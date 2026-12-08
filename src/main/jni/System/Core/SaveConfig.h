#ifndef SAVECONFIG_H
#define SAVECONFIG_H

#include <iomanip>
#include <sstream>
#include <ctime>
#include <chrono>
#include <thread>

#include "../foxcheats/include/json.hpp"
#include "../../Hacks/Feature/Init_Hacks.h"
#include "FeedbackService.h"
#include "ConfigManager.h"  // Include ConfigManager.h for TrackAllEnabledFeatures

// Externals defined in Main.cpp
extern float menu[4];
extern bool isJumpAdjustmentEnabled;
extern float jumpHeightMultiplier;
extern bool SnowB;
extern float SnowBsize;
extern bool isSpeedHackEnabled;
extern float speedHackMultiplier;
extern bool isExecute;
extern float SlideRange;
extern bool wallh;
extern bool RedWallhackShow;
extern bool ClearDisplay;
extern bool ShowFPS;
extern bool g_HideFromRecord;

std::string androidFilesDir = "/storage/emulated/0/Android/data/com.garena.game.codm/files/";

// Helper function to ensure directory exists
void EnsureDirectoryExists(const std::string& path) {
    struct stat st;
    if (stat(path.c_str(), &st) != 0) {
        mkdir(path.c_str(), 0777);
    }
}

// ============================================================================
// TRACK ALL ENABLED FEATURES - DECLARATION ONLY (defined in ConfigManager.h)
// ============================================================================
// TrackAllEnabledFeatures() is defined in ConfigManager.h
// Do NOT redefine it here!

// ============================================================================
// SAVE CONFIGURATION (JSON)
// ============================================================================
bool SaveConfiguration(const std::string& filename) {
    try {
        nlohmann::json config;

        // ============ ESP MENU ============
        config["ESPMenu"]["isPlayerLine"] = Config.ESPMenu.isPlayerLine;
        config["ESPMenu"]["Box"] = Config.ESPMenu.Box;
        config["ESPMenu"]["Name"] = Config.ESPMenu.Name;
        config["ESPMenu"]["Health"] = Config.ESPMenu.Health;
        config["ESPMenu"]["Armor"] = Config.ESPMenu.Armor;
        config["ESPMenu"]["BRClass"] = Config.ESPMenu.BRClass;
        config["ESPMenu"]["Skeleton"] = Config.ESPMenu.Skeleton;
        config["ESPMenu"]["Distance"] = Config.ESPMenu.Distance;
        config["ESPMenu"]["Count"] = Config.ESPMenu.Count;
        config["ESPMenu"]["Vehicle"] = Config.ESPMenu.Vehicle;
        config["ESPMenu"]["VehicleHealth"] = Config.ESPMenu.VehicleHealth;
        config["ESPMenu"]["Alert"] = Config.ESPMenu.Alert;
        config["ESPMenu"]["GrenadeWarn"] = Config.ESPMenu.GrenadeWarn;
        config["ESPMenu"]["Aimline"] = Config.ESPMenu.Aimline;
        config["ESPMenu"]["ShowFov"] = Config.ESPMenu.ShowFov;
        config["ESPMenu"]["Crosshair"] = Config.ESPMenu.Crosshair;
        config["ESPMenu"]["Signal"] = Config.ESPMenu.Signal;
        config["ESPMenu"]["Target"] = static_cast<int>(Config.ESPMenu.Target);
        config["ESPMenu"]["BoxType"] = static_cast<int>(Config.ESPMenu.BoxType);
        config["ESPMenu"]["HealthPosition"] = static_cast<int>(Config.ESPMenu.HealthPosition);
        config["ESPMenu"]["CrosshairType"] = static_cast<int>(Config.ESPMenu.CrosshairType);
        config["ESPMenu"]["EspStyle"] = static_cast<int>(Config.ESPMenu.EspStyle);
        
        // ============ AIM MENU ============
        config["Aim"]["Aimbot360"] = Config.Aim.Aimbot360;
        config["Aim"]["AimSilent"] = Config.Aim.AimSilent;
        config["Aim"]["AimAssistSize"] = Config.Aim.AimAssistSize;
        config["Aim"]["Target"] = static_cast<int>(Config.Aim.Target);
        config["Aim"]["Trigger"] = static_cast<int>(Config.Aim.Trigger);
        config["Aim"]["By"] = static_cast<int>(Config.Aim.By);
        config["Aim"]["size"] = Config.Aim.size;
        config["Aim"]["Cross"] = Config.Aim.Cross;
        config["Aim"]["FpsLevel"] = Config.Aim.FpsLevel;
        config["Aim"]["FpsLevel1"] = Config.Aim.FpsLevel1;
        config["Aim"]["showFPSLevelSlider"] = Config.Aim.showFPSLevelSlider;
        config["Aim"]["FpsLevelUltra"] = Config.Aim.FpsLevelUltra;
        config["Aim"]["FpsLevelUltra1"] = Config.Aim.FpsLevelUltra1;
        config["Aim"]["showFPSLevelUltraSlider"] = Config.Aim.showFPSLevelUltraSlider;

        // ============ EXTRA MENU ============
        config["ExtraMenu"]["ClearDisplay"] = Config.ExtraMenu.ClearDisplay;
        config["ExtraMenu"]["ClearTerrain"] = Config.ExtraMenu.ClearTerrain;
        config["ExtraMenu"]["ResetGuest"] = Config.ExtraMenu.ResetGuest;
        config["ExtraMenu"]["Grap"] = Config.ExtraMenu.Grap;
        config["ExtraMenu"]["Grapss"] = Config.ExtraMenu.Grapss;
        config["ExtraMenu"]["Fps"] = Config.ExtraMenu.Fps;
        config["ExtraMenu"]["Frame"] = Config.ExtraMenu.Frame;
        config["ExtraMenu"]["SpeedhackX"] = Config.ExtraMenu.SpeedhackX;
        config["ExtraMenu"]["NoCrouch"] = Config.ExtraMenu.NoCrouch;
        config["ExtraMenu"]["NoWingsuit"] = Config.ExtraMenu.NoWingsuit;
        config["ExtraMenu"]["Flash"] = Config.ExtraMenu.Flash;
        config["ExtraMenu"]["Diving"] = Config.ExtraMenu.Diving;
        config["ExtraMenu"]["Fire"] = Config.ExtraMenu.Fire;
        config["ExtraMenu"]["Hit"] = Config.ExtraMenu.Hit;
        config["ExtraMenu"]["Rpd"] = Config.ExtraMenu.Rpd;
        config["ExtraMenu"]["Parachute"] = Config.ExtraMenu.Parachute;
        config["ExtraMenu"]["Recoil"] = Config.ExtraMenu.Recoil;
        config["ExtraMenu"]["Shake"] = Config.ExtraMenu.Shake;
        config["ExtraMenu"]["Spread"] = Config.ExtraMenu.Spread;
        config["ExtraMenu"]["Reload"] = Config.ExtraMenu.Reload;
        config["ExtraMenu"]["Scope"] = Config.ExtraMenu.Scope;
        config["ExtraMenu"]["Switch"] = Config.ExtraMenu.Switch;
        config["ExtraMenu"]["Kinetic"] = Config.ExtraMenu.Kinetic;
        config["ExtraMenu"]["NoGravity"] = Config.ExtraMenu.NoGravity;
        config["ExtraMenu"]["NoGravityScale"] = Config.ExtraMenu.NoGravityScale;
        config["ExtraMenu"]["Blueprints"] = Config.ExtraMenu.Blueprints;
        config["ExtraMenu"]["Attachment"] = Config.ExtraMenu.Attachment;
        config["ExtraMenu"]["WallHack"] = Config.ExtraMenu.WallHack;
        config["ExtraMenu"]["RedWallhack"] = Config.ExtraMenu.RedWallhack;
        config["ExtraMenu"]["Spectatex"] = Config.ExtraMenu.Spectatex;
        config["ExtraMenu"]["CamoTest"] = Config.ExtraMenu.CamoTest;
        config["ExtraMenu"]["CamoTestMode"] = Config.ExtraMenu.CamoTestMode;
        config["ExtraMenu"]["CameraPov"] = Config.ExtraMenu.CameraPov;
        config["ExtraMenu"]["CameraPovSize"] = Config.ExtraMenu.CameraPovSize;
        config["ExtraMenu"]["WalkUnderWater"] = Config.ExtraMenu.WalkUnderWater;
        config["ExtraMenu"]["HighFps"] = Config.ExtraMenu.HighFps;
        config["ExtraMenu"]["SmartReload"] = Config.ExtraMenu.SmartReload;
        config["ExtraMenu"]["NoSmoke"] = Config.ExtraMenu.NoSmoke;
        config["ExtraMenu"]["EnhanceFPS"] = Config.ExtraMenu.EnhanceFPS;
        config["ExtraMenu"]["LongSlide"] = Config.ExtraMenu.LongSlide;
        config["ExtraMenu"]["UnliSlide"] = Config.ExtraMenu.UnliSlide;
        config["ExtraMenu"]["UnliAmmo"] = Config.ExtraMenu.UnliAmmo;
        config["ExtraMenu"]["VehicleScale"] = Config.ExtraMenu.VehicleScale;
        config["ExtraMenu"]["g_HideFromRecord"] = g_HideFromRecord;
        
        // ===== FEEDBACK SETTINGS =====
        config["ExtraMenu"]["FeedbackMode"] = Config.ExtraMenu.FeedbackMode;
        config["ExtraMenu"]["Feedback"] = Config.ExtraMenu.Feedback;
        config["ExtraMenu"]["FeedbackInterval"] = Config.ExtraMenu.FeedbackInterval;
        config["ExtraMenu"]["FeedbackGameCount"] = Config.ExtraMenu.FeedbackGameCount;
        config["ExtraMenu"]["BlurScreenshot"] = Config.ExtraMenu.BlurScreenshot;

        // ============ EXTERNAL VARIABLES ============
        config["isJumpAdjustmentEnabled"] = isJumpAdjustmentEnabled;
        config["jumpHeightMultiplier"] = jumpHeightMultiplier;
        config["SnowB"] = SnowB;
        config["SnowBsize"] = SnowBsize;
        config["isSpeedHackEnabled"] = isSpeedHackEnabled;
        config["speedHackMultiplier"] = speedHackMultiplier;
        config["isExecute"] = isExecute;
        config["SlideRange"] = SlideRange;
        config["wallh"] = wallh;
        config["RedWallhackShow"] = RedWallhackShow;
        config["ClearDisplay"] = ClearDisplay;
        config["ShowFPS"] = ShowFPS;

        // ============ MENU COLORS ============
        config["menu"][0] = menu[0];
        config["menu"][1] = menu[1];
        config["menu"][2] = menu[2];

        // ============ COLORS ============
        // Player Colors
        config["Colors"]["LinePLAYER_R"] = Config.sColorsESPPLAYER.LinePLAYER[0];
        config["Colors"]["LinePLAYER_G"] = Config.sColorsESPPLAYER.LinePLAYER[1];
        config["Colors"]["LinePLAYER_B"] = Config.sColorsESPPLAYER.LinePLAYER[2];
        config["Colors"]["LinePLAYER_A"] = Config.sColorsESPPLAYER.LinePLAYER[3];
        config["Colors"]["BoxPLAYER_R"] = Config.sColorsESPPLAYER.BoxPLAYER[0];
        config["Colors"]["BoxPLAYER_G"] = Config.sColorsESPPLAYER.BoxPLAYER[1];
        config["Colors"]["BoxPLAYER_B"] = Config.sColorsESPPLAYER.BoxPLAYER[2];
        config["Colors"]["BoxPLAYER_A"] = Config.sColorsESPPLAYER.BoxPLAYER[3];
        config["Colors"]["NamePLAYER_R"] = Config.sColorsESPPLAYER.NamePLAYER[0];
        config["Colors"]["NamePLAYER_G"] = Config.sColorsESPPLAYER.NamePLAYER[1];
        config["Colors"]["NamePLAYER_B"] = Config.sColorsESPPLAYER.NamePLAYER[2];
        config["Colors"]["NamePLAYER_A"] = Config.sColorsESPPLAYER.NamePLAYER[3];
        config["Colors"]["DistancePLAYER_R"] = Config.sColorsESPPLAYER.DistancePLAYER[0];
        config["Colors"]["DistancePLAYER_G"] = Config.sColorsESPPLAYER.DistancePLAYER[1];
        config["Colors"]["DistancePLAYER_B"] = Config.sColorsESPPLAYER.DistancePLAYER[2];
        config["Colors"]["DistancePLAYER_A"] = Config.sColorsESPPLAYER.DistancePLAYER[3];
        config["Colors"]["HealthPLAYER_R"] = Config.sColorsESPPLAYER.HealthPLAYER[0];
        config["Colors"]["HealthPLAYER_G"] = Config.sColorsESPPLAYER.HealthPLAYER[1];
        config["Colors"]["HealthPLAYER_B"] = Config.sColorsESPPLAYER.HealthPLAYER[2];
        config["Colors"]["HealthPLAYER_A"] = Config.sColorsESPPLAYER.HealthPLAYER[3];
        config["Colors"]["SkeletonPLAYER_R"] = Config.sColorsESPPLAYER.SkeletonPLAYER[0];
        config["Colors"]["SkeletonPLAYER_G"] = Config.sColorsESPPLAYER.SkeletonPLAYER[1];
        config["Colors"]["SkeletonPLAYER_B"] = Config.sColorsESPPLAYER.SkeletonPLAYER[2];
        config["Colors"]["SkeletonPLAYER_A"] = Config.sColorsESPPLAYER.SkeletonPLAYER[3];

        // Bot Colors
        config["Colors"]["LineBOT_R"] = Config.sColorsESPBOT.LineBOT[0];
        config["Colors"]["LineBOT_G"] = Config.sColorsESPBOT.LineBOT[1];
        config["Colors"]["LineBOT_B"] = Config.sColorsESPBOT.LineBOT[2];
        config["Colors"]["LineBOT_A"] = Config.sColorsESPBOT.LineBOT[3];
        config["Colors"]["BoxBOT_R"] = Config.sColorsESPBOT.BoxBOT[0];
        config["Colors"]["BoxBOT_G"] = Config.sColorsESPBOT.BoxBOT[1];
        config["Colors"]["BoxBOT_B"] = Config.sColorsESPBOT.BoxBOT[2];
        config["Colors"]["BoxBOT_A"] = Config.sColorsESPBOT.BoxBOT[3];
        config["Colors"]["NameBOT_R"] = Config.sColorsESPBOT.NameBOT[0];
        config["Colors"]["NameBOT_G"] = Config.sColorsESPBOT.NameBOT[1];
        config["Colors"]["NameBOT_B"] = Config.sColorsESPBOT.NameBOT[2];
        config["Colors"]["NameBOT_A"] = Config.sColorsESPBOT.NameBOT[3];
        config["Colors"]["HealthBOT_R"] = Config.sColorsESPBOT.HealthBOT[0];
        config["Colors"]["HealthBOT_G"] = Config.sColorsESPBOT.HealthBOT[1];
        config["Colors"]["HealthBOT_B"] = Config.sColorsESPBOT.HealthBOT[2];
        config["Colors"]["HealthBOT_A"] = Config.sColorsESPBOT.HealthBOT[3];
        config["Colors"]["DistanceBOT_R"] = Config.sColorsESPBOT.DistanceBOT[0];
        config["Colors"]["DistanceBOT_G"] = Config.sColorsESPBOT.DistanceBOT[1];
        config["Colors"]["DistanceBOT_B"] = Config.sColorsESPBOT.DistanceBOT[2];
        config["Colors"]["DistanceBOT_A"] = Config.sColorsESPBOT.DistanceBOT[3];
        config["Colors"]["SkeletonBOT_R"] = Config.sColorsESPBOT.SkeletonBOT[0];
        config["Colors"]["SkeletonBOT_G"] = Config.sColorsESPBOT.SkeletonBOT[1];
        config["Colors"]["SkeletonBOT_B"] = Config.sColorsESPBOT.SkeletonBOT[2];
        config["Colors"]["SkeletonBOT_A"] = Config.sColorsESPBOT.SkeletonBOT[3];

        // Other Colors
        config["Colors"]["PovOTHERS_R"] = Config.sColorsESPOTHERS.PovOTHERS[0];
        config["Colors"]["PovOTHERS_G"] = Config.sColorsESPOTHERS.PovOTHERS[1];
        config["Colors"]["PovOTHERS_B"] = Config.sColorsESPOTHERS.PovOTHERS[2];
        config["Colors"]["PovOTHERS_A"] = Config.sColorsESPOTHERS.PovOTHERS[3];

        // ============ OTHER ============
        config["Bline"] = Config.Bline;
        config["Pline"] = Config.Pline;
        config["TeleportEnemy"] = Config.TeleportEnemy;
        config["UnlimitedAmmo"] = Config.UnlimitedAmmo;

        // Ensure directory exists
        std::string configDir = androidFilesDir + "configs";
        EnsureDirectoryExists(configDir);

        // Save with temporary file first to prevent corruption
        std::string filePath = configDir + "/" + filename + ".json";
        std::string tempPath = configDir + "/" + filename + ".tmp";
        
        std::ofstream file(tempPath);
        if (file.is_open()) {
            file << std::setw(4) << config;
            file.close();
            
            // Rename temp file to actual file (atomic operation)
            if (rename(tempPath.c_str(), filePath.c_str()) != 0) {
                // If rename fails, try to copy
                std::ifstream src(tempPath, std::ios::binary);
                std::ofstream dst(filePath, std::ios::binary);
                dst << src.rdbuf();
                src.close();
                dst.close();
                remove(tempPath.c_str());
            }
            
            // Small delay to ensure file is written
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            return true;
        }
        return false;
    }
    catch (const std::exception& e) {
        return false;
    }
}

// ============================================================================
// LOAD CONFIGURATION (JSON)
// ============================================================================
bool LoadConfiguration(const std::string& filename) {
    try {
        std::string filePath = androidFilesDir + "configs/" + filename + ".json";
        
        // Check if file exists
        std::ifstream testFile(filePath);
        if (!testFile.is_open()) {
            return false;
        }
        testFile.close();
        
        // Read the file
        std::ifstream file(filePath);
        if (!file.is_open()) {
            return false;
        }

        nlohmann::json config;
        file >> config;
        file.close();

        // ============ ESP MENU ============
        if (config.contains("ESPMenu")) {
            if (config["ESPMenu"].contains("isPlayerLine")) Config.ESPMenu.isPlayerLine = config["ESPMenu"]["isPlayerLine"].get<bool>();
            if (config["ESPMenu"].contains("Box")) Config.ESPMenu.Box = config["ESPMenu"]["Box"].get<bool>();
            if (config["ESPMenu"].contains("Name")) Config.ESPMenu.Name = config["ESPMenu"]["Name"].get<bool>();
            if (config["ESPMenu"].contains("Health")) Config.ESPMenu.Health = config["ESPMenu"]["Health"].get<bool>();
            if (config["ESPMenu"].contains("Armor")) Config.ESPMenu.Armor = config["ESPMenu"]["Armor"].get<bool>();
            if (config["ESPMenu"].contains("BRClass")) Config.ESPMenu.BRClass = config["ESPMenu"]["BRClass"].get<bool>();
            if (config["ESPMenu"].contains("Skeleton")) Config.ESPMenu.Skeleton = config["ESPMenu"]["Skeleton"].get<bool>();
            if (config["ESPMenu"].contains("Distance")) Config.ESPMenu.Distance = config["ESPMenu"]["Distance"].get<bool>();
            if (config["ESPMenu"].contains("Count")) Config.ESPMenu.Count = config["ESPMenu"]["Count"].get<bool>();
            if (config["ESPMenu"].contains("Vehicle")) Config.ESPMenu.Vehicle = config["ESPMenu"]["Vehicle"].get<bool>();
            if (config["ESPMenu"].contains("VehicleHealth")) Config.ESPMenu.VehicleHealth = config["ESPMenu"]["VehicleHealth"].get<bool>();
            if (config["ESPMenu"].contains("Alert")) Config.ESPMenu.Alert = config["ESPMenu"]["Alert"].get<bool>();
            if (config["ESPMenu"].contains("GrenadeWarn")) Config.ESPMenu.GrenadeWarn = config["ESPMenu"]["GrenadeWarn"].get<bool>();
            if (config["ESPMenu"].contains("Aimline")) Config.ESPMenu.Aimline = config["ESPMenu"]["Aimline"].get<bool>();
            if (config["ESPMenu"].contains("ShowFov")) Config.ESPMenu.ShowFov = config["ESPMenu"]["ShowFov"].get<bool>();
            if (config["ESPMenu"].contains("Crosshair")) Config.ESPMenu.Crosshair = config["ESPMenu"]["Crosshair"].get<bool>();
            if (config["ESPMenu"].contains("Signal")) Config.ESPMenu.Signal = config["ESPMenu"]["Signal"].get<bool>();
            if (config["ESPMenu"].contains("Target")) Config.ESPMenu.Target = static_cast<LineTarget>(config["ESPMenu"]["Target"].get<int>());
            if (config["ESPMenu"].contains("BoxType")) Config.ESPMenu.BoxType = static_cast<EspBoxType>(config["ESPMenu"]["BoxType"].get<int>());
            if (config["ESPMenu"].contains("HealthPosition")) Config.ESPMenu.HealthPosition = static_cast<EspHealthPosition>(config["ESPMenu"]["HealthPosition"].get<int>());
            if (config["ESPMenu"].contains("CrosshairType")) Config.ESPMenu.CrosshairType = static_cast<CrosshairTarget>(config["ESPMenu"]["CrosshairType"].get<int>());
            if (config["ESPMenu"].contains("EspStyle")) Config.ESPMenu.EspStyle = static_cast<EspStyleTarget>(config["ESPMenu"]["EspStyle"].get<int>());
        }

        // ============ AIM MENU ============
        if (config.contains("Aim")) {
            if (config["Aim"].contains("Aimbot360")) Config.Aim.Aimbot360 = config["Aim"]["Aimbot360"].get<bool>();
            if (config["Aim"].contains("AimSilent")) Config.Aim.AimSilent = config["Aim"]["AimSilent"].get<bool>();
            if (config["Aim"].contains("AimAssistSize")) Config.Aim.AimAssistSize = config["Aim"]["AimAssistSize"].get<float>();
            if (config["Aim"].contains("Target")) Config.Aim.Target = static_cast<EAimTarget>(config["Aim"]["Target"].get<int>());
            if (config["Aim"].contains("Trigger")) Config.Aim.Trigger = static_cast<EAimTrigger>(config["Aim"]["Trigger"].get<int>());
            if (config["Aim"].contains("By")) Config.Aim.By = static_cast<EAim>(config["Aim"]["By"].get<int>());
            if (config["Aim"].contains("size")) Config.Aim.size = config["Aim"]["size"].get<float>();
            if (config["Aim"].contains("Cross")) Config.Aim.Cross = config["Aim"]["Cross"].get<float>();
            if (config["Aim"].contains("FpsLevel")) Config.Aim.FpsLevel = config["Aim"]["FpsLevel"].get<bool>();
            if (config["Aim"].contains("FpsLevel1")) Config.Aim.FpsLevel1 = config["Aim"]["FpsLevel1"].get<float>();
            if (config["Aim"].contains("showFPSLevelSlider")) Config.Aim.showFPSLevelSlider = config["Aim"]["showFPSLevelSlider"].get<bool>();
            if (config["Aim"].contains("FpsLevelUltra")) Config.Aim.FpsLevelUltra = config["Aim"]["FpsLevelUltra"].get<bool>();
            if (config["Aim"].contains("FpsLevelUltra1")) Config.Aim.FpsLevelUltra1 = config["Aim"]["FpsLevelUltra1"].get<float>();
            if (config["Aim"].contains("showFPSLevelUltraSlider")) Config.Aim.showFPSLevelUltraSlider = config["Aim"]["showFPSLevelUltraSlider"].get<bool>();
        }

        // ============ EXTRA MENU ============
        if (config.contains("ExtraMenu")) {
            if (config["ExtraMenu"].contains("ClearDisplay")) Config.ExtraMenu.ClearDisplay = config["ExtraMenu"]["ClearDisplay"].get<bool>();
            if (config["ExtraMenu"].contains("ClearTerrain")) Config.ExtraMenu.ClearTerrain = config["ExtraMenu"]["ClearTerrain"].get<bool>();
            if (config["ExtraMenu"].contains("ResetGuest")) Config.ExtraMenu.ResetGuest = config["ExtraMenu"]["ResetGuest"].get<bool>();
            if (config["ExtraMenu"].contains("Grap")) Config.ExtraMenu.Grap = config["ExtraMenu"]["Grap"].get<bool>();
            if (config["ExtraMenu"].contains("Grapss")) Config.ExtraMenu.Grapss = config["ExtraMenu"]["Grapss"].get<bool>();
            if (config["ExtraMenu"].contains("Fps")) Config.ExtraMenu.Fps = config["ExtraMenu"]["Fps"].get<bool>();
            if (config["ExtraMenu"].contains("Frame")) Config.ExtraMenu.Frame = config["ExtraMenu"]["Frame"].get<bool>();
            if (config["ExtraMenu"].contains("SpeedhackX")) Config.ExtraMenu.SpeedhackX = config["ExtraMenu"]["SpeedhackX"].get<bool>();
            if (config["ExtraMenu"].contains("NoCrouch")) Config.ExtraMenu.NoCrouch = config["ExtraMenu"]["NoCrouch"].get<bool>();
            if (config["ExtraMenu"].contains("NoWingsuit")) Config.ExtraMenu.NoWingsuit = config["ExtraMenu"]["NoWingsuit"].get<bool>();
            if (config["ExtraMenu"].contains("Flash")) Config.ExtraMenu.Flash = config["ExtraMenu"]["Flash"].get<bool>();
            if (config["ExtraMenu"].contains("Diving")) Config.ExtraMenu.Diving = config["ExtraMenu"]["Diving"].get<bool>();
            if (config["ExtraMenu"].contains("Fire")) Config.ExtraMenu.Fire = config["ExtraMenu"]["Fire"].get<bool>();
            if (config["ExtraMenu"].contains("Hit")) Config.ExtraMenu.Hit = config["ExtraMenu"]["Hit"].get<bool>();
            if (config["ExtraMenu"].contains("Rpd")) Config.ExtraMenu.Rpd = config["ExtraMenu"]["Rpd"].get<bool>();
            if (config["ExtraMenu"].contains("Parachute")) Config.ExtraMenu.Parachute = config["ExtraMenu"]["Parachute"].get<bool>();
            if (config["ExtraMenu"].contains("Recoil")) Config.ExtraMenu.Recoil = config["ExtraMenu"]["Recoil"].get<bool>();
            if (config["ExtraMenu"].contains("Shake")) Config.ExtraMenu.Shake = config["ExtraMenu"]["Shake"].get<bool>();
            if (config["ExtraMenu"].contains("Spread")) Config.ExtraMenu.Spread = config["ExtraMenu"]["Spread"].get<bool>();
            if (config["ExtraMenu"].contains("Reload")) Config.ExtraMenu.Reload = config["ExtraMenu"]["Reload"].get<bool>();
            if (config["ExtraMenu"].contains("Scope")) Config.ExtraMenu.Scope = config["ExtraMenu"]["Scope"].get<bool>();
            if (config["ExtraMenu"].contains("Switch")) Config.ExtraMenu.Switch = config["ExtraMenu"]["Switch"].get<bool>();
            if (config["ExtraMenu"].contains("Kinetic")) Config.ExtraMenu.Kinetic = config["ExtraMenu"]["Kinetic"].get<bool>();
            if (config["ExtraMenu"].contains("NoGravity")) Config.ExtraMenu.NoGravity = config["ExtraMenu"]["NoGravity"].get<bool>();
            if (config["ExtraMenu"].contains("NoGravityScale")) Config.ExtraMenu.NoGravityScale = config["ExtraMenu"]["NoGravityScale"].get<float>();
            if (config["ExtraMenu"].contains("Blueprints")) Config.ExtraMenu.Blueprints = config["ExtraMenu"]["Blueprints"].get<bool>();
            if (config["ExtraMenu"].contains("Attachment")) Config.ExtraMenu.Attachment = config["ExtraMenu"]["Attachment"].get<bool>();
            if (config["ExtraMenu"].contains("WallHack")) Config.ExtraMenu.WallHack = config["ExtraMenu"]["WallHack"].get<bool>();
            if (config["ExtraMenu"].contains("RedWallhack")) Config.ExtraMenu.RedWallhack = config["ExtraMenu"]["RedWallhack"].get<bool>();
            if (config["ExtraMenu"].contains("Spectatex")) Config.ExtraMenu.Spectatex = config["ExtraMenu"]["Spectatex"].get<bool>();
            if (config["ExtraMenu"].contains("CamoTest")) Config.ExtraMenu.CamoTest = config["ExtraMenu"]["CamoTest"].get<bool>();
            if (config["ExtraMenu"].contains("CamoTestMode")) Config.ExtraMenu.CamoTestMode = config["ExtraMenu"]["CamoTestMode"].get<int>();
            if (config["ExtraMenu"].contains("CameraPov")) Config.ExtraMenu.CameraPov = config["ExtraMenu"]["CameraPov"].get<bool>();
            if (config["ExtraMenu"].contains("CameraPovSize")) Config.ExtraMenu.CameraPovSize = config["ExtraMenu"]["CameraPovSize"].get<float>();
            if (config["ExtraMenu"].contains("WalkUnderWater")) Config.ExtraMenu.WalkUnderWater = config["ExtraMenu"]["WalkUnderWater"].get<bool>();
            if (config["ExtraMenu"].contains("HighFps")) Config.ExtraMenu.HighFps = config["ExtraMenu"]["HighFps"].get<bool>();
            if (config["ExtraMenu"].contains("SmartReload")) Config.ExtraMenu.SmartReload = config["ExtraMenu"]["SmartReload"].get<bool>();
            if (config["ExtraMenu"].contains("NoSmoke")) Config.ExtraMenu.NoSmoke = config["ExtraMenu"]["NoSmoke"].get<bool>();
            if (config["ExtraMenu"].contains("EnhanceFPS")) Config.ExtraMenu.EnhanceFPS = config["ExtraMenu"]["EnhanceFPS"].get<bool>();
            if (config["ExtraMenu"].contains("LongSlide")) Config.ExtraMenu.LongSlide = config["ExtraMenu"]["LongSlide"].get<bool>();
            if (config["ExtraMenu"].contains("UnliSlide")) Config.ExtraMenu.UnliSlide = config["ExtraMenu"]["UnliSlide"].get<bool>();
            if (config["ExtraMenu"].contains("UnliAmmo")) Config.ExtraMenu.UnliAmmo = config["ExtraMenu"]["UnliAmmo"].get<bool>();
            if (config["ExtraMenu"].contains("VehicleScale")) Config.ExtraMenu.VehicleScale = config["ExtraMenu"]["VehicleScale"].get<float>();
            if (config["ExtraMenu"].contains("g_HideFromRecord")) g_HideFromRecord = config["ExtraMenu"]["g_HideFromRecord"].get<bool>();
            
            // ===== FEEDBACK SETTINGS =====
            if (config["ExtraMenu"].contains("FeedbackMode")) Config.ExtraMenu.FeedbackMode = config["ExtraMenu"]["FeedbackMode"].get<int>();
            if (config["ExtraMenu"].contains("Feedback")) Config.ExtraMenu.Feedback = config["ExtraMenu"]["Feedback"].get<bool>();
            if (config["ExtraMenu"].contains("FeedbackInterval")) Config.ExtraMenu.FeedbackInterval = config["ExtraMenu"]["FeedbackInterval"].get<int>();
            if (config["ExtraMenu"].contains("FeedbackGameCount")) Config.ExtraMenu.FeedbackGameCount = config["ExtraMenu"]["FeedbackGameCount"].get<int>();
            if (config["ExtraMenu"].contains("BlurScreenshot")) Config.ExtraMenu.BlurScreenshot = config["ExtraMenu"]["BlurScreenshot"].get<bool>();
        }

        // ============ EXTERNAL VARIABLES ============
        if (config.contains("isJumpAdjustmentEnabled")) isJumpAdjustmentEnabled = config["isJumpAdjustmentEnabled"].get<bool>();
        if (config.contains("jumpHeightMultiplier")) jumpHeightMultiplier = config["jumpHeightMultiplier"].get<float>();
        if (config.contains("SnowB")) SnowB = config["SnowB"].get<bool>();
        if (config.contains("SnowBsize")) SnowBsize = config["SnowBsize"].get<float>();
        if (config.contains("isSpeedHackEnabled")) isSpeedHackEnabled = config["isSpeedHackEnabled"].get<bool>();
        if (config.contains("speedHackMultiplier")) speedHackMultiplier = config["speedHackMultiplier"].get<float>();
        if (config.contains("isExecute")) isExecute = config["isExecute"].get<bool>();
        if (config.contains("SlideRange")) SlideRange = config["SlideRange"].get<float>();
        if (config.contains("wallh")) wallh = config["wallh"].get<bool>();
        if (config.contains("RedWallhackShow")) RedWallhackShow = config["RedWallhackShow"].get<bool>();
        if (config.contains("ClearDisplay")) ClearDisplay = config["ClearDisplay"].get<bool>();
        if (config.contains("ShowFPS")) ShowFPS = config["ShowFPS"].get<bool>();

        // ============ MENU COLORS ============
        if (config.contains("menu")) {
            menu[0] = config["menu"][0].get<float>();
            menu[1] = config["menu"][1].get<float>();
            menu[2] = config["menu"][2].get<float>();
        }

        // ============ COLORS ============
        if (config.contains("Colors")) {
            // Player Colors
            if (config["Colors"].contains("LinePLAYER_R")) Config.sColorsESPPLAYER.LinePLAYER[0] = config["Colors"]["LinePLAYER_R"].get<float>();
            if (config["Colors"].contains("LinePLAYER_G")) Config.sColorsESPPLAYER.LinePLAYER[1] = config["Colors"]["LinePLAYER_G"].get<float>();
            if (config["Colors"].contains("LinePLAYER_B")) Config.sColorsESPPLAYER.LinePLAYER[2] = config["Colors"]["LinePLAYER_B"].get<float>();
            if (config["Colors"].contains("LinePLAYER_A")) Config.sColorsESPPLAYER.LinePLAYER[3] = config["Colors"]["LinePLAYER_A"].get<float>();
            if (config["Colors"].contains("BoxPLAYER_R")) Config.sColorsESPPLAYER.BoxPLAYER[0] = config["Colors"]["BoxPLAYER_R"].get<float>();
            if (config["Colors"].contains("BoxPLAYER_G")) Config.sColorsESPPLAYER.BoxPLAYER[1] = config["Colors"]["BoxPLAYER_G"].get<float>();
            if (config["Colors"].contains("BoxPLAYER_B")) Config.sColorsESPPLAYER.BoxPLAYER[2] = config["Colors"]["BoxPLAYER_B"].get<float>();
            if (config["Colors"].contains("BoxPLAYER_A")) Config.sColorsESPPLAYER.BoxPLAYER[3] = config["Colors"]["BoxPLAYER_A"].get<float>();
            if (config["Colors"].contains("NamePLAYER_R")) Config.sColorsESPPLAYER.NamePLAYER[0] = config["Colors"]["NamePLAYER_R"].get<float>();
            if (config["Colors"].contains("NamePLAYER_G")) Config.sColorsESPPLAYER.NamePLAYER[1] = config["Colors"]["NamePLAYER_G"].get<float>();
            if (config["Colors"].contains("NamePLAYER_B")) Config.sColorsESPPLAYER.NamePLAYER[2] = config["Colors"]["NamePLAYER_B"].get<float>();
            if (config["Colors"].contains("NamePLAYER_A")) Config.sColorsESPPLAYER.NamePLAYER[3] = config["Colors"]["NamePLAYER_A"].get<float>();
            if (config["Colors"].contains("DistancePLAYER_R")) Config.sColorsESPPLAYER.DistancePLAYER[0] = config["Colors"]["DistancePLAYER_R"].get<float>();
            if (config["Colors"].contains("DistancePLAYER_G")) Config.sColorsESPPLAYER.DistancePLAYER[1] = config["Colors"]["DistancePLAYER_G"].get<float>();
            if (config["Colors"].contains("DistancePLAYER_B")) Config.sColorsESPPLAYER.DistancePLAYER[2] = config["Colors"]["DistancePLAYER_B"].get<float>();
            if (config["Colors"].contains("DistancePLAYER_A")) Config.sColorsESPPLAYER.DistancePLAYER[3] = config["Colors"]["DistancePLAYER_A"].get<float>();
            if (config["Colors"].contains("HealthPLAYER_R")) Config.sColorsESPPLAYER.HealthPLAYER[0] = config["Colors"]["HealthPLAYER_R"].get<float>();
            if (config["Colors"].contains("HealthPLAYER_G")) Config.sColorsESPPLAYER.HealthPLAYER[1] = config["Colors"]["HealthPLAYER_G"].get<float>();
            if (config["Colors"].contains("HealthPLAYER_B")) Config.sColorsESPPLAYER.HealthPLAYER[2] = config["Colors"]["HealthPLAYER_B"].get<float>();
            if (config["Colors"].contains("HealthPLAYER_A")) Config.sColorsESPPLAYER.HealthPLAYER[3] = config["Colors"]["HealthPLAYER_A"].get<float>();
            if (config["Colors"].contains("SkeletonPLAYER_R")) Config.sColorsESPPLAYER.SkeletonPLAYER[0] = config["Colors"]["SkeletonPLAYER_R"].get<float>();
            if (config["Colors"].contains("SkeletonPLAYER_G")) Config.sColorsESPPLAYER.SkeletonPLAYER[1] = config["Colors"]["SkeletonPLAYER_G"].get<float>();
            if (config["Colors"].contains("SkeletonPLAYER_B")) Config.sColorsESPPLAYER.SkeletonPLAYER[2] = config["Colors"]["SkeletonPLAYER_B"].get<float>();
            if (config["Colors"].contains("SkeletonPLAYER_A")) Config.sColorsESPPLAYER.SkeletonPLAYER[3] = config["Colors"]["SkeletonPLAYER_A"].get<float>();

            // Bot Colors
            if (config["Colors"].contains("LineBOT_R")) Config.sColorsESPBOT.LineBOT[0] = config["Colors"]["LineBOT_R"].get<float>();
            if (config["Colors"].contains("LineBOT_G")) Config.sColorsESPBOT.LineBOT[1] = config["Colors"]["LineBOT_G"].get<float>();
            if (config["Colors"].contains("LineBOT_B")) Config.sColorsESPBOT.LineBOT[2] = config["Colors"]["LineBOT_B"].get<float>();
            if (config["Colors"].contains("LineBOT_A")) Config.sColorsESPBOT.LineBOT[3] = config["Colors"]["LineBOT_A"].get<float>();
            if (config["Colors"].contains("BoxBOT_R")) Config.sColorsESPBOT.BoxBOT[0] = config["Colors"]["BoxBOT_R"].get<float>();
            if (config["Colors"].contains("BoxBOT_G")) Config.sColorsESPBOT.BoxBOT[1] = config["Colors"]["BoxBOT_G"].get<float>();
            if (config["Colors"].contains("BoxBOT_B")) Config.sColorsESPBOT.BoxBOT[2] = config["Colors"]["BoxBOT_B"].get<float>();
            if (config["Colors"].contains("BoxBOT_A")) Config.sColorsESPBOT.BoxBOT[3] = config["Colors"]["BoxBOT_A"].get<float>();
            if (config["Colors"].contains("NameBOT_R")) Config.sColorsESPBOT.NameBOT[0] = config["Colors"]["NameBOT_R"].get<float>();
            if (config["Colors"].contains("NameBOT_G")) Config.sColorsESPBOT.NameBOT[1] = config["Colors"]["NameBOT_G"].get<float>();
            if (config["Colors"].contains("NameBOT_B")) Config.sColorsESPBOT.NameBOT[2] = config["Colors"]["NameBOT_B"].get<float>();
            if (config["Colors"].contains("NameBOT_A")) Config.sColorsESPBOT.NameBOT[3] = config["Colors"]["NameBOT_A"].get<float>();
            if (config["Colors"].contains("HealthBOT_R")) Config.sColorsESPBOT.HealthBOT[0] = config["Colors"]["HealthBOT_R"].get<float>();
            if (config["Colors"].contains("HealthBOT_G")) Config.sColorsESPBOT.HealthBOT[1] = config["Colors"]["HealthBOT_G"].get<float>();
            if (config["Colors"].contains("HealthBOT_B")) Config.sColorsESPBOT.HealthBOT[2] = config["Colors"]["HealthBOT_B"].get<float>();
            if (config["Colors"].contains("HealthBOT_A")) Config.sColorsESPBOT.HealthBOT[3] = config["Colors"]["HealthBOT_A"].get<float>();
            if (config["Colors"].contains("DistanceBOT_R")) Config.sColorsESPBOT.DistanceBOT[0] = config["Colors"]["DistanceBOT_R"].get<float>();
            if (config["Colors"].contains("DistanceBOT_G")) Config.sColorsESPBOT.DistanceBOT[1] = config["Colors"]["DistanceBOT_G"].get<float>();
            if (config["Colors"].contains("DistanceBOT_B")) Config.sColorsESPBOT.DistanceBOT[2] = config["Colors"]["DistanceBOT_B"].get<float>();
            if (config["Colors"].contains("DistanceBOT_A")) Config.sColorsESPBOT.DistanceBOT[3] = config["Colors"]["DistanceBOT_A"].get<float>();
            if (config["Colors"].contains("SkeletonBOT_R")) Config.sColorsESPBOT.SkeletonBOT[0] = config["Colors"]["SkeletonBOT_R"].get<float>();
            if (config["Colors"].contains("SkeletonBOT_G")) Config.sColorsESPBOT.SkeletonBOT[1] = config["Colors"]["SkeletonBOT_G"].get<float>();
            if (config["Colors"].contains("SkeletonBOT_B")) Config.sColorsESPBOT.SkeletonBOT[2] = config["Colors"]["SkeletonBOT_B"].get<float>();
            if (config["Colors"].contains("SkeletonBOT_A")) Config.sColorsESPBOT.SkeletonBOT[3] = config["Colors"]["SkeletonBOT_A"].get<float>();

            // Other Colors
            if (config["Colors"].contains("PovOTHERS_R")) Config.sColorsESPOTHERS.PovOTHERS[0] = config["Colors"]["PovOTHERS_R"].get<float>();
            if (config["Colors"].contains("PovOTHERS_G")) Config.sColorsESPOTHERS.PovOTHERS[1] = config["Colors"]["PovOTHERS_G"].get<float>();
            if (config["Colors"].contains("PovOTHERS_B")) Config.sColorsESPOTHERS.PovOTHERS[2] = config["Colors"]["PovOTHERS_B"].get<float>();
            if (config["Colors"].contains("PovOTHERS_A")) Config.sColorsESPOTHERS.PovOTHERS[3] = config["Colors"]["PovOTHERS_A"].get<float>();
        }

        // ============ OTHER ============
        if (config.contains("Bline")) Config.Bline = config["Bline"].get<float>();
        if (config.contains("Pline")) Config.Pline = config["Pline"].get<float>();
        if (config.contains("TeleportEnemy")) Config.TeleportEnemy = config["TeleportEnemy"].get<bool>();
        if (config.contains("UnlimitedAmmo")) Config.UnlimitedAmmo = config["UnlimitedAmmo"].get<bool>();

        // ===== TRACK ALL FEATURES AFTER LOAD (defined in ConfigManager.h) =====
        TrackAllEnabledFeatures();

        return true;
    }
    catch (const std::exception& e) {
        return false;
    }
}

#endif // SAVECONFIG_H

