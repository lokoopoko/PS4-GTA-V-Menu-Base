#pragma once

struct VehInfo {
	const char* name;
	const char* model;
};

static const VehInfo vehSuper[] = {
	{"Adder", "adder"}, {"Autarch", "autarch"}, {"Banshee 900R", "banshee2"}, {"Bullet", "bullet"},
	{"Cheetah", "cheetah"}, {"Cyclone", "cyclone"}, {"Deveste Eight", "deveste"}, {"Emerus", "emerus"},
	{"Entity XF", "entityxf"}, {"Entity XXR", "entity2"}, {"ETR1", "sheava"}, {"FMJ", "fmj"},
	{"Furia", "furia"}, {"GP1", "gp1"}, {"Infernus", "infernus"}, {"Itali GTB", "italigtb"},
	{"Itali GTB Custom", "italigtb2"}, {"Krieger", "krieger"}, {"Nero", "nero"}, {"Nero Custom", "nero2"},
	{"Osiris", "osiris"}, {"Penetrator", "penetrator"}, {"Pfister 811", "pfister811"}, {"RE-7B", "le7b"},
	{"Reaper", "reaper"}, {"S80RR", "s80"}, {"SC1", "sc1"}, {"Scramjet", "scramjet"},
	{"Sultan RS", "sultanrs"}, {"T20", "t20"}, {"Taipan", "taipan"}, {"Tempesta", "tempesta"},
	{"Tezeract", "tezeract"}, {"Thrax", "thrax"}, {"Tigon", "tigon"}, {"Turismo R", "turismor"},
	{"Tyrant", "tyrant"}, {"Tyrus", "tyrus"}, {"Vacca", "vacca"}, {"Vagner", "vagner"},
	{"Vigilante", "vigilante"}, {"Visione", "visione"}, {"Voltic", "voltic"}, {"Rocket Voltic", "voltic2"},
	{"X80 Proto", "prototipo"}, {"XA-21", "xa21"}, {"Zentorno", "zentorno"}, {"Zorrusso", "zorrusso"}
};

static const VehInfo vehSports[] = {
	{"Alpha", "alpha"}, {"Banshee", "banshee"}, {"Bestia GTS", "bestiagts"}, {"Blista Compact", "blista2"},
	{"Buffalo", "buffalo"}, {"Buffalo S", "buffalo2"}, {"Carbonizzare", "carbonizzare"}, {"Comet", "comet2"},
	{"Comet Retro", "comet3"}, {"Comet Safari", "comet4"}, {"Comet SR", "comet5"}, {"Coquette", "coquette"},
	{"Coquette D10", "coquette4"}, {"Draft", "drafter"}, {"Elegy Retro", "elegy"}, {"Elegy RH8", "elegy2"},
	{"Feltzer", "feltzer2"}, {"Flash GT", "flashgt"}, {"Furore GT", "furoregt"}, {"Fusilade", "fusilade"},
	{"Futo", "futo"}, {"GB200", "gb200"}, {"Hotring Sabre", "hotring"}, {"Imorgon", "imorgon"},
	{"Issi Sport", "issi7"}, {"Itali GTO", "italigto"}, {"Itali RSX", "italirsx"}, {"Jester", "jester"},
	{"Jester Racecar", "jester2"}, {"Jugular", "jugular"}, {"Khamelion", "khamelion"}, {"Komoda", "komoda"},
	{"Kuruma", "kuruma"}, {"Kuruma Armored", "kuruma2"}, {"Locust", "locust"}, {"Lynx", "lynx"},
	{"Massacro", "massacro"}, {"Massacro Racecar", "massacro2"}, {"Neo", "neo"}, {"Neon", "neon"},
	{"NineF", "ninef"}, {"NineF Cabrio", "ninef2"}, {"Omnis", "omnis"}, {"Paragon R", "paragon"},
	{"Paragon R Armored", "paragon2"}, {"Pariah", "pariah"}, {"Penumbra", "penumbra"}, {"Penumbra FF", "penumbra2"},
	{"Raiden", "raiden"}, {"Rapid GT", "rapidgt"}, {"Rapid GT Cabrio", "rapidgt2"}, {"Raptor", "raptor"},
	{"Revolter", "revolter"}, {"Ruston", "ruston"}, {"Schafter V12", "schafter3"}, {"Schlagen GT", "schlagen"},
	{"Schwarzer", "schwarzer"}, {"Sentinel Classic", "sentinel3"}, {"Seven-70", "seven70"}, {"Specter", "specter"},
	{"Specter Custom", "specter2"}, {"Streiter", "streiter"}, {"Sugoi", "sugoi"}, {"Sultan", "sultan"},
	{"Sultan Classic", "sultan2"}, {"Surano", "surano"}, {"Tampa Drift", "tampa2"}, {"Tropos Rallye", "tropos"},
	{"V-STR", "vstr"}, {"Verlierer", "verlierer2"}, {"Veto Classic", "veto"}, {"Veto Modern", "veto2"}
};

static const VehInfo vehClassics[] = {
	{"190z", "z190"}, {"Ardent", "ardent"}, {"Casco", "casco"}, {"Cheburek", "cheburek"},
	{"Cheetah Classic", "cheetah2"}, {"Coquette Classic", "coquette2"}, {"Deluxo", "deluxo"}, {"Dynasty", "dynasty"},
	{"Fagaloa", "fagaloa"}, {"Franken Stange", "btype2"}, {"GT500", "gt500"}, {"Infernus Classic", "infernus2"},
	{"JB 700", "jb700"}, {"JB 700W", "jb7002"}, {"Mamba", "mamba"}, {"Manana", "manana"},
	{"Michelli GT", "michelli"}, {"Monroe", "monroe"}, {"Nebula Turbo", "nebula"}, {"Peyote", "peyote"},
	{"Peyote Custom", "peyote3"}, {"Pigalle", "pigalle"}, {"Rapid GT Classic", "rapidgt3"}, {"Retinue", "retinue"},
	{"Retinue Mk II", "retinue2"}, {"Roosevelt", "btype"}, {"Roosevelt Valor", "btype3"}, {"Savestra", "savestra"},
	{"Stinger", "stinger"}, {"Stinger GT", "stingergt"}, {"Stirling GT", "feltzer3"}, {"Stromberg", "stromberg"},
	{"Swinger", "swinger"}, {"Toreador", "toreador"}, {"Torero", "torero"}, {"Tornado", "tornado"},
	{"Tornado Custom", "tornado5"}, {"Turismo Classic", "turismo2"}, {"Viseris", "viseris"}, {"Z-Type", "ztype"},
	{"Zion Classic", "zion3"}
};

static const VehInfo vehMuscle[] = {
	{"Blade", "blade"}, {"Buccaneer", "buccaneer"}, {"Buccaneer Custom", "buccaneer2"}, {"Chino", "chino"},
	{"Chino Custom", "chino2"}, {"Clique", "clique"}, {"Coquette BlackFin", "coquette3"}, {"Deviant", "deviant"},
	{"Dominator", "dominator"}, {"Dominator GTX", "dominator3"}, {"Dominator Arena", "dominator4"}, {"Dukes", "dukes"},
	{"Duke ODeath", "dukes2"}, {"Beater Dukes", "dukes3"}, {"Ellie", "ellie"}, {"Faction", "faction"},
	{"Faction Custom", "faction2"}, {"Faction Donk", "faction3"}, {"Gauntlet", "gauntlet"}, {"Gauntlet Classic", "gauntlet3"},
	{"Gauntlet Hellfire", "gauntlet4"}, {"Gauntlet Classic Custom", "gauntlet5"}, {"Hermes", "hermes"}, {"Hotknife", "hotknife"},
	{"Hustler", "hustler"}, {"Impaler", "impaler"}, {"Imperator", "imperator"}, {"Lurcher", "lurcher"},
	{"Manana Custom", "manana2"}, {"Moonbeam", "moonbeam"}, {"Moonbeam Custom", "moonbeam2"}, {"Nightshade", "nightshade"},
	{"Peyote Gasser", "peyote2"}, {"Phoenix", "phoenix"}, {"Picador", "picador"}, {"Rat-Loader", "ratloader"},
	{"Rat-Truck", "ratloader2"}, {"Ruiner", "ruiner"}, {"Ruiner 2000", "ruiner2"}, {"Sabre Turbo", "sabregt"},
	{"Sabre Turbo Custom", "sabregt2"}, {"Slamvan", "slamvan"}, {"Slamvan Custom", "slamvan3"}, {"Stallion", "stalion"},
	{"Tampa", "tampa"}, {"Weaponized Tampa", "tampa3"}, {"Tulip", "tulip"}, {"Vamos", "vamos"},
	{"Vigero", "vigero"}, {"Virgo", "virgo"}, {"Virgo Classic", "virgo2"}, {"Voodoo", "voodoo"},
	{"Voodoo Custom", "voodoo2"}, {"Yosemite", "yosemite"}, {"Drift Yosemite", "yosemite2"}
};

static const VehInfo vehMotorcycles[] = {
	{"Akuma", "akuma"}, {"Avarus", "avarus"}, {"Bagger", "bagger"}, {"Bati 801", "bati"},
	{"Bati 801RR", "bati2"}, {"BF400", "bf400"}, {"Carbon RS", "carbonrs"}, {"Chimera", "chimera"},
	{"Cliffhanger", "cliffhanger"}, {"Daemon", "daemon"}, {"Daemon Custom", "daemon2"}, {"Deathbike", "deathbike"},
	{"Defiler", "defiler"}, {"Diabolus", "diabolus"}, {"Diabolus Custom", "diabolus2"}, {"Double-T", "double"},
	{"Enduro", "enduro"}, {"Esskey", "esskey"}, {"Faggio", "faggio2"}, {"Faggio Sport", "faggio"},
	{"Faggio Mod", "faggio3"}, {"FCR 1000", "fcr"}, {"FCR 1000 Custom", "fcr2"}, {"Gargoyle", "gargoyle"},
	{"Hakuchou", "hakuchou"}, {"Hakuchou Drag", "hakuchou2"}, {"Hexer", "hexer"}, {"Innovation", "innovation"},
	{"Lectro", "lectro"}, {"Manchez", "manchez"}, {"Manchez Scout", "manchez2"}, {"Nemesis", "nemesis"},
	{"Nightblade", "nightblade"}, {"Oppressor", "oppressor"}, {"Oppressor Mk II", "oppressor2"}, {"PCJ 600", "pcj"},
	{"Rat Bike", "ratbike"}, {"Ruffian", "ruffian"}, {"Sanchez", "sanchez"}, {"Sanctus", "sanctus"},
	{"Shotaro", "shotaro"}, {"Sovereign", "sovereign"}, {"Stryder", "stryder"}, {"Thrust", "thrust"},
	{"Vader", "vader"}, {"Vindicator", "vindicator"}, {"Vortex", "vortex"}, {"Wolfsbane", "wolfsbane"},
	{"Zombie Bobber", "zombiea"}, {"Zombie Chopper", "zombieb"}
};

static const VehInfo vehOffRoad[] = {
	{"Bifta", "bifta"}, {"Blazer", "blazer"}, {"Blazer Lifeguard", "blazer2"}, {"Hot Rod Blazer", "blazer3"},
	{"Street Blazer", "blazer4"}, {"Blazer Aqua", "blazer5"}, {"Bodhi", "bodhi2"}, {"Brawler", "brawler"},
	{"Bruiser", "bruiser"}, {"Brutus", "brutus"}, {"Caracara", "caracara"}, {"Caracara 4x4", "caracara2"},
	{"Desert Raid", "trophytruck2"}, {"Dubsta 6x6", "dubsta3"}, {"Dune Buggy", "dune"}, {"Space Docker", "dune2"},
	{"Ramp Buggy", "dune4"}, {"Everon", "everon"}, {"Freecrawler", "freecrawler"}, {"Hellion", "hellion"},
	{"Insurgent", "insurgent2"}, {"Insurgent Pick-Up", "insurgent"}, {"Insurgent Custom", "insurgent3"},
	{"Kalahari", "kalahari"}, {"Kamacho", "kamacho"}, {"Liberator", "monster"}, {"Marshall", "marshall"},
	{"Menacer", "menacer"}, {"Mesa Merryweather", "mesa3"}, {"Nightshark", "nightshark"}, {"Outlaw", "outlaw"},
	{"Rancher XL", "rancherxl"}, {"RC Bandito", "rcbandito"}, {"Rebel", "rebel2"}, {"Riata", "riata"},
	{"Sandking XL", "sandking"}, {"Sandking SWB", "sandking2"}, {"Sasquatch", "monster3"}, {"Technical", "technical"},
	{"Technical Aqua", "technical2"}, {"Technical Custom", "technical3"}, {"Trophy Truck", "trophytruck"},
	{"Vagrant", "vagrant"}, {"Winky", "winky"}, {"Yosemite Rancher", "yosemite3"}, {"Zhaba", "zhaba"}
};

static const VehInfo vehPlanesHelis[] = {
	{"Akula", "akula"}, {"Alkonost", "alkonost"}, {"Alpha-Z1", "alphaz1"}, {"Annihilator", "annihilator"},
	{"Annihilator Stealth", "annihilator2"}, {"Avenger", "avenger"}, {"B-11 Strikeforce", "strikeforce"},
	{"Besra", "besra"}, {"Blimp", "blimp"}, {"Atomic Blimp", "blimp2"}, {"Buzzard Attack", "buzzard"},
	{"Cargobob", "cargobob"}, {"Cuban 800", "cuban800"}, {"Dodo", "dodo"}, {"Duster", "duster"},
	{"Frogger", "frogger"}, {"Havok", "havok"}, {"Howard NX-25", "howard"}, {"Hunter", "hunter"},
	{"Hydra", "hydra"}, {"Luxor", "luxor"}, {"Luxor Deluxe", "luxor2"}, {"Mallard", "stunt"},
	{"Mammatus", "mammatus"}, {"Maverick", "maverick"}, {"Mogul", "mogul"}, {"Molotok", "molotok"},
	{"Nimbus", "nimbus"}, {"Nokota", "nokota"}, {"Pyro", "pyro"}, {"RM-10 Bombushka", "bombushka"},
	{"Rogue", "rogue"}, {"Savage", "savage"}, {"Seabreeze", "seabreeze"}, {"Seasparrow", "seasparrow"},
	{"Shamal", "shamal"}, {"Skylift", "skylift"}, {"Sparrow", "seasparrow2"}, {"Starling", "starling"},
	{"SuperVolito", "supervolito"}, {"SuperVolito Carbon", "supervolito2"}, {"Swift", "swift"},
	{"Swift Deluxe", "swift2"}, {"Titan", "titan"}, {"Tula", "tula"}, {"Ultralight", "microlight"},
	{"Valkyrie", "valkyrie"}, {"Velum", "velum2"}, {"Vestra", "vestra"}, {"Volatol", "volatol"},
	{"P-996 LAZER", "lazer"}
};


static const VehInfo vehMilitaryEmergency[] = {
	{"APC", "apc"}, {"Barracks", "barracks"}, {"Barrage", "barrage"}, {"Chernobog", "chernobog"},
	{"Crusader", "crusader"}, {"Half-track", "halftrack"}, {"TM-02 Khanjali", "khanjali"},
	{"Rhino Tank", "rhino"}, {"Scarab", "scarab"}, {"Thruster (Jetpack)", "thruster"}, {"Trailer Large (MOC)", "trailerlarge"},
	{"Anti-Aircraft Trailer", "trailersmall2"}, {"Ambulance", "ambulance"}, {"FIB Buffalo", "fbi"},
	{"FIB Granger", "fbi2"}, {"Fire Truck", "firetruk"}, {"Lifeguard", "lguard"}, {"Police Cruiser", "police"},
	{"Police Interceptor", "police3"}, {"Police Buffalo", "police2"}, {"Police Bike", "policeb"},
	{"Police Riot", "riot"}, {"RCV", "riot2"}, {"Sheriff Cruiser", "sheriff"}, {"Sheriff SUV", "sheriff2"},
	{"Prison Bus", "pbus"}, {"Party Bus", "pbus2"}, {"Kosatka (Submarino)", "kosatka"}
};

static const VehInfo vehSUVsSedansCompacts[] = {
	{"Asbo", "asbo"}, {"Asea", "asea"}, {"Asterope", "asterope"}, {"Baller", "baller"},
	{"Baller LE", "baller3"}, {"Baller LE LWB Armored", "baller6"}, {"BeeJay XL", "bjxl"}, {"Blista", "blista"},
	{"Blista Kanjo", "kanjo"}, {"Brioso R/A", "brioso"}, {"Brioso 300", "brioso2"}, {"Cavalcade", "cavalcade2"},
	{"Club", "club"}, {"Cognoscenti", "cognoscenti"}, {"Cognoscenti 55 Armored", "cog552"}, {"Contender", "contender"},
	{"Dilettante", "dilettante"}, {"Dubsta", "dubsta2"}, {"Emperor", "emperor"}, {"Exemplar", "exemplar"},
	{"F620", "f620"}, {"Felon", "felon"}, {"Felon GT", "felon2"}, {"FQ 2", "fq2"},
	{"Fugitive", "fugitive"}, {"Glendale", "glendale"}, {"Glendale Custom", "glendale2"}, {"Granger", "granger"},
	{"Gresley", "gresley"}, {"Habanero", "habanero"}, {"Huntley S", "huntley"}, {"Ingot", "ingot"},
	{"Intruder", "intruder"}, {"Issi", "issi2"}, {"Issi Classic", "issi3"}, {"Jackal", "jackal"},
	{"Landstalker", "landstalker"}, {"Landstalker XL", "landstalker2"}, {"Novak", "novak"}, {"Oracle", "oracle2"},
	{"Panto", "panto"}, {"Patriot", "patriot"}, {"Patriot Stretch", "patriot2"}, {"Prairie", "prairie"},
	{"Premier", "premier"}, {"Primo", "primo"}, {"Primo Custom", "primo2"}, {"Radius", "radi"},
	{"Rebla GTS", "rebla"}, {"Regina", "regina"}, {"Rhapsody", "rhapsody"}, {"Rocoto", "rocoto"},
	{"Romero Hearse", "romero"}, {"Schafter", "schafter2"}, {"Schafter LWB Armored", "schafter6"},
	{"Seminole", "seminole"}, {"Seminole Frontier", "seminole2"}, {"Sentinel", "sentinel2"}, {"Serrano", "serrano"},
	{"Stafford", "stafford"}, {"Stanier", "stanier"}, {"Stratum", "stratum"}, {"Stretch", "stretch"},
	{"Super Diamond", "superd"}, {"Surge", "surge"}, {"Tailgater", "tailgater"}, {"Toros", "toros"},
	{"Warrener", "warrener"}, {"Washington", "washington"}, {"Weevil", "weevil"}, {"Windsor", "windsor"},
	{"Windsor Drop", "windsor2"}, {"XLS", "xls"}, {"XLS Armored", "xls2"}, {"Zion", "zion"}
};

