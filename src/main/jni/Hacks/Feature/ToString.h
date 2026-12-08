#pragma once

enum EVehicleType {
    eVehicleType_Plane = 31707001,
    eVehicleType_Helicopter = 31707601,
    eVehicleType_HelicopterSecurity = 31707602,
    eVehicleType_HelicopterBlima = 31707118,
    eVehicleType_JetFighter = 31707127,
    eVehicleType_Buick = 31707102,
    eVehicleType_Jeep = 31707105,
    eVehicleType_Pickup = 31707106,
    eVehicleType_BeachMotor = 31707107,
    eVehicleType_Boat = 31707301,
    eVehicleType_Motor = 31707401,
    eVehicleType_Bike = 31707402,
    eVehicleType_Drone = 31707611,
    eVehicleType_InterferDrone = 31707621,
    eVehicleType_Turret = 31707901,
    eVehicleType_ReconCar = 31707108,
    eVehicleType_ATV = 31707101,
    eVehicleType_TRUCK = 31707103,
    eVehicleType_Assault = 31707104,
    eVehicleType_Tank = 31707109,
    eVehicleType_Snowboard = 31707110,
    eVehicleType_LandRover = 31707112,
    eVehicleType_HeavyTank = 31707111,
    eVehicleType_Harley2020 = 31707113,
    eVehicleType_HarleyMod = 31707114,
    eVehicleType_HawkX3 = 31707115,
    eVehicleType_Coupe = 31707116,
    eVehicleType_CoupeGT500 = 31707117,
    eVehicleType_LamborghiniCountach = 31707119,
    eVehicleType_RallyCar = 31707120,
    eVehicleType_Lamborghini350GT = 31707121,
    eVehicleType_Lamborghini400GTS = 31707122,
    eVehicleType_A20NightDrive = 31707123,
    eVehicleType_JeepHoliday = 31707124,
    eVehicleType_AntiHero = 31707125,
    eVehicleType_CyberbrainDrone = 31707126,
    eVehicleType_CodmKG_Vehicle = 31707128,
    eVehicleType_HoverMotor = 31707129,
    eVehicleType_TankWarBeast = 31707130,
};

std::string EVehicleToString(EVehicleType eVehicleType) {
    std::string strVehicle;
    
    switch(eVehicleType) {
    
    case eVehicleType_Plane:
        strVehicle += std::string(OBFUSCATE("Plane"));
        break;
    case eVehicleType_Helicopter:
        strVehicle += std::string(OBFUSCATE("Helicopter"));
        break;
    case eVehicleType_HelicopterSecurity:
        strVehicle += std::string(OBFUSCATE("Helicopter Security"));
        break;
    case eVehicleType_HelicopterBlima:
        strVehicle += std::string(OBFUSCATE("Helicopter Blima"));
        break;
    case eVehicleType_JetFighter:
        strVehicle += std::string(OBFUSCATE("JetFighter"));
        break;
    case eVehicleType_Buick:
        strVehicle += std::string(OBFUSCATE("Buick"));
        break;
    case eVehicleType_Jeep:
        strVehicle += std::string(OBFUSCATE("Jeep"));
        break;
    case eVehicleType_Pickup:
        strVehicle += std::string(OBFUSCATE("Pickup"));
        break;
    case eVehicleType_BeachMotor:
        strVehicle += std::string(OBFUSCATE("BeachMotor"));
        break;
    case eVehicleType_Boat:
        strVehicle += std::string(OBFUSCATE("Boat"));
        break;
    case eVehicleType_Motor:
        strVehicle += std::string(OBFUSCATE("Motor"));
        break;
    case eVehicleType_Bike:
        strVehicle += std::string(OBFUSCATE("Bike"));
        break;
    case eVehicleType_Drone:
        strVehicle += std::string(OBFUSCATE("Drone"));
        break;
    case eVehicleType_InterferDrone:
        strVehicle += std::string(OBFUSCATE("InterferDrone"));
        break;
    case eVehicleType_Turret:
        strVehicle += std::string(OBFUSCATE("Turret"));
        break;
    case eVehicleType_ReconCar:
        strVehicle += std::string(OBFUSCATE("ReconCar"));
        break;
    case eVehicleType_ATV:
        strVehicle += std::string(OBFUSCATE("ATV"));
        break;
    case eVehicleType_TRUCK:
        strVehicle += std::string(OBFUSCATE("TRUCK"));
        break;
    case eVehicleType_Assault:
        strVehicle += std::string(OBFUSCATE("Assault"));
        break;
    case eVehicleType_Tank:
        strVehicle += std::string(OBFUSCATE("Tank"));
        break;
    case eVehicleType_Snowboard:
        strVehicle += std::string(OBFUSCATE("Snowboard"));
        break;
    case eVehicleType_LandRover:
        strVehicle += std::string(OBFUSCATE("LandRover"));
        break;
    case eVehicleType_HeavyTank:
        strVehicle += std::string(OBFUSCATE("HeavyTank"));
        break;
    case eVehicleType_Harley2020:
        strVehicle += std::string(OBFUSCATE("Harley2020"));
        break;
    case eVehicleType_HarleyMod:
        strVehicle += std::string(OBFUSCATE("HarleyMod"));
        break;
    case eVehicleType_HawkX3:
        strVehicle += std::string(OBFUSCATE("HawkX3"));
        break;
    case eVehicleType_Coupe:
        strVehicle += std::string(OBFUSCATE("Coupe"));
        break;
    case eVehicleType_CoupeGT500:
        strVehicle += std::string(OBFUSCATE("CoupeGT500"));
        break;
    case eVehicleType_LamborghiniCountach:
        strVehicle += std::string(OBFUSCATE("LamborghiniCountach"));
        break;
    case eVehicleType_RallyCar:
        strVehicle += std::string(OBFUSCATE("RallyCar"));
        break;
    case eVehicleType_Lamborghini350GT:
        strVehicle += std::string(OBFUSCATE("Lamborghini350GT"));
        break;
    case eVehicleType_Lamborghini400GTS:
        strVehicle += std::string(OBFUSCATE("Lamborghini400GTS"));
        break;
    case eVehicleType_A20NightDrive:
        strVehicle += std::string(OBFUSCATE("A20NightDrive"));
        break;
    case eVehicleType_JeepHoliday:
        strVehicle += std::string(OBFUSCATE("JeepHoliday"));
        break;
    case eVehicleType_AntiHero:
        strVehicle += std::string(OBFUSCATE("AntiHero"));
        break;
    case eVehicleType_CyberbrainDrone:
        strVehicle += std::string(OBFUSCATE("CyberbrainDrone"));
        break;
    case eVehicleType_CodmKG_Vehicle:
        strVehicle += std::string(OBFUSCATE("CodmKG_Vehicle"));
        break;
    case eVehicleType_HoverMotor:
        strVehicle += std::string(OBFUSCATE("HoverMotor"));
        break;
    case eVehicleType_TankWarBeast:
        strVehicle += std::string(OBFUSCATE("TankWarBeast"));
        break;
    default:
        strVehicle += "";
    }
    return strVehicle;
}

std::string EWeaponConfigIDToString(int configID) {
    std::string strWeapon;
    
    switch(configID) {
        case 10109001: case 10109201: strWeapon = "M4A1"; break;
        case 10107001: case 10107201: strWeapon = "AK47"; break;
        case 10101001: case 10101201: strWeapon = "Type 25"; break;
        case 10111001: case 10111201: strWeapon = "LK24"; break;
        case 10116001: case 10116201: strWeapon = "HVK-30"; break;
        case 10105001: case 10105201: strWeapon = "M16A4"; break;
        case 10106001: case 10106201: strWeapon = "AK117"; break;
        case 10108001: case 10108201: strWeapon = "ASM10"; break;
        case 10113001: case 10113201: strWeapon = "Man-O-War"; break;
        case 10132001: case 10132201: strWeapon = "Type 19"; break;
        case 10112001: case 10112201: strWeapon = "ICR-1"; break;
        case 10114001: case 10114201: strWeapon = "KN-44"; break;
        case 10115002: case 10115201: strWeapon = "HBRa3"; break;
        case 10125001: case 10125201: strWeapon = "Oden"; break;
        case 10117001: case 10117201: strWeapon = "DR-H"; break;
        case 10118001: case 10118201: strWeapon = "Peacekeeper"; break;
        case 10119001: case 10119201: strWeapon = "FR .556"; break;
        case 10120001: case 10120201: strWeapon = "AS VAL"; break;
        case 10121001: case 10121201: strWeapon = "CR-56 AMAX"; break;
        case 10122001: case 10122201: strWeapon = "M13"; break;
        case 10124001: case 10124201: strWeapon = "Kilo 141"; break;
        case 10126001: case 10126201: strWeapon = "Krig 6"; break;
        case 10110001: case 10110201: strWeapon = "BK57"; break;
        case 10135001: case 10135201: strWeapon = "XM4"; break;
        case 10129001: case 10129201: strWeapon = "FFAR"; break;
        case 10130001: case 10130201: strWeapon = "Grau 5.56"; break;
        case 10131001: case 10131201: strWeapon = "Groza"; break;
        case 10128001: case 10128201: strWeapon = "Maddox"; break;
        case 10123001: case 10123201: strWeapon = "Swordfish"; break;
        case 10138001: case 10138201: strWeapon = "Vargo"; break;
        
        case 10207001: case 10207201: strWeapon = "DL Q33"; break;
        case 10203001: case 10203201: strWeapon = "XPR50"; break;
        case 10205001: case 10205201: strWeapon = "M21EBR"; break;
        case 10208001: case 10208201: strWeapon = "Locus"; break;
        case 10209001: case 10209201: strWeapon = "NA45"; break;
        case 10210001: case 10210201: strWeapon = "Outlaw"; break;  
        case 10211001: case 10211201: strWeapon = "AMR"; break; 
        case 10212001: case 10212201: strWeapon = "SVD"; break; 
        case 10213001: case 10213201: strWeapon = "Koshka"; break;
        case 10214001: case 10214201: strWeapon = "ZRG20"; break;
        case 10215001: case 10215201: strWeapon = "HDR"; break;
        case 10216001: case 10216201: strWeapon = "Thundra"; break;
            
        case 10403001: case 10403201: strWeapon = "AKS-74U"; break;
        case 10406001: case 10406201: strWeapon = "PDW-57"; break;
        case 10406015: case 10406215: strWeapon = "Razorback"; break;
        case 10408001: case 10408201: strWeapon = "MSMC"; break;
        case 10409001: case 10409201: strWeapon = "HG40"; break;
        case 10411001: case 10411201: strWeapon = "Pharo"; break;
        case 10412001: case 10412201: strWeapon = "GKS"; break;
        case 10413001: case 10413201: strWeapon = "Cortdite"; break;
        case 10414001: case 10414201: strWeapon = "QQ9"; break;
        case 10415001: case 10415201: strWeapon = "Fennec"; break;
        case 10416001: case 10416201: strWeapon = "AGR56"; break;
        case 10418001: case 10418201: strWeapon = "Bizon"; break;
        case 10419001: case 10419201: strWeapon = "MX9"; break;
        case 10420001: case 10420201: strWeapon = "P90"; break;
        case 10421001: case 10421201: strWeapon = "PPSH41"; break;
        case 10422001: case 10422201: strWeapon = "MAC10"; break;
        case 10423001: case 10423201: strWeapon = "KSP45"; break;
        case 10424001: case 10424201: strWeapon = "Switchblade"; break;
        case 10425001: case 10425201: strWeapon = "Lapa"; break;
        case 10426001: case 10426201: strWeapon = "Qts"; break;
        case 10427001: case 10427201: strWeapon = "Striker45"; break;
        case 10428001: case 10428201: strWeapon = "CX9"; break;
        case 10429001: case 10429201: strWeapon = "Tec9"; break;
        case 10430001: case 10430201: strWeapon = "ISO"; break;
        
        case 10304001: case 10304201: strWeapon = "UL736"; break;
        case 10305001: case 10305201: strWeapon = "RPD"; break;
        case 10306001: case 10306201: strWeapon = "M4LMG"; break;
        case 10308001: case 10308201: strWeapon = "Chopper"; break;
        case 10309001: case 10309201: strWeapon = "Holger26"; break;
        case 10310001: case 10310201: strWeapon = "Hades"; break;
        case 10311001: case 10311201: strWeapon = "PKM"; break;
        case 10312001: case 10312201: strWeapon = "Dingo"; break;
        case 10313001: case 10313201: strWeapon = "BruenMK9"; break;
        
        case 10503001: case 10503201: strWeapon = "BY15"; break;
        case 10504001: case 10504201: strWeapon = "M1887"; break;
        case 10508001: case 10508201: strWeapon = "KRM-262"; break;
        case 10509001: case 10509201: strWeapon = "Echo"; break;
        case 10510001: case 10510201: strWeapon = "R90"; break;
        case 10520001: case 10520201: strWeapon = "JAK12"; break;
        case 10521001: case 10521201: strWeapon = "Argus"; break;
        
        case 10602001: case 10602201: strWeapon = "J358"; break;
        case 10607001: case 10607201: strWeapon = "50GS"; break;
        case 10608001: case 10608201: strWeapon = "Renetti"; break;
        case 10609001: case 10609201: strWeapon = "725"; break;
        case 10610001: case 10610201: strWeapon = "Crossbow"; break;
        case 10611001: case 10611201: strWeapon = "LCAR9"; break;
        case 10613001: case 10613201: strWeapon = "Nailgun"; break;
        
        case 10804001: case 10804201: strWeapon = "Thumper"; break;
        case 10805001: case 10805201: strWeapon = "D13Sector"; break;
        
        case 11201001: case 11201201: strWeapon = "Kar98K"; break;
        case 11202001: case 11202201: strWeapon = "Sks"; break;
        case 11203001: case 11203201: strWeapon = "SPR208"; break;
        
        default: strWeapon = ""; break;
    }
    return strWeapon;
}

std::string EAmmoTypeToString(int ammoType) {
    switch(ammoType) {
        case 5: return "Rocket";
        case 20: return "Sniper";
        case 50: return "Shotgun";
        case 400: return "Heavy";
        case 200: return "Light";
        case 600: return "Balistic";
        default: return "";
    }
}

std::string EAttachmentCategoryToString(int category) {
    switch(category) {
        case 0: return "None";
        
        //-- Sight
        case 2266930800: return "Reflex";
        case 1677433174: return "Holographic";
        case 2266930608: return "1.5x";
        case 2266930560: return "3x";
        case 2266930512: return "4x";
        case 2266930464: return "4.4x";
        
        //-- Yellow Mods
        case 1593812144: return "Hipfire";
        case 1593811904: return "Precise";
        case 2266927632: return "Long Barrel";
        case 1593811424: return "Vertical Recoil";
        case 2266927392: return "Extended Mag";
        case 1738639184: return "Long Range";
        case 11: return "Fast Ads";
        case 2266927152: return "Lateral Recoil";       
        case 2266980144: return "Sniper Expert";
        case 2266979904: return "Extended Mag SR";
        
        //-- Violet Mods
        case 2266928880: return "Hipfire";
        case 2266928640: return "Precise";
        case 2266928400: return "Long Barrel";
        case 2266928160: return "Vertical Recoil";
        case 2266927920: return "Extended Mag";
        case 2266927680: return "Long Range";
        case 2266927440: return "Fast Ads";
        case 2266927200: return "Lateral Recoil";       
        case 1: return "Sniper Expert";
        case 2266979952: return "Extended Mag SR";
        
        //-- Blue Mods
        case 2266928928: return "Hipfire";
        case 2266928688: return "Precise";
        case 2266928448: return "Long Barrel";
        case 2266928208: return "Vertical Recoil";
        case 2266927968: return "Extended Mag";
        case 2266927728: return "Long Range";
        case 2266927488: return "Fast Ads";
        case 2266927248: return "Lateral Recoil";       
        case 2266980240: return "Sniper Expert";
        case 2: return "Extended Mag SR";
        
        //-- Green Mods
        case 3: return "Hipfire";
        case 2266928736: return "Precise";
        case 4: return "Long Barrel";
        case 2266928256: return "Vertical Recoil";
        case 2266928016: return "Extended Mag";
        case 6: return "Long Range";
        case 2266927536: return "Fast Ads";
        case 2266927296: return "Lateral Recoil";       
        case 2266980288: return "Sniper Expert";
        case 7: return "Extended Mag SR";
        
        //-- White Mods
        case 2266929024: return "Hipfire";
        case 2266928784: return "Precise";
        case 2266928544: return "Long Barrel";
        case 2266928304: return "Vertical Recoil";
        case 2266928064: return "Extended Mag";
        case 2266927824: return "Long Range";
        case 8: return "Fast Ads";
        case 9: return "Lateral Recoil";       
        case 2266927104: return "Sniper Expert";
        case 10: return "Extended Mag SR";
    }
}

std::string EArmorTypeToString(int armorType) {
    switch(armorType) {
        case 1: return "Armor Repair";
        case 2: return "Advanced Armor Repair";
        case 3: return "Kinetic Armor";
        default: return "";
    }
}

std::string EThrowableTypeToString(int throwID) {
    switch(throwID) {
        case 10717101: return "Frag Grenade";
        case 10717201: return "Flash Grenade";
        case 10717401: return "Smoke Grenade";
        case 10717501: return "Concussion";
        case 10717901: return "Molotov";
        case 10719301: return "Thermite";
        case 10718801: return "Nova Gas";
        case 10719101: return "Cluster Grenade";
        case 10717701: return "Trophy System";
        case 10718001: return "Cryo Bomb";
        case 10718101: return "Gas Grenade";
        default: return "";
    }
}

