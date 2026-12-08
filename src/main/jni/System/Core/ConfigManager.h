#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <string>
#include <fstream>
#include <sstream>
#include <jni.h>
#include "FileUtils.h"
#include "Hacks/Hacks.h"
#include "FeedbackService.h"

extern JavaVM* VM;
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

// ============================================================================
// TRACK ALL ENABLED FEATURES - Called after loading config
// ============================================================================
void TrackAllEnabledFeatures() {
    // ===== ESP FEATURES =====
    feedback::TrackFeature("ESP", "Line", Config.ESPMenu.isPlayerLine);
    feedback::TrackFeature("ESP", "Box", Config.ESPMenu.Box);
    feedback::TrackFeature("ESP", "Health", Config.ESPMenu.Health);
    feedback::TrackFeature("ESP", "Name", Config.ESPMenu.Name);
    feedback::TrackFeature("ESP", "Distance", Config.ESPMenu.Distance);
    feedback::TrackFeature("ESP", "Count", Config.ESPMenu.Count);
    feedback::TrackFeature("ESP", "Armor", Config.ESPMenu.Armor);
    feedback::TrackFeature("ESP", "BR Class", Config.ESPMenu.BRClass);
    feedback::TrackFeature("ESP", "Skeleton", Config.ESPMenu.Skeleton);
    feedback::TrackFeature("ESP", "Vehicle", Config.ESPMenu.Vehicle);
    feedback::TrackFeature("ESP", "Vehicle Health", Config.ESPMenu.VehicleHealth);
    feedback::TrackFeature("ESP", "Alert", Config.ESPMenu.Alert);
    feedback::TrackFeature("ESP", "Grenade Warn", Config.ESPMenu.GrenadeWarn);
    feedback::TrackFeature("ESP", "Aimline", Config.ESPMenu.Aimline);
    feedback::TrackFeature("ESP", "Show FOV", Config.ESPMenu.ShowFov);
    feedback::TrackFeature("ESP", "Crosshair", Config.ESPMenu.Crosshair);
    feedback::TrackFeature("ESP", "Signal", Config.ESPMenu.Signal);
    
    // ===== AIM FEATURES =====
    feedback::TrackFeature("AIM", "Aimbot 360", Config.Aim.Aimbot360);
    feedback::TrackFeature("AIM", "Bullet Track", Config.Aim.AimSilent);
    feedback::TrackFeatureValue("AIM", "Aim Assist", Config.Aim.AimAssistSize);
    feedback::TrackFeature("AIM", "Terrain Clarity", Config.ExtraMenu.ClearTerrain);
    feedback::TrackFeatureValue("AIM", "FOV Size", Config.Aim.Cross);
    feedback::TrackFeature("AIM", "Camera Pov", Config.ExtraMenu.CameraPov);
    feedback::TrackFeatureValue("AIM", "Camera Pov Speed", Config.ExtraMenu.CameraPovSize);
    
    // ===== MEMORY FEATURES =====
    feedback::TrackFeature("MEMORY", "Smart Reload", Config.ExtraMenu.SmartReload);
    feedback::TrackFeature("MEMORY", "Throwable Alert", Config.ESPMenu.GrenadeWarn);
    feedback::TrackFeature("MEMORY", "Hitbox", Config.ExtraMenu.Hit);
    feedback::TrackFeature("MEMORY", "No Recoil", Config.ExtraMenu.Recoil);
    feedback::TrackFeature("MEMORY", "No Smoke", Config.ExtraMenu.NoSmoke);
    feedback::TrackFeature("MEMORY", "No Crouch", Config.ExtraMenu.NoCrouch);
    feedback::TrackFeature("MEMORY", "No Spread", Config.ExtraMenu.Spread);
    feedback::TrackFeature("MEMORY", "No Shake", Config.ExtraMenu.Shake);
    feedback::TrackFeature("MEMORY", "No Overheat", Config.ExtraMenu.Rpd);
    feedback::TrackFeature("MEMORY", "No Parachute", Config.ExtraMenu.Parachute);
    feedback::TrackFeature("MEMORY", "No Wingsuit", Config.ExtraMenu.NoWingsuit);
    feedback::TrackFeature("MEMORY", "No Flashbang", Config.ExtraMenu.Flash);
    feedback::TrackFeature("MEMORY", "Firerate", Config.ExtraMenu.Fire);
    feedback::TrackFeature("MEMORY", "Fast Dive", Config.ExtraMenu.Diving);
    feedback::TrackFeature("MEMORY", "Walk Under Water", Config.ExtraMenu.WalkUnderWater);
    feedback::TrackFeature("MEMORY", "Fast Reload", Config.ExtraMenu.Reload);
    feedback::TrackFeature("MEMORY", "Fast Scope", Config.ExtraMenu.Scope);
    feedback::TrackFeature("MEMORY", "Quick Switch", Config.ExtraMenu.Switch);
    feedback::TrackFeature("MEMORY", "Weapon Kinetic", Config.ExtraMenu.Kinetic);
    
    // ===== MISC FEATURES =====
    feedback::TrackFeatureValue("MISC", "Snowboard Speed", SnowBsize);
    feedback::TrackFeatureValue("MISC", "Slide Distance", SlideRange);
    feedback::TrackFeatureValue("MISC", "SpeedHack", speedHackMultiplier);
    feedback::TrackFeatureValue("MISC", "High Jump", jumpHeightMultiplier);
    feedback::TrackFeatureValue("MISC", "Gravity", Config.ExtraMenu.NoGravityScale);
    feedback::TrackFeature("MISC", "Hide Esp/Menu", g_HideFromRecord);
    feedback::TrackFeature("MISC", "No Gravity", Config.ExtraMenu.NoGravity);
    feedback::TrackFeature("MISC", "Unlock Blueprints", Config.ExtraMenu.Blueprints);
    feedback::TrackFeature("MISC", "Unlock Attachment", Config.ExtraMenu.Attachment);
    feedback::TrackFeature("MISC", "Long Execute", isExecute);
    feedback::TrackFeature("MISC", "Teleport Kill", Config.TeleportEnemy);
    feedback::TrackFeature("MISC", "Yellow Wallhack", Config.ExtraMenu.WallHack);
    feedback::TrackFeature("MISC", "Red Wallhack", Config.ExtraMenu.RedWallhack);
    feedback::TrackFeature("MISC", "Spectate No Delay", Config.ExtraMenu.Spectatex);
    feedback::TrackFeature("MISC", "Camo Mode", Config.ExtraMenu.CamoTest);
    
    // ===== FEEDBACK SETTINGS =====
    feedback::TrackFeature("FEEDBACK", "Mode : Auto", Config.ExtraMenu.FeedbackMode == 0);
    feedback::TrackFeature("FEEDBACK", "Mode : After X Games", Config.ExtraMenu.FeedbackMode == 1);
    feedback::TrackFeature("FEEDBACK", "Mode : Manual", Config.ExtraMenu.FeedbackMode == 2);
    feedback::TrackFeatureValue("FEEDBACK", "Auto Interval", Config.ExtraMenu.FeedbackInterval);
    feedback::TrackFeatureValue("FEEDBACK", "Game Count", Config.ExtraMenu.FeedbackGameCount);
    feedback::TrackFeature("FEEDBACK", "Blur Screenshot", Config.ExtraMenu.BlurScreenshot);
    feedback::TrackFeature("FEEDBACK", "Enabled", Config.ExtraMenu.Feedback);
}

// ============================================================================
// LOAD CONFIGURATION
// ============================================================================
void LoadConfig() {
    std::string textfile = GetFilesDirPath(VM) + "/codmconfig.ini";
    std::ifstream file(textfile.c_str());

    if (!file.is_open()) {
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        size_t lastSpace = line.find_last_of(' ');
        if (lastSpace == std::string::npos) {
            continue;
        }

        std::string key = line.substr(0, lastSpace);
        std::string valueStr = line.substr(lastSpace + 1);

        // ============ ESP MENU ============
        if (key == "ESPMenu.isPlayerLine") Config.ESPMenu.isPlayerLine = (valueStr == "1");
        else if (key == "ESPMenu.Box") Config.ESPMenu.Box = (valueStr == "1");
        else if (key == "ESPMenu.Health") Config.ESPMenu.Health = (valueStr == "1");
        else if (key == "ESPMenu.Name") Config.ESPMenu.Name = (valueStr == "1");
        else if (key == "ESPMenu.Distance") Config.ESPMenu.Distance = (valueStr == "1");
        else if (key == "ESPMenu.Count") Config.ESPMenu.Count = (valueStr == "1");
        else if (key == "ESPMenu.Armor") Config.ESPMenu.Armor = (valueStr == "1");
        else if (key == "ESPMenu.BRClass") Config.ESPMenu.BRClass = (valueStr == "1");
        else if (key == "ESPMenu.Skeleton") Config.ESPMenu.Skeleton = (valueStr == "1");
        else if (key == "ESPMenu.Vehicle") Config.ESPMenu.Vehicle = (valueStr == "1");
        else if (key == "ESPMenu.VehicleHealth") Config.ESPMenu.VehicleHealth = (valueStr == "1");
        else if (key == "ESPMenu.Alert") Config.ESPMenu.Alert = (valueStr == "1");
        else if (key == "ESPMenu.GrenadeWarn") Config.ESPMenu.GrenadeWarn = (valueStr == "1");
        else if (key == "ESPMenu.Crosshair") Config.ESPMenu.Crosshair = (valueStr == "1");
        else if (key == "ESPMenu.Aimline") Config.ESPMenu.Aimline = (valueStr == "1");
        else if (key == "ESPMenu.ShowFov") Config.ESPMenu.ShowFov = (valueStr == "1");
        else if (key == "ESPMenu.Signal") Config.ESPMenu.Signal = (valueStr == "1");
        else if (key == "ESPMenu.Target") Config.ESPMenu.Target = static_cast<LineTarget>(std::stoi(valueStr));
        else if (key == "ESPMenu.BoxType") Config.ESPMenu.BoxType = static_cast<EspBoxType>(std::stoi(valueStr));
        else if (key == "ESPMenu.HealthPosition") Config.ESPMenu.HealthPosition = static_cast<EspHealthPosition>(std::stoi(valueStr));
        else if (key == "ESPMenu.CrosshairType") Config.ESPMenu.CrosshairType = static_cast<CrosshairTarget>(std::stoi(valueStr));
        else if (key == "ESPMenu.EspStyle") Config.ESPMenu.EspStyle = static_cast<EspStyleTarget>(std::stoi(valueStr));
        
        // ============ AIM MENU ============
        else if (key == "Aim.size") Config.Aim.size = std::stof(valueStr);
        else if (key == "Aim.AimAssistSize") Config.Aim.AimAssistSize = std::stof(valueStr);
        else if (key == "Aim.Aimbot360") Config.Aim.Aimbot360 = (valueStr == "1");
        else if (key == "Aim.AimSilent") Config.Aim.AimSilent = (valueStr == "1");
        else if (key == "Aim.Target") Config.Aim.Target = static_cast<EAimTarget>(std::stoi(valueStr));
        else if (key == "Aim.Trigger") Config.Aim.Trigger = static_cast<EAimTrigger>(std::stoi(valueStr));
        else if (key == "Aim.By") Config.Aim.By = static_cast<EAim>(std::stoi(valueStr));
        else if (key == "Aim.Cross") Config.Aim.Cross = std::stof(valueStr);
        else if (key == "Aim.FpsLevel") Config.Aim.FpsLevel = (valueStr == "1");
        else if (key == "Aim.FpsLevel1") Config.Aim.FpsLevel1 = std::stof(valueStr);
        else if (key == "Aim.showFPSLevelSlider") Config.Aim.showFPSLevelSlider = (valueStr == "1");
        else if (key == "Aim.FpsLevelUltra") Config.Aim.FpsLevelUltra = (valueStr == "1");
        else if (key == "Aim.FpsLevelUltra1") Config.Aim.FpsLevelUltra1 = std::stof(valueStr);
        else if (key == "Aim.showFPSLevelUltraSlider") Config.Aim.showFPSLevelUltraSlider = (valueStr == "1");

        // ============ EXTRA MENU ============
        else if (key == "ExtraMenu.ClearDisplay") Config.ExtraMenu.ClearDisplay = (valueStr == "1");
        else if (key == "ExtraMenu.ClearTerrain") Config.ExtraMenu.ClearTerrain = (valueStr == "1");
        else if (key == "ExtraMenu.ResetGuest") Config.ExtraMenu.ResetGuest = (valueStr == "1");
        else if (key == "ExtraMenu.Grap") Config.ExtraMenu.Grap = (valueStr == "1");
        else if (key == "ExtraMenu.Grapss") Config.ExtraMenu.Grapss = (valueStr == "1");
        else if (key == "ExtraMenu.Fps") Config.ExtraMenu.Fps = (valueStr == "1");
        else if (key == "ExtraMenu.Frame") Config.ExtraMenu.Frame = (valueStr == "1");
        else if (key == "ExtraMenu.SpeedhackX") Config.ExtraMenu.SpeedhackX = (valueStr == "1");
        else if (key == "ExtraMenu.NoCrouch") Config.ExtraMenu.NoCrouch = (valueStr == "1");
        else if (key == "ExtraMenu.NoWingsuit") Config.ExtraMenu.NoWingsuit = (valueStr == "1");
        else if (key == "ExtraMenu.Kinetic") Config.ExtraMenu.Kinetic = (valueStr == "1");
        else if (key == "ExtraMenu.Recoil") Config.ExtraMenu.Recoil = (valueStr == "1");
        else if (key == "ExtraMenu.Spread") Config.ExtraMenu.Spread = (valueStr == "1");
        else if (key == "ExtraMenu.Reload") Config.ExtraMenu.Reload = (valueStr == "1");
        else if (key == "ExtraMenu.Scope") Config.ExtraMenu.Scope = (valueStr == "1");
        else if (key == "ExtraMenu.Switch") Config.ExtraMenu.Switch = (valueStr == "1");
        else if (key == "ExtraMenu.Shake") Config.ExtraMenu.Shake = (valueStr == "1");
        else if (key == "ExtraMenu.Flash") Config.ExtraMenu.Flash = (valueStr == "1");
        else if (key == "ExtraMenu.Rpd") Config.ExtraMenu.Rpd = (valueStr == "1");
        else if (key == "ExtraMenu.Hit") Config.ExtraMenu.Hit = (valueStr == "1");
        else if (key == "ExtraMenu.Fire") Config.ExtraMenu.Fire = (valueStr == "1");
        else if (key == "ExtraMenu.Parachute") Config.ExtraMenu.Parachute = (valueStr == "1");
        else if (key == "ExtraMenu.Diving") Config.ExtraMenu.Diving = (valueStr == "1");
        else if (key == "ExtraMenu.WallHack") Config.ExtraMenu.WallHack = (valueStr == "1");
        else if (key == "ExtraMenu.RedWallhack") Config.ExtraMenu.RedWallhack = (valueStr == "1");
        else if (key == "ExtraMenu.Spectatex") Config.ExtraMenu.Spectatex = (valueStr == "1");
        else if (key == "ExtraMenu.CamoTest") Config.ExtraMenu.CamoTest = (valueStr == "1");
        else if (key == "ExtraMenu.CamoTestMode") Config.ExtraMenu.CamoTestMode = std::stoi(valueStr);
        else if (key == "ExtraMenu.CameraPov") Config.ExtraMenu.CameraPov = (valueStr == "1");
        else if (key == "ExtraMenu.CameraPovSize") Config.ExtraMenu.CameraPovSize = std::stof(valueStr);
        else if (key == "ExtraMenu.WalkUnderWater") Config.ExtraMenu.WalkUnderWater = (valueStr == "1");
        else if (key == "ExtraMenu.HighFps") Config.ExtraMenu.HighFps = (valueStr == "1");
        else if (key == "ExtraMenu.SmartReload") Config.ExtraMenu.SmartReload = (valueStr == "1");
        else if (key == "ExtraMenu.NoSmoke") Config.ExtraMenu.NoSmoke = (valueStr == "1");
        else if (key == "ExtraMenu.NoGravity") Config.ExtraMenu.NoGravity = (valueStr == "1");
        else if (key == "ExtraMenu.NoGravityScale") Config.ExtraMenu.NoGravityScale = std::stof(valueStr);
        else if (key == "ExtraMenu.Blueprints") Config.ExtraMenu.Blueprints = (valueStr == "1");
        else if (key == "ExtraMenu.Attachment") Config.ExtraMenu.Attachment = (valueStr == "1");
        else if (key == "ExtraMenu.EnhanceFPS") Config.ExtraMenu.EnhanceFPS = (valueStr == "1");
        else if (key == "ExtraMenu.LongSlide") Config.ExtraMenu.LongSlide = (valueStr == "1");
        else if (key == "ExtraMenu.UnliSlide") Config.ExtraMenu.UnliSlide = (valueStr == "1");
        else if (key == "ExtraMenu.UnliAmmo") Config.ExtraMenu.UnliAmmo = (valueStr == "1");
        else if (key == "ExtraMenu.VehicleScale") Config.ExtraMenu.VehicleScale = std::stof(valueStr);
        else if (key == "ExtraMenu.g_HideFromRecord") g_HideFromRecord = (valueStr == "1");
        
        // ===== FEEDBACK SETTINGS =====
        else if (key == "ExtraMenu.FeedbackMode") Config.ExtraMenu.FeedbackMode = std::stoi(valueStr);
        else if (key == "ExtraMenu.Feedback") Config.ExtraMenu.Feedback = (valueStr == "1");
        else if (key == "ExtraMenu.FeedbackInterval") Config.ExtraMenu.FeedbackInterval = std::stoi(valueStr);
        else if (key == "ExtraMenu.FeedbackGameCount") Config.ExtraMenu.FeedbackGameCount = std::stoi(valueStr);
        else if (key == "ExtraMenu.BlurScreenshot") Config.ExtraMenu.BlurScreenshot = (valueStr == "1");
        
        // ============ EXTERNAL VARIABLES ============
        else if (key == "isJumpAdjustmentEnabled") isJumpAdjustmentEnabled = (valueStr == "1");
        else if (key == "jumpHeightMultiplier") jumpHeightMultiplier = std::stof(valueStr);
        else if (key == "SnowB") SnowB = (valueStr == "1");
        else if (key == "SnowBsize") SnowBsize = std::stof(valueStr);
        else if (key == "isSpeedHackEnabled") isSpeedHackEnabled = (valueStr == "1");
        else if (key == "speedHackMultiplier") speedHackMultiplier = std::stof(valueStr);
        else if (key == "isExecute") isExecute = (valueStr == "1");
        else if (key == "SlideRange") SlideRange = std::stof(valueStr);
        else if (key == "wallh") wallh = (valueStr == "1");
        else if (key == "RedWallhackShow") RedWallhackShow = (valueStr == "1");
        else if (key == "ClearDisplay") ClearDisplay = (valueStr == "1");
        else if (key == "ShowFPS") ShowFPS = (valueStr == "1");

        // ============ MENU COLORS ============
        else if (key == "menu0") menu[0] = std::stof(valueStr);
        else if (key == "menu1") menu[1] = std::stof(valueStr);
        else if (key == "menu2") menu[2] = std::stof(valueStr);

        // ============ COLORS ============
        else if (key == "LinePLAYER_R") Config.sColorsESPPLAYER.LinePLAYER[0] = std::stof(valueStr);
        else if (key == "LinePLAYER_G") Config.sColorsESPPLAYER.LinePLAYER[1] = std::stof(valueStr);
        else if (key == "LinePLAYER_B") Config.sColorsESPPLAYER.LinePLAYER[2] = std::stof(valueStr);
        else if (key == "LinePLAYER_A") Config.sColorsESPPLAYER.LinePLAYER[3] = std::stof(valueStr);
        else if (key == "BoxPLAYER_R") Config.sColorsESPPLAYER.BoxPLAYER[0] = std::stof(valueStr);
        else if (key == "BoxPLAYER_G") Config.sColorsESPPLAYER.BoxPLAYER[1] = std::stof(valueStr);
        else if (key == "BoxPLAYER_B") Config.sColorsESPPLAYER.BoxPLAYER[2] = std::stof(valueStr);
        else if (key == "BoxPLAYER_A") Config.sColorsESPPLAYER.BoxPLAYER[3] = std::stof(valueStr);
        else if (key == "NamePLAYER_R") Config.sColorsESPPLAYER.NamePLAYER[0] = std::stof(valueStr);
        else if (key == "NamePLAYER_G") Config.sColorsESPPLAYER.NamePLAYER[1] = std::stof(valueStr);
        else if (key == "NamePLAYER_B") Config.sColorsESPPLAYER.NamePLAYER[2] = std::stof(valueStr);
        else if (key == "NamePLAYER_A") Config.sColorsESPPLAYER.NamePLAYER[3] = std::stof(valueStr);
        else if (key == "DistancePLAYER_R") Config.sColorsESPPLAYER.DistancePLAYER[0] = std::stof(valueStr);
        else if (key == "DistancePLAYER_G") Config.sColorsESPPLAYER.DistancePLAYER[1] = std::stof(valueStr);
        else if (key == "DistancePLAYER_B") Config.sColorsESPPLAYER.DistancePLAYER[2] = std::stof(valueStr);
        else if (key == "DistancePLAYER_A") Config.sColorsESPPLAYER.DistancePLAYER[3] = std::stof(valueStr);
        else if (key == "HealthPLAYER_R") Config.sColorsESPPLAYER.HealthPLAYER[0] = std::stof(valueStr);
        else if (key == "HealthPLAYER_G") Config.sColorsESPPLAYER.HealthPLAYER[1] = std::stof(valueStr);
        else if (key == "HealthPLAYER_B") Config.sColorsESPPLAYER.HealthPLAYER[2] = std::stof(valueStr);
        else if (key == "HealthPLAYER_A") Config.sColorsESPPLAYER.HealthPLAYER[3] = std::stof(valueStr);
        else if (key == "SkeletonPLAYER_R") Config.sColorsESPPLAYER.SkeletonPLAYER[0] = std::stof(valueStr);
        else if (key == "SkeletonPLAYER_G") Config.sColorsESPPLAYER.SkeletonPLAYER[1] = std::stof(valueStr);
        else if (key == "SkeletonPLAYER_B") Config.sColorsESPPLAYER.SkeletonPLAYER[2] = std::stof(valueStr);
        else if (key == "SkeletonPLAYER_A") Config.sColorsESPPLAYER.SkeletonPLAYER[3] = std::stof(valueStr);

        // Bot Colors
        else if (key == "LineBOT_R") Config.sColorsESPBOT.LineBOT[0] = std::stof(valueStr);
        else if (key == "LineBOT_G") Config.sColorsESPBOT.LineBOT[1] = std::stof(valueStr);
        else if (key == "LineBOT_B") Config.sColorsESPBOT.LineBOT[2] = std::stof(valueStr);
        else if (key == "LineBOT_A") Config.sColorsESPBOT.LineBOT[3] = std::stof(valueStr);
        else if (key == "BoxBOT_R") Config.sColorsESPBOT.BoxBOT[0] = std::stof(valueStr);
        else if (key == "BoxBOT_G") Config.sColorsESPBOT.BoxBOT[1] = std::stof(valueStr);
        else if (key == "BoxBOT_B") Config.sColorsESPBOT.BoxBOT[2] = std::stof(valueStr);
        else if (key == "BoxBOT_A") Config.sColorsESPBOT.BoxBOT[3] = std::stof(valueStr);
        else if (key == "NameBOT_R") Config.sColorsESPBOT.NameBOT[0] = std::stof(valueStr);
        else if (key == "NameBOT_G") Config.sColorsESPBOT.NameBOT[1] = std::stof(valueStr);
        else if (key == "NameBOT_B") Config.sColorsESPBOT.NameBOT[2] = std::stof(valueStr);
        else if (key == "NameBOT_A") Config.sColorsESPBOT.NameBOT[3] = std::stof(valueStr);
        else if (key == "HealthBOT_R") Config.sColorsESPBOT.HealthBOT[0] = std::stof(valueStr);
        else if (key == "HealthBOT_G") Config.sColorsESPBOT.HealthBOT[1] = std::stof(valueStr);
        else if (key == "HealthBOT_B") Config.sColorsESPBOT.HealthBOT[2] = std::stof(valueStr);
        else if (key == "HealthBOT_A") Config.sColorsESPBOT.HealthBOT[3] = std::stof(valueStr);
        else if (key == "DistanceBOT_R") Config.sColorsESPBOT.DistanceBOT[0] = std::stof(valueStr);
        else if (key == "DistanceBOT_G") Config.sColorsESPBOT.DistanceBOT[1] = std::stof(valueStr);
        else if (key == "DistanceBOT_B") Config.sColorsESPBOT.DistanceBOT[2] = std::stof(valueStr);
        else if (key == "DistanceBOT_A") Config.sColorsESPBOT.DistanceBOT[3] = std::stof(valueStr);
        else if (key == "SkeletonBOT_R") Config.sColorsESPBOT.SkeletonBOT[0] = std::stof(valueStr);
        else if (key == "SkeletonBOT_G") Config.sColorsESPBOT.SkeletonBOT[1] = std::stof(valueStr);
        else if (key == "SkeletonBOT_B") Config.sColorsESPBOT.SkeletonBOT[2] = std::stof(valueStr);
        else if (key == "SkeletonBOT_A") Config.sColorsESPBOT.SkeletonBOT[3] = std::stof(valueStr);

        // Other Colors
        else if (key == "PovOTHERS_R") Config.sColorsESPOTHERS.PovOTHERS[0] = std::stof(valueStr);
        else if (key == "PovOTHERS_G") Config.sColorsESPOTHERS.PovOTHERS[1] = std::stof(valueStr);
        else if (key == "PovOTHERS_B") Config.sColorsESPOTHERS.PovOTHERS[2] = std::stof(valueStr);
        else if (key == "PovOTHERS_A") Config.sColorsESPOTHERS.PovOTHERS[3] = std::stof(valueStr);

        // ============ OTHER ============
        else if (key == "Bline") Config.Bline = std::stof(valueStr);
        else if (key == "Pline") Config.Pline = std::stof(valueStr);
        else if (key == "TeleportEnemy") Config.TeleportEnemy = (valueStr == "1");
        else if (key == "UnlimitedAmmo") Config.UnlimitedAmmo = (valueStr == "1");
    }
    file.close();
    
    // ===== TRACK ALL FEATURES AFTER LOAD =====
    TrackAllEnabledFeatures();
}

// ============================================================================
// SAVE CONFIGURATION
// ============================================================================
void SaveConfig() {
    std::string textfile = GetFilesDirPath(VM) + "/codmconfig.ini";
    std::ofstream file(textfile.c_str());

    if (!file.is_open()) {
        return;
    }

    // ============ ESP MENU ============
    file << "ESPMenu.isPlayerLine " << Config.ESPMenu.isPlayerLine << "\n";
    file << "ESPMenu.Box " << Config.ESPMenu.Box << "\n";
    file << "ESPMenu.Health " << Config.ESPMenu.Health << "\n";
    file << "ESPMenu.Name " << Config.ESPMenu.Name << "\n";
    file << "ESPMenu.Distance " << Config.ESPMenu.Distance << "\n";
    file << "ESPMenu.Count " << Config.ESPMenu.Count << "\n";
    file << "ESPMenu.Armor " << Config.ESPMenu.Armor << "\n";
    file << "ESPMenu.BRClass " << Config.ESPMenu.BRClass << "\n";
    file << "ESPMenu.Skeleton " << Config.ESPMenu.Skeleton << "\n";
    file << "ESPMenu.Vehicle " << Config.ESPMenu.Vehicle << "\n";
    file << "ESPMenu.VehicleHealth " << Config.ESPMenu.VehicleHealth << "\n";
    file << "ESPMenu.Alert " << Config.ESPMenu.Alert << "\n";
    file << "ESPMenu.GrenadeWarn " << Config.ESPMenu.GrenadeWarn << "\n";
    file << "ESPMenu.Crosshair " << Config.ESPMenu.Crosshair << "\n";
    file << "ESPMenu.Aimline " << Config.ESPMenu.Aimline << "\n";
    file << "ESPMenu.ShowFov " << Config.ESPMenu.ShowFov << "\n";
    file << "ESPMenu.Signal " << Config.ESPMenu.Signal << "\n";
    file << "ESPMenu.Target " << Config.ESPMenu.Target << "\n";
    file << "ESPMenu.BoxType " << Config.ESPMenu.BoxType << "\n";
    file << "ESPMenu.HealthPosition " << Config.ESPMenu.HealthPosition << "\n";
    file << "ESPMenu.CrosshairType " << Config.ESPMenu.CrosshairType << "\n";
    file << "ESPMenu.EspStyle " << Config.ESPMenu.EspStyle << "\n";

    // ============ AIM MENU ============
    file << "Aim.size " << Config.Aim.size << "\n";
    file << "Aim.AimAssistSize " << Config.Aim.AimAssistSize << "\n";
    file << "Aim.Aimbot360 " << Config.Aim.Aimbot360 << "\n";
    file << "Aim.AimSilent " << Config.Aim.AimSilent << "\n";
    file << "Aim.Target " << Config.Aim.Target << "\n";
    file << "Aim.Trigger " << Config.Aim.Trigger << "\n";
    file << "Aim.By " << Config.Aim.By << "\n";
    file << "Aim.Cross " << Config.Aim.Cross << "\n";
    file << "Aim.FpsLevel " << Config.Aim.FpsLevel << "\n";
    file << "Aim.FpsLevel1 " << Config.Aim.FpsLevel1 << "\n";
    file << "Aim.showFPSLevelSlider " << Config.Aim.showFPSLevelSlider << "\n";
    file << "Aim.FpsLevelUltra " << Config.Aim.FpsLevelUltra << "\n";
    file << "Aim.FpsLevelUltra1 " << Config.Aim.FpsLevelUltra1 << "\n";
    file << "Aim.showFPSLevelUltraSlider " << Config.Aim.showFPSLevelUltraSlider << "\n";

    // ============ EXTRA MENU ============
    file << "ExtraMenu.ClearDisplay " << Config.ExtraMenu.ClearDisplay << "\n";
    file << "ExtraMenu.ClearTerrain " << Config.ExtraMenu.ClearTerrain << "\n";
    file << "ExtraMenu.ResetGuest " << Config.ExtraMenu.ResetGuest << "\n";
    file << "ExtraMenu.Grap " << Config.ExtraMenu.Grap << "\n";
    file << "ExtraMenu.Grapss " << Config.ExtraMenu.Grapss << "\n";
    file << "ExtraMenu.Fps " << Config.ExtraMenu.Fps << "\n";
    file << "ExtraMenu.Frame " << Config.ExtraMenu.Frame << "\n";
    file << "ExtraMenu.SpeedhackX " << Config.ExtraMenu.SpeedhackX << "\n";
    file << "ExtraMenu.NoCrouch " << Config.ExtraMenu.NoCrouch << "\n";
    file << "ExtraMenu.NoWingsuit " << Config.ExtraMenu.NoWingsuit << "\n";
    file << "ExtraMenu.Kinetic " << Config.ExtraMenu.Kinetic << "\n";
    file << "ExtraMenu.Recoil " << Config.ExtraMenu.Recoil << "\n";
    file << "ExtraMenu.Spread " << Config.ExtraMenu.Spread << "\n";
    file << "ExtraMenu.Reload " << Config.ExtraMenu.Reload << "\n";
    file << "ExtraMenu.Scope " << Config.ExtraMenu.Scope << "\n";
    file << "ExtraMenu.Switch " << Config.ExtraMenu.Switch << "\n";
    file << "ExtraMenu.Shake " << Config.ExtraMenu.Shake << "\n";
    file << "ExtraMenu.Flash " << Config.ExtraMenu.Flash << "\n";
    file << "ExtraMenu.Rpd " << Config.ExtraMenu.Rpd << "\n";
    file << "ExtraMenu.Hit " << Config.ExtraMenu.Hit << "\n";
    file << "ExtraMenu.Fire " << Config.ExtraMenu.Fire << "\n";
    file << "ExtraMenu.Parachute " << Config.ExtraMenu.Parachute << "\n";
    file << "ExtraMenu.Diving " << Config.ExtraMenu.Diving << "\n";
    file << "ExtraMenu.WallHack " << Config.ExtraMenu.WallHack << "\n";
    file << "ExtraMenu.RedWallhack " << Config.ExtraMenu.RedWallhack << "\n";
    file << "ExtraMenu.Spectatex " << Config.ExtraMenu.Spectatex << "\n";
    file << "ExtraMenu.CamoTest " << Config.ExtraMenu.CamoTest << "\n";
    file << "ExtraMenu.CamoTestMode " << Config.ExtraMenu.CamoTestMode << "\n";
    file << "ExtraMenu.CameraPov " << Config.ExtraMenu.CameraPov << "\n";
    file << "ExtraMenu.CameraPovSize " << Config.ExtraMenu.CameraPovSize << "\n";
    file << "ExtraMenu.WalkUnderWater " << Config.ExtraMenu.WalkUnderWater << "\n";
    file << "ExtraMenu.HighFps " << Config.ExtraMenu.HighFps << "\n";
    file << "ExtraMenu.SmartReload " << Config.ExtraMenu.SmartReload << "\n";
    file << "ExtraMenu.NoSmoke " << Config.ExtraMenu.NoSmoke << "\n";
    file << "ExtraMenu.NoGravity " << Config.ExtraMenu.NoGravity << "\n";
    file << "ExtraMenu.NoGravityScale " << Config.ExtraMenu.NoGravityScale << "\n";
    file << "ExtraMenu.Blueprints " << Config.ExtraMenu.Blueprints << "\n";
    file << "ExtraMenu.Attachment " << Config.ExtraMenu.Attachment << "\n";
    file << "ExtraMenu.EnhanceFPS " << Config.ExtraMenu.EnhanceFPS << "\n";
    file << "ExtraMenu.LongSlide " << Config.ExtraMenu.LongSlide << "\n";
    file << "ExtraMenu.UnliSlide " << Config.ExtraMenu.UnliSlide << "\n";
    file << "ExtraMenu.UnliAmmo " << Config.ExtraMenu.UnliAmmo << "\n";
    file << "ExtraMenu.VehicleScale " << Config.ExtraMenu.VehicleScale << "\n";
    file << "ExtraMenu.g_HideFromRecord " << g_HideFromRecord << "\n";
    
    // ===== FEEDBACK SETTINGS =====
    file << "ExtraMenu.FeedbackMode " << Config.ExtraMenu.FeedbackMode << "\n";
    file << "ExtraMenu.Feedback " << Config.ExtraMenu.Feedback << "\n";
    file << "ExtraMenu.FeedbackInterval " << Config.ExtraMenu.FeedbackInterval << "\n";
    file << "ExtraMenu.FeedbackGameCount " << Config.ExtraMenu.FeedbackGameCount << "\n";
    file << "ExtraMenu.BlurScreenshot " << Config.ExtraMenu.BlurScreenshot << "\n";

    // ============ EXTERNAL VARIABLES ============
    file << "isJumpAdjustmentEnabled " << isJumpAdjustmentEnabled << "\n";
    file << "jumpHeightMultiplier " << jumpHeightMultiplier << "\n";
    file << "SnowB " << SnowB << "\n";
    file << "SnowBsize " << SnowBsize << "\n";
    file << "isSpeedHackEnabled " << isSpeedHackEnabled << "\n";
    file << "speedHackMultiplier " << speedHackMultiplier << "\n";
    file << "isExecute " << isExecute << "\n";
    file << "SlideRange " << SlideRange << "\n";
    file << "wallh " << wallh << "\n";
    file << "RedWallhackShow " << RedWallhackShow << "\n";
    file << "ClearDisplay " << ClearDisplay << "\n";
    file << "ShowFPS " << ShowFPS << "\n";

    // ============ MENU COLORS ============
    file << "menu0 " << menu[0] << "\n";
    file << "menu1 " << menu[1] << "\n";
    file << "menu2 " << menu[2] << "\n";

    // ============ COLORS ============
    file << "LinePLAYER_R " << Config.sColorsESPPLAYER.LinePLAYER[0] << "\n";
    file << "LinePLAYER_G " << Config.sColorsESPPLAYER.LinePLAYER[1] << "\n";
    file << "LinePLAYER_B " << Config.sColorsESPPLAYER.LinePLAYER[2] << "\n";
    file << "LinePLAYER_A " << Config.sColorsESPPLAYER.LinePLAYER[3] << "\n";
    file << "BoxPLAYER_R " << Config.sColorsESPPLAYER.BoxPLAYER[0] << "\n";
    file << "BoxPLAYER_G " << Config.sColorsESPPLAYER.BoxPLAYER[1] << "\n";
    file << "BoxPLAYER_B " << Config.sColorsESPPLAYER.BoxPLAYER[2] << "\n";
    file << "BoxPLAYER_A " << Config.sColorsESPPLAYER.BoxPLAYER[3] << "\n";
    file << "NamePLAYER_R " << Config.sColorsESPPLAYER.NamePLAYER[0] << "\n";
    file << "NamePLAYER_G " << Config.sColorsESPPLAYER.NamePLAYER[1] << "\n";
    file << "NamePLAYER_B " << Config.sColorsESPPLAYER.NamePLAYER[2] << "\n";
    file << "NamePLAYER_A " << Config.sColorsESPPLAYER.NamePLAYER[3] << "\n";
    file << "DistancePLAYER_R " << Config.sColorsESPPLAYER.DistancePLAYER[0] << "\n";
    file << "DistancePLAYER_G " << Config.sColorsESPPLAYER.DistancePLAYER[1] << "\n";
    file << "DistancePLAYER_B " << Config.sColorsESPPLAYER.DistancePLAYER[2] << "\n";
    file << "DistancePLAYER_A " << Config.sColorsESPPLAYER.DistancePLAYER[3] << "\n";
    file << "HealthPLAYER_R " << Config.sColorsESPPLAYER.HealthPLAYER[0] << "\n";
    file << "HealthPLAYER_G " << Config.sColorsESPPLAYER.HealthPLAYER[1] << "\n";
    file << "HealthPLAYER_B " << Config.sColorsESPPLAYER.HealthPLAYER[2] << "\n";
    file << "HealthPLAYER_A " << Config.sColorsESPPLAYER.HealthPLAYER[3] << "\n";
    file << "SkeletonPLAYER_R " << Config.sColorsESPPLAYER.SkeletonPLAYER[0] << "\n";
    file << "SkeletonPLAYER_G " << Config.sColorsESPPLAYER.SkeletonPLAYER[1] << "\n";
    file << "SkeletonPLAYER_B " << Config.sColorsESPPLAYER.SkeletonPLAYER[2] << "\n";
    file << "SkeletonPLAYER_A " << Config.sColorsESPPLAYER.SkeletonPLAYER[3] << "\n";

    // Bot Colors
    file << "LineBOT_R " << Config.sColorsESPBOT.LineBOT[0] << "\n";
    file << "LineBOT_G " << Config.sColorsESPBOT.LineBOT[1] << "\n";
    file << "LineBOT_B " << Config.sColorsESPBOT.LineBOT[2] << "\n";
    file << "LineBOT_A " << Config.sColorsESPBOT.LineBOT[3] << "\n";
    file << "BoxBOT_R " << Config.sColorsESPBOT.BoxBOT[0] << "\n";
    file << "BoxBOT_G " << Config.sColorsESPBOT.BoxBOT[1] << "\n";
    file << "BoxBOT_B " << Config.sColorsESPBOT.BoxBOT[2] << "\n";
    file << "BoxBOT_A " << Config.sColorsESPBOT.BoxBOT[3] << "\n";
    file << "NameBOT_R " << Config.sColorsESPBOT.NameBOT[0] << "\n";
    file << "NameBOT_G " << Config.sColorsESPBOT.NameBOT[1] << "\n";
    file << "NameBOT_B " << Config.sColorsESPBOT.NameBOT[2] << "\n";
    file << "NameBOT_A " << Config.sColorsESPBOT.NameBOT[3] << "\n";
    file << "HealthBOT_R " << Config.sColorsESPBOT.HealthBOT[0] << "\n";
    file << "HealthBOT_G " << Config.sColorsESPBOT.HealthBOT[1] << "\n";
    file << "HealthBOT_B " << Config.sColorsESPBOT.HealthBOT[2] << "\n";
    file << "HealthBOT_A " << Config.sColorsESPBOT.HealthBOT[3] << "\n";
    file << "DistanceBOT_R " << Config.sColorsESPBOT.DistanceBOT[0] << "\n";
    file << "DistanceBOT_G " << Config.sColorsESPBOT.DistanceBOT[1] << "\n";
    file << "DistanceBOT_B " << Config.sColorsESPBOT.DistanceBOT[2] << "\n";
    file << "DistanceBOT_A " << Config.sColorsESPBOT.DistanceBOT[3] << "\n";
    file << "SkeletonBOT_R " << Config.sColorsESPBOT.SkeletonBOT[0] << "\n";
    file << "SkeletonBOT_G " << Config.sColorsESPBOT.SkeletonBOT[1] << "\n";
    file << "SkeletonBOT_B " << Config.sColorsESPBOT.SkeletonBOT[2] << "\n";
    file << "SkeletonBOT_A " << Config.sColorsESPBOT.SkeletonBOT[3] << "\n";

    // Other Colors
    file << "PovOTHERS_R " << Config.sColorsESPOTHERS.PovOTHERS[0] << "\n";
    file << "PovOTHERS_G " << Config.sColorsESPOTHERS.PovOTHERS[1] << "\n";
    file << "PovOTHERS_B " << Config.sColorsESPOTHERS.PovOTHERS[2] << "\n";
    file << "PovOTHERS_A " << Config.sColorsESPOTHERS.PovOTHERS[3] << "\n";

    // ============ OTHER ============
    file << "Bline " << Config.Bline << "\n";
    file << "Pline " << Config.Pline << "\n";
    file << "TeleportEnemy " << Config.TeleportEnemy << "\n";
    file << "UnlimitedAmmo " << Config.UnlimitedAmmo << "\n";

    file.close();
}

#endif // CONFIGMANAGER_H

