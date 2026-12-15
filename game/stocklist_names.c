/* SPDX-License-Identifier: MPL-2.0 */
/* Copyright (c) 2026 retromodding90 and the Open-rFactor contributors */
/* Written by tools/stocklist.py from a clean rFactor 1.255 installation: the names of its folders and files
   under rFm, GameData\Vehicles, GameData\Locations and GameData\Talent (283 folders, 1876 files). Names only,
   never a byte of a game file (game/stocklist.h; AGENTS.md, "Clean room"). Do not edit: write it again with the tool. */
#include "stocklist.h"

/* Each file's name, its folder's together, by name in ASCII capitals. */
const char *const k_stock_files[] = {
    /* GameData/Locations */
    "commonmaps.mas", "terrain.tdf",
    /* GameData/Locations/BamaSuperspeedway */
    "BamaSuperspeedway.tdf", "Bama_SS.mas", "Bama_SS_Maps.mas", "Bama_SS_Sponsors.mas",
    /* GameData/Locations/BamaSuperspeedway/Alabama500 */
    "Alabama500.AIW", "Alabama500.cam", "Alabama500.gdb", "Alabama500.SCN", "Alabama500mini.tga",
    "Alabama500Thmb.tga", "Alabama500_Loading.jpg",
    /* GameData/Locations/Barcelona */
    "Barcelona.mas", "Barcelona.tdf", "Barcelona_Maps.mas",
    /* GameData/Locations/Barcelona/Barcelona_GP */
    "Barcelona_GP.AIW", "Barcelona_GP.cam", "Barcelona_GP.gdb", "Barcelona_GP.SCN", "Barcelona_GPmini.tga",
    "Barcelona_GPThmb.tga", "Barcelona_GP_loading.jpg",
    /* GameData/Locations/Brianza */
    "Brianza.mas", "Brianza.tdf", "BrianzaMaps.mas", "BrianzaShadows.mas",
    /* GameData/Locations/Brianza/Brianza_Full */
    "Brianza_Full.AIW", "Brianza_Full.cam", "Brianza_Full.gdb", "Brianza_Full.MAS", "Brianza_Full.SCN",
    "Brianza_Fullmini.tga", "Brianza_FullThmb.tga", "Brianza_Full_loading.jpg",
    /* GameData/Locations/Brianza/Brianza_HistA */
    "Brianza_HistA.AIW", "Brianza_HistA.cam", "Brianza_HistA.gdb", "Brianza_HistA.MAS", "Brianza_HistA.SCN",
    "Brianza_HistAmini.tga", "Brianza_HistAThmb.tga", "Brianza_HistA_loading.jpg",
    /* GameData/Locations/Brianza/Brianza_HistB */
    "Brianza_HistB.AIW", "Brianza_HistB.cam", "Brianza_HistB.gdb", "Brianza_HistB.MAS", "Brianza_HistB.SCN",
    "Brianza_HistBmini.tga", "Brianza_HistBThmb.tga", "Brianza_HistB_loading.jpg",
    /* GameData/Locations/Brianza/Brianza_ItalianGP */
    "BrianzaIGP.MAS", "Brianza_ItalianGP.AIW", "Brianza_ItalianGP.cam", "Brianza_ItalianGP.gdb",
    "Brianza_ItalianGP.SCN", "Brianza_ItalianGPmini.tga", "Brianza_ItalianGPThmb.tga",
    "Brianza_ItalianGP_loading.jpg",
    /* GameData/Locations/Brianza/Brianza_JR */
    "Brianza_JR.AIW", "Brianza_JR.cam", "Brianza_JR.gdb", "Brianza_JR.MAS", "Brianza_JR.SCN", "Brianza_JRmini.tga",
    "Brianza_JRThmb.tga", "Brianza_JR_loading.jpg",
    /* GameData/Locations/Brianza/Brianza_Oval */
    "Brianza_Oval.AIW", "Brianza_Oval.cam", "Brianza_Oval.gdb", "Brianza_Oval.MAS", "Brianza_Oval.SCN",
    "Brianza_Ovalmini.tga", "Brianza_OvalThmb.tga", "Brianza_Oval_loading.jpg",
    /* GameData/Locations/Essington */
    "Essington_Long.mas", "Essington_Long_maps.mas",
    /* GameData/Locations/Essington/Essington_Long */
    "ESSINGTON_LONG.AIW", "ESSINGTON_LONG.cam", "ESSINGTON_LONG.gdb", "ESSINGTON_LONG.SCN", "ESSINGTON_LONGmini.tga",
    "ESSINGTON_LONGThmb.tga", "ESSINGTON_LONG_loading.jpg",
    /* GameData/Locations/EuroRing */
    "EuroRing.mas", "EuroRing.tdf", "EuroRing_Maps.mas", "EuroRing_SponsorMaps.mas",
    /* GameData/Locations/EuroRing/Euro_GP */
    "Euro_GP.AIW", "Euro_GP.cam", "Euro_GP.gdb", "Euro_GP.SCN", "Euro_GPmini.tga", "Euro_GPThmb.tga",
    "Euro_GP_loading.jpg",
    /* GameData/Locations/Jacksonville */
    "JACKSONVILLE.mas", "JACKSONVILLE_MAPS.MAS",
    /* GameData/Locations/Jacksonville/Jacksonville500 */
    "Jacksonville500.AIW", "Jacksonville500.cam", "Jacksonville500.gdb", "Jacksonville500.SCN",
    "Jacksonville500mini.tga", "Jacksonville500Thmb.tga", "Jacksonville500_Loading.jpg",
    /* GameData/Locations/Jiading */
    "Jiading.mas", "Jiading.tdf", "Jiading_Maps.mas", "Jiading_Sponsors.mas",
    /* GameData/Locations/Jiading/China_West_Long */
    "China_West_Long.AIW", "China_West_Long.cam", "China_West_Long.gdb", "China_West_Long.SCN",
    "China_West_Longmini.tga", "China_West_LongThmb.tga", "China_West_Long_loading.jpg",
    /* GameData/Locations/Jiading/China_West_Short */
    "China_West_Short.AIW", "China_West_Short.cam", "China_West_Short.gdb", "China_West_Short.SCN",
    "China_West_Shortmini.tga", "China_West_ShortThmb.tga", "China_West_Short_loading.jpg",
    /* GameData/Locations/Jiading/Chinese_GP */
    "Chinese_GP.AIW", "Chinese_GP.cam", "Chinese_GP.gdb", "Chinese_GP.SCN", "Chinese_GPmini.tga",
    "Chinese_GPThmb.tga", "Chinese_GP_loading.jpg",
    /* GameData/Locations/Joesville */
    "JoesVille_Speedway.mas", "Joesville_Speedway.tdf", "JoesVille_Speedway_map.mas",
    /* GameData/Locations/Joesville/JoesVille_Speedway */
    "Joesville_Speedway.AIW", "Joesville_Speedway.cam", "Joesville_Speedway.gdb", "Joesville_Speedway.scn",
    "Joesville_Speedwaymini.tga", "Joesville_SpeedwayThmb.tga", "Joesville_Speedway_loading.jpg",
    /* GameData/Locations/Lienz */
    "Lienz.mas", "Lienz.tdf", "Lienz_Maps.mas", "sky01.dds",
    /* GameData/Locations/Lienz/Lienz_24H */
    "Lienz_24H.AIW", "Lienz_24H.cam", "Lienz_24H.gdb", "Lienz_24H.mas", "Lienz_24H.SCN", "Lienz_24Hmini.tga",
    "Lienz_24HThmb.tga", "Lienz_24H_loading.jpg",
    /* GameData/Locations/Lienz/Lienz_Foothills */
    "Lienz_FH.MAS", "Lienz_Foothills.AIW", "Lienz_Foothills.cam", "Lienz_Foothills.gdb", "Lienz_Foothills.SCN",
    "Lienz_Foothillsmini.tga", "Lienz_FoothillsThmb.tga", "Lienz_Foothills_loading.jpg",
    /* GameData/Locations/Lienz/Lienz_GP */
    "Lienz_GP.AIW", "Lienz_GP.cam", "Lienz_GP.gdb", "Lienz_GP.MAS", "Lienz_GP.SCN", "Lienz_GPmini.tga",
    "Lienz_GPThmb.tga", "Lienz_GP_loading.jpg",
    /* GameData/Locations/Lienz/Lienz_InnerCity */
    "Lienz_IC.MAS", "Lienz_InnerCity.AIW", "Lienz_InnerCity.cam", "Lienz_InnerCity.gdb", "Lienz_InnerCity.SCN",
    "Lienz_InnerCitymini.tga", "Lienz_InnerCityThmb.tga", "Lienz_InnerCity_loading.jpg",
    /* GameData/Locations/Lienz/Lienz_MiniGP */
    "Lienz_MiniGP.AIW", "Lienz_MiniGP.cam", "Lienz_MiniGP.gdb", "Lienz_MiniGP.MAS", "Lienz_MiniGP.SCN",
    "Lienz_MiniGPmini.tga", "Lienz_MiniGPThmb.tga", "Lienz_MiniGP_loading.jpg",
    /* GameData/Locations/Lienz/Lienz_RHC */
    "Lienz_RHC.AIW", "Lienz_RHC.cam", "Lienz_RHC.gdb", "Lienz_RHC.mas", "Lienz_RHC.SCN", "Lienz_RHCmini.tga",
    "Lienz_RHCThmb.tga", "Lienz_RHC_loading.jpg",
    /* GameData/Locations/Mills */
    "Mills.mas", "Millsmap.mas", "Mills_Long_rev.mas",
    /* GameData/Locations/Mills/Mills_Long */
    "MILLS_LONG.AIW", "MILLS_LONG.cam", "MILLS_LONG.gdb", "MILLS_LONG.SCN", "MILLS_LONGmini.tga",
    "MILLS_LONGThmb.tga", "MILLS_LONG_loading.jpg",
    /* GameData/Locations/Mills/Mills_Long_Rev */
    "Mills_Long_rev.AIW", "Mills_Long_rev.cam", "Mills_Long_rev.gdb", "Mills_Long_rev.SCN", "Mills_Long_revmini.tga",
    "Mills_Long_revThmb.tga", "Mills_Long_rev_loading.jpg",
    /* GameData/Locations/Mills/Mills_Short */
    "Mills_Short.AIW", "Mills_Short.cam", "Mills_Short.gdb", "Mills_Short.SCN", "Mills_Shortmini.tga",
    "Mills_ShortThmb.tga", "Mills_Short_loading.jpg",
    /* GameData/Locations/Montreal */
    "Montreal.mas", "Montreal.tdf", "Montreal_Maps.mas",
    /* GameData/Locations/Montreal/Montreal_GP */
    "MONTREAL_GP.AIW", "MONTREAL_GP.cam", "Montreal_GP.gdb", "MONTREAL_GP.SCN", "MONTREAL_GPmini.tga",
    "MONTREAL_GPThmb.tga", "MONTREAL_GP_loading.jpg",
    /* GameData/Locations/Northamptonshire */
    "Northamptonshire.mas", "Northamptonshire.tdf", "NorthamptonshireMaps.mas",
    /* GameData/Locations/Northamptonshire/NAS_BritishGP */
    "NasBGP.mas", "NAS_BritishGP.AIW", "NAS_BritishGP.cam", "NAS_BritishGP.gdb", "NAS_BritishGP.SCN",
    "NAS_BritishGPmini.tga", "NAS_BritishGPThmb.tga", "NAS_BritishGP_loading.jpg",
    /* GameData/Locations/Northamptonshire/NAS_International */
    "NasINTER.mas", "NAS_International.AIW", "NAS_International.cam", "NAS_International.gdb",
    "NAS_International.SCN", "NAS_Internationalmini.tga", "NAS_InternationalThmb.tga",
    "NAS_International_loading.jpg",
    /* GameData/Locations/Northamptonshire/NAS_National */
    "NasNAT.mas", "NAS_National.AIW", "NAS_National.cam", "NAS_National.gdb", "NAS_National.SCN",
    "NAS_Nationalmini.tga", "NAS_NationalThmb.tga", "NAS_National_loading.jpg",
    /* GameData/Locations/Nuerburg */
    "Nuerburg.mas", "Nuerburg.tdf", "NuerburgMaps.mas",
    /* GameData/Locations/Nuerburg/Nuer_EuropeanGP */
    "Nuer_EuropeanGP.AIW", "Nuer_EuropeanGP.cam", "Nuer_EuropeanGP.gdb", "Nuer_EuropeanGP.SCN",
    "Nuer_EuropeanGPmini.tga", "Nuer_EuropeanGPThmb.tga", "Nuer_EuropeanGP_loading.jpg",
    /* GameData/Locations/Nuerburg/Nuer_Sprint */
    "NuerSprint.mas", "Nuer_Sprint.AIW", "Nuer_Sprint.cam", "Nuer_Sprint.gdb", "Nuer_Sprint.SCN",
    "Nuer_Sprintmini.tga", "Nuer_SprintThmb.tga", "Nuer_Sprint_loading.jpg",
    /* GameData/Locations/OrchardLake */
    "ORCHARDLAKE.MAS", "ORCHARDLAKEMAP.MAS", "orchard_lake.tdf",
    /* GameData/Locations/OrchardLake/Orchard_Lake_Oval */
    "Orchard_Lake_Oval.AIW", "Orchard_Lake_Oval.cam", "Orchard_Lake_Oval.gdb", "Orchard_Lake_Oval.SCN",
    "ORCHARD_LAKE_OVALmini.tga", "ORCHARD_LAKE_OVALthmb.tga", "ORCHARD_LAKE_OVAL_LOADING.jpg",
    /* GameData/Locations/OrchardLake/Orchard_Lake_RC */
    "Orchard_Lake_RC.AIW", "Orchard_Lake_RC.cam", "Orchard_Lake_RC.gdb", "Orchard_Lake_RC.SCN",
    "ORCHARD_LAKE_RCmini.tga", "ORCHARD_LAKE_RCthmb.tga", "ORCHARD_LAKE_RC_LOADING.jpg",
    /* GameData/Locations/Sardian_Heights */
    "Sardian_Heights.mas", "Sardian_Heightsmap.mas",
    /* GameData/Locations/Sardian_Heights/S_Heights_Long */
    "S_HEIGHTS_LONG.AIW", "S_Heights_Long.cam", "S_Heights_Long.gdb", "S_HEIGHTS_LONG.SCN", "S_Heights_Longmini.tga",
    "S_Heights_LongThmb.tga", "S_Heights_Long_loading.jpg",
    /* GameData/Locations/Sardian_Heights/S_Heights_Short */
    "S_Heights_Short.AIW", "S_Heights_Short.cam", "S_Heights_Short.gdb", "S_Heights_Short.SCN",
    "S_Heights_Shortmini.tga", "S_Heights_ShortThmb.tga", "S_Heights_Short_loading.jpg",
    /* GameData/Locations/Toban */
    "Toban.mas", "Tobanmap.mas", "Toban_rev.mas",
    /* GameData/Locations/Toban/Toban_Long */
    "TOBAN_LONG.AIW", "TOBAN_LONG.cam", "TOBAN_LONG.gdb", "TOBAN_LONG.SCN", "TOBAN_LONGmini.tga",
    "TOBAN_LONGthmb.tga", "TOBAN_LONG_Loading.jpg",
    /* GameData/Locations/Toban/Toban_Long_24 */
    "Toban_Long_24.AIW", "Toban_Long_24.cam", "Toban_Long_24.gdb", "Toban_Long_24.SCN", "Toban_Long_24mini.tga",
    "Toban_Long_24thmb.tga", "Toban_Long_24_Loading.jpg",
    /* GameData/Locations/Toban/Toban_Long_Rev */
    "TOBAN_LONG_rev.AIW", "TOBAN_LONG_REV.cam", "TOBAN_LONG_REV.gdb", "TOBAN_LONG_rev.SCN", "TOBAN_LONG_REVmini.tga",
    "TOBAN_LONG_REVthmb.tga", "TOBAN_LONG_REV_Loading.jpg",
    /* GameData/Locations/Toban/Toban_Short */
    "TOBAN_Short.AIW", "TOBAN_Short.cam", "TOBAN_Short.gdb", "TOBAN_Short.SCN", "TOBAN_Shortmini.tga",
    "TOBAN_ShortThmb.tga", "TOBAN_Short_LOADING.jpg",
    /* GameData/Locations/Toban/Toban_Short_Rev */
    "TOBAN_Short_REV.AIW", "TOBAN_Short_REV.cam", "TOBAN_Short_REV.gdb", "TOBAN_Short_REV.SCN",
    "TOBAN_Short_REVmini.tga", "TOBAN_Short_REVThmb.tga", "TOBAN_Short_REV_LOADING.jpg",
    /* GameData/Talent */
    "AbdulCorrell.rcd", "AbdulJordan.rcd", "AbdulRoberts.rcd", "AbeVentra.rcd", "AFieldstone.rcd", "AiWood.rcd",
    "AlanWood.rcd", "AlbertBlack.rcd", "AlexPeal.rcd", "AndyForsythe.rcd", "AriPopovich.rcd", "BankyHolden.rcd",
    "BiffBauer.rcd", "BiffElton.rcd", "BiffWaston.rcd", "BillMantooth.rcd", "BillRoquin.rcd", "BillZotta.rcd",
    "BLuddington.rcd", "BMatthews.rcd", "BobCypher.rcd", "BobFulton.rcd", "BortFamiglietti.rcd", "BortLang.rcd",
    "BOrton.rcd", "BradManning.rcd", "BradShuber.rcd", "BradWashington.rcd", "BradyStevens.rcd", "BrandonLang.rcd",
    "BrandonNixon.rcd", "BrandonSamson.rcd", "BrandonTimms.rcd", "BrentJamison.rcd", "BrittNixon.rcd",
    "BrittShah.rcd", "BrittWilson.rcd", "BruceJones.rcd", "BrunoLee.rcd", "BuddyLittle.rcd", "BusterDevall.rcd",
    "BusterHolden.rcd", "BusterTimms.rcd", "ChanceRobert.rcd", "ChrisFulton.rcd", "ChrisLang.rcd",
    "ChristianAlamana.rcd", "ChuckLing.rcd", "CJames.rcd", "ClarkBlack.rcd", "ClarkJefferson.rcd", "ClarkNosse.rcd",
    "ClarkWashington.rcd", "ClaudeCypher.rcd", "ClaudeElton.rcd", "CliffTimms.rcd", "ClintBenton.rcd",
    "ClintCypher.rcd", "CMcCowen.rcd", "CorbinEvans.rcd", "CoryDaily.rcd", "CPhillips.rcd", "CurtisLee.rcd",
    "CurtisMasters.rcd", "CurtisSullivan.rcd", "CWilliams.rcd", "DaleWashington.rcd", "DanPeal.rcd", "DarinAbner.rcd",
    "DarinBlack.rcd", "DarinCage.rcd", "DarinWinkler.rcd", "DarrenCarlson.rcd", "DavidHentz.rcd", "DavidSchlurz.rcd",
    "DeanSerkes.rcd", "DennisWilson.rcd", "Dialog.ini", "DickJordan.rcd", "DickRoquin.rcd", "DrakeFinster.rcd",
    "DrakeSpencer.rcd", "DrakeWilliams.rcd", "DustinElders.rcd", "ErnieMantooth.rcd", "ErniePhilips.rcd",
    "EvanCage.rcd", "FernandoOrtez.rcd", "FrankTimms.rcd", "FredCorleone.rcd", "FredKesler.rcd", "FredLewis.rcd",
    "FredLincoln.rcd", "GaryBauer.rcd", "GaryDaly.rcd", "GaryReid.rcd", "GaryWilson.rcd", "GeoffreyLewis.rcd",
    "GjonCamaj.rcd", "GusFowler.rcd", "GusGrant.rcd", "GusHarvey.rcd", "GusNixon.rcd", "HankCorrell.rcd",
    "HankDevall.rcd", "HankJordan.rcd", "HankLincoln.rcd", "HankWashington.rcd", "HaroldStump.rcd",
    "HenryMerriman.rcd", "HidekeOsaka.rcd", "HLiefer.rcd", "IDudley.rcd", "IvanCrump.rcd", "JackBower.rcd",
    "JacksonHills.rcd", "JamesFritz.rcd", "JAndrews.rcd", "JanFrichter.rcd", "JBlack.rcd", "JDurden.rcd",
    "JeffFreezewell.rcd", "JeremyMiller.rcd", "JeremyYokum.rcd", "JimJackson.rcd", "JimMiller.rcd", "JimmyPultz.rcd",
    "JoeCampana.rcd", "JoeMiller.rcd", "JohnLucas.rcd", "JohnRadon.rcd", "JohnTomlinson.rcd", "JuanPerez.rcd",
    "Keikki Nokolain.rcd", "KennyJones.rcd", "KenWashington.rcd", "KenWilson.rcd", "KJohnson.rcd", "KlauseGoble.rcd",
    "KlauseManning.rcd", "LAbrahms.rcd", "LarryBauer.rcd", "LarryFowler.rcd", "LarryPatterson.rcd", "LarryShaver.rcd",
    "LarryUlysses.rcd", "LCorleone.rcd", "LesterEvans.rcd", "LesterJordan.rcd", "LesterSober.rcd",
    "LizDellarocco.rcd", "MattBeck.rcd", "MDaly.rcd", "MDiPonio.rcd", "MFaction.rcd", "MichaelPiola.rcd",
    "MichaelSchmidt.rcd", "MikeZielinski.rcd", "MingLi.rcd", "NickPeterson.rcd", "NikiKovalev.rcd",
    "NortonScraples.rcd", "OsloGrouper.rcd", "OsloRogers.rcd", "ParkerPennington.rcd", "PaulGrouper.rcd",
    "PaulZimmerman.rcd", "PLang.rcd", "RalfCorrell.rcd", "RalfGreen.rcd", "RandallOsbourne.rcd", "RandyDaniels.rcd",
    "RandyVeder.rcd", "RDonaldson.rcd", "ReaganDonaldson.rcd", "RickyClawson.rcd", "RickyJefferson.rcd",
    "RobBenton.rcd", "RobertCrypto.rcd", "RobertHanker.rcd", "RobKesler.rcd", "RogerBrady.rcd", "RonaldHarvey.rcd",
    "RonaldLang.rcd", "RonaldLee.rcd", "RonaldTariaki.rcd", "RonaldWilson.rcd", "RoyHines.rcd", "RoyMandrake.rcd",
    "RoyShork.rcd", "RoyWinger.rcd", "RoyZotta.rcd", "RuddyFaction.rcd", "RuddyFuller.rcd", "RudolphBenton.rcd",
    "SalDaniels.rcd", "SalMatthews.rcd", "SalPhilips.rcd", "SamElkins.rcd", "SandyFowler.rcd", "SandyGrouper.rcd",
    "SidBradfield.rcd", "SteveBauer.rcd", "SteveBenton.rcd", "SteveFodale.rcd", "TerenceGroening.rcd",
    "TerryMatthews.rcd", "TerryUnderwood.rcd", "ThadNosse.rcd", "ThorBenton.rcd", "TimPatterson.rcd", "TimTzou.rcd",
    "TimZotta.rcd", "TonyCorrell.rcd", "TonyRoberts.rcd", "TonySamson.rcd", "Tora Naga.rcd", "VickGreen.rcd",
    "VickRoquin.rcd", "VinceEvans.rcd", "VinceMiller.rcd", "VladimirGorsky.rcd", "WalterCrankshaw.rcd",
    "WalterFamiglietti.rcd", "WandaParingua.rcd", "WayneElton.rcd", "WayneEvans.rcd", "WesleyBauer.rcd",
    "WesleyLee.rcd", "ZacheryFaust.rcd", "ZacheryNosse.rcd", "ZanderAlbright.rcd", "ZebuDapony.rcd",
    /* GameData/Vehicles */
    "cmaps.mas", "damage.ini", "default.cam", "default.sfx", "doublewishbone.pm", "HeadPhysics.ini", "Multicar.mas",
    "MultiplayerVehicle.SCN", "rFHUD.mas", "showroom.mas", "Vview.scn",
    /* GameData/Vehicles/FormulaIS/Season_2006 */
    "Form06.gen", "Form06.hdv", "Form06.MAS", "Form06_cockpitinfo.ini", "Form06_Damage.ini", "Form06_Engine.ini",
    "Form06_Gears.ini", "Form06_Spinner.gen", "Form06_Susp.pm", "Form06_Tires.tbc", "Form06_Upgrades.ini",
    "FormulaIS06.sfx", "FormulaIS06_cams.cam", "HeadPhysics.ini", "Orchard Lake Oval.svm", "Toban Long.svm",
    "TrackConfigsBase.ini",
    /* GameData/Vehicles/FormulaIS/Season_2006/All_Teams/BALLRACING */
    "form06_01.veh", "form06_02.veh", "form_01.dds", "form_01.txt", "form_01driver.dds", "form_01helmet.dds",
    "form_01number.tga", "form_01team.tga", "form_02.dds", "form_02.txt", "form_02driver.dds", "form_02helmet.dds",
    "form_02number.tga", "form_02team.tga",
    /* GameData/Vehicles/FormulaIS/Season_2006/All_Teams/DUISBURG */
    "form06_05.veh", "form06_06.veh", "form_05.dds", "form_05.txt", "form_05driver.dds", "form_05helmet.dds",
    "form_05number.tga", "form_05team.tga", "form_06.dds", "form_06.txt", "form_06driver.dds", "form_06helmet.dds",
    "form_06number.tga", "form_06team.tga",
    /* GameData/Vehicles/FormulaIS/Season_2006/All_Teams/Green Panther */
    "form06_15.veh", "form06_16.veh", "form_15.dds", "form_15.txt", "form_15driver.dds", "form_15helmet.dds",
    "form_15number.tga", "form_15team.tga", "form_16.dds", "form_16.txt", "form_16driver.dds", "form_16helmet.dds",
    "form_16number.tga", "form_16team.tga",
    /* GameData/Vehicles/FormulaIS/Season_2006/All_Teams/GROENING */
    "form06_09.veh", "form06_10.veh", "form_09.dds", "form_09.txt", "form_09driver.dds", "form_09helmet.dds",
    "form_09number.tga", "form_09team.tga", "form_10.dds", "form_10.txt", "form_10driver.dds", "form_10helmet.dds",
    "form_10number.tga", "form_10team.tga",
    /* GameData/Vehicles/FormulaIS/Season_2006/All_Teams/LUCASPRO */
    "form06_19.veh", "form06_20.veh", "form_19.dds", "form_19.txt", "form_19driver.dds", "form_19helmet.dds",
    "form_19number.tga", "form_19team.tga", "form_20.dds", "form_20.txt", "form_20driver.dds", "form_20helmet.dds",
    "form_20number.tga", "form_20team.tga",
    /* GameData/Vehicles/FormulaIS/Season_2006/All_Teams/MILLER */
    "form06_11.veh", "form06_12.veh", "form_11.dds", "form_11.txt", "form_11driver.dds", "form_11helmet.dds",
    "form_11number.tga", "form_11team.tga", "form_12.dds", "form_12.txt", "form_12driver.dds", "form_12helmet.dds",
    "form_12number.tga", "form_12team.tga",
    /* GameData/Vehicles/FormulaIS/Season_2006/All_Teams/PEALLE */
    "form06_17.veh", "form06_18.veh", "form_17.dds", "form_17.txt", "form_17driver.dds", "form_17helmet.dds",
    "form_17number.tga", "form_17team.tga", "form_18.dds", "form_18.txt", "form_18driver.dds", "form_18helmet.dds",
    "form_18number.tga", "form_18team.tga",
    /* GameData/Vehicles/FormulaIS/Season_2006/All_Teams/RFACTOR */
    "form06_07.veh", "form06_08.veh", "form_07.dds", "form_07.txt", "form_07driver.dds", "form_07helmet.dds",
    "form_07number.tga", "form_07team.tga", "form_08.dds", "form_08.txt", "form_08driver.dds", "form_08helmet.dds",
    "form_08number.tga", "form_08team.tga",
    /* GameData/Vehicles/FormulaIS/Season_2006/All_Teams/SILVERWINGS */
    "form06_03.veh", "form06_04.veh", "form_03.dds", "form_03.txt", "form_03driver.dds", "form_03helmet.dds",
    "form_03number.tga", "form_03team.tga", "form_04.dds", "form_04.txt", "form_04driver.dds", "form_04helmet.dds",
    "form_04number.tga", "form_04team.tga",
    /* GameData/Vehicles/FormulaIS/Season_2006/All_Teams/Z */
    "form06_13.veh", "form06_14.veh", "form_13.dds", "form_13.txt", "form_13driver.dds", "form_13helmet.dds",
    "form_13number.tga", "form_13team.tga", "form_14.dds", "form_14.txt", "form_14driver.dds", "form_14helmet.dds",
    "form_14number.tga", "form_14team.tga",
    /* GameData/Vehicles/Hammer */
    "Hammer.hdv", "Hammer.mas", "Hammer.pm", "Hammer.sfx", "Hammer_cams.cam", "Hammer_cockpitinfo.ini",
    "Hammer_engine.ini", "Hammer_Gears.ini", "Hammer_spinner.gen", "Hammer_Tires_lvl1.tbc", "Hammer_Tires_lvl2.tbc",
    "Hammer_Tires_lvl3.tbc", "Hammer_upgrades.gen", "Hammer_Upgrades.ini",
    /* GameData/Vehicles/Hammer/Hammer6/Dapony_Auto_Parts */
    "Dapony Auto Partsicon.tga", "Dapony_Auto_18.dds", "Dapony_Auto_18.txt", "Dapony_Auto_18.veh",
    "Dapony_Auto_18drvr.tga", "Dapony_Auto_18number.tga", "Dapony_Auto_18rims.dds",
    /* GameData/Vehicles/Hammer/Hammer6/Detroit_Racing */
    "Detroit Racingicon.tga", "Detroit_Racing_16.dds", "Detroit_Racing_16.txt", "Detroit_Racing_16.veh",
    "Detroit_Racing_16drvr.tga", "Detroit_Racing_16number.tga", "Detroit_Racing_17.dds", "Detroit_Racing_17.txt",
    "Detroit_Racing_17.veh", "Detroit_Racing_17drvr.tga", "Detroit_Racing_17number.tga",
    /* GameData/Vehicles/Hammer/Hammer6/Viperpainter */
    "Viperpainter Racingicon.tga", "Viperpainter_3.dds", "Viperpainter_3.txt", "Viperpainter_3.veh",
    "Viperpainter_3drvr.tga", "Viperpainter_3number.tga", "Viperpainter_8.dds", "Viperpainter_8.txt",
    "Viperpainter_8.veh", "Viperpainter_8drvr.tga", "Viperpainter_8number.tga",
    /* GameData/Vehicles/Hammer/HammerCompR/Black_Ice */
    "Black Ice Racingicon.tga", "Black_Ice_44.dds", "Black_Ice_44.veh", "Black_Ice_44drvr.tga",
    "Black_Ice_44number.tga", "Black_Ice_44rims.dds",
    /* GameData/Vehicles/Hammer/HammerCompR/Vault */
    "Vault of Midnighticon.tga", "Voh_54.dds", "VoH_54.veh", "VoH_54drvr.tga", "VoH_54number.tga", "Voh_54rims.dds",
    "Voh_55.dds", "VoH_55.veh", "VoH_55drvr.tga", "VoH_55number.tga", "Voh_55rims.dds",
    /* GameData/Vehicles/Hammer/HammerCompR/West_Texas */
    "West Texas Motorsportsicon.tga", "west_texas_77.dds", "west_texas_77.veh", "west_texas_77drvr.tga",
    "west_texas_77number.tga", "west_texas_77rims.dds", "west_texas_78.dds", "west_texas_78.veh",
    "west_texas_78drvr.tga", "west_texas_78number.tga", "west_texas_78rims.dds",
    /* GameData/Vehicles/Hammer/HammerGT/Banky_Racing */
    "Banky Motorsportsicon.tga", "Banky_31.dds", "Banky_31.veh", "Banky_31drvr.tga", "Banky_31number.tga",
    /* GameData/Vehicles/Hammer/HammerGT/Red_Square */
    "Red Square Racingicon.tga", "Red_Square_41.dds", "Red_Square_41.veh", "Red_Square_41drvr.tga",
    "Red_Square_41number.tga", "Red_Square_41rims.dds", "Red_Square_42.dds", "Red_Square_42.veh",
    "Red_Square_42drvr.tga", "Red_Square_42number.tga", "Red_Square_42rims.dds",
    /* GameData/Vehicles/Hammer/HammerGT/Team_Spanner */
    "Spanner_61.dds", "Spanner_61.veh", "Spanner_61drvr.tga", "Spanner_61number.tga", "Spanner_62.dds",
    "Spanner_62.veh", "Spanner_62drvr.tga", "Spanner_62number.tga", "Team Spannericon.tga",
    /* GameData/Vehicles/Hammer/SRGP */
    "SRGPlogo.tga",
    /* GameData/Vehicles/Hammer/SRGP/Campana */
    "Campana_H27.dds", "Campana_H27.txt", "Campana_H27.veh", "Campana_H27number.tga", "Campana_H27team.tga",
    /* GameData/Vehicles/Hammer/SRGP/DRD */
    "DRD_H25.dds", "DRD_H25.txt", "DRD_H25.veh", "DRD_H25number.tga", "DRD_H25team.tga",
    /* GameData/Vehicles/Hammer/SRGP/ImageSpace_Racing */
    "rfactor_20.dds", "rfactor_20.txt", "rfactor_20.veh", "rfactor_20number.tga", "rfactor_20rims.dds",
    "rfactor_20team.tga",
    /* GameData/Vehicles/Hammer/SRGP/Ronin_Works */
    "Ronin_Works_84.dds", "Ronin_Works_84.txt", "Ronin_Works_84.veh", "Ronin_Works_84number.tga",
    "Ronin_Works_84rims.dds", "Ronin_Works_84team.tga", "Ronin_Works_85.dds", "Ronin_Works_85.txt",
    "Ronin_Works_85.veh", "Ronin_Works_85number.tga", "Ronin_Works_85rims.dds", "Ronin_Works_85team.tga",
    /* GameData/Vehicles/Hammer/SRGP/Shub */
    "Shub_H29.dds", "Shub_H29.txt", "Shub_H29.veh", "Shub_H29number.tga", "Shub_H29team.tga",
    /* GameData/Vehicles/Hammer/SRGP/Skend */
    "Skend_H30.dds", "Skend_H30.txt", "Skend_H30.veh", "Skend_H30number.tga", "Skend_H30team.tga",
    /* GameData/Vehicles/Hammer/SRGP/Tbone */
    "Tbone_H04.dds", "Tbone_H04.txt", "Tbone_H04.veh", "Tbone_H04number.tga", "Tbone_H04rims.dds",
    "Tbone_H04team.tga",
    /* GameData/Vehicles/Howston */
    "H6.MAS", "Howston.sfx", "Howston_cams.cam", "HW.hdv", "HW_cockpitinfo.ini", "HW_engine.ini", "HW_Gears.ini",
    "HW_Spinner.gen", "HW_Susp.pm", "HW_Tires_lvl1.tbc", "HW_Tires_lvl2.tbc", "HW_Tires_lvl3.tbc", "HW_upgrades.gen",
    "HW_Upgrades.ini",
    /* GameData/Vehicles/Howston/GP1/JS Supply */
    "JSSUP_19.dds", "JSSUP_19.txt", "JSSUP_19.veh", "JSSUP_19Helmet.dds", "JSSUP_20.dds", "JSSUP_20.txt",
    "JSSUP_20.veh", "JSSUP_20Helmet.dds",
    /* GameData/Vehicles/Howston/GP1/TCI */
    "TCI_17.dds", "TCI_17.txt", "TCI_17.veh", "TCI_18.dds", "TCI_18.txt", "TCI_18.veh",
    /* GameData/Vehicles/Howston/GP1/Xtreme DDF */
    "XDDF_21.dds", "XDDF_21.txt", "XDDF_21.veh", "XDDF_22.dds", "XDDF_22.txt", "XDDF_22.veh",
    /* GameData/Vehicles/Howston/GP2/Eastern */
    "Eastern_13.dds", "Eastern_13.txt", "Eastern_13.veh", "Eastern_14.dds", "Eastern_14.txt", "Eastern_14.veh",
    /* GameData/Vehicles/Howston/GP2/Global */
    "Global_11.dds", "Global_11.txt", "Global_11.veh", "Global_12.dds", "Global_12.txt", "Global_12.veh",
    /* GameData/Vehicles/Howston/GP2/OutDoor */
    "Outdoor_15.dds", "Outdoor_15.txt", "Outdoor_15.veh", "Outdoor_16.dds", "Outdoor_16.txt", "Outdoor_16.veh",
    /* GameData/Vehicles/Howston/GP3/Team Green */
    "Green_05.dds", "Green_05.txt", "Green_05.veh",
    /* GameData/Vehicles/Howston/GP3/Team White */
    "White_07.dds", "White_07.txt", "White_07.veh", "White_08.dds", "White_08.txt", "White_08.veh",
    /* GameData/Vehicles/Howston/GP3/Team Yellow */
    "Yellow_09.dds", "Yellow_09.txt", "Yellow_09.veh",
    /* GameData/Vehicles/Howston/SRGP */
    "SRGPlogo.tga",
    /* GameData/Vehicles/Howston/SRGP/Campana */
    "Campana_27.dds", "Campana_27.veh",
    /* GameData/Vehicles/Howston/SRGP/DRD */
    "Diponio_25.dds", "Diponio_25.txt", "Diponio_25.veh",
    /* GameData/Vehicles/Howston/SRGP/SAI */
    "SAI_38.dds", "SAI_38.txt", "SAI_38.veh",
    /* GameData/Vehicles/Howston/SRGP/Shub */
    "Shuber_29.dds", "Shuber_29.veh",
    /* GameData/Vehicles/Howston/SRGP/Skend */
    "Ske_30.dds", "Ske_30.veh", "Ske_30window.dds",
    /* GameData/Vehicles/Howston/SRGP/Tbone */
    "Tbo_04.dds", "Tbo_04.veh",
    /* GameData/Vehicles/Howston/SRGP/Team Blue */
    "Ble_01.dds", "ble_01.veh",
    /* GameData/Vehicles/Howston/SRGP/Team Red */
    "Red_03.dds", "Red_03.veh",
    /* GameData/Vehicles/Howston/SRGP/Team Silver */
    "Sil_40.dds", "sil_40.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006 */
    "NSC06.MAS", "NSC06_cams.cam", "NSC06_Centennial.hdv", "NSC06_Centennial.sfx", "NSC06_cockpitinfo.ini",
    "NSC06_Damage.ini", "NSC06_Edgar.hdv", "NSC06_Edgar.sfx", "NSC06_engine.ini", "NSC06_Gears.ini",
    "NSC06_HeadPhysics.ini", "NSC06_platetires.tbc", "NSC06_restricted_engine.ini", "NSC06_roadtires.tbc",
    "NSC06_shorttires.tbc", "NSC06_Spinner.gen", "NSC06_susp.pm", "NSC06_tires.tbc", "NSC06_Titan.hdv",
    "NSC06_Titan.sfx", "NSC06_Upgrades.gen", "NSC06_Upgrades.ini", "TrackConfigsBase.ini",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial */
    "Centenniallogo.tga",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_01 */
    "NSC06_01.dds", "NSC06_01.txt", "NSC06_01.veh", "NSC06_01pitbox.dds",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_1 */
    "NSC06_1.dds", "NSC06_1.txt", "NSC06_1.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_11 */
    "NSC06_11.dds", "NSC06_11.txt", "NSC06_11.veh", "NSC06_11pitbox.dds",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_14 */
    "NSC06_14.dds", "NSC06_14.txt", "NSC06_14.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_15 */
    "NSC06_15.dds", "NSC06_15.txt", "NSC06_15.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_18 */
    "NSC06_18.dds", "NSC06_18.txt", "NSC06_18.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_20 */
    "NSC06_20.dds", "NSC06_20.txt", "NSC06_20.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_24 */
    "NSC06_24.dds", "NSC06_24.txt", "NSC06_24.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_25 */
    "NSC06_25.dds", "NSC06_25.txt", "NSC06_25.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_27 */
    "NSC06_27.dds", "NSC06_27.txt", "NSC06_27.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_29 */
    "NSC06_29.dds", "NSC06_29.txt", "NSC06_29.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_36 */
    "NSC06_36.dds", "NSC06_36.txt", "NSC06_36.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_4 */
    "NSC06_4.dds", "NSC06_4.txt", "NSC06_4.veh", "NSC06_4pitbox.dds",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_48 */
    "NSC06_48.dds", "NSC06_48.txt", "NSC06_48.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_8 */
    "NSC06_8.dds", "NSC06_8.txt", "NSC06_8.veh", "NSC06_8pitbox.dds",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Edgar */
    "Edgarlogo.tga",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_0 */
    "NSC06_0.dds", "NSC06_0.txt", "NSC06_0.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_16 */
    "NSC06_16.dds", "NSC06_16.txt", "NSC06_16.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_17 */
    "NSC06_17.dds", "NSC06_17.txt", "NSC06_17.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_21 */
    "NSC06_21.dds", "NSC06_21.txt", "NSC06_21.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_23 */
    "NSC06_23.dds", "NSC06_23.txt", "NSC06_23.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_26 */
    "NSC06_26.dds", "NSC06_26.txt", "NSC06_26.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_32 */
    "NSC06_32.dds", "NSC06_32.txt", "NSC06_32.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_6 */
    "NSC06_6.dds", "NSC06_6.txt", "NSC06_6.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_99 */
    "NSC06_99.dds", "NSC06_99.txt", "NSC06_99.veh", "NSC06_99pitbox.dds",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Titan */
    "Titanlogo.tga",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_10 */
    "NSC06_10.dds", "NSC06_10.txt", "NSC06_10.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_12 */
    "NSC06_12.dds", "NSC06_12.txt", "NSC06_12.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_19 */
    "NSC06_19.dds", "NSC06_19.txt", "NSC06_19.veh", "NSC06_19pitbox.dds",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_2 */
    "NSC06_2.dds", "NSC06_2.txt", "NSC06_2.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_22 */
    "NSC06_22.dds", "NSC06_22.txt", "NSC06_22.veh", "NSC06_22pitbox.dds",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_40 */
    "NSC06_40.dds", "NSC06_40.txt", "NSC06_40.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_41 */
    "NSC06_41.dds", "NSC06_41.txt", "NSC06_41.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_43 */
    "NSC06_43.dds", "NSC06_43.txt", "NSC06_43.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_45 */
    "NSC06_45.dds", "NSC06_45.txt", "NSC06_45.veh",
    /* GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_9 */
    "NSC06_9.dds", "NSC06_9.txt", "NSC06_9.veh",
    /* GameData/Vehicles/PaceCar/Hammer_PC */
    "Hammer_PC.gen", "Hammer_PC.hdv", "Hammer_PC.mas", "Hammer_PC.pm", "Hammer_PC.veh", "Hammer_PC_engine.ini",
    "hammer_PC_gears.ini", "hammer_PC_tires_lvl1.tbc",
    /* GameData/Vehicles/Panoz */
    "1997_GT1_Goodyear_Tires.tbc", "2006_ALMS_Pirelli_Tires.tbc", "ALMS.sfx", "ALMS_cockpitinfo.ini",
    "ALMS_LIGHTS.mas", "ALMS_Spinner.gen", "ALMS_upgrades.gen", "ALMS_Upgrades.ini", "Esp.mas", "Esp.sfx",
    "EspCabriolet_Spinner.gen", "EspCabriolet_Upgrades.gen", "EspCabriolet_Upgrades.ini", "EspCoupe_Spinner.gen",
    "EspCoupe_Upgrades.gen", "EspCoupe_Upgrades.ini", "Esperante.hdv", "EsperanteALMS.hdv", "EsperanteGT.hdv",
    "EsperanteGTLM.hdv", "EsperanteGTR1.hdv", "EsperanteGTR1_1997.hdv", "EsperanteGTR1_1998.hdv", "EsperanteGTS.hdv",
    "EsperanteJRD.hdv", "EspGTCabriolet_Upgrades.ini", "EspGTCoupe_Upgrades.ini", "EspGTLM.sfx",
    "EspGTLMCabriolet_Upgrades.ini", "EspGTLMCoupe_Upgrades.ini", "EspJRDCabriolet_Upgrades.ini",
    "EspJRDCoupe_Upgrades.ini", "Esp_ALMS_Susp.pm", "Esp_cams.cam", "Esp_cockpitinfo.ini", "Esp_GTR1_Susp.pm",
    "ESP_LIGHTS.mas", "Esp_Susp.pm", "Esp_Tires_lvl1.tbc", "Esp_Tires_lvl2.tbc", "Esp_Tires_lvl3.tbc",
    "Esp_Tires_lvl4.tbc", "Esp_Tires_lvl5.tbc", "FordGTS_engine.ini", "FordV8Supercharged_engine.ini",
    "FordV8_engine.ini", "GTLMALMS_engine.ini", "GTR1.sfx", "GTR1B_Spinner.gen", "GTR1B_upgrades.gen",
    "GTR1C_Spinner.gen", "GTR1C_upgrades.gen", "GTR1_cams.cam", "GTR1_cockpitinfo.ini", "GTR1_LIGHTS.mas",
    "GTR1_Spinner.gen", "GTR1_Tires.tbc", "GTR1_upgrades.gen", "GTR1_Upgrades.ini", "GTR1_Upgrades_1997.ini",
    "GTR1_Upgrades_1998.ini", "GTS.sfx", "GTS_cams.cam", "GTS_cockpitinfo.ini", "GTS_LIGHTS.mas", "GTS_Spinner.gen",
    "GTS_Susp.pm", "GTS_upgrades.gen", "GTS_Upgrades.ini", "Hewland_IGT-C_Gears.ini",
    "JRDFordV8Supercharged_engine.ini", "PanozGTR1_1997_Engine.ini", "PanozGTR1_1998_Engine.ini",
    "PanozGTR1_Engine.ini", "Panoz_Damage.ini", "TremecT45_Gears.ini", "TremecT56_Gears.ini",
    "TremecTKO-600_Gears.ini", "X-Trac_Panoz_Gears.ini",
    /* GameData/Vehicles/Panoz/Esp */
    "Esp_CabrioGrey.veh", "Esp_CabrioRed.veh", "Esp_CoupeGrey.veh", "Esp_CoupeRed.veh", "Esp_Grey.dds",
    "Esp_Grey.txt", "Esp_GreyHelmet.dds", "Esp_Red.dds", "Esp_Red.txt", "Esp_RedHelmet.dds",
    /* GameData/Vehicles/Panoz/EspALMS/MULTIMATIC */
    "ALMS_50.dds", "ALMS_50.txt", "ALMS_50.veh", "ALMS_50extra0.dds", "ALMS_50extra3.dds", "ALMS_50helmet.dds",
    "ALMS_50window.dds", "ALMS_51.dds", "ALMS_51.veh", "ALMS_51extra0.dds", "ALMS_51extra3.dds", "ALMS_51helmet.dds",
    "ALMS_51window.dds",
    /* GameData/Vehicles/Panoz/EspALMS/TeamLNT */
    "ALMS_80.dds", "ALMS_80.veh", "ALMS_80extra0.dds", "ALMS_80extra3.dds", "ALMS_80helmet.dds", "ALMS_80window.dds",
    /* GameData/Vehicles/Panoz/EspGT */
    "EspGT_CabrioGrey.veh", "EspGT_CabrioRed.veh", "EspGT_CoupeGrey.veh", "EspGT_CoupeRed.veh", "Esp_grey.dds",
    "Esp_grey.txt", "Esp_greyHelmet.dds", "Esp_red.dds", "Esp_red.txt", "Esp_redHelmet.dds",
    /* GameData/Vehicles/Panoz/EspGTLM */
    "EspGTLM_CabrioGrey.veh", "EspGTLM_CabrioShiny.veh", "EspGTLM_CoupeGrey.veh", "EspGTLM_CoupeShiny.veh",
    "EspGTLM_grey.dds", "EspGTLM_grey.txt", "EspGTLM_greyHelmet.dds", "EspGTLM_Shiny.dds", "EspGTLM_Shiny.txt",
    "EspGTLM_ShinyHelmet.dds",
    /* GameData/Vehicles/Panoz/EspGTR1/DAMS_1997 */
    "GTR1_22.dds", "GTR1_22.veh", "GTR1_22helmet.dds", "GTR1_22window.dds", "GTR1_52.dds", "GTR1_52.veh",
    "GTR1_52helmet.dds", "GTR1_52window.dds", "GTR1_66.dds", "GTR1_66.veh", "GTR1_66helmet.dds", "GTR1_66window.dds",
    /* GameData/Vehicles/Panoz/EspGTR1/David Price Racing */
    "GTR1_55.dds", "GTR1_55.veh", "GTR1_55helmet.dds", "GTR1_55window.dds",
    /* GameData/Vehicles/Panoz/EspGTR1/PANOZ MOTORSPORT INC */
    "GTR1_44.dds", "GTR1_44.veh", "GTR1_44helmet.dds", "GTR1_44window.dds",
    /* GameData/Vehicles/Panoz/EspGTS/MendezRacing */
    "GTS_10.dds", "GTS_10.veh", "GTS_10window.dds", "GTS_11.dds", "GTS_11.veh", "GTS_11window.dds",
    /* GameData/Vehicles/Panoz/EspGTS/Quaker */
    "GTS_84.dds", "GTS_84.veh", "GTS_84extra0.dds", "GTS_84helmet.dds", "GTS_84window.dds", "GTS_85.dds",
    "GTS_85.veh", "GTS_85extra0.dds", "GTS_85window.dds",
    /* GameData/Vehicles/Panoz/EspGTS/RacingFP */
    "GTS_03.dds", "GTS_03.veh", "GTS_03window.dds", "GTS_04.dds", "GTS_04.veh", "GTS_04window.dds", "Thumbs.db",
    /* GameData/Vehicles/Panoz/EspGTS/Riders */
    "GTS_08.dds", "GTS_08.veh", "GTS_08helmet.dds", "GTS_08window.dds", "GTS_09.dds", "GTS_09.veh",
    "GTS_09window.dds",
    /* GameData/Vehicles/Panoz/EspGTS/RoadRunners */
    "GTS_12.dds", "GTS_12.veh", "GTS_12window.dds", "GTS_13.dds", "GTS_13.veh", "GTS_13window.dds",
    /* GameData/Vehicles/Panoz/EspGTS/TeamAmerica */
    "GTS_14.dds", "GTS_14.veh", "GTS_14window.dds", "GTS_15.dds", "GTS_15.veh", "GTS_15window.dds",
    /* GameData/Vehicles/Panoz/EspGTS/TeamEgham */
    "GTS_01.dds", "GTS_01.veh", "GTS_01window.dds", "GTS_02.dds", "GTS_02.veh", "GTS_02window.dds",
    /* GameData/Vehicles/Panoz/EspGTS/TeamRD */
    "GTS_05.dds", "GTS_05.veh", "GTS_05extra0.dds", "GTS_05helmet.dds", "GTS_05window.dds", "GTS_06.dds",
    "GTS_06.veh", "GTS_06window.dds",
    /* GameData/Vehicles/Panoz/EspJRD */
    "EspJRD_CoupeGrey.veh", "EspJRD_CoupeRed.veh", "EspJRD_CoupeShiny.veh", "EspJRD_grey.dds", "EspJRD_grey.txt",
    "EspJRD_greyHelmet.dds", "EspJRD_Red.dds", "EspJRD_Red.txt", "EspJRD_RedHelmet.dds", "EspJRD_Shiny.dds",
    "EspJRD_Shiny.txt", "EspJRD_ShinyHelmet.dds",
    /* GameData/Vehicles/Rayzor */
    "Lienz_RHC.svm", "rayzor.mas", "RC.hdv", "RC.sfx", "RC_alum_Upgrades.ini", "RC_cams.cam", "RC_cockpitinfo.ini",
    "RC_engine.ini", "RC_Gears.ini", "RC_gold_Upgrades.ini", "RC_grap_Upgrades.ini", "RC_HeadPhysics.ini",
    "RC_Spinner.gen", "RC_Susp.pm", "RC_Tires_lvl1.tbc", "RC_Tires_lvl2.tbc", "RC_Tires_lvl3.tbc", "RC_upgrades.gen",
    /* GameData/Vehicles/Rayzor/RC1 */
    "Lienzlogo.tga",
    /* GameData/Vehicles/Rayzor/RC1/Axian */
    "Axian_31.dds", "Axian_31.veh",
    /* GameData/Vehicles/Rayzor/RC1/Evo1 */
    "Evo1_41.dds", "Evo1_41.veh",
    /* GameData/Vehicles/Rayzor/RC1/LaFontaine */
    "LaFontaine_51.dds", "LaFontaine_51.veh",
    /* GameData/Vehicles/Rayzor/RC1/Lunara */
    "Lunara_21.dds", "Lunara_21.veh",
    /* GameData/Vehicles/Rayzor/RC2 */
    "Lienzlogo.tga",
    /* GameData/Vehicles/Rayzor/RC2/Kodi */
    "Kodi_60.dds", "Kodi_60.veh",
    /* GameData/Vehicles/Rayzor/RC2/LaFontaine */
    "LaFontaine_50.dds", "LaFontaine_50.veh",
    /* GameData/Vehicles/Rayzor/RC2/Lunara */
    "Lunara_20.dds", "Lunara_20.veh",
    /* GameData/Vehicles/Rayzor/RC3/Axian */
    "Axian_30.dds", "Axian_30.veh",
    /* GameData/Vehicles/Rayzor/RC3/Evo1 */
    "Evo1_40.dds", "Evo1_40.veh",
    /* GameData/Vehicles/Rayzor/RC3/Kodi */
    "Kodi_61.dds", "Kodi_61.veh",
    /* GameData/Vehicles/rF3 */
    "rF3.gen", "rF3.hdv", "rF3.mas", "rF3.sfx", "rF3_cam.cam", "rF3_cockpitinfo.ini", "rF3_damage.ini",
    "rF3_engine.ini", "rF3_Gears.ini", "rF3_Spinner.gen", "rF3_susp.pm", "rF3_Tires.tbc", "rF3_Upgrades.ini",
    "Vview.scn",
    /* GameData/Vehicles/rF3/Squadra Una */
    "rF305.dds", "rF305.txt", "rF305.veh", "rF305arms.dds", "rF305driver.dds", "rF305helmet.dds", "rF306.dds",
    "rF306.txt", "rF306.veh", "rF306arms.dds", "rF306driver.dds", "rF306helmet.dds",
    /* GameData/Vehicles/rF3/TEAM +octane */
    "rF301.dds", "rF301.txt", "rF301.veh", "rF301arms.dds", "rF301driver.dds", "rF301helmet.dds", "rF302.dds",
    "rF302.txt", "rF302.veh", "rF302arms.dds", "rF302driver.dds", "rF302helmet.dds",
    /* GameData/Vehicles/rF3/TEAM Arturo */
    "rF311.dds", "rF311.txt", "rF311.veh", "rF311arms.dds", "rF311driver.dds", "rF311helmet.dds", "rF312.dds",
    "rF312.txt", "rF312.veh", "rF312arms.dds", "rF312driver.dds", "rF312helmet.dds",
    /* GameData/Vehicles/rF3/TEAM grey */
    "rF317.dds", "rF317.txt", "rF317.veh", "rF317arms.dds", "rF317driver.dds", "rF317helmet.dds",
    /* GameData/Vehicles/rF3/TEAM HENRIK */
    "rF303.dds", "rF303.txt", "rF303.veh", "rF303arms.dds", "rF303driver.dds", "rF303helmet.dds", "rF304.dds",
    "rF304.txt", "rF304.veh", "rF304arms.dds", "rF304driver.dds", "rF304helmet.dds",
    /* GameData/Vehicles/rF3/TEAM ISI */
    "rF315.dds", "rF315.txt", "rF315.veh", "rF315arms.dds", "rF315driver.dds", "rF315helmet.dds", "rF316.dds",
    "rF316.txt", "rF316.veh", "rF316arms.dds", "rF316driver.dds", "rF316helmet.dds",
    /* GameData/Vehicles/rF3/TEAM Mazzotti */
    "rF313.dds", "rF313.txt", "rF313.veh", "rF313arms.dds", "rF313driver.dds", "rF313helmet.dds",
    /* GameData/Vehicles/rF3/TEAM OSAKA */
    "rF309.dds", "rF309.txt", "rF309.veh", "rF309arms.dds", "rF309driver.dds", "rF309helmet.dds",
    /* GameData/Vehicles/rF3/TEAM red */
    "rF319.dds", "rF319.txt", "rF319.veh", "rF319arms.dds", "rF319driver.dds", "rF319helmet.dds",
    /* GameData/Vehicles/rF3/TEAM rfactor */
    "rF321.dds", "rF321.txt", "rF321.veh", "rF321arms.dds", "rF321driver.dds", "rF321helmet.dds", "rF322.dds",
    "rF322.txt", "rF322.veh", "rF322arms.dds", "rF322driver.dds", "rF322helmet.dds",
    /* GameData/Vehicles/rF3/TEAM WY */
    "rF307.dds", "rF307.txt", "rF307.veh", "rF307arms.dds", "rF307driver.dds", "rF307helmet.dds",
    /* GameData/Vehicles/Rhez/2005Rhez */
    "Rhez.hdv", "Rhez.MAS", "rhez.sfx", "Rhez_cams.cam", "Rhez_cockpitinfo.ini", "Rhez_engine.ini", "Rhez_Gears.ini",
    "rhez_spinner.gen", "rhez_suspbase.pm", "rhez_suspupgrade.pm", "Rhez_tires_lvl1.tbc", "Rhez_tires_lvl2.tbc",
    "Rhez_Tires_lvl3.tbc", "Rhez_upgrades.gen", "Rhez_Upgrades.ini",
    /* GameData/Vehicles/Rhez/2005Rhez/GT1/Greene */
    "Greene_17.dds", "Greene_17.txt", "Greene_17.veh", "Greene_18.dds", "Greene_18.txt", "Greene_18.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/GT1/JS */
    "JS_19.dds", "JS_19.txt", "JS_19.veh", "JS_20.dds", "JS_20.txt", "JS_20.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/GT1/VAULT */
    "VAM_23.dds", "VAM_23.txt", "VAM_23.veh", "VAM_24.dds", "VAM_24.txt", "VAM_24.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/GT1/Xtreme */
    "Xtr_21.dds", "Xtr_21.txt", "Xtr_21.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/GT2/Apex */
    "Apex_13.dds", "Apex_13.txt", "Apex_13.veh", "Apex_14.dds", "Apex_14.txt", "Apex_14.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/GT2/LAM */
    "LAM_15.dds", "LAM_15.txt", "LAM_15.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/GT2/pHil Tech */
    "pHil_11.dds", "pHil_11.txt", "pHil_11.veh", "pHil_12.dds", "pHil_12.txt", "pHil_12.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/GT3/Team Blue */
    "BLU_07.DDS", "BLU_07.txt", "BLU_07.veh", "BLU_08.DDS", "BLU_08.txt", "BLU_08.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/GT3/Team White */
    "WHT_05.DDS", "WHT_05.txt", "WHT_05.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/GT3/Team Yellow */
    "YEL_09.DDS", "YEL_09.txt", "YEL_09.veh", "YEL_10.DDS", "YEL_10.txt", "YEL_10.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/SRGP */
    "SRGPlogo.tga",
    /* GameData/Vehicles/Rhez/2005Rhez/SRGP/Campana */
    "Campa_27.dds", "Campa_27.txt", "Campa_27.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/SRGP/Rfactor */
    "Rfactor_41.DDS", "Rfactor_41.txt", "Rfactor_41.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/SRGP/shub */
    "shube_29.dds", "Shube_29.txt", "Shube_29.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/SRGP/Skend */
    "Sken_30.dds", "Sken_30.txt", "Sken_30.veh", "Sken_30window.dds",
    /* GameData/Vehicles/Rhez/2005Rhez/SRGP/Tbone */
    "Tbon_04.dds", "Tbon_04.txt", "Tbon_04.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/SRGP/Team Black */
    "BLK_03.DDS", "BLK_03.txt", "BLK_03.veh", "BLK_04.DDS", "BLK_04.txt", "BLK_04.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/SRGP/Team ISI */
    "ISI_35.DDS", "ISI_35.txt", "ISI_35.veh", "ISI_36.DDS", "ISI_36.txt", "ISI_36.veh",
    /* GameData/Vehicles/Rhez/2005Rhez/SRGP/Team Red */
    "Rd_01.DDS", "Rd_01.txt", "Rd_01.veh", "Rd_02.DDS", "Rd_02.txt", "Rd_02.veh",
    /* GameData/Vehicles/Rhez/2006Rhez */
    "Lienz_RHC.svm", "Rally_damage.ini", "Rhez06.hdv", "Rhez06.mas", "Rhez06.sfx", "Rhez06Race_engine.ini",
    "Rhez06_cams.cam", "Rhez06_cockpitinfo.ini", "Rhez06_engine.ini", "Rhez06_Gears.ini", "Rhez06_HeadPhysics.ini",
    "Rhez06_Spinner.gen", "Rhez06_Susp.pm", "Rhez06_Tires_lvl1.tbc", "Rhez06_Tires_lvl2.tbc", "Rhez06_Tires_lvl3.tbc",
    "Rhez06_upgrades.gen", "Rhez06_Upgrades.ini",
    /* GameData/Vehicles/Rhez/2006Rhez/RGT1/RhezRC_09 */
    "RhezRC_09.dds", "RhezRC_09.txt", "RhezRC_09.veh",
    /* GameData/Vehicles/Rhez/2006Rhez/RGT1/RhezRC_10 */
    "RhezRC_10.dds", "RhezRC_10.txt", "RhezRC_10.veh",
    /* GameData/Vehicles/Rhez/2006Rhez/RGT1/RhezRC_11 */
    "RhezRC_11.dds", "RhezRC_11.txt", "RhezRC_11.veh",
    /* GameData/Vehicles/Rhez/2006Rhez/RGT2/RhezRC_05 */
    "RhezRC_05.dds", "RhezRC_05.txt", "RhezRC_05.veh",
    /* GameData/Vehicles/Rhez/2006Rhez/RGT2/RhezRC_06 */
    "RhezRC_06.dds", "RhezRC_06.txt", "RhezRC_06.veh",
    /* GameData/Vehicles/Rhez/2006Rhez/RGT2/RhezRC_07 */
    "RhezRC_07.dds", "RhezRC_07.txt", "RhezRC_07.veh",
    /* GameData/Vehicles/Rhez/2006Rhez/RGT3/RhezRC_01 */
    "RhezRC_01.dds", "RhezRC_01.txt", "RhezRC_01.veh",
    /* GameData/Vehicles/Rhez/2006Rhez/RGT3/RhezRC_02 */
    "RhezRC_02.dds", "RhezRC_02.txt", "RhezRC_02.veh",
    /* GameData/Vehicles/Rhez/2006Rhez/RGT3/RhezRC_03 */
    "RhezRC_03.dds", "RhezRC_03.txt", "RhezRC_03.veh",
    /* GameData/Vehicles/Rhez/2006Rhez/RGTQ/RhezRC_04 */
    "RhezRC_04.dds", "RhezRC_04.txt", "RhezRC_04.veh",
    /* GameData/Vehicles/Rhez/2006Rhez/RGTQ/RhezRC_08 */
    "RhezRC_08.dds", "RhezRC_08.txt", "RhezRC_08.veh",
    /* GameData/Vehicles/Rhez/2006Rhez/RGTQ/RhezRC_12 */
    "RhezRC_12.dds", "RhezRC_12.txt", "RhezRC_12.veh",
    /* GameData/Vehicles/rTrainer */
    "Orchard Lake Oval.svm", "R-Trainerlogo.tga", "rFactor Academy Racericon.tga", "rTrainer_cam.cam", "Trainer.hdv",
    "TRAINER.MAS", "Trainer.sfx", "Trainer_A.gen", "Trainer_A_Spinner.gen", "Trainer_B.gen", "Trainer_B_Spinner.gen",
    "Trainer_C.gen", "Trainer_cockpitinfo.ini", "Trainer_C_Spinner.gen", "Trainer_D.gen", "Trainer_damage.ini",
    "Trainer_D_Spinner.gen", "Trainer_E.gen", "Trainer_engine.ini", "Trainer_E_Spinner.gen", "Trainer_F.gen",
    "Trainer_F_Spinner.gen", "Trainer_Gears.ini", "Trainer_susp.pm", "Trainer_Tires_lvl1.tbc",
    "Trainer_Tires_lvl2.tbc", "Trainer_Upgrades.ini",
    /* GameData/Vehicles/rTrainer/All_Teams */
    "a_Trainer01.veh", "a_Trainer02.veh", "a_Trainer03.veh", "a_Trainer04.veh", "a_Trainer05.veh", "a_Trainer06.veh",
    "a_Trainer07.veh", "a_Trainer08.veh", "a_Trainer09.veh", "a_Trainer10.veh", "a_Trainer11.veh", "a_Trainer12.veh",
    "r_Trainer01.dds", "r_Trainer01.txt", "r_Trainer01.veh", "r_Trainer02.dds", "r_Trainer02.txt", "r_Trainer02.veh",
    "r_Trainer03.dds", "r_Trainer03.txt", "r_Trainer03.veh", "r_Trainer04.dds", "r_Trainer04.txt", "r_Trainer04.veh",
    "r_Trainer05.dds", "r_Trainer05.txt", "r_Trainer05.veh", "r_Trainer06.dds", "r_Trainer06.txt", "r_Trainer06.veh",
    "r_Trainer07.dds", "r_Trainer07.txt", "r_Trainer07.veh", "r_Trainer08.dds", "r_Trainer08.txt", "r_Trainer08.veh",
    "r_Trainer09.dds", "r_Trainer09.txt", "r_Trainer09.veh", "r_Trainer10.dds", "r_Trainer10.txt", "r_Trainer10.veh",
    "r_Trainer11.dds", "r_Trainer11.txt", "r_Trainer11.veh", "r_Trainer12.dds", "r_Trainer12.txt", "r_Trainer12.veh",
    /* GameData/Vehicles/Venom */
    "DC.hdv", "DC.sfx", "DC_Alum_Upgrades.ini", "DC_cams.cam", "DC_cockpitinfo.ini", "DC_engine.ini", "DC_Gears.ini",
    "DC_Gold_Upgrades.ini", "DC_Grap_Upgrades.ini", "DC_HeadPhysics.ini", "DC_Spinner.gen", "DC_Susp.pm",
    "DC_Tires_lvl1.tbc", "DC_Tires_lvl2.tbc", "DC_Tires_lvl3.tbc", "DC_upgrades.gen", "Lienz_RHC.svm", "Venom.mas",
    /* GameData/Vehicles/Venom/RC1/JMX */
    "JMX_28.dds", "JMX_28.veh",
    /* GameData/Vehicles/Venom/RC1/RisingSun */
    "RisingSun_59.dds", "RisingSun_59.VEH",
    /* GameData/Vehicles/Venom/RC1/Synergy */
    "Synergy_76.dds", "Synergy_76.VEH",
    /* GameData/Vehicles/Venom/RC2/Duisburg */
    "Duisburg_69.dds", "Duisburg_69.veh",
    /* GameData/Vehicles/Venom/RC2/JMX */
    "JMX_27.dds", "JMX_27.veh",
    /* GameData/Vehicles/Venom/RC2/Synergy */
    "Synergy_75.dds", "Synergy_75.veh",
    /* GameData/Vehicles/Venom/RC3/Duisburg */
    "Duisburg_68.dds", "Duisburg_68.veh",
    /* GameData/Vehicles/Venom/RC3/RisingSun */
    "RisingSun_58.dds", "RisingSun_58.veh",
    /* GameData/Vehicles/ZR */
    "ZR.hdv", "ZR.MAS", "ZR.sfx", "ZR_cams.cam", "ZR_cockpitinfo.ini", "ZR_engine.ini", "ZR_Gears.ini",
    "ZR_Spinner.gen", "ZR_susp.pm", "ZR_Tires_lvl1.tbc", "ZR_Tires_lvl2.tbc", "ZR_Tires_lvl3.tbc", "ZR_upgrades.gen",
    "ZR_Upgrades.ini",
    /* GameData/Vehicles/ZR/SRGP */
    "SRGPlogo.tga",
    /* GameData/Vehicles/ZR/SRGP/Campana */
    "Camp_27.dds", "Camp_27.txt", "Camp_27.veh",
    /* GameData/Vehicles/ZR/SRGP/DRD */
    "DRD_ZR25.dds", "DRD_ZR25.txt", "DRD_ZR25.veh",
    /* GameData/Vehicles/ZR/SRGP/RFACTOR */
    "rft_01.dds", "rft_01.txt", "rft_01.veh", "rft_02.dds", "rft_02.txt", "rft_02.veh",
    /* GameData/Vehicles/ZR/SRGP/Shub */
    "Shub_29.dds", "Shub_29.txt", "Shub_29.veh",
    /* GameData/Vehicles/ZR/SRGP/Skend */
    "Skend_30.dds", "Skend_30.txt", "Skend_30.veh",
    /* GameData/Vehicles/ZR/SRGP/Tbone */
    "Tbone_04.dds", "Tbone_04.txt", "TBONE_04.veh",
    /* GameData/Vehicles/ZR/SRGP/TEAM_AMERICA */
    "AMR_46.dds", "AMR_46.txt", "AMR_46.veh",
    /* GameData/Vehicles/ZR/SRGP/Team_Green */
    "GRN_07.dds", "GRN_07.txt", "GRN_07.veh", "GRN_08.dds", "GRN_08.txt", "GRN_08.veh", "GRN_08_logitech.dds",
    /* GameData/Vehicles/ZR/SRGP/Team_Yellow */
    "YLO_09.dds", "YLO_09.txt", "YLO_09.veh",
    /* GameData/Vehicles/ZR/TypeA/Team_ Red */
    "Red_01.dds", "Red_01.txt", "Red_01.veh", "Red_02.dds", "Red_02.txt", "Red_02.veh",
    /* GameData/Vehicles/ZR/TypeA/Team_Blue */
    "Blu_03.DDS", "Blu_03.txt", "Blu_03.veh", "Blu_04.dds", "Blu_04.txt", "Blu_04.veh",
    /* GameData/Vehicles/ZR/TypeA/Team_Gray */
    "GRY_05.DDS", "GRY_05.txt", "GRY_05.veh", "GRY_06.dds", "GRY_06.txt", "GRY_06.veh",
    /* GameData/Vehicles/ZR/TypeM/Blue_Laser */
    "BL_13.dds", "BL_13.txt", "BL_13.veh", "BL_14.dds", "BL_14.txt", "BL_14.veh",
    /* GameData/Vehicles/ZR/TypeM/ISM */
    "ISM_15.dds", "ISM_15.txt", "ISM_15.veh", "ISM_16.dds", "ISM_16.txt", "ISM_16.veh",
    /* GameData/Vehicles/ZR/TypeM/Zone_Star */
    "ZS_11.dds", "ZS_11.txt", "ZS_11.veh", "ZS_12.dds", "ZS_12.txt", "ZS_12.veh",
    /* GameData/Vehicles/ZR/TypeZ/AutoSport */
    "AS_19.dds", "AS_19.txt", "AS_19.veh", "AS_20.dds", "AS_20.txt", "AS_20.veh",
    /* GameData/Vehicles/ZR/TypeZ/JS_Supply */
    "JS_21.dds", "JS_21.txt", "JS_21.veh", "JS_22.dds", "JS_22.txt", "JS_22.veh",
    /* GameData/Vehicles/ZR/TypeZ/OrangeCrush */
    "OC_17.dds", "OC_17.txt", "OC_17.veh", "OC_18.dds", "OC_18.txt", "OC_18.veh",
    /* GameData/Vehicles/ZR/TypeZ/Vault */
    "VOM_23.dds", "VOM_23.txt", "VOM_23.veh", "VOM_24.dds", "VOM_24.txt", "VOM_24.veh",
    /* rFm */
    "ANY_DEV_ONLY.rfm", "ANY_DEV_ONLY.tga", "ANY_DEV_ONLY_logo.tga", "Lienz2006.rfm", "Lienz2006.tga",
    "Lienz2006_logo.tga", "NSCRS06.rfm", "NSCRS06.tga", "NSCRS06_logo.tga", "OWChallenge06.bik", "OWChallenge06.rfm",
    "OWChallenge06.tga", "OWChallenge06_logo.tga", "Panoz.rfm", "Panoz.tga", "Panoz_logo.tga", "SRGrandPrix05.bik",
    "SRGrandPrix05.rfm", "SRGrandPrix05.tga", "SRGrandPrix05_logo.tga",
};
const int k_stock_file_n = (int)(sizeof(k_stock_files) / sizeof(k_stock_files[0]));

/* Each folder's whole path from the game's root, by that path in ASCII capitals, and its files in k_stock_files. */
const StockDir k_stock_dirs[] = {
    {"GameData/Locations", 0, 2},
    {"GameData/Locations/BamaSuperspeedway", 2, 4},
    {"GameData/Locations/BamaSuperspeedway/Alabama500", 6, 7},
    {"GameData/Locations/Barcelona", 13, 3},
    {"GameData/Locations/Barcelona/Barcelona_GP", 16, 7},
    {"GameData/Locations/Brianza", 23, 4},
    {"GameData/Locations/Brianza/Brianza_Full", 27, 8},
    {"GameData/Locations/Brianza/Brianza_HistA", 35, 8},
    {"GameData/Locations/Brianza/Brianza_HistB", 43, 8},
    {"GameData/Locations/Brianza/Brianza_ItalianGP", 51, 8},
    {"GameData/Locations/Brianza/Brianza_JR", 59, 8},
    {"GameData/Locations/Brianza/Brianza_Oval", 67, 8},
    {"GameData/Locations/Essington", 75, 2},
    {"GameData/Locations/Essington/Essington_Long", 77, 7},
    {"GameData/Locations/EuroRing", 84, 4},
    {"GameData/Locations/EuroRing/Euro_GP", 88, 7},
    {"GameData/Locations/Jacksonville", 95, 2},
    {"GameData/Locations/Jacksonville/Jacksonville500", 97, 7},
    {"GameData/Locations/Jiading", 104, 4},
    {"GameData/Locations/Jiading/China_West_Long", 108, 7},
    {"GameData/Locations/Jiading/China_West_Short", 115, 7},
    {"GameData/Locations/Jiading/Chinese_GP", 122, 7},
    {"GameData/Locations/Joesville", 129, 3},
    {"GameData/Locations/Joesville/JoesVille_Speedway", 132, 7},
    {"GameData/Locations/Lienz", 139, 4},
    {"GameData/Locations/Lienz/Lienz_24H", 143, 8},
    {"GameData/Locations/Lienz/Lienz_Foothills", 151, 8},
    {"GameData/Locations/Lienz/Lienz_GP", 159, 8},
    {"GameData/Locations/Lienz/Lienz_InnerCity", 167, 8},
    {"GameData/Locations/Lienz/Lienz_MiniGP", 175, 8},
    {"GameData/Locations/Lienz/Lienz_RHC", 183, 8},
    {"GameData/Locations/Mills", 191, 3},
    {"GameData/Locations/Mills/Mills_Long", 194, 7},
    {"GameData/Locations/Mills/Mills_Long_Rev", 201, 7},
    {"GameData/Locations/Mills/Mills_Short", 208, 7},
    {"GameData/Locations/Montreal", 215, 3},
    {"GameData/Locations/Montreal/Montreal_GP", 218, 7},
    {"GameData/Locations/Northamptonshire", 225, 3},
    {"GameData/Locations/Northamptonshire/NAS_BritishGP", 228, 8},
    {"GameData/Locations/Northamptonshire/NAS_International", 236, 8},
    {"GameData/Locations/Northamptonshire/NAS_National", 244, 8},
    {"GameData/Locations/Nuerburg", 252, 3},
    {"GameData/Locations/Nuerburg/Nuer_EuropeanGP", 255, 7},
    {"GameData/Locations/Nuerburg/Nuer_Sprint", 262, 8},
    {"GameData/Locations/OrchardLake", 270, 3},
    {"GameData/Locations/OrchardLake/Orchard_Lake_Oval", 273, 7},
    {"GameData/Locations/OrchardLake/Orchard_Lake_RC", 280, 7},
    {"GameData/Locations/Sardian_Heights", 287, 2},
    {"GameData/Locations/Sardian_Heights/S_Heights_Long", 289, 7},
    {"GameData/Locations/Sardian_Heights/S_Heights_Short", 296, 7},
    {"GameData/Locations/Toban", 303, 3},
    {"GameData/Locations/Toban/Toban_Long", 306, 7},
    {"GameData/Locations/Toban/Toban_Long_24", 313, 7},
    {"GameData/Locations/Toban/Toban_Long_Rev", 320, 7},
    {"GameData/Locations/Toban/Toban_Short", 327, 7},
    {"GameData/Locations/Toban/Toban_Short_Rev", 334, 7},
    {"GameData/Talent", 341, 233},
    {"GameData/Vehicles", 574, 11},
    {"GameData/Vehicles/FormulaIS", 585, 0},
    {"GameData/Vehicles/FormulaIS/Season_2006", 585, 17},
    {"GameData/Vehicles/FormulaIS/Season_2006/All_Teams", 602, 0},
    {"GameData/Vehicles/FormulaIS/Season_2006/All_Teams/BALLRACING", 602, 14},
    {"GameData/Vehicles/FormulaIS/Season_2006/All_Teams/DUISBURG", 616, 14},
    {"GameData/Vehicles/FormulaIS/Season_2006/All_Teams/Green Panther", 630, 14},
    {"GameData/Vehicles/FormulaIS/Season_2006/All_Teams/GROENING", 644, 14},
    {"GameData/Vehicles/FormulaIS/Season_2006/All_Teams/LUCASPRO", 658, 14},
    {"GameData/Vehicles/FormulaIS/Season_2006/All_Teams/MILLER", 672, 14},
    {"GameData/Vehicles/FormulaIS/Season_2006/All_Teams/PEALLE", 686, 14},
    {"GameData/Vehicles/FormulaIS/Season_2006/All_Teams/RFACTOR", 700, 14},
    {"GameData/Vehicles/FormulaIS/Season_2006/All_Teams/SILVERWINGS", 714, 14},
    {"GameData/Vehicles/FormulaIS/Season_2006/All_Teams/Z", 728, 14},
    {"GameData/Vehicles/Hammer", 742, 14},
    {"GameData/Vehicles/Hammer/Hammer6", 756, 0},
    {"GameData/Vehicles/Hammer/Hammer6/Dapony_Auto_Parts", 756, 7},
    {"GameData/Vehicles/Hammer/Hammer6/Detroit_Racing", 763, 11},
    {"GameData/Vehicles/Hammer/Hammer6/Viperpainter", 774, 11},
    {"GameData/Vehicles/Hammer/HammerCompR", 785, 0},
    {"GameData/Vehicles/Hammer/HammerCompR/Black_Ice", 785, 6},
    {"GameData/Vehicles/Hammer/HammerCompR/Vault", 791, 11},
    {"GameData/Vehicles/Hammer/HammerCompR/West_Texas", 802, 11},
    {"GameData/Vehicles/Hammer/HammerGT", 813, 0},
    {"GameData/Vehicles/Hammer/HammerGT/Banky_Racing", 813, 5},
    {"GameData/Vehicles/Hammer/HammerGT/Red_Square", 818, 11},
    {"GameData/Vehicles/Hammer/HammerGT/Team_Spanner", 829, 9},
    {"GameData/Vehicles/Hammer/SRGP", 838, 1},
    {"GameData/Vehicles/Hammer/SRGP/Campana", 839, 5},
    {"GameData/Vehicles/Hammer/SRGP/DRD", 844, 5},
    {"GameData/Vehicles/Hammer/SRGP/ImageSpace_Racing", 849, 6},
    {"GameData/Vehicles/Hammer/SRGP/Ronin_Works", 855, 12},
    {"GameData/Vehicles/Hammer/SRGP/Shub", 867, 5},
    {"GameData/Vehicles/Hammer/SRGP/Skend", 872, 5},
    {"GameData/Vehicles/Hammer/SRGP/Tbone", 877, 6},
    {"GameData/Vehicles/Howston", 883, 14},
    {"GameData/Vehicles/Howston/GP1", 897, 0},
    {"GameData/Vehicles/Howston/GP1/JS Supply", 897, 8},
    {"GameData/Vehicles/Howston/GP1/TCI", 905, 6},
    {"GameData/Vehicles/Howston/GP1/Xtreme DDF", 911, 6},
    {"GameData/Vehicles/Howston/GP2", 917, 0},
    {"GameData/Vehicles/Howston/GP2/Eastern", 917, 6},
    {"GameData/Vehicles/Howston/GP2/Global", 923, 6},
    {"GameData/Vehicles/Howston/GP2/OutDoor", 929, 6},
    {"GameData/Vehicles/Howston/GP3", 935, 0},
    {"GameData/Vehicles/Howston/GP3/Team Green", 935, 3},
    {"GameData/Vehicles/Howston/GP3/Team White", 938, 6},
    {"GameData/Vehicles/Howston/GP3/Team Yellow", 944, 3},
    {"GameData/Vehicles/Howston/SRGP", 947, 1},
    {"GameData/Vehicles/Howston/SRGP/Campana", 948, 2},
    {"GameData/Vehicles/Howston/SRGP/DRD", 950, 3},
    {"GameData/Vehicles/Howston/SRGP/SAI", 953, 3},
    {"GameData/Vehicles/Howston/SRGP/Shub", 956, 2},
    {"GameData/Vehicles/Howston/SRGP/Skend", 958, 3},
    {"GameData/Vehicles/Howston/SRGP/Tbone", 961, 2},
    {"GameData/Vehicles/Howston/SRGP/Team Blue", 963, 2},
    {"GameData/Vehicles/Howston/SRGP/Team Red", 965, 2},
    {"GameData/Vehicles/Howston/SRGP/Team Silver", 967, 2},
    {"GameData/Vehicles/NationalStockCar", 969, 0},
    {"GameData/Vehicles/NationalStockCar/Season_2006", 969, 23},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial", 992, 1},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_01", 993, 4},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_1", 997, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_11", 1000, 4},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_14", 1004, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_15", 1007, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_18", 1010, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_20", 1013, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_24", 1016, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_25", 1019, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_27", 1022, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_29", 1025, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_36", 1028, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_4", 1031, 4},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_48", 1035, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Centennial/NSC06_8", 1038, 4},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Edgar", 1042, 1},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_0", 1043, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_16", 1046, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_17", 1049, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_21", 1052, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_23", 1055, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_26", 1058, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_32", 1061, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_6", 1064, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Edgar/NSC06_99", 1067, 4},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Titan", 1071, 1},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_10", 1072, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_12", 1075, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_19", 1078, 4},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_2", 1082, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_22", 1085, 4},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_40", 1089, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_41", 1092, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_43", 1095, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_45", 1098, 3},
    {"GameData/Vehicles/NationalStockCar/Season_2006/Titan/NSC06_9", 1101, 3},
    {"GameData/Vehicles/PaceCar", 1104, 0},
    {"GameData/Vehicles/PaceCar/Hammer_PC", 1104, 8},
    {"GameData/Vehicles/Panoz", 1112, 79},
    {"GameData/Vehicles/Panoz/Esp", 1191, 10},
    {"GameData/Vehicles/Panoz/EspALMS", 1201, 0},
    {"GameData/Vehicles/Panoz/EspALMS/MULTIMATIC", 1201, 13},
    {"GameData/Vehicles/Panoz/EspALMS/TeamLNT", 1214, 6},
    {"GameData/Vehicles/Panoz/EspGT", 1220, 10},
    {"GameData/Vehicles/Panoz/EspGTLM", 1230, 10},
    {"GameData/Vehicles/Panoz/EspGTR1", 1240, 0},
    {"GameData/Vehicles/Panoz/EspGTR1/DAMS_1997", 1240, 12},
    {"GameData/Vehicles/Panoz/EspGTR1/David Price Racing", 1252, 4},
    {"GameData/Vehicles/Panoz/EspGTR1/PANOZ MOTORSPORT INC", 1256, 4},
    {"GameData/Vehicles/Panoz/EspGTS", 1260, 0},
    {"GameData/Vehicles/Panoz/EspGTS/MendezRacing", 1260, 6},
    {"GameData/Vehicles/Panoz/EspGTS/Quaker", 1266, 9},
    {"GameData/Vehicles/Panoz/EspGTS/RacingFP", 1275, 7},
    {"GameData/Vehicles/Panoz/EspGTS/Riders", 1282, 7},
    {"GameData/Vehicles/Panoz/EspGTS/RoadRunners", 1289, 6},
    {"GameData/Vehicles/Panoz/EspGTS/TeamAmerica", 1295, 6},
    {"GameData/Vehicles/Panoz/EspGTS/TeamEgham", 1301, 6},
    {"GameData/Vehicles/Panoz/EspGTS/TeamRD", 1307, 8},
    {"GameData/Vehicles/Panoz/EspJRD", 1315, 12},
    {"GameData/Vehicles/Rayzor", 1327, 18},
    {"GameData/Vehicles/Rayzor/RC1", 1345, 1},
    {"GameData/Vehicles/Rayzor/RC1/Axian", 1346, 2},
    {"GameData/Vehicles/Rayzor/RC1/Evo1", 1348, 2},
    {"GameData/Vehicles/Rayzor/RC1/LaFontaine", 1350, 2},
    {"GameData/Vehicles/Rayzor/RC1/Lunara", 1352, 2},
    {"GameData/Vehicles/Rayzor/RC2", 1354, 1},
    {"GameData/Vehicles/Rayzor/RC2/Kodi", 1355, 2},
    {"GameData/Vehicles/Rayzor/RC2/LaFontaine", 1357, 2},
    {"GameData/Vehicles/Rayzor/RC2/Lunara", 1359, 2},
    {"GameData/Vehicles/Rayzor/RC3", 1361, 0},
    {"GameData/Vehicles/Rayzor/RC3/Axian", 1361, 2},
    {"GameData/Vehicles/Rayzor/RC3/Evo1", 1363, 2},
    {"GameData/Vehicles/Rayzor/RC3/Kodi", 1365, 2},
    {"GameData/Vehicles/rF3", 1367, 14},
    {"GameData/Vehicles/rF3/Squadra Una", 1381, 12},
    {"GameData/Vehicles/rF3/TEAM +octane", 1393, 12},
    {"GameData/Vehicles/rF3/TEAM Arturo", 1405, 12},
    {"GameData/Vehicles/rF3/TEAM grey", 1417, 6},
    {"GameData/Vehicles/rF3/TEAM HENRIK", 1423, 12},
    {"GameData/Vehicles/rF3/TEAM ISI", 1435, 12},
    {"GameData/Vehicles/rF3/TEAM Mazzotti", 1447, 6},
    {"GameData/Vehicles/rF3/TEAM OSAKA", 1453, 6},
    {"GameData/Vehicles/rF3/TEAM red", 1459, 6},
    {"GameData/Vehicles/rF3/TEAM rfactor", 1465, 12},
    {"GameData/Vehicles/rF3/TEAM WY", 1477, 6},
    {"GameData/Vehicles/Rhez", 1483, 0},
    {"GameData/Vehicles/Rhez/2005Rhez", 1483, 15},
    {"GameData/Vehicles/Rhez/2005Rhez/GT1", 1498, 0},
    {"GameData/Vehicles/Rhez/2005Rhez/GT1/Greene", 1498, 6},
    {"GameData/Vehicles/Rhez/2005Rhez/GT1/JS", 1504, 6},
    {"GameData/Vehicles/Rhez/2005Rhez/GT1/VAULT", 1510, 6},
    {"GameData/Vehicles/Rhez/2005Rhez/GT1/Xtreme", 1516, 3},
    {"GameData/Vehicles/Rhez/2005Rhez/GT2", 1519, 0},
    {"GameData/Vehicles/Rhez/2005Rhez/GT2/Apex", 1519, 6},
    {"GameData/Vehicles/Rhez/2005Rhez/GT2/LAM", 1525, 3},
    {"GameData/Vehicles/Rhez/2005Rhez/GT2/pHil Tech", 1528, 6},
    {"GameData/Vehicles/Rhez/2005Rhez/GT3", 1534, 0},
    {"GameData/Vehicles/Rhez/2005Rhez/GT3/Team Blue", 1534, 6},
    {"GameData/Vehicles/Rhez/2005Rhez/GT3/Team White", 1540, 3},
    {"GameData/Vehicles/Rhez/2005Rhez/GT3/Team Yellow", 1543, 6},
    {"GameData/Vehicles/Rhez/2005Rhez/SRGP", 1549, 1},
    {"GameData/Vehicles/Rhez/2005Rhez/SRGP/Campana", 1550, 3},
    {"GameData/Vehicles/Rhez/2005Rhez/SRGP/Rfactor", 1553, 3},
    {"GameData/Vehicles/Rhez/2005Rhez/SRGP/shub", 1556, 3},
    {"GameData/Vehicles/Rhez/2005Rhez/SRGP/Skend", 1559, 4},
    {"GameData/Vehicles/Rhez/2005Rhez/SRGP/Tbone", 1563, 3},
    {"GameData/Vehicles/Rhez/2005Rhez/SRGP/Team Black", 1566, 6},
    {"GameData/Vehicles/Rhez/2005Rhez/SRGP/Team ISI", 1572, 6},
    {"GameData/Vehicles/Rhez/2005Rhez/SRGP/Team Red", 1578, 6},
    {"GameData/Vehicles/Rhez/2006Rhez", 1584, 18},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT1", 1602, 0},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT1/RhezRC_09", 1602, 3},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT1/RhezRC_10", 1605, 3},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT1/RhezRC_11", 1608, 3},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT2", 1611, 0},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT2/RhezRC_05", 1611, 3},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT2/RhezRC_06", 1614, 3},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT2/RhezRC_07", 1617, 3},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT3", 1620, 0},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT3/RhezRC_01", 1620, 3},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT3/RhezRC_02", 1623, 3},
    {"GameData/Vehicles/Rhez/2006Rhez/RGT3/RhezRC_03", 1626, 3},
    {"GameData/Vehicles/Rhez/2006Rhez/RGTQ", 1629, 0},
    {"GameData/Vehicles/Rhez/2006Rhez/RGTQ/RhezRC_04", 1629, 3},
    {"GameData/Vehicles/Rhez/2006Rhez/RGTQ/RhezRC_08", 1632, 3},
    {"GameData/Vehicles/Rhez/2006Rhez/RGTQ/RhezRC_12", 1635, 3},
    {"GameData/Vehicles/rTrainer", 1638, 27},
    {"GameData/Vehicles/rTrainer/All_Teams", 1665, 48},
    {"GameData/Vehicles/Venom", 1713, 18},
    {"GameData/Vehicles/Venom/RC1", 1731, 0},
    {"GameData/Vehicles/Venom/RC1/JMX", 1731, 2},
    {"GameData/Vehicles/Venom/RC1/RisingSun", 1733, 2},
    {"GameData/Vehicles/Venom/RC1/Synergy", 1735, 2},
    {"GameData/Vehicles/Venom/RC2", 1737, 0},
    {"GameData/Vehicles/Venom/RC2/Duisburg", 1737, 2},
    {"GameData/Vehicles/Venom/RC2/JMX", 1739, 2},
    {"GameData/Vehicles/Venom/RC2/Synergy", 1741, 2},
    {"GameData/Vehicles/Venom/RC3", 1743, 0},
    {"GameData/Vehicles/Venom/RC3/Duisburg", 1743, 2},
    {"GameData/Vehicles/Venom/RC3/RisingSun", 1745, 2},
    {"GameData/Vehicles/ZR", 1747, 14},
    {"GameData/Vehicles/ZR/SRGP", 1761, 1},
    {"GameData/Vehicles/ZR/SRGP/Campana", 1762, 3},
    {"GameData/Vehicles/ZR/SRGP/DRD", 1765, 3},
    {"GameData/Vehicles/ZR/SRGP/RFACTOR", 1768, 6},
    {"GameData/Vehicles/ZR/SRGP/Shub", 1774, 3},
    {"GameData/Vehicles/ZR/SRGP/Skend", 1777, 3},
    {"GameData/Vehicles/ZR/SRGP/Tbone", 1780, 3},
    {"GameData/Vehicles/ZR/SRGP/TEAM_AMERICA", 1783, 3},
    {"GameData/Vehicles/ZR/SRGP/Team_Green", 1786, 7},
    {"GameData/Vehicles/ZR/SRGP/Team_Yellow", 1793, 3},
    {"GameData/Vehicles/ZR/TypeA", 1796, 0},
    {"GameData/Vehicles/ZR/TypeA/Team_ Red", 1796, 6},
    {"GameData/Vehicles/ZR/TypeA/Team_Blue", 1802, 6},
    {"GameData/Vehicles/ZR/TypeA/Team_Gray", 1808, 6},
    {"GameData/Vehicles/ZR/TypeM", 1814, 0},
    {"GameData/Vehicles/ZR/TypeM/Blue_Laser", 1814, 6},
    {"GameData/Vehicles/ZR/TypeM/ISM", 1820, 6},
    {"GameData/Vehicles/ZR/TypeM/Zone_Star", 1826, 6},
    {"GameData/Vehicles/ZR/TypeZ", 1832, 0},
    {"GameData/Vehicles/ZR/TypeZ/AutoSport", 1832, 6},
    {"GameData/Vehicles/ZR/TypeZ/JS_Supply", 1838, 6},
    {"GameData/Vehicles/ZR/TypeZ/OrangeCrush", 1844, 6},
    {"GameData/Vehicles/ZR/TypeZ/Vault", 1850, 6},
    {"rFm", 1856, 20},
};
const int k_stock_dir_n = (int)(sizeof(k_stock_dirs) / sizeof(k_stock_dirs[0]));
