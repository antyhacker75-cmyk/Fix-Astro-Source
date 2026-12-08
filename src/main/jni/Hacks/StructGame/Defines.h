#pragma once

#define m_UNITYLIB "libunity.so"
#define m_ANOGSLIB "libanogs.so"

#define SLEEP_TIME 1000LL / 60LL
uintptr_t m_unity;

uintptr_t libs;
uintptr_t Class_Pawn_get_AimRotation;
uintptr_t Class_Component_get_gameObject;
uintptr_t Class_Transform_get_position;
uintptr_t Class_Transform_set_position;
uintptr_t Class_Transform_set_localPosition;
uintptr_t Class_Transform_get_eulerAngles;
uintptr_t Class_Gameplay_get_MatchGame;
uintptr_t Class_Gameplay_get_LocalPawn;
uintptr_t Class_Pawn_get_IsFiring;
uintptr_t Class_Pawn_IsAiming;
uintptr_t Class_Pawn_get_TriggerQuickKnife;
uintptr_t Class_Pawn_set_AimRotation;
uintptr_t Class_Pawn_get_MapShowRotation;
uintptr_t Class_MatchGame_get_DroppedPickUpMgr;

uintptr_t Class_PlayerInfo_m_VestValue;
uintptr_t Class_PlayerInfo_m_VestMaxValue;
uintptr_t Class_Pawn_get_LastPawnPos;
uintptr_t Class_Pawn_get_HeadPosition;
uintptr_t Class_Pawn_get_PlayerName;
uintptr_t Class_Pawn_get_TeamSeatId;
uintptr_t Class_Pawn_get_TeamId;          // NEW in dump - added
uintptr_t PlayerVisibleC;

//=========={ ImGui Rqd }============
uintptr_t Class_Input_GetTouch;
uintptr_t Class_Input_get_touchSupported;
uintptr_t Class_Input_get_touchCount;
uintptr_t Class_Input_get_mousePosition;
uintptr_t Screen_get_width;
uintptr_t Screen_get_height;
uintptr_t Screen_get_dpi;

//=========={ FIELDS }================
uintptr_t Class_Pawn_m_PlayerInfo;
uintptr_t Class_PlayerInfo_m_IsPlayerDead;
uintptr_t Class_PlayerInfo_m_NickName;
uintptr_t Class_AttackableTarget_m_AttackableInfo;
uintptr_t Class_AttackableTarget_m_Health;
uintptr_t Class_AttackableTarget_m_MaxHealth;
uintptr_t Class_Pawn_CheckVisible;
uintptr_t Class_AttackableTarget_m_ExtraHealth;
uintptr_t Class_AttackableTarget_m_MaxExtraHealth;
uintptr_t Class_Pawn_m_IsBot;
uintptr_t Class_Pawn_m_IsAlive;
uintptr_t Class_Pawn_IsFadeOut;
uintptr_t Class_Pawn_m_Mesh;
uintptr_t Class_Pawn_m_HeadBone;
uintptr_t Class_BaseGame_EnemyPawns;
uintptr_t Class_Pawn_bDiedRespawn;
uintptr_t Class_Pawn_m_LastFireWeaponName;
uintptr_t Class_PhysicsVehicle_vehicleType;
uintptr_t Class_PhysicsVehicle_get_Health;
uintptr_t Class_BaseGame_m_AllVehicles;
uintptr_t Class_Transform_set_localScale;

uintptr_t Class_PlayerInfo_m_ProfessionChipID;

uintptr_t Class_Physics_Raycast;

//-- Esp Items
uintptr_t Class_LethalAndTacticalConfConfig_MarkOfName;
uintptr_t Class_BRDroppedPickUpNormal_mThrowConf;
uintptr_t Class_BRDroppedPickUpMgr_mNormalItemEntityDic;              // OLD name - kept
uintptr_t Class_OpenWorldDroppedPickUpMgr_mNormalItemEntityDic;       // NEW name in dump - added
uintptr_t Class_BRDroppedPickUpNormal_ItemConfigType;
uintptr_t Class_BRDroppedPickUpNormal_mWeaponConf;
uintptr_t Class_WeaponConfConfig_LOCID_Name;
uintptr_t Class_LethalAndTacticalConfConfig_LOCID_Name;

// -------- UPDATED OFFSETS (from new dump) --------
uintptr_t api1  = 0x5307FDC; // Input_get_touchCount           // updated from 0x5057E08
uintptr_t api2  = 0x5307FEC; // Input_GetTouch                 // updated from 0x5057E18
uintptr_t api3  = 0x5307994; // Input_get_mousePosition        // updated from 0x50577C0
uintptr_t api4  = 0x530005C; // Screen_get_width               // updated from 0x50504BC
uintptr_t api5  = 0x53000C0; // Screen_get_height              // updated from 0x5050520
uintptr_t api6  = 0x5339A00; // Screen_get_dpi                 // updated from 0x5087930
uintptr_t api7  = 0x52D5CDC; // Camera_get_main                // updated from 0x5024010
uintptr_t api8  = 0x52D5820; // Camera_WorldToScreenPoint      // updated from 0x5023B54
uintptr_t api9  = 0x52DAEC4; // Component_get_transform        // updated from 0x50291B0
uintptr_t api10 = 0x532DF40; // Transform_get_position         // updated from 0x507C19C
uintptr_t api11 = 0x801191C; // Gameplay_get_MatchGame         // updated from 0x8569B10
uintptr_t api12 = 0x8012814; // Gameplay_get_LocalPawn         // updated from 0x856AA08
uintptr_t api13 = 0x5379778; // Pawn_get_IsFiring              // updated from 0x51A8A38
uintptr_t api14 = 0x5386048; // Pawn_set_AimRotation           // updated from 0x51B42E4
uintptr_t api15 = 0x536BAE0; // Pawn_IsAiming                  // updated from 0x519BB10
uintptr_t api16 = 0x8015B84; // Pawn_get_LocalOrViewTargetPlayerInfo // updated from 0x856DD28
uintptr_t api17 = 0x538AABC; // Pawn_get_LastPawnPos           // updated from 0x51B8D30
uintptr_t api18 = 0x538A478; // Pawn_get_HeadPosition          // updated from 0x51B86EC
uintptr_t api19 = 0x538A968; // Pawn_get_PlayerName            // updated from 0x51B8BDC
uintptr_t api20 = 0x538A780; // Pawn_get_TeamSeatId            // updated from 0x51B89F4
uintptr_t api21 = 0x53080D4; // Input_get_touchSupported       // updated from 0x5057F00
uintptr_t api22 = 0x535BE4C; // Pawn_get_CurrentWeapon         // updated from 0x518BEA8
uintptr_t api23 = 0x54A25F8; // Weapon_GetWeaponId             // updated from 0x51199AC
uintptr_t api31 = 0x538A758; // Pawn_get_TeamId                // NEW in dump

//-- Room Info (kept from old file - NOT in new dump - need manually find)
uintptr_t api24 = 0x5C1;     // private bool m_IsBot;        // not in new dump - need manually find (dup of Class_Pawn_m_IsBot)
uintptr_t api25 = 0x550;     // protected bool m_IsAlive;    // not in new dump - need manually find
uintptr_t api26 = 0x1C4;     // public int LadderLevel;      // not in new dump - need manually find
uintptr_t api27 = 0x1C0;     // private int m_LadderScore;   // not in new dump - need manually find
uintptr_t api28 = 0x374;     // private int m_Level;         // not in new dump - need manually find
uintptr_t api29 = 0x310;     // protected int m_KillEnemyCount; // not in new dump - need manually find
uintptr_t api30 = 0x318;     // protected int m_DeathCount;  // not in new dump - need manually find
uintptr_t api31_assistcount = 0x328; // protected uint m_AssistCount; // not in new dump - need manually find
                             // NOTE: old file used name "api31" here for m_AssistCount,
                             //       renamed to api31_assistcount to avoid clash with new TeamId api31

void UpdateAllOffset(){
// ======== API macros ========
#define Class_Input_get_touchCount (m_unity + api1)   // updated from 0x5057E08
#define Class_Input_GetTouch (m_unity + api2)         // updated from 0x5057E18
#define Class_Input_get_mousePosition (m_unity + api3)// updated from 0x50577C0
#define Class_Screen_get_width (m_unity + api4)       // updated from 0x50504BC
#define Class_Screen_get_height (m_unity + api5)      // updated from 0x5050520
#define Class_Screen_get_dpi (m_unity + api6)         // updated from 0x5087930
#define Class_Camera_get_main (m_unity + api7)        // updated from 0x5024010
#define Class_Camera_WorldToScreenPoint (m_unity + api8) // updated from 0x5023B54
#define Class_Component_get_transform (m_unity + api9)// updated from 0x50291B0
#define Class_Transform_get_position (m_unity + api10)// updated from 0x507C19C
#define Class_Gameplay_get_MatchGame (m_unity + api11)// updated from 0x8569B10
#define Class_Gameplay_get_LocalPawn (m_unity + api12)// updated from 0x856AA08
#define Class_Pawn_get_IsFiring (m_unity + api13)     // updated from 0x51A8A38
#define Class_Pawn_set_AimRotation (m_unity + api14)  // updated from 0x51B42E4
#define Class_Pawn_IsAiming (m_unity + api15)         // updated from 0x519BB10
#define Class_Pawn_get_LocalOrViewTargetPlayerInfo (m_unity + api16) // updated from 0x856DD28
#define Class_Pawn_get_LastPawnPos (m_unity + api17)  // updated from 0x51B8D30
#define Class_Pawn_get_HeadPosition (m_unity + api18) // updated from 0x51B86EC
#define Class_Pawn_get_PlayerName (m_unity + api19)   // updated from 0x51B8BDC
#define Class_Pawn_get_TeamSeatId (m_unity + api20)   // updated from 0x51B89F4
#define Class_Pawn_get_TeamId (m_unity + api31)       // NEW in dump
#define Class_Input_get_touchSupported (m_unity + api21) // updated from 0x5057F00

// ======== Field offsets ========
#define Class_Pawn_m_PlayerInfo (0x5C8)               // updated from 0x5C0
#define Class_Pawn_m_IsBot (0x5C1)                    // updated from 0x5B9
#define Class_Pawn_m_IsAlive (0x550)                  // updated from 0x548
#define Class_Pawn_IsFadeOut (0x5C8)                  // updated from 0x5B8
#define Class_Pawn_m_Mesh (0x630)                     // updated from 0x628
#define Class_Pawn_m_HeadBone (0x310)                 // updated from 0x308
#define Class_PlayerInfo_m_NickName (0x158)           // updated from 0x160
#define Class_AttackableTarget_m_AttackableInfo (0x78)// unchanged
#define Class_AttackableTarget_m_Health (0x34)        // unchanged
#define Class_AttackableTarget_m_MaxHealth (0x38)     // unchanged

// Bone offsets (not in new dump - need manually find)
#define Class_Pawn_m_SpineBone (0x1E18)               // not in new dump - need manually find
#define Class_Pawn_m_NeckBone (0x1E20)                // not in new dump - need manually find
#define Class_Pawn_m_HipsBone (0x1E28)                // not in new dump - need manually find
#define Class_Pawn_m_LeftAnkleBone (0x1E30)           // not in new dump - need manually find
#define Class_Pawn_m_RightAnkleBone (0x1E38)          // not in new dump - need manually find

#define Class_MatchGame_get_DroppedPickUpMgr (m_unity + 0x5BDC4C8) // updated from 0x5914C74
#define Pawn_get_CurrentWeapon (m_unity + api22)      // updated from 0x518BEA8
#define Weapon_GetWeaponId (m_unity + api23)          // updated from 0x51199AC

#define Class_Transform_set_localScale (m_unity + 0x534EF70) // updated from 0x509C8F4
#define Class_PhysicsVehicle__vehicleType (0x18C)     // not in new dump - need manually find
#define Class_BaseGame__m_AllVehicles (0x1A0)         // not in new dump - need manually find
#define Class_PhysicsVehicle_get_Health (m_unity + 0x670D60C) // not in new dump - need manually find

#define Class_Transform_set_position (m_unity + 0x52D22E4)     // updated from 0x50206AC
#define Class_Transform_set_localPosition (m_unity + 0x532CAA8) // updated from 0x507AD40
#define Class_Time_set_timeScale (m_unity + 0x534D984)         // updated from 0x509B320
#define Class_Time_get_timeScale (m_unity + 0x52D2370)         // updated from 0x5020738

// Weapon fire components (not in new dump - need manually find)
#define Class_Weapon_m_FireComponents (0x00)          // not in new dump - need manually find
#define Class_FireComponentArray_m_CurrentComponent (0x00) // not in new dump - need manually find
#define Class_WeaponFireComponent_m_ClipAmmoCount (0xA8)   // not in new dump - need manually find
#define Class_WeaponFireComponent_m_CarriedAmmoCount (0xAC)// not in new dump - need manually find
#define Class_WeaponFireComponent_m_BaseClipAmmoCount (0x00)// not in new dump - need manually find

#define Class_BaseGame_EnemyPawns (0x178)             // unchanged
#define Class_BaseGame_m_World (0x150)                // unchanged
#define Class_BaseWorld_m_ActorList (0x40)            // unchanged

#define Class_PlayerInfo_m_ProfessionChipID 0x208     // unchanged
#define Class_PlayerInfo_m_PreProfessionChipID 0x20C  // not in new dump - need manually find
#define Class_PlayerInfo_ChipSkinID 0x410             // not in new dump - need manually find
#define Class_BRProfessionChipConfig_ItemID 0x24      // not in new dump - need manually find

#define Class_PlayerInfo_m_VestValue (0x5E8)          // updated from 0x5F8
#define Class_PlayerInfo_m_VestMaxValue (0x414)       // updated from 0x5FC

#define Class_Physics_Raycast (m_unity + 0x714AE54)   // not in new dump - need manually find

//-- ESP Items
#define Class_BRDroppedPickUpNormal_ItemConfigType (0xB0) // not in new dump - need manually find
#define Class_BRDroppedPickUpNormal_mThrowConf (0xE8)     // unchanged
#define Class_BRDroppedPickUpNormal_mWeaponConf (0xE0)    // not in new dump - need manually find
#define Class_BRDroppedPickUpNormal_mDroppedPickUpConfig (0xD8) // not in new dump - need manually find
#define Class_DroppedPickUpConfig_configID (0x90)         // not in new dump - need manually find
#define Class_BRDroppedPickUpMgr_mNormalItemEntityDic (0x118)          // OLD name - kept (same value)
#define Class_OpenWorldDroppedPickUpMgr_mNormalItemEntityDic (0x118)   // NEW name in dump - renamed from BRDroppedPickUpMgr_mNormalItemEntityDic
#define Class_WeaponConfConfig_LOCID_Name (0x68)          // not in new dump - need manually find
#define Class_LethalAndTacticalConfConfig_LOCID_Name (0x68) // not in new dump - need manually find
#define Class_LethalAndTacticalConfConfig_MarkOfName (0x50) // unchanged

// (Optional) additional field from new dump
#define m_IsInEM3Eye (0x188) // not in new dump - need manually find
}

// -------- helper functions (unchanged) --------
bool get_touchSupported(void *instance) {
    return reinterpret_cast<bool(__fastcall *)(void *)>(Class_Input_get_touchSupported)(instance);
}

int get_touchCount() {
    return reinterpret_cast<int(__fastcall *)()>(Class_Input_get_touchCount)();
}

Vector3 get_mousePosition(void *instance) {
    return reinterpret_cast<Vector3(__fastcall *)(void *)>(Class_Input_get_mousePosition)(instance);
}

int get_width() {
    return reinterpret_cast<int(__fastcall *)()>(Class_Screen_get_width)();
}

int get_height() {
    return reinterpret_cast<int(__fastcall *)()>(Class_Screen_get_height)();
}

int get_dpi() {
    return reinterpret_cast<int(__fastcall *)()>(Class_Screen_get_dpi)();
}
