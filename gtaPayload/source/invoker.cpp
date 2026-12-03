#include "invoker.h"
#include "natives.h"
#include <stdio.h>
#include <string.h>

extern "C" {
	int sceKernelGetModuleInfo(int handle, void* info);
}

struct ModuleSegmentInfo {
	uint64_t baseAddr;
	uint32_t size;
	int32_t prot;
};

struct ModuleInfo {
	size_t size;
	char name[256];
	ModuleSegmentInfo segmentInfo[4];
	uint32_t segmentCount;
	uint8_t fingerprint[20];
};

NativeArg_s nativeArg;
u64 args[32];

void resetArgs() {
	nativeArg.argCount = 0;
	nativeArg.vectorCount = 0;
	nativeArg.argValues = args;
	nativeArg.returnValue = args;
}

void setVectors() {
	while (nativeArg.vectorCount) {
		nativeArg.vectorCount--;
		Vector3* vec = nativeArg.argVectors[nativeArg.vectorCount];
		vec->x = nativeArg.tempVectors[nativeArg.vectorCount].x;
		vec->y = nativeArg.tempVectors[nativeArg.vectorCount].y;
		vec->z = nativeArg.tempVectors[nativeArg.vectorCount].z;
	}
}

struct NativeReg157 {
	NativeReg157* nextRegistration;
	void* handlers[7];
	uint32_t numEntries;
	uint64_t hashes[7];
};

NativeReg157** registrationTable157 = nullptr;

void* getNativeAddressByHash(u64 hash) {
	if (!registrationTable157) return nullptr;
	NativeReg157* table = registrationTable157[hash & 0xFF];
	for (; table; table = table->nextRegistration) {
		for (uint32_t i = 0; i < table->numEntries; i++) {
			if (hash == table->hashes[i]) {
				return table->handlers[i];
			}
		}
	}
	return nullptr;
}

void nativeCall(u64 hash) {
	void* handler = getNativeAddressByHash(hash);
	if (handler) {
		((void(*)(NativeArg_s*))handler)(&nativeArg);
		setVectors();
	}
}

uintptr_t findPatternSafe(uintptr_t start, size_t length, const uint8_t* pattern, const char* mask) {
	size_t maskLen = strlen(mask);
	if (length < maskLen) return 0;

	for (size_t i = 0; i <= length - maskLen; i++) {
		bool found = true;
		for (size_t j = 0; j < maskLen; j++) {
			if (mask[j] != '?' && *(uint8_t*)(start + i + j) != pattern[j]) {
				found = false;
				break;
			}
		}
		if (found) return start + i;
	}
	return 0;
}

bool initInvoker157() {
	ModuleInfo modInfo;
	memset(&modInfo, 0, sizeof(modInfo));
	modInfo.size = sizeof(modInfo);

	if (sceKernelGetModuleInfo(0, &modInfo) != 0) {
		printf("[GTAV-157] Falha ao obter ModuleInfo do eboot.bin\n");
		return false;
	}

	uintptr_t textBase = modInfo.segmentInfo[0].baseAddr;
	size_t textSize = modInfo.segmentInfo[0].size;
	printf("[GTAV-157] eboot.bin base: 0x%lx | tamanho: 0x%lx\n", textBase, textSize);

	// 1. Assinatura da Native Registration Table (GTA V 1.57 PS4)
	const uint8_t regPat[] = { 0x48, 0x8D, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x48, 0x8B, 0x14, 0xC1, 0x48, 0x85, 0xD2 };
	const char* regMask = "xxx????xxxxxxx";
	uintptr_t regAddr = findPatternSafe(textBase, textSize, regPat, regMask);

	if (regAddr) {
		int32_t relOffset = *(int32_t*)(regAddr + 3);
		registrationTable157 = (NativeReg157**)(regAddr + 7 + relOffset);
		printf("[GTAV-157] NativeTable encontrada em: 0x%lx\n", (uintptr_t)registrationTable157);
	}
	else {
		printf("[GTAV-157] NativeTable nao encontrada.\n");
		return false;
	}

	// 2. Assinatura do Loop Principal (GET_FRAME_COUNT / Script Tick 1.57)
	const uint8_t tickPat[] = { 0x8B, 0x05, 0x00, 0x00, 0x00, 0x00, 0x89, 0x03, 0xC3 };
	const char* tickMask = "xx????xxx";
	uintptr_t tickAddr = findPatternSafe(textBase, textSize, tickPat, tickMask);

	if (tickAddr) {
		printf("[GTAV-157] TickHook encontrado em: 0x%lx\n", tickAddr);
	}
	else {
		printf("[GTAV-157] TickHook nao encontrado.\n");
		return false;
	}

	return true;
}
