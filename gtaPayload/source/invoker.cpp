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

NativeRegistration** registrationTable = nullptr;
uintptr_t tickHookAddr = 0;

struct NativeArg {
	uint64_t* returnValue;
	uint32_t argCount;
	uint64_t* argValues;
	uint32_t vectorCount;
	Vector3* vectorSpace[4];
	Vector4 tempVectors[4];
};

NativeArg nativeArg;
uint64_t args[32];
uint64_t retVal[3];

void resetArgs() {
	nativeArg.argCount = 0;
	nativeArg.vectorCount = 0;
	nativeArg.argValues = args;
	nativeArg.returnValue = retVal;
}

void setVectors() {
	while (nativeArg.vectorCount) {
		nativeArg.vectorCount--;
		Vector3* vec = nativeArg.vectorSpace[nativeArg.vectorCount];
		vec->x = nativeArg.tempVectors[nativeArg.vectorCount].x;
		vec->y = nativeArg.tempVectors[nativeArg.vectorCount].y;
		vec->z = nativeArg.tempVectors[nativeArg.vectorCount].z;
	}
}

void* getNativeHandler(uint64_t hash) {
	if (!registrationTable) return nullptr;
	NativeRegistration* table = registrationTable[hash & 0xFF];
	for (; table; table = table->nextRegistration) {
		for (uint32_t i = 0; i < table->numEntries; i++) {
			if (hash == table->hashes[i]) {
				return table->handlers[i];
			}
		}
	}
	return nullptr;
}

void nativeCall(uint64_t hash) {
	void* handler = getNativeHandler(hash);
	if (handler) {
		((void(*)(NativeArg*))handler)(&nativeArg);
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

extern "C" void _main(void);

uint8_t originalBytes[16];
void (*originalTick)(void) = nullptr;

void hookedTick() {
	if (originalTick) {
		originalTick();
	}
	_main();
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
		registrationTable = (NativeRegistration**)(regAddr + 7 + relOffset);
		printf("[GTAV-157] NativeTable encontrada em: 0x%lx\n", (uintptr_t)registrationTable);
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
