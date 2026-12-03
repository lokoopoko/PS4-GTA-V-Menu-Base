#include <Common.h>
#include <Utilities.h>
#include "natives.h"
#include "menu.h"
#include "lib.h"
#include "vehicles.h"

bool init = false;
int frameCount = 0;
Menu menu;

// Variaveis Self & Rank
bool superJump = false;
bool superRun = false;
bool explosiveAmmo = false;
bool explosiveMelee = false;

// Variaveis Veiculos
Color vehPrimaryRGB = { 255, 0, 0, 255 };
Color vehSecondaryRGB = { 0, 0, 0, 255 };
Color vehNeonRGB = { 0, 255, 255, 255 };
Color vehSmokeRGB = { 255, 255, 255, 255 };
int bennysWheelIndex = 0;
int f1WheelIndex = 0;

// Variaveis Online Players (Money Drop & RP Drop)
Player selectedPlayer = 0;
bool moneyDropLoop[32] = { false };
bool rpDropLoop[32] = { false };
int dropAmount = 2500;

// --- FUNCOES DE NIVEL (RP) & UNLOCK ALL ---
int levelToRP(int level) {
	if (level <= 1) return 0;
	if (level == 120) return 2165850;
	if (level == 500) return 17425850;
	if (level >= 8000) return 1787576850;
	return (level * level * 25) + (level * 8000);
}

void setSelfLevel(int level) {
	int rp = levelToRP(level);
	STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY("MP0_CHAR_SET_RP_GIFT_ADMIN"), rp, true);
	STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY("MP1_CHAR_SET_RP_GIFT_ADMIN"), rp, true);
	STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY("MP0_CHAR_XP_FM"), rp, true);
	STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY("MP1_CHAR_XP_FM"), rp, true);
	menu.drawFeedNotification("Nivel atualizado! Troque de sessao para aplicar.", "Rank");
}

void levelKeyboardHandler(char* text) {
	int lvl = atoi(text);
	if (lvl >= 1 && lvl <= 8000) {
		setSelfLevel(lvl);
	}
	else {
		menu.drawFeedNotification("Digite um nivel entre 1 e 8000", "Erro");
	}
}

void unlockAll() {
	char statName[64];
	const char* prefixes[] = { "MP0_", "MP1_" };

	for (int p = 0; p < 2; p++) {
		// Pinturas Faciais (Face Paints)
		snprintf(statName, sizeof(statName), "%sCHAR_FM_FACEPAINT_UNLCK", prefixes[p]);
		STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);

		// Tatuagens
		for (int i = 0; i < 50; i++) {
			snprintf(statName, sizeof(statName), "%sTATTOO_FM_UNLOCKS_%d", prefixes[p], i);
			STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);
		}

		// Roupas, Mascaras e Cabelos
		for (int i = 0; i < 60; i++) {
			snprintf(statName, sizeof(statName), "%sCLTHS_AVAILABLE_HAIR_%d", prefixes[p], i);
			STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);
			snprintf(statName, sizeof(statName), "%sCLTHS_AVAILABLE_OUTFIT_%d", prefixes[p], i);
			STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);
			snprintf(statName, sizeof(statName), "%sCLTHS_AVAILABLE_JBIB_%d", prefixes[p], i);
			STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);
			snprintf(statName, sizeof(statName), "%sCLTHS_AVAILABLE_LEGS_%d", prefixes[p], i);
			STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);
			snprintf(statName, sizeof(statName), "%sCLTHS_AVAILABLE_FEET_%d", prefixes[p], i);
			STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);
			snprintf(statName, sizeof(statName), "%sCLTHS_AVAILABLE_BERD_%d", prefixes[p], i);
			STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);
		}

		// Habilidades 100%
		const char* skills[] = { "STAMINA", "STRENGTH", "LUNG_CAPACITY", "WHEELIE_ABILITY", "FLYING_ABILITY", "SHOOTING_ABILITY", "STEALTH_ABILITY" };
		for (int s = 0; s < 7; s++) {
			snprintf(statName, sizeof(statName), "%sSCRIPT_INCREASE_%s", prefixes[p], skills[s]);
			STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), 100, true);
		}

		// Tuning LSC e Armas
		snprintf(statName, sizeof(statName), "%sCHAR_FM_CARMOD_1_UNLCK", prefixes[p]);
		STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);
		snprintf(statName, sizeof(statName), "%sCHAR_FM_CARMOD_2_UNLCK", prefixes[p]);
		STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);
		snprintf(statName, sizeof(statName), "%sCHAR_FM_WEAP_UNLOCKED", prefixes[p]);
		STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);
		snprintf(statName, sizeof(statName), "%sCHAR_FM_WEAP_UNLOCKED2", prefixes[p]);
		STATS::STAT_SET_INT(GAMEPLAY::GET_HASH_KEY(statName), -1, true);
	}

	menu.drawFeedNotification("Unlock All + Pinturas Faciais ativado!", "Sucesso");
}

void selfLoops() {
	Player player = PLAYER::PLAYER_ID();

	if (superJump) GAMEPLAY::SET_SUPER_JUMP_THIS_FRAME(player);
	if (superRun) PLAYER::SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER(player, 1.49f);
	else PLAYER::SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER(player, 1.0f);
	if (explosiveAmmo) GAMEPLAY::SET_EXPLOSIVE_AMMO_THIS_FRAME(player);
	if (explosiveMelee) GAMEPLAY::SET_EXPLOSIVE_MELEE_THIS_FRAME(player);
}

void rankMenu() {
	menu.banner("Dar / Diminuir Nivel");
	menu.option("Diminuir para Nivel 1").call(setSelfLevel, 1);
	menu.option("Setar Nivel 120").call(setSelfLevel, 120);
	menu.option("Setar Nivel 500").call(setSelfLevel, 500);
	menu.option("Setar Nivel 8000 (Max)").call(setSelfLevel, 8000);
	menu.option("Digitar Nivel Manualmente").keyboard(levelKeyboardHandler, 5);
}

void selfOptions() {
	menu.banner("Self Options");

	bool godmode = PLAYER::GET_PLAYER_INVINCIBLE(PLAYER::PLAYER_ID());
	menu.option("Godmode").data(godmode).call(PLAYER::SET_PLAYER_INVINCIBLE, PLAYER::PLAYER_ID(), !godmode);

	bool invisibility = !ENTITY::IS_ENTITY_VISIBLE(PLAYER::PLAYER_PED_ID());
	menu.option("Invisibility").data(invisibility).call(ENTITY::SET_ENTITY_VISIBLE, PLAYER::PLAYER_PED_ID(), invisibility, false);

	menu.option("Fast Run").toggle(&superRun);
	menu.option("Super Jump").toggle(&superJump);
	menu.option("Explosive Ammo").toggle(&explosiveAmmo);
	menu.option("Explosive Melee").toggle(&explosiveMelee);
	menu.option("Clear Wanted Level").call(PLAYER::CLEAR_PLAYER_WANTED_LEVEL, PLAYER::PLAYER_ID());
	menu.option("Dar / Diminuir Nivel (RP)").submenu(rankMenu);
	menu.option("Unlock All (Incl. Pinturas Faciais)").call(unlockAll);
}

// --- ONLINE PLAYERS (MONEY DROP & RP DROP) ---
void dropCashOnce(Player target, int amount) {
	Ped targetPed = PLAYER::GET_PLAYER_PED(target);
	if (ENTITY::DOES_ENTITY_EXIST(targetPed)) {
		Hash moneyBag = 0x113FD533;
		STREAMING::REQUEST_MODEL(moneyBag);
		if (STREAMING::HAS_MODEL_LOADED(moneyBag)) {
			Vector3 coords = ENTITY::GET_ENTITY_COORDS(targetPed, true);
			OBJECT::CREATE_AMBIENT_PICKUP(0xCE6FDD6B, coords.x, coords.y, coords.z + 1.5f, 0, amount, moneyBag, false, true);
		}
	}
}

void dropRPOnce(Player target) {
	Ped targetPed = PLAYER::GET_PLAYER_PED(target);
	if (ENTITY::DOES_ENTITY_EXIST(targetPed)) {
		Hash rpProp = 0xE5751C82;
		STREAMING::REQUEST_MODEL(rpProp);
		if (STREAMING::HAS_MODEL_LOADED(rpProp)) {
			Vector3 coords = ENTITY::GET_ENTITY_COORDS(targetPed, true);
			OBJECT::CREATE_AMBIENT_PICKUP(0x2C014CA6, coords.x, coords.y, coords.z + 1.5f, 0, 1000, rpProp, false, true);
		}
	}
}

void onlineLoops() {
	for (int i = 0; i < 32; i++) {
		if (NETWORK::NETWORK_IS_PLAYER_ACTIVE(i)) {
			if (moneyDropLoop[i]) dropCashOnce(i, dropAmount);
			if (rpDropLoop[i]) dropRPOnce(i);
		}
		else {
			moneyDropLoop[i] = false;
			rpDropLoop[i] = false;
		}
	}
}

void dropAmountKeyboardHandler(char* text) {
	int val = atoi(text);
	if (val > 0 && val <= 10000000) {
		dropAmount = val;
		menu.drawFeedNotification("Valor do Drop atualizado!", "Money Drop");
	}
}

void selectedPlayerMenu() {
	char* pName = PLAYER::GET_PLAYER_NAME(selectedPlayer);
	menu.banner(pName ? pName : (char*)"Player");
	menu.option("Dropar Dinheiro (Unico)").call(dropCashOnce, selectedPlayer, dropAmount);
	menu.option("Loop Money Drop (Continuo)").toggle(&moneyDropLoop[selectedPlayer]);
	menu.option("Valor por Saco ($)").scroller(&dropAmount, 2500, 100000, true, true);
	menu.option("Digitar Valor do Drop").keyboard(dropAmountKeyboardHandler, 8);
	menu.option("Dropar Nivel / RP (Unico)").call(dropRPOnce, selectedPlayer);
	menu.option("Loop RP Drop (Subir Nivel Player)").toggle(&rpDropLoop[selectedPlayer]);
}

void onlinePlayersMenu() {
	menu.banner("Online Players");
	for (int i = 0; i < 32; i++) {
		if (NETWORK::NETWORK_IS_PLAYER_ACTIVE(i)) {
			char* name = PLAYER::GET_PLAYER_NAME(i);
			menu.option(name ? name : (char*)"Player");
			if (menu.pressed()) {
				selectedPlayer = i;
				menu.changeSubmenu(selectedPlayerMenu);
			}
		}
	}
}

// --- MODS DE VEICULOS (LSC, RGB, BENNYS, F1, SALVAR NA GARAGEM) ---
Vehicle getCurrentVehicle() {
	Ped ped = PLAYER::PLAYER_PED_ID();
	if (PED::IS_PED_IN_ANY_VEHICLE(ped, false)) {
		return PED::GET_VEHICLE_PED_IS_USING(ped);
	}
	return 0;
}

void repairVehicle() {
	Vehicle veh = getCurrentVehicle();
	if (veh) {
		VEHICLE::SET_VEHICLE_FIXED(veh);
		VEHICLE::SET_VEHICLE_DEFORMATION_FIXED(veh);
		VEHICLE::SET_VEHICLE_DIRT_LEVEL(veh, 0.0f);
		menu.drawFeedNotification("Veiculo reparado!", "LSC");
	}
}

void maxUpgradeVehicle() {
	Vehicle veh = getCurrentVehicle();
	if (veh) {
		VEHICLE::SET_VEHICLE_MOD_KIT(veh, 0);
		for (int i = 0; i < 50; i++) {
			if (i == 23 || i == 24) continue;
			int maxMods = VEHICLE::GET_NUM_VEHICLE_MODS(veh, i);
			if (maxMods > 0) VEHICLE::SET_VEHICLE_MOD(veh, i, maxMods - 1, false);
		}
		VEHICLE::TOGGLE_VEHICLE_MOD(veh, 18, true);
		VEHICLE::TOGGLE_VEHICLE_MOD(veh, 20, true);
		VEHICLE::TOGGLE_VEHICLE_MOD(veh, 22, true);
		VEHICLE::SET_VEHICLE_WINDOW_TINT(veh, 1);
		VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(veh, false);
		menu.drawFeedNotification("Tunagem Maxima aplicada!", "LSC");
	}
}

void applyPrimaryRGB() {
	Vehicle veh = getCurrentVehicle();
	if (veh) VEHICLE::SET_VEHICLE_CUSTOM_PRIMARY_COLOUR(veh, vehPrimaryRGB.r, vehPrimaryRGB.g, vehPrimaryRGB.b);
}

void applySecondaryRGB() {
	Vehicle veh = getCurrentVehicle();
	if (veh) VEHICLE::SET_VEHICLE_CUSTOM_SECONDARY_COLOUR(veh, vehSecondaryRGB.r, vehSecondaryRGB.g, vehSecondaryRGB.b);
}

void applyNeonRGB() {
	Vehicle veh = getCurrentVehicle();
	if (veh) {
		for (int i = 0; i < 4; i++) VEHICLE::SET_VEHICLE_NEON_LIGHT_ENABLED(veh, i, true);
		VEHICLE::SET_VEHICLE_NEON_LIGHTS_COLOUR(veh, vehNeonRGB.r, vehNeonRGB.g, vehNeonRGB.b);
	}
}

void applySmokeRGB() {
	Vehicle veh = getCurrentVehicle();
	if (veh) {
		VEHICLE::SET_VEHICLE_MOD_KIT(veh, 0);
		VEHICLE::TOGGLE_VEHICLE_MOD(veh, 20, true);
		VEHICLE::SET_VEHICLE_TYRE_SMOKE_COLOR(veh, vehSmokeRGB.r, vehSmokeRGB.g, vehSmokeRGB.b);
	}
}

void applyBennysWheels(int wheelType) {
	Vehicle veh = getCurrentVehicle();
	if (veh) {
		VEHICLE::SET_VEHICLE_MOD_KIT(veh, 0);
		VEHICLE::SET_VEHICLE_WHEEL_TYPE(veh, wheelType);
		VEHICLE::SET_VEHICLE_MOD(veh, 23, bennysWheelIndex, false);
		VEHICLE::SET_VEHICLE_MOD(veh, 24, bennysWheelIndex, false);
	}
}

void applyF1Wheels() {
	Vehicle veh = getCurrentVehicle();
	if (veh) {
		VEHICLE::SET_VEHICLE_MOD_KIT(veh, 0);
		VEHICLE::SET_VEHICLE_WHEEL_TYPE(veh, 10);
		VEHICLE::SET_VEHICLE_MOD(veh, 23, f1WheelIndex, false);
		VEHICLE::SET_VEHICLE_MOD(veh, 24, f1WheelIndex, false);
	}
}

void prepareGarageSave() {
	Vehicle veh = getCurrentVehicle();
	if (veh) {
		ENTITY::SET_ENTITY_AS_MISSION_ENTITY(veh, true, true);
		VEHICLE::SET_VEHICLE_IS_STOLEN(veh, false);
		VEHICLE::SET_VEHICLE_HAS_BEEN_OWNED_BY_PLAYER(veh, true);
		DECORATOR::DECOR_SET_INT(veh, "MPBitset", 0);
		DECORATOR::DECOR_REMOVE(veh, "Player_Vehicle");
		menu.drawFeedNotification("Veiculo liberado! Entre na garagem cheia e substitua um carro.", "Garagem");
	}
}

void vehicleModsMenu() {
	menu.banner("Vehicle Mods (LSC)");
	menu.option("Max Upgrade (LSC Full)").call(maxUpgradeVehicle);
	menu.option("Repair & Wash").call(repairVehicle);
	menu.option("Pintura Primaria RGB").editColor(&vehPrimaryRGB, false, applyPrimaryRGB);
	menu.option("Pintura Secundaria RGB").editColor(&vehSecondaryRGB, false, applySecondaryRGB);
	menu.option("Neon RGB").editColor(&vehNeonRGB, false, applyNeonRGB);
	menu.option("Fumaca Pneu RGB").editColor(&vehSmokeRGB, false, applySmokeRGB);
	menu.option("Modelo Roda Benny's").scroller(&bennysWheelIndex, 0, 215, true, true);
	menu.option("Aplicar Benny's Originals").call(applyBennysWheels, 8);
	menu.option("Aplicar Benny's Bespoke").call(applyBennysWheels, 9);
	menu.option("Modelo Roda F1").scroller(&f1WheelIndex, 0, 25, false, true);
	menu.option("Aplicar Rodas F1 (Open Wheel)").call(applyF1Wheels);
	menu.option("Liberar para Salvar na Garagem").call(prepareGarageSave);
}

void vehSpawnKeyboardHandler(char* text) {
	Hash vehHash = GAMEPLAY::GET_HASH_KEY(text);
	if (STREAMING::IS_MODEL_A_VEHICLE(vehHash)) menu.vehicleToSpawn = vehHash;
	else menu.drawFeedNotification("Invalid vehicle model", "Error");
}

void vehSpawnHandler() {
	if (menu.vehicleToSpawn) {
		if (STREAMING::HAS_MODEL_LOADED(menu.vehicleToSpawn)) {
			Ped playerPed = PLAYER::PLAYER_PED_ID();
			Vector3 myCoords = ENTITY::GET_ENTITY_COORDS(playerPed, false);
			Vehicle newVehicle = VEHICLE::CREATE_VEHICLE(menu.vehicleToSpawn, myCoords.x, myCoords.y, myCoords.z, ENTITY::GET_ENTITY_HEADING(playerPed), true, false);

			if (ENTITY::DOES_ENTITY_EXIST(newVehicle)) {
				float currentSpeed = 0;
				if (PED::IS_PED_IN_ANY_VEHICLE(playerPed, false)) {
					Vehicle currentVehicle = PED::GET_VEHICLE_PED_IS_USING(playerPed);
					currentSpeed = ENTITY::GET_ENTITY_SPEED(currentVehicle);
					VEHICLE::DELETE_VEHICLE(&currentVehicle);
				}

				PED::SET_PED_INTO_VEHICLE(playerPed, newVehicle, -1);
				VEHICLE::SET_VEHICLE_FORWARD_SPEED(newVehicle, currentSpeed);
				STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(menu.vehicleToSpawn);
				menu.vehicleToSpawn = 0;
			}
		}
		else {
			STREAMING::REQUEST_MODEL(menu.vehicleToSpawn);
		}
	}
}

void renderVehList(const char* title, const VehInfo* list, int count) {
	menu.banner((char*)title);
	for (int i = 0; i < count; i++) {
		menu.option((char*)list[i].name).vehicleSpawn(GAMEPLAY::GET_HASH_KEY((char*)list[i].model));
	}
}

void subSuper() { renderVehList("Super", vehSuper, sizeof(vehSuper) / sizeof(VehInfo)); }
void subSports() { renderVehList("Sports", vehSports, sizeof(vehSports) / sizeof(VehInfo)); }
void subClassics() { renderVehList("Sports Classics", vehClassics, sizeof(vehClassics) / sizeof(VehInfo)); }
void subMuscle() { renderVehList("Muscle", vehMuscle, sizeof(vehMuscle) / sizeof(VehInfo)); }
void subBikes() { renderVehList("Motorcycles", vehMotorcycles, sizeof(vehMotorcycles) / sizeof(VehInfo)); }
void subOffRoad() { renderVehList("Off-Road", vehOffRoad, sizeof(vehOffRoad) / sizeof(VehInfo)); }
void subAir() { renderVehList("Planes & Helis", vehPlanesHelis, sizeof(vehPlanesHelis) / sizeof(VehInfo)); }
void subMilitary() { renderVehList("Military & Emergency", vehMilitaryEmergency, sizeof(vehMilitaryEmergency) / sizeof(VehInfo)); }
void subOther() { renderVehList("SUVs, Sedans & Compacts", vehSUVsSedansCompacts, sizeof(vehSUVsSedansCompacts) / sizeof(VehInfo)); }

void vehicleSpawner() {
	menu.banner("Vehicle Spawner");
	menu.option("Super").submenu(subSuper);
	menu.option("Sports").submenu(subSports);
	menu.option("Sports Classics").submenu(subClassics);
	menu.option("Muscle").submenu(subMuscle);
	menu.option("Motorcycles").submenu(subBikes);
	menu.option("Off-Road").submenu(subOffRoad);
	menu.option("Planes & Helis").submenu(subAir);
	menu.option("Military & Emergency").submenu(subMilitary);
	menu.option("SUVs, Sedans & Compacts").submenu(subOther);
	menu.option("Custom (Digitar Nome)").keyboard(vehSpawnKeyboardHandler, 20);
}

void bannerSettings() {
	menu.banner("Banner Settings");
	menu.option("Color").editColor(&menu.bannerColor, true);
	menu.option("Indicator Color").editColor(&menu.indicatorColor, true);
	menu.option("Text Color").editColor(&menu.bannerTextColor, true);
	menu.option("Text Font").scroller(&menu.titleFont);
}
void optionSettings() {
	menu.banner("Option Settings");
	menu.option("Background Color").editColor(&menu.bodyColor, true);
	menu.option("Scroller Color").editColor(&menu.scrollerColor, true);
	menu.option("Text Active Color").editColor(&menu.optionsActiveColor, true);
	menu.option("Text Inactive Color").editColor(&menu.optionsInactiveColor, true);
	menu.option("Text Font").scroller(&menu.optionsFont);
	menu.option("Max Options").scroller(&menu.maxOptions, 1, 30, false, false);
}
void instructionSettings() {
	menu.banner("Instruction Settings");
	menu.option("Show").toggle(&menu.instructions);
	menu.option("Color").editColor(&menu.instructionsColor, true);
}
void menuSettings() {
	menu.banner("Menu Settings");
	menu.option("Banner Settings").submenu(bannerSettings);
	menu.option("Option Settings").submenu(optionSettings);
	menu.option("Instruction Settings").submenu(instructionSettings);
	menu.option("Sounds").toggle(&menu.sounds);
}

void mainMenu() {
	menu.banner("GTA V 1.57 Menu");
	menu.option("Self Options & Rank").submenu(selfOptions);
	menu.option("Online Players (Money / RP Drop)").submenu(onlinePlayersMenu);
	menu.option("Vehicle Spawner (Todos)").submenu(vehicleSpawner);
	menu.option("Vehicle Mods (LSC / RGB / F1)").submenu(vehicleModsMenu);
	menu.option("Settings").submenu(menuSettings);
}

extern "C" void _main(void) {
	if (!init) {
		resolveLibs();
		menu = Menu(mainMenu);
		init = true;
	}

	int newFrameCount = GAMEPLAY::GET_FRAME_COUNT();
	if (newFrameCount > frameCount) {
		frameCount = newFrameCount;

		menu.monitorButtons();

		selfLoops();
		onlineLoops();
		vehSpawnHandler();

		if (menu.open) {
			menu.run();
		}
	}
}
void sendNotification(const char* text) {
	OrbisNotificationRequest notifyBuffer;
	memset(&notifyBuffer, 0, sizeof(notifyBuffer));
	notifyBuffer.type = NotificationRequest;
	notifyBuffer.unk3 = 0;
	notifyBuffer.useIconImageUri = 1;
	notifyBuffer.targetId = -1;
	strcpy(notifyBuffer.iconUri, "cxml://psnotification/tex_icon_system");
	strncpy(notifyBuffer.message, text, sizeof(notifyBuffer.message) - 1);
	sceKernelSendNotificationRequest(0, &notifyBuffer, sizeof(notifyBuffer), 0);
}

void* initThread(void* arg) {
	sceKernelSleep(10);

	if (initInvoker157()) {
		sendNotification("GTA V 1.57 Menu Ativado!\nPressione R1 + X");
	}
	else {
		sendNotification("Plugin Carregado!\nVeja o Klog para assinaturas");
	}

	return nullptr;
}
	else {
		if (sendNotif) sendNotif(222, "Plugin Carregado!\nHook 1.57 pendente");
	}

	return nullptr;
}

extern "C" __attribute__((visibility("default"))) int plugin_load(int argc, const char* argv[]) {
	OrbisPthread thread;
	scePthreadCreate(&thread, NULL, initThread, NULL, "GTAV_Init_Thread");
	return 0;
}

extern "C" __attribute__((visibility("default"))) int plugin_unload(int argc, const char* argv[]) {
	return 0;
}

extern "C" int module_start(size_t argc, const void* args) {
	return 0;
}

extern "C" int module_stop(size_t argc, const void* args) {
	return 0;
}
extern "C" {
	extern __attribute__((visibility("default"))) const char g_pluginName[] = "GTA V 1.57 Menu";
	extern __attribute__((visibility("default"))) const char g_pluginDesc[] = "Mod Menu Completo 1.57 (R1 + X)";
	extern __attribute__((visibility("default"))) const char g_pluginAuth[] = "lokoopoko";
	__attribute__((visibility("default"))) uint32_t g_pluginVersion = 0x00000100;
}
