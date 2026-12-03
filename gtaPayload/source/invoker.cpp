#include "invoker.h"
#include "natives.h"
#include <stdio.h>
#include <string.h>
#include <orbis/libkernel.h>
#include <Detour.h>

struct NativeReg157 {
	NativeReg157* nextRegistration;
	void* handlers[7];
	uint32_t numEntries;
	uint64_t hashes[7];
};

NativeReg157** registrationTable157 = nullptr;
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

u64 getNativeAddressByHash(u64 hash) {
	if (!registrationTable157) return 0;
	NativeReg157* table = registrationTable157[hash & 0xFF];
	for (; table; table = table->nextRegistration) {
		for (uint32_t i = 0; i < table->numEntries; i++) {
			if (hash == table->hashes[i]) {
				return (u64)table->handlers[i];
			}
		}
	}
	return 0;
}

void nativeCall(u64 hash) {
	u64 handler = getNativeAddressByHash(hash);
	if (handler) {
		((void(*)(NativeArg_s*))handler)(&nativeArg);
		setVectors();
	}
}

uintptr_t findPatternSafe(uintptr_t start, size_t length, const uint8_t* pattern, const char* mask) {
	if (!start || length == 0) return 0;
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

Detour tickDetour;
void (*origScriptTick)(void* a1, void* a2) = nullptr;

void hookScriptTick(void* a1, void* a2) {
	if (origScriptTick) {
		origScriptTick(a1, a2);
	}
	_main();
}

bool initInvoker157() {
	OrbisKernelModuleInfo modInfo;
	memset(&modInfo, 0, sizeof(modInfo));
	modInfo.size = sizeof(modInfo);

	int ret = sceKernelGetModuleInfo(0, &modInfo);
	printf("[GTAV-157] sceKernelGetModuleInfo ret: 0x%x\n", ret);
	if (ret != 0) return false;

	uintptr_t textBase = (uintptr_t)modInfo.segmentInfo[0].address;
	size_t textSize = modInfo.segmentInfo[0].size;
	printf("[GTAV-157] eboot.bin base: 0x%lx | tamanho: 0x%lx\n", textBase, textSize);

	if (!textBase || textSize < 0x100000) return false;

	// 1. Native Registration Table (GTA V PS4 1.57)
	const uint8_t regPat[] = { 0x48, 0x8D, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x48, 0x8B, 0x14, 0xC1, 0x48, 0x85, 0xD2 };
	const char* regMask = "xxx????xxxxxxx";
	uintptr_t regAddr = findPatternSafe(textBase, textSize, regPat, regMask);

	if (regAddr) {
		int32_t relOffset = *(int32_t*)(regAddr + 3);
		registrationTable157 = (NativeReg157**)(regAddr + 7 + relOffset);
		printf("[GTAV-157] NativeTable: 0x%lx\n", (uintptr_t)registrationTable157);
	}
	else {
		printf("[GTAV-157] NativeTable NAO encontrada!\n");
		return false;
	}

	// 2. Hook no Script Thread Tick (DOES_CAM_EXIST / Script VM Tick 1.57)
	// Assinatura padrao da funcao de tick de scripts do RAGE Engine PS4
	const uint8_t tickPat[] = { 0x55, 0x48, 0x89, 0xE5, 0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x53, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x89, 0xFB, 0x80, 0x7F, 0x00, 0x00 };
	const char* tickMask = "xxxxxxxxxxxxxxxxxxxxxx??";
	uintptr_t tickAddr = findPatternSafe(textBase, textSize, tickPat, tickMask);

			if (tickAddr) {
		printf("[GTAV-157] Aplicando Detour em: 0x%lx\n", tickAddr);
		Detour_Construct(&tickDetour, DetourMode_x64);
		origScriptTick = (void(*)(void*, void*))Detour_DetourFunction(&tickDetour, tickAddr, (void*)hookScriptTick);
		return true;
	}



	printf("[GTAV-157] TickHook NAO encontrado!\n");
	return false;
}
