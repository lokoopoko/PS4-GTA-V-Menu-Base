#include "invoker.h"
#include <orbis/libkernel.h>
#include <sys/mman.h>
#include <string.h>

NativeArg_s nativeArg;
u64 args[30];

struct NativeRegistration {
	NativeRegistration* nextRegistration;
	u64 handlers[7];
	u32 numEntries;
	u64 hashes[7];
};

static NativeRegistration** g_registrationTable = nullptr;
static u64 g_ebootBase = 0;

void setVectors() {
	while (nativeArg.vectorCount) {
		nativeArg.vectorCount--;

		Vector3* argVector = nativeArg.argVectors[nativeArg.vectorCount];
		Vector4 tempVector = nativeArg.tempVectors[nativeArg.vectorCount];
		argVector->x = tempVector.x;
		argVector->y = tempVector.y;
		argVector->z = tempVector.z;
	}
}

void resetArgs() {
	nativeArg.argCount = 0;
	nativeArg.vectorCount = 0;
	nativeArg.argValues = nativeArg.returnValue = args;
}

static u64 findPattern(u64 start, size_t length, const u8* pattern, const char* mask) {
	size_t maskLen = strlen(mask);
	for (size_t i = 0; i < length - maskLen; i++) {
		bool found = true;
		for (size_t j = 0; j < maskLen; j++) {
			if (mask[j] != '?' && pattern[j] != *(u8*)(start + i + j)) {
				found = false;
				break;
			}
		}
		if (found) return start + i;
	}
	return 0;
}

extern "C" void _main(void);

// Hook chamado a cada frame dentro da thread principal do GTA V (1.57)
static u8 originalBytes[14];
static u64 hookTargetAddr = 0;

static void hookStub() {
	_main();
}

bool initInvoker157() {
	OrbisKernelModuleInfo modInfo;
	modInfo.size = sizeof(modInfo);

	// Modulo 0 sempre e o eboot.bin do jogo ativo (CUSA00411 ou CUSA00419)
	if (sceKernelGetModuleInfo(0, &modInfo) != 0) {
		return false;
	}

	g_ebootBase = (u64)modInfo.segmentInfo[0].address;
	size_t textSize = modInfo.segmentInfo[0].size;

	// Pattern Scan da NativeRegistrationTable (compativel com CUSA00411 e CUSA00419 v1.57)
	const u8 regPat[] = { 0x48, 0x8D, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x48, 0x8B, 0x14, 0xFA, 0x48, 0x85, 0xD2 };
	u64 regMatch = findPattern(g_ebootBase, textSize, regPat, "xxx????xxxxxxx");
	if (regMatch) {
		int32_t rel = *(int32_t*)(regMatch + 3);
		g_registrationTable = (NativeRegistration**)(regMatch + 7 + rel);
	}

	// Pattern Scan do loop de tick do script (IS_PLAYER_ONLINE / ScriptTick 1.57)
	const u8 tickPat[] = { 0x48, 0x89, 0x5C, 0x24, 0x08, 0x57, 0x48, 0x83, 0xEC, 0x20, 0x80, 0x3D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x74 };
	hookTargetAddr = findPattern(g_ebootBase, textSize, tickPat, "xxxxxxxxxxxx????xx");

	if (hookTargetAddr) {
		// Torna a pagina de codigo gravavel e redireciona para o menu
		u64 pageStart = hookTargetAddr & ~0x3FFFULL;
		mprotect((void*)pageStart, 0x8000, PROT_READ | PROT_WRITE | PROT_EXEC);
		memcpy(originalBytes, (void*)hookTargetAddr, 14);

		// Jump absoluto 64-bit: FF 25 00 00 00 00 + [8 bytes endereco]
		u8 jmp[14] = { 0xFF, 0x25, 0x00, 0x00, 0x00, 0x00 };
		*(u64*)(jmp + 6) = (u64)&hookStub;
		memcpy((void*)hookTargetAddr, jmp, 14);
	}

	return (g_registrationTable != nullptr);
}

u64 getNativeAddressByHash(u64 hash) {
	if (!g_registrationTable) return 0;

	NativeRegistration* table = g_registrationTable[hash & 0xFF];
	for (; table; table = table->nextRegistration) {
		for (u32 i = 0; i < table->numEntries; i++) {
			if (table->hashes[i] == hash) {
				return table->handlers[i];
			}
		}
	}
	return 0;
}
