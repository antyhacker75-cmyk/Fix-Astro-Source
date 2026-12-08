#pragma once
#include "../ImGui/imgui.h"
#include "Keyboard.h"
#include <string>
#include <algorithm>
#include <map>
#include <vector>
#include <cmath>
#include <functional>
#include "../ImGui/imgui_settings.h"
#include "../ImGui/custom_widgets.hpp"

#include "../Skin/Fields.h"
#include "../Skin/Thread.h"
#include "../Skin/Camo.h"

// ============ USER TYPE EXTERNS ============
extern std::string userType;        // Internal code: CODMPREM, CODMFREE, CODMTEST
extern std::string userTypeDisplay; // Display text: PREMIUM USER, FREE USER, BETA USER
// ============ END USER TYPE EXTERNS ============

extern float menu[4];
extern char searchQuery[256];
extern bool showKeyboard;
extern ImFont* F50;
extern ImFont* F107;  // FontAwesome font
extern JavaVM* jvm;   // JavaVM for JNI calls
namespace font {
    extern ImFont* inter_semibold;
}

const int MIN_SEARCH_LENGTH = 3;
static int skinSubTab = 0;
static float cursorBlinkTimer = 0.0f;
static bool cursorVisible = true;
static std::string activeInputID = "";

// ============ FREE USER RESTRICTION DIALOG ============
bool showRestrictionDialog = false;
std::string restrictedFeatureName = "";
float dialogTimer = 0.0f;
bool dialogVisible = false;

// ============ USER TYPE CHECK FUNCTIONS ============
bool IsUserFree() {
    return (userType == "CODMFREE" || userTypeDisplay == "FREE USER");
}

bool IsUserPremium() {
    return (userType == "CODMPREM" || userTypeDisplay == "PREMIUM USER");
}

bool IsUserBeta() {
    return (userType == "CODMTEST" || userTypeDisplay == "BETA USER");
}

bool CanAccessPremiumFeatures() {
    return !IsUserFree();
}
// ============ END USER TYPE CHECK FUNCTIONS ============

void ShowRestrictionDialog(const std::string& featureName) {
    restrictedFeatureName = featureName;
    showRestrictionDialog = true;
    dialogVisible = true;
    dialogTimer = 0.0f;
}

// ============ OPEN TELEGRAM LINK FUNCTION ============
void OpenTelegramLink() {
    JNIEnv* env = nullptr;
    jvm->AttachCurrentThread(&env, nullptr);
    
    if (env) {
        // Get the current activity/context
        jclass activityThreadClass = env->FindClass("android/app/ActivityThread");
        jmethodID currentActivityThreadMethod = env->GetStaticMethodID(activityThreadClass, "currentActivityThread", "()Landroid/app/ActivityThread;");
        jobject currentActivityThread = env->CallStaticObjectMethod(activityThreadClass, currentActivityThreadMethod);
        
        jmethodID getApplicationMethod = env->GetMethodID(activityThreadClass, "getApplication", "()Landroid/app/Application;");
        jobject context = env->CallObjectMethod(currentActivityThread, getApplicationMethod);
        
        // Create intent to open URL
        jclass uriClass = env->FindClass("android/net/Uri");
        jmethodID parseMethod = env->GetStaticMethodID(uriClass, "parse", "(Ljava/lang/String;)Landroid/net/Uri;");
        jstring urlString = env->NewStringUTF("https://t.me/starzone_modz/3");
        jobject uri = env->CallStaticObjectMethod(uriClass, parseMethod, urlString);
        
        jclass intentClass = env->FindClass("android/content/Intent");
        jmethodID intentConstructor = env->GetMethodID(intentClass, "<init>", "(Ljava/lang/String;Landroid/net/Uri;)V");
        jstring actionView = env->NewStringUTF("android.intent.action.VIEW");
        jobject intent = env->NewObject(intentClass, intentConstructor, actionView, uri);
        
        // Add FLAG_ACTIVITY_NEW_TASK
        jmethodID addFlagsMethod = env->GetMethodID(intentClass, "addFlags", "(I)Landroid/content/Intent;");
        jint flagNewTask = 0x10000000; // FLAG_ACTIVITY_NEW_TASK
        intent = env->CallObjectMethod(intent, addFlagsMethod, flagNewTask);
        
        // Start activity
        jclass contextClass = env->FindClass("android/content/Context");
        jmethodID startActivityMethod = env->GetMethodID(contextClass, "startActivity", "(Landroid/content/Intent;)V");
        env->CallVoidMethod(context, startActivityMethod, intent);
        
        // Clean up
        env->DeleteLocalRef(uriClass);
        env->DeleteLocalRef(urlString);
        env->DeleteLocalRef(uri);
        env->DeleteLocalRef(intentClass);
        env->DeleteLocalRef(actionView);
        env->DeleteLocalRef(intent);
        env->DeleteLocalRef(contextClass);
        env->DeleteLocalRef(activityThreadClass);
        env->DeleteLocalRef(currentActivityThread);
        env->DeleteLocalRef(context);
    }
    
    jvm->DetachCurrentThread();
}
// ============ END OPEN TELEGRAM LINK FUNCTION ============

// ============ END FREE USER RESTRICTION DIALOG ============

std::string ToLower(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

struct checkbox_state
{
    ImVec4 background, circle, text, box;
    float slow_circle;
};

enum class SkinTier {
    None,
    Mythic,
    Legendary,
    Epic,
    Common
};

static SkinTier DetectSkinTier(const std::string& rawName) {
    if (rawName.find("[M]") != std::string::npos || rawName.find("[MYTHIC]") != std::string::npos) return SkinTier::Mythic;
    if (rawName.find("[L]") != std::string::npos || rawName.find("[LEGENDARY]") != std::string::npos) return SkinTier::Legendary;
    if (rawName.find("[E]") != std::string::npos || rawName.find("[EPIC]") != std::string::npos) return SkinTier::Epic;
    if (rawName.find("[C]") != std::string::npos || rawName.find("[COMMON]") != std::string::npos) return SkinTier::Common;
    return SkinTier::None;
}

static std::string StripTierTag(const std::string& rawName) {
    std::string out = rawName;
    const char* tags[] = {"[MYTHIC]", "[LEGENDARY]", "[EPIC]", "[COMMON]", "[M]", "[L]", "[E]", "[C]"};
    for (const char* tag : tags) {
        const std::string t(tag);
        size_t pos = out.find(t);
        if (pos != std::string::npos) {
            out.erase(pos, t.length());
            while (!out.empty() && out.front() == ' ')
                out.erase(out.begin());
            while (!out.empty() && out.back() == ' ')
                out.pop_back();
            break;
        }
    }
    return out;
}

std::string GetBaseWeaponName(const std::string& fullName) {
    size_t dashPos = fullName.find(" - ");
    if (dashPos == std::string::npos) return fullName;
    std::string base = fullName.substr(0, dashPos);
    size_t tagEnd = base.find("] ");
    if (tagEnd != std::string::npos && tagEnd + 2 < base.length())
        base = base.substr(tagEnd + 2);
    return base;
}

namespace ImGui {
bool AstralInput(const char* label, char* buf, size_t buf_size, const ImVec2& size = ImVec2(0, 0)) {
    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    ImGuiIO& io = g.IO;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);

    ImVec2 pos = window->DC.CursorPos;
    ImVec2 inputSize = size;
    if (inputSize.x <= 0.0f)
        inputSize.x = GetContentRegionAvail().x;
    if (inputSize.y <= 0.0f)
        inputSize.y = 50.0f;

    ImRect bb(pos, ImVec2(pos.x + inputSize.x, pos.y + inputSize.y));
    ItemSize(bb, style.FramePadding.y);
    if (!ItemAdd(bb, id))
        return false;

    bool hovered, held;
    ButtonBehavior(bb, id, &hovered, &held);
    bool clicked = hovered && IsMouseClicked(0);
    bool isActive = (g.ActiveId == id);

    if (clicked) {
        SetActiveID(id, window);
        SetFocusID(id, window);
        FocusWindow(window);
        activeInputID = label;
    }

    if (isActive) {
        cursorBlinkTimer += io.DeltaTime;
        if (cursorBlinkTimer >= 1.0f) {
            cursorBlinkTimer = 0.0f;
            cursorVisible = !cursorVisible;
        }
    } else {
        cursorBlinkTimer = 0.0f;
        cursorVisible = true;
    }

    ImU32 bgColor = GetColorU32(isActive ? c::elements::background_hovered : hovered ? c::button::background_hovered : c::widget::background);
    ImU32 borderColor = GetColorU32(isActive ? c::accent : c::button::outline);

    ImDrawList* draw_list = window->DrawList;

    draw_list->AddRectFilled(bb.Min, bb.Max, bgColor, 4.0f);
    draw_list->AddRect(bb.Min, bb.Max, borderColor, 4.0f, 0, 1.0f);

    std::string text = buf;
    ImVec2 textPos = ImVec2(bb.Min.x + 15.0f, bb.Min.y + (inputSize.y - GetFontSize()) * 0.5f);

    PushClipRect(ImVec2(bb.Min.x + 10.0f, bb.Min.y), ImVec2(bb.Max.x - 10.0f, bb.Max.y), true);

    if (text.empty() && !isActive) {
        ImVec4 hintColor = c::text::text_hov;
        hintColor.w *= 0.70f;
        draw_list->AddText(textPos, GetColorU32(hintColor), "Type here...");
    } else {
        draw_list->AddText(textPos, GetColorU32(c::text::text_active), text.c_str());

        if (isActive && cursorVisible) {
            ImVec2 textSize = CalcTextSize(text.c_str());
            float cursorX = textPos.x + textSize.x + 2.0f;
            float cursorY1 = textPos.y;
            float cursorY2 = textPos.y + GetFontSize();
            draw_list->AddLine(ImVec2(cursorX, cursorY1), ImVec2(cursorX, cursorY2),
                               GetColorU32(c::text::text_active), 2.0f);
        }
    }

    PopClipRect();

    if (isActive) {
        float animProgress = fmod(cursorBlinkTimer, 1.0f);
        float lineWidth = bb.GetWidth() * 0.3f;
        float lineStart = bb.Min.x + (bb.GetWidth() - lineWidth) * 0.5f;
        float lineEnd = lineStart + lineWidth;

        float alpha = 1.0f - animProgress;
        if (animProgress > 0.5f) {
            alpha = (1.0f - animProgress) * 2.0f;
        } else {
            alpha = animProgress * 2.0f;
        }

        ImVec4 lineColorF = c::accent;
        lineColorF.w = alpha;
        ImU32 lineColor = GetColorU32(lineColorF);
        draw_list->AddLine(ImVec2(lineStart, bb.Max.y - 2.0f),
                           ImVec2(lineEnd, bb.Max.y - 2.0f),
                           lineColor, 3.0f);
    }

    return false;
}

    bool CheckboxFullWidth(const char* label, bool* v)
    {
        return custom::Checkbox(label, v);
    }
}

static bool DrawTieredSkinCheckbox(const char* label, bool* value, std::function<void()> applySkin = nullptr, bool isRestrictedFeature = false) {
    if (!value) return false;

    std::string rawLabel = label;
    const SkinTier tier = DetectSkinTier(rawLabel);
    const std::string cleanLabel = StripTierTag(rawLabel);
    
    ImGui::PushID(label);
    
    // ============ CHECK IF FEATURE IS RESTRICTED FOR FREE USER ============
    bool isFreeUser = IsUserFree();
    bool featureLocked = isRestrictedFeature && isFreeUser;
    
    const bool pressed = custom::Checkbox("##skin_checkbox", value);
    
    // ============ HANDLE RESTRICTED FEATURE CLICK ============
    if (pressed && featureLocked) {
        // Show restriction dialog
        ShowRestrictionDialog(cleanLabel);
        // Revert the checkbox state
        *value = false;
    }
    // ============ END HANDLE RESTRICTED FEATURE CLICK ============
    
    if (pressed && applySkin && !featureLocked) {
        applySkin(); 
    }
    
    const bool hovered = ImGui::IsItemHovered();
    const ImVec2 rowMin = ImGui::GetItemRectMin();
    const ImVec2 rowMax = ImGui::GetItemRectMax();
    const float su = c::scale * c::widget_scale;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImFont* labelFont = font::inter_semibold ? font::inter_semibold : ImGui::GetFont();
    const float labelSize = labelFont->FontSize * 0.84f;

    float currentX = rowMin.x + 35.0f * su; 

    // ============ DRAW LOCK ICON USING F107 (FONTAWESOME) ============
    if (featureLocked) {
        ImU32 lockColor = IM_COL32(255, 215, 0, 200);
        const char* lockIcon = "\xef\x80\xa3"; // FontAwesome lock icon in hex
        // Use F107 which contains FontAwesome glyphs
        ImFont* faFont = F107 ? F107 : ImGui::GetFont();
        const ImVec2 lockSize = faFont->CalcTextSizeA(labelSize, FLT_MAX, 0.0f, lockIcon);
        const float lockY = rowMin.y + (rowMax.y - rowMin.y - lockSize.y) * 0.5f;
        dl->AddText(faFont, labelSize, ImVec2(currentX, lockY), lockColor, lockIcon);
        currentX += lockSize.x + (4.0f * su);
    }
    // ============ END DRAW LOCK ICON ============

    if (tier != SkinTier::None) {
        const char* badgeText = "";
        ImU32 badgeBg = IM_COL32(34, 46, 41, 170);
        ImU32 badgeFg = IM_COL32(210, 226, 218, 245);

        if (tier == SkinTier::Mythic) {
            badgeText = "MYTHIC";
            badgeBg = IM_COL32(145, 30, 34, 190);
            badgeFg = IM_COL32(255, 184, 184, 250);
        } else if (tier == SkinTier::Legendary) {
            badgeText = "LEGENDARY";
            badgeBg = IM_COL32(137, 79, 16, 190);
            badgeFg = IM_COL32(255, 217, 151, 250);
        } else if (tier == SkinTier::Epic) {
            badgeText = "EPIC";
            badgeBg = IM_COL32(90, 52, 150, 190);
            badgeFg = IM_COL32(227, 196, 255, 250);
        } else if (tier == SkinTier::Common) {
            badgeText = "COMMON";
            badgeBg = IM_COL32(23, 74, 40, 200);     
            badgeFg = IM_COL32(74, 222, 128, 255);    
        }
        
        const ImVec2 badgeTextSize = labelFont->CalcTextSizeA(labelSize, FLT_MAX, 0.0f, badgeText);
        const float badgePadX = 6.0f * su;
        const float badgePadY = 2.0f * su;
        const float badgeH = badgeTextSize.y + (badgePadY * 2.0f);
        const float badgeW = badgeTextSize.x + (badgePadX * 2.0f);

        const ImVec2 badgeMin(currentX, rowMin.y + (rowMax.y - rowMin.y - badgeH) * 0.5f);
        const ImVec2 badgeMax(badgeMin.x + badgeW, badgeMin.y + badgeH);

        dl->AddRectFilled(badgeMin, badgeMax, badgeBg, 4.0f * su);
        dl->AddText(labelFont, labelSize, ImVec2(badgeMin.x + badgePadX, badgeMin.y + badgePadY), badgeFg, badgeText);

        currentX += badgeW + (6.0f * su); 
    }
    
    const ImVec2 nameSize = labelFont->CalcTextSizeA(labelSize, FLT_MAX, 0.0f, cleanLabel.c_str());
    const float nameY = rowMin.y + (rowMax.y - rowMin.y - nameSize.y) * 0.5f;
    
    // ============ CHANGE TEXT COLOR FOR LOCKED ITEMS ============
    ImU32 textColor = featureLocked ? IM_COL32(180, 180, 180, 200) : (hovered ? IM_COL32(240, 232, 248, 255) : IM_COL32(236, 240, 246, 255));
    dl->AddText(
        labelFont,
        labelSize,
        ImVec2(currentX, nameY),
        textColor,
        cleanLabel.c_str()
    );
    // ============ END CHANGE TEXT COLOR ============
    
    ImGui::PopID();
    return pressed;
}

static bool SkinCheckbox(const char* label, bool* value, std::function<void()> applySkin = nullptr, bool isRestrictedFeature = false) {
    return DrawTieredSkinCheckbox(label, value, applySkin, isRestrictedFeature);
}

static bool WeaponSkinCheckbox(const char* label, bool* value, std::function<void()> applySkin = nullptr) {
    return DrawTieredSkinCheckbox(label, value, applySkin, false);
}

inline void SelectSnowboardSkin(int skinId)
{
    void* selectedSkin = FindVehicleSkinConfigById(skinId);
    if (!SkinPtr(selectedSkin))
        return;

    auto* fields = (VehicleSkinConfFields*)((uintptr_t)selectedSkin + 0x10);
    if (!SkinPtr(fields))
        return;

    activeVehicleSkins[31707110] = skinId;
    activeVehicleSkinsById[(int)fields->VehicleId] = skinId;
    activeVehicleSkinConfs[skinId] = selectedSkin;
}

// ============ RENDER RESTRICTION DIALOG ============
void RenderRestrictionDialog() {
    if (!showRestrictionDialog || !dialogVisible) return;
    
    ImGui::OpenPopup("Premium Feature Locked");
    
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    
    // ============ MODERN POPUP STYLE ============
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 16.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(30, 25));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10, 8));
    
    if (ImGui::BeginPopupModal("Premium Feature Locked", nullptr, 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoTitleBar | 
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoScrollbar)) {
        
        ImDrawList* draw = ImGui::GetWindowDrawList();
        ImVec2 winPos = ImGui::GetWindowPos();
        ImVec2 winSize = ImGui::GetWindowSize();
        float winWidth = winSize.x;
        float winHeight = winSize.y;
        
        // ============ LOCK ICON WITH PROPER CENTERING ============
        float iconSize = 70.0f;
        float iconY = 25.0f;
        ImVec2 iconCenter = ImVec2(winPos.x + winWidth * 0.5f, winPos.y + iconY + iconSize * 0.5f);
        float iconRadius = iconSize * 0.5f;
        
        // Glow effect
        ImU32 glowColor = IM_COL32(255, 215, 0, 25);
        draw->AddCircleFilled(iconCenter, iconRadius + 15.0f, glowColor, 32);
        
        // Solid circle background
        ImU32 circleBg = IM_COL32(255, 215, 0, 35);
        draw->AddCircleFilled(iconCenter, iconRadius, circleBg, 32);
        
        // Border ring
        ImU32 ringColor = IM_COL32(255, 215, 0, 80);
        draw->AddCircle(iconCenter, iconRadius, ringColor, 32, 2.5f);
        
        // Second inner ring
        ImU32 innerRingColor = IM_COL32(255, 215, 0, 40);
        draw->AddCircle(iconCenter, iconRadius * 0.75f, innerRingColor, 32, 1.5f);
        
        // Lock icon using F107 - properly centered
        ImFont* faFont = F107 ? F107 : ImGui::GetFont();
        float iconFontSize = 32.0f;
        const char* lockIcon = "\xef\x80\xa3";
        ImVec2 iconTextSize = faFont->CalcTextSizeA(iconFontSize, FLT_MAX, 0.0f, lockIcon);
        
        // Center the icon text perfectly
        ImVec2 iconTextPos = ImVec2(
            iconCenter.x - iconTextSize.x * 0.5f,
            iconCenter.y - iconTextSize.y * 0.5f
        );
        
        // Draw lock icon with glow
        ImU32 iconColor = IM_COL32(255, 215, 0, 255);
        draw->AddText(faFont, iconFontSize, ImVec2(iconTextPos.x + 1.0f, iconTextPos.y + 1.0f), IM_COL32(255, 215, 0, 30), lockIcon);
        draw->AddText(faFont, iconFontSize, iconTextPos, iconColor, lockIcon);
        // ============ END LOCK ICON ============
        
        // ============ TITLE - Centered ============
        float titleY = iconY + iconSize + 20.0f;
        ImGui::SetCursorPosX((winWidth - 250) * 0.5f);
        ImGui::SetCursorPosY(titleY);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.84f, 0.0f, 1.0f));
        ImGui::PushFont(F50);
        ImGui::SetWindowFontScale(0.70f);
        ImGui::TextUnformatted("PREMIUM FEATURE LOCKED");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopFont();
        ImGui::PopStyleColor();
        // ============ END TITLE ============
        
        // ============ DIVIDER LINE ============
        float dividerY = titleY + 35.0f;
        ImGui::SetCursorPosY(dividerY);
        ImGui::SetCursorPosX(20);
        ImGui::Dummy(ImVec2(0, 2));
        ImVec2 lineStart = ImVec2(winPos.x + 30, winPos.y + dividerY + 5);
        ImVec2 lineEnd = ImVec2(winPos.x + winWidth - 30, winPos.y + dividerY + 5);
        draw->AddLine(lineStart, lineEnd, IM_COL32(255, 215, 0, 50), 1.5f);
        ImGui::Dummy(ImVec2(0, 12));
        // ============ END DIVIDER ============
        
        // ============ DESCRIPTION - Centered ============
        float descY = dividerY + 25.0f;
        ImGui::SetCursorPosX(20);
        ImGui::SetCursorPosY(descY);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 0.90f));
        
        // Centered text - Line 1
        const char* desc1 = "This feature is only available for";
        ImVec2 desc1Size = ImGui::CalcTextSize(desc1);
        ImGui::SetCursorPosX((winWidth - desc1Size.x) * 0.5f);
        ImGui::TextUnformatted(desc1);
        
        // Centered text - Line 2 (PREMIUM USERS)
        const char* desc2 = "PREMIUM USERS.";
        ImVec2 desc2Size = ImGui::CalcTextSize(desc2);
        ImGui::SetCursorPosX((winWidth - desc2Size.x) * 0.5f);
        ImGui::TextUnformatted(desc2);
        ImGui::PopStyleColor();
        // ============ END DESCRIPTION ============
        
        // ============ UPGRADE MESSAGE - Centered ============
        float upgradeY = descY + 45.0f;
        ImGui::SetCursorPosX(20);
        ImGui::SetCursorPosY(upgradeY);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.7f, 0.3f, 0.85f));
        const char* upgradeMsg = "Upgrade to PREMIUM to unlock all features!";
        ImVec2 upgradeSize = ImGui::CalcTextSize(upgradeMsg);
        ImGui::SetCursorPosX((winWidth - upgradeSize.x) * 0.5f);
        ImGui::TextUnformatted(upgradeMsg);
        ImGui::PopStyleColor();
        // ============ END UPGRADE MESSAGE ============
        
        // ============ FEATURE NAME - Centered ============
        if (!restrictedFeatureName.empty()) {
            float featureY = upgradeY + 35.0f;
            ImGui::SetCursorPosX(20);
            ImGui::SetCursorPosY(featureY);
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 0.8f, 1.0f, 0.7f));
            ImGui::SetWindowFontScale(0.85f);
            char featureText[256];
            snprintf(featureText, sizeof(featureText), "Feature: %s", restrictedFeatureName.c_str());
            ImVec2 featureSize = ImGui::CalcTextSize(featureText);
            ImGui::SetCursorPosX((winWidth - featureSize.x) * 0.5f);
            ImGui::TextUnformatted(featureText);
            ImGui::SetWindowFontScale(1.0f);
            ImGui::PopStyleColor();
        }
        // ============ END FEATURE NAME ============
        
        ImGui::Dummy(ImVec2(0, 25));
        
        // ============ MODERN BUTTONS - Centered ============
        float buttonWidth = 165.0f;
        float buttonPadding = 15.0f;
        float totalButtonsWidth = (buttonWidth * 2) + buttonPadding;
        float startX = (winWidth - totalButtonsWidth) * 0.5f;
        
        // ============ UPGRADE NOW BUTTON (Primary) ============
        ImGui::SetCursorPosX(startX);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 5);
        
        // Gradient style for UPGRADE NOW button
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(1.0f, 0.7f, 0.0f, 0.92f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.8f, 0.2f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.9f, 0.6f, 0.0f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(15, 10));
        
        if (ImGui::Button("UPGRADE NOW", ImVec2(buttonWidth, 45))) {
            showRestrictionDialog = false;
            dialogVisible = false;
            ImGui::CloseCurrentPopup();
            OpenTelegramLink();
        }
        
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(4);
        // ============ END UPGRADE NOW BUTTON ============
        
        // ============ GOT IT BUTTON (Secondary) ============
        ImGui::SameLine(0, buttonPadding);
        
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f, 0.28f, 0.32f, 0.7f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.35f, 0.38f, 0.42f, 0.85f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.18f, 0.22f, 0.9f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 0.85f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(15, 10));
        
        if (ImGui::Button("GOT IT", ImVec2(buttonWidth, 45))) {
            showRestrictionDialog = false;
            dialogVisible = false;
            ImGui::CloseCurrentPopup();
        }
        
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(4);
        // ============ END GOT IT BUTTON ============
        
        // Add bottom padding
        ImGui::Dummy(ImVec2(0, 10));
        
        ImGui::EndPopup();
    }
    
    ImGui::PopStyleVar(4);
}
// ============ END RENDER RESTRICTION DIALOG ============

inline void RenderSkinCategoryContent(int categoryIndex, bool drawSubTabs = false) {

    // --- Camo States ---
    static bool camoOff = true;
    static bool camoDiamond = false;
    static bool camoRedSprite = false; 

    #define ID_DIAMOND 0x1D37F758 
    #define ID_RED_SPRITE 0x1D37F77E 

    ImGui::BeginChild("SkinContent", ImVec2(0, 0));
    ImGui::Dummy(ImVec2(0, 8 * c::scale));
    
    if (drawSubTabs) {
        const float tabSpacing = 8.0f * c::scale;
        const float tabHeight = 34.0f * c::scale;
        const float tabWidth = ImMax(32.0f, (ImGui::GetContentRegionAvail().x - tabSpacing * 6.0f) / 7.0f);
        ImFont* subTabFont = font::inter_semibold ? font::inter_semibold : F50;
        
        if (subTabFont) ImGui::PushFont(subTabFont);
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(tabSpacing, tabSpacing));
        
        if (custom::Page(skinSubTab == 0, "Character", ImVec2(tabWidth, tabHeight), false, false)) skinSubTab = 0;
        ImGui::SameLine();
        if (custom::Page(skinSubTab == 1, "Watch", ImVec2(tabWidth, tabHeight), false, false)) skinSubTab = 1;
        ImGui::SameLine();
        if (custom::Page(skinSubTab == 2, "Deadbox", ImVec2(tabWidth, tabHeight), false, false)) skinSubTab = 2;
        ImGui::SameLine();
        if (custom::Page(skinSubTab == 3, "Plane", ImVec2(tabWidth, tabHeight), false, false)) skinSubTab = 3;
        ImGui::SameLine();
        if (custom::Page(skinSubTab == 4, "Weapon", ImVec2(tabWidth, tabHeight), false, false)) skinSubTab = 4;
        ImGui::SameLine();
        if (custom::Page(skinSubTab == 5, "Camo", ImVec2(tabWidth, tabHeight), false, false)) skinSubTab = 5;
        ImGui::SameLine();
        if (custom::Page(skinSubTab == 6, "Snowboard", ImVec2(tabWidth, tabHeight), false, false)) skinSubTab = 6;
        if (subTabFont) ImGui::PopFont();
    }

    static char charSearchQuery[256] = "";
    static bool skinSearchWasActive = false;
    static bool charSearchWasActive = false;
    bool charActive = false;
    bool charHovered = false;
    
    ImGui::Indent(10.0f);
    float totalAvail = ImGui::GetContentRegionAvail().x - 20.0f;
    float halfWidth = (totalAvail - 10.0f) * 0.5f;
    float searchWidth = (skinSubTab == 0) ? halfWidth : totalAvail;
    
    ImGui::TextColored(c::text::text_active, "Search Skin:");
    if (skinSubTab == 0) {
        ImGui::SameLine(halfWidth + 20.0f);
        ImGui::TextColored(c::text::text_active, "Search Custom Char:");
    }
    
    ImGui::AstralInput("##SearchSkin", searchQuery, IM_ARRAYSIZE(searchQuery), ImVec2(searchWidth, 50));
    bool skinClicked = ImGui::IsItemClicked();
    bool skinActive  = ImGui::IsItemActive();
    bool skinHovered = ImGui::IsItemHovered();
    if (skinClicked || (!skinSearchWasActive && skinActive)) {
        activeInputID = "##SearchSkin";
        showKeyboard = true;
    }
    skinSearchWasActive = skinActive;
    
    if (skinSubTab == 0) {
        ImGui::SameLine(0.0f, 10.0f);
        ImGui::AstralInput("##SearchCustomChar", charSearchQuery, IM_ARRAYSIZE(charSearchQuery), ImVec2(halfWidth, 50));
        bool charClicked = ImGui::IsItemClicked();
        charActive = ImGui::IsItemActive();
        charHovered = ImGui::IsItemHovered();
        if (charClicked || (!charSearchWasActive && charActive)) {
            activeInputID = "##SearchCustomChar";
            showKeyboard = true;
        }
        charSearchWasActive = charActive;
    }
        
    if (showKeyboard && !skinActive && (skinSubTab != 0 || (!charSearchWasActive && !charActive && !charHovered)) && ImGui::IsMouseClicked(0)) {
        ImGuiIO& io = ImGui::GetIO();
        float screenHeight = io.DisplaySize.y;
        float keyboardHeight = screenHeight * 0.60f;
        if (ImGui::GetMousePos().y < screenHeight - keyboardHeight) {
            showKeyboard = false;
        }
    }

    custom::Separator_line();
    ImGui::Unindent(30.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8, 4));
    ImGui::Indent(20.0f);
    std::string searchLower = ToLower(searchQuery);
    int itemCount = 0;
    const char *itemType = "";
    switch (skinSubTab)
    {
    case 0:
        itemCount = charData.size();
        itemType = "Characters";
        break;
    case 1:
        itemCount = watch.size();
        itemType = "Watches";
        break;
    case 2:
        itemCount = deadboxF.size();
        itemType = "Deadboxes";
        break;
    case 3:
        itemCount = dropplane.size();
        itemType = "Planes";
        break;
    case 4:
        itemCount = itemData.size();
        itemType = "Weapons";
        break;
    case 5:
        itemCount = itemData.size();
        itemType = "Camo";
        break;
    case 6:
        itemCount = snowboardData.size();
        itemType = "Snowboards";
        break;
    }
    if (skinSubTab == 0 && !g_targetCharacters.empty()) {
        std::string charSearchLower = ToLower(charSearchQuery);
        std::vector<int> filteredIndices;
        std::vector<const char*> filteredNames;

        for (size_t i = 0; i < g_targetCharacters.size(); i++) {
            if (strlen(charSearchQuery) >= MIN_SEARCH_LENGTH) {
                if (ToLower(g_targetCharacters[i].name).find(charSearchLower) == std::string::npos) continue;
            }
            filteredIndices.push_back(i);
            filteredNames.push_back(g_targetCharacters[i].name.c_str());
        }

        if (!filteredNames.empty()) {
            int currentInFiltered = 0;
            for (size_t i = 0; i < filteredIndices.size(); i++) {
                if (filteredIndices[i] == g_selectedTargetCharIndex) { currentInFiltered = i; break; }
            }
            custom::BeginGroup();
            if (custom::Combo("Target Character:", &currentInFiltered, filteredNames.data(), filteredNames.size())) {
                g_selectedTargetCharIndex = filteredIndices[currentInFiltered];
            }
            custom::EndGroup();
        }
    }

    ImGui::BeginChild("##SkinList", ImVec2(0, ImGui::GetContentRegionAvail().y - 10), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);

    switch (skinSubTab) {
case 0:
    if (!charData.empty()) {

        for (const auto& getchar : charData) {

            if (strlen(searchQuery) >= MIN_SEARCH_LENGTH) {

                if (ToLower(getchar.charName).find(searchLower) == std::string::npos)
                    continue;
            }

            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8, 8));

            // ============ CHARACTERS ARE RESTRICTED FOR FREE USERS ============
            SkinCheckbox(getchar.charName.c_str(), &sBool[getchar.charName], [&]() {

                for (auto& pair : sBool) {

                    if (pair.first != getchar.charName)
                        pair.second = false;
                }

                if (!CharacterModelConfigInstance.empty() &&
                    !itemResourceConfigInstance.empty() &&
                    !RoleConfConfigInstance.empty() &&
                    !RolePackConfConfigInstance.empty()) {

                    auto& target = g_targetCharacters[g_selectedTargetCharIndex];

                    int selTraitor1P = (target.name == "Charly")
                                       ? 710001101
                                       : target.traitor1p;

                    int selTraitor3P = (target.name == "Charly")
                                       ? 710001102
                                       : target.traitor3p;

                    int selItemID = (target.name == "Charly")
                                    ? 100301208
                                    : target.itemID;

                    int selRoleID = (target.name == "Charly")
                                    ? 100301208
                                    : target.roleID;

                    int selPackID = target.rolepackID;

                    for (auto charModel : CharacterModelConfigInstance) {

                        if (!charModel)
                            continue;

                        auto* cf = (CharacterModelFields*)((uintptr_t)charModel + 0x10);

                        if (cf->Traitor1P == selTraitor1P ||
                            cf->Traitor3P == selTraitor3P ||
                            cf->Traitor1P == 710001101) {

                            cf->BRBagModel         = getchar.charModel[0];
                            cf->BRHeadModel        = getchar.charModel[1];
                            cf->BRLobby            = getchar.charModel[2];
                            cf->BRModel            = getchar.charModel[3];
                            cf->BindEffect1P       = getchar.charModel[4];
                            cf->ChangeClipEffect1P = getchar.charModel[5];
                            cf->DefaultModelID     = getchar.charModel[6];
                            cf->Guarder1P          = getchar.charModel[7];
                            cf->Guarder3P          = getchar.charModel[8];
                            cf->GuarderBagModel    = getchar.charModel[9];
                            cf->GuarderHeadModel   = getchar.charModel[10];
                            cf->GuarderLobby       = getchar.charModel[11];
                        }
                    }

                    // ITEM RESOURCE
                    for (auto itemRes : itemResourceConfigInstance) {

                        if (!itemRes)
                            continue;

                        auto* itf = (ItemResourceFields*)((uintptr_t)itemRes + 0x10);

                        if (itf->ID == selItemID ||
                            itf->ID == 100301208) {

                            itf->FxAssetID          = getchar.charRes[0];
                            itf->InventoryModelID   = getchar.charRes[1];
                            itf->ModelAssetIDRaw    = getchar.charRes[2];
                            itf->UIMiniSpriteName   = getchar.charRes2[0];
                            itf->UISmallSpriteName  = getchar.charRes2[1];
                            itf->UISpriteName       = getchar.charRes2[2];
                            itf->UISquareSpriteName = getchar.charRes2[3];
                        }
                    }

                    for (auto roles : RoleConfConfigInstance) {

                        if (!roles)
                            continue;

                        auto* rf = (RoleConfFields*)((uintptr_t)roles + 0x10);

                        if (rf->ID == selRoleID ||
                            rf->ID == 100301208) {

                            rf->roleLeftArmID       = getchar.charRole[0];
                            rf->roleFinalSuitID     = getchar.charRole[1];
                            rf->roleBasicHologramID = getchar.charRole[2];
                            rf->ColorID             = getchar.charRole[3];
                            rf->ColorSubID          = getchar.charRole[4];
                            rf->ShowRare            = getchar.charRole[5];
                            rf->RoleLvGroupID       = getchar.charRole[6];
                            rf->RolePackID          = getchar.charRole[7];
                            rf->LOCID_Name          = getchar.charRole2[0];
                        }
                    }

                    for (auto pack : RolePackConfConfigInstance) {

                        if (!pack)
                            continue;

                        auto* pf = (RolePackFields*)((uintptr_t)pack + 0x10);

                        if (pf->RolePackID == selPackID &&
                            pf->LobbySceneType == 0 &&
                            pf->LoadingFrame != 0) {

                            pf->EntryAnimID      = getchar.charPack[1];
                            pf->GestureId        = getchar.charPack[2];
                            pf->HandEffectUI     = getchar.charPack[3];
                            pf->LoadingFrame     = getchar.charPack[4];
                            pf->KillStreakSkinID = getchar.charPack[5];
                        }
                    }
                }
            }, true); // <-- RESTRICTED FEATURE: true
            // ============ END CHARACTER RESTRICTION ============

            ImGui::PopStyleVar();
        }
    }
    break;

case 1:
    for (const auto& w : watch) {

        if (strlen(searchQuery) >= MIN_SEARCH_LENGTH &&
            ToLower(w.watchname).find(searchLower) == std::string::npos)
            continue;

        if (w.watchname.find("Watch") == std::string::npos)
            continue;

        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8, 8));

        // ============ WATCHES ARE NOT RESTRICTED ============
        SkinCheckbox(w.watchname.c_str(), &sBool[w.watchname], [&]() {

            int sT1P = (g_targetCharacters[g_selectedTargetCharIndex].name == "Charly")
                       ? 710001101
                       : g_targetCharacters[g_selectedTargetCharIndex].traitor1p;

            for (auto m : CharacterModelConfigInstance) {

                auto* cf = (CharacterModelFields*)((uintptr_t)m + 0x10);

                if (cf->Traitor1P == sT1P ||
                    cf->Traitor1P == 710001101) {

                    cf->BindEffect1P = w.watchvalue;
                }
            }
        }, false); // <-- NOT RESTRICTED
        // ============ END WATCH RESTRICTION ============

        ImGui::PopStyleVar();
    }
    break;

case 2:
    for (const auto& d : deadboxF) {

        if (strlen(searchQuery) >= MIN_SEARCH_LENGTH &&
            ToLower(d.deadname).find(searchLower) == std::string::npos)
            continue;

        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8, 8));

        // ============ DEADBOXES ARE NOT RESTRICTED ============
        SkinCheckbox(d.deadname.c_str(), &sBool[d.deadname], [&]() {

            for (auto db : BRDeadboxSkinConfigInstance) {

                auto* df = (BRDeadboxSkinFields*)((uintptr_t)db + 0x10);

                if (df->ID == 180300004) {

                    df->ColorID            = d.dead[0];
                    df->DeadBoxEffectAsset = d.dead[1];
                    df->Flag               = d.dead[2];
                    df->FlagAsset          = d.dead[3];
                    df->ModelAsset3P       = d.dead[4];
                    df->ModelAssetUI       = d.dead[5];
                }
            }
        }, false); // <-- NOT RESTRICTED
        // ============ END DEADBOX RESTRICTION ============

        ImGui::PopStyleVar();
    }
    break;

case 3:
    for (const auto& p : dropplane) {

        if (strlen(searchQuery) >= MIN_SEARCH_LENGTH &&
            ToLower(p.planename).find(searchLower) == std::string::npos)
            continue;

        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8, 8));

        // ============ PLANES ARE RESTRICTED FOR FREE USERS ============
        SkinCheckbox(p.planename.c_str(), &sBool[p.planename], [&]() {

            for (auto pl : BRDropPlaneSkinConfigInstance) {

                auto* dpf = (BRDropPlaneSkinFields*)((uintptr_t)pl + 0x10);

                if (dpf->ID == 0) {

                    dpf->ColorID          = p.plane[0];
                    dpf->ModelAsset1P     = p.plane[1];
                    dpf->ModelAsset3P     = p.plane[2];
                    dpf->ModelAssetCutScene = p.plane[3];
                    dpf->ModelAssetUI     = p.plane[4];
                    dpf->Priority         = p.plane[5];
                }
            }
        }, true); // <-- RESTRICTED FEATURE: true
        // ============ END PLANE RESTRICTION ============

        ImGui::PopStyleVar();
    }
    break;

    case 4:
        if (!itemData.empty())
        {
            auto applyWeaponSkin = [&](const auto& getitem) {
                int baseID = getitem.WeaponConf[0];
                int extraID = getitem.WeaponExtra[0];
                int skinID = getitem.WeaponConf[2];
                int itemID = getitem.Item2Inventory[0];
                int lootID = getitem.Item2Inventory[3];
                for (auto item : itemInventoryInstance)
                {
                    if (!item)
                        continue;
                    item2Fields = (Item2InventoryFields *)((uintptr_t)item + 0x20);
                    if (item2Fields->ItemID == getitem.Item2Inventory[0] || item2Fields->ItemID == getitem.Item2Inventory[3])
                    {
                        item2Fields->WeaponAssetGroupID = getitem.Item2Inventory[1];
                        item2Fields->WeaponIconID = getitem.Item2Inventory[2];
                    }
                }
                for (auto conf : weaponConfInstance)
                {
                    if (!conf)
                        continue;
                    weaponconfFields = (WeaponConfFields *)((uintptr_t)conf + 0x20);
                    if (baseID == weaponconfFields->ID ||
                            extraID == weaponconfFields->ID ||
                            skinID == weaponconfFields->ID ||
                            itemID == weaponconfFields->ID ||
                            lootID == weaponconfFields->ID)
                    {
                        weaponconfFields->DefWeaponSkinID = getitem.WeaponConf[2];
                        weaponconfFields->DefaultKillBrocast = getitem.WeaponConf[3];
                        weaponconfFields->ExternalUnVisible = true;

                        for (auto skinConf : weaponConfInstance)
                        {
                            if (!skinConf)
                                continue;
                            WeaponConfFields *skinFields = (WeaponConfFields *)((uintptr_t)skinConf + 0x20);
                            if (skinFields->ID == getitem.WeaponConf[2])
                            {
                                weaponconfFields->LOCID_Name = skinFields->LOCID_Name;
                                break;
                            }
                        }
                        if (baseID == weaponconfFields->ID)
                        {
                            weaponconfFields->ColorID = getitem.WeaponConf[1];
                        }
                    }
                }
                if (getitem.WeaponExtra[4] > 0)
                {
                    activeKillEffects[baseID] = getitem.WeaponExtra[4];
                    activeKillEffects[extraID] = getitem.WeaponExtra[4];
                    activeKillEffects[skinID] = getitem.WeaponExtra[4];
                    activeKillEffects[itemID] = getitem.WeaponExtra[4];
                    activeKillEffects[lootID] = getitem.WeaponExtra[4];
                }
                for (auto extra : weaponExtraInstance)
                {
                    if (!extra)
                        continue;
                    weaponextraFields = (WeaponConfExtraFields *)((uintptr_t)extra + 0x10);
                    if (weaponextraFields->ID == baseID ||
                            weaponextraFields->ID == extraID ||
                            weaponextraFields->ID == skinID ||
                            weaponextraFields->ID == itemID ||
                            weaponextraFields->ID == lootID)
                    {
                        // ============ FIXED: Mythic detection and assignment ============
                        if (getitem.itemName.find("[M]") != std::string::npos)
                        {
                            weaponextraFields->DefaultMythicArmor = getitem.WeaponExtra[1];
                            weaponextraFields->DefaultMythicSig   = getitem.WeaponExtra[2];
                        }
                        weaponextraFields->DefaultDeadReplayEffectId = getitem.WeaponExtra[3];
                        weaponextraFields->DefaultKillEffectId = getitem.WeaponExtra[4];
                    }
                }
                for (auto asset : weaponAssetGroupInstance)
                {
                    if (!asset)
                        continue;
                    weaponAssetFields = (WeaponAssetGroupFields *)((uintptr_t)asset + 0x40);
                    if (weaponAssetFields->Id == getitem.WeaponAsset[0])
                    {
                        if (getitem.WeaponAsset[1] / 10 == getitem.WeaponAsset[2] / 10 && getitem.WeaponAsset[1] > 0)
                        {
                            weaponAssetFields->FireEffectGroupID = getitem.WeaponAsset[1];
                        }
                    }
                }
                for (auto itemResource : itemResourceConfigInstance)
                {
                    if (!itemResource)
                        continue;
                    itemFields = (ItemResourceFields *)((uintptr_t)itemResource + 0x10);
                    if (itemFields->ID == skinID)
                    {
                        itemFields->FxAssetID = getitem.WeaponConf[0];
                        itemFields->InventoryModelID = getitem.ItemResInt[1];
                        itemFields->ModelAssetIDRaw = getitem.ItemResInt[2];
                        itemFields->UIMiniSpriteName = getitem.ItemRes[0];
                        itemFields->UISmallSpriteName = getitem.ItemRes[1];
                        itemFields->UISpriteName = getitem.ItemRes[2];
                        itemFields->UISquareSpriteName = getitem.ItemRes[3];
                    }
                    if (itemFields->ID == skinID)
                    {
                        itemFields->FxAssetID = getitem.ItemResInt[0];
                        itemFields->InventoryModelID = getitem.ItemResInt[1];
                        itemFields->ModelAssetIDRaw = getitem.ItemResInt[2];
                        itemFields->UIMiniSpriteName = getitem.ItemRes[0];
                        itemFields->UISmallSpriteName = getitem.ItemRes[1];
                        itemFields->UISquareSpriteName = getitem.ItemRes[3];
                    }
                    if (itemFields->ID == itemID)
                    {
                        itemFields->FxAssetID = getitem.ItemResInt[0];
                        itemFields->InventoryModelID = getitem.ItemResInt[1];
                        itemFields->ModelAssetIDRaw = getitem.ItemResInt[2];
                        itemFields->UIMiniSpriteName = getitem.ItemRes[0];
                        itemFields->UISmallSpriteName = getitem.ItemRes[1];
                        itemFields->UISpriteName = getitem.ItemRes[2];
                    }
                    if (itemFields->ID == lootID)
                    {
                        itemFields->FxAssetID = getitem.ItemResInt[0];
                        itemFields->InventoryModelID = getitem.ItemResInt[1];
                        itemFields->ModelAssetIDRaw = getitem.ItemResInt[2];
                        itemFields->UIMiniSpriteName = getitem.ItemRes[0];
                        itemFields->UISmallSpriteName = getitem.ItemRes[1];
                        itemFields->UISpriteName = getitem.ItemRes[2];
                        itemFields->UISquareSpriteName = getitem.ItemRes[3];
                    }
                    if (itemFields->ID == extraID)
                    {
                        itemFields->FxAssetID = getitem.ItemResInt[0];
                        itemFields->InventoryModelID = getitem.ItemResInt[1];
                        itemFields->ModelAssetIDRaw = getitem.ItemResInt[2];
                        itemFields->UIMiniSpriteName = getitem.ItemRes[0];
                        itemFields->UISmallSpriteName = getitem.ItemRes[1];
                        itemFields->UISpriteName = getitem.ItemRes[2];
                    }
                    if (itemFields->ID == baseID)
                    {
                        itemFields->FxAssetID = getitem.ItemResInt[0];
                        itemFields->InventoryModelID = getitem.ItemResInt[1];
                        itemFields->ModelAssetIDRaw = getitem.ItemResInt[2];
                        itemFields->UIMiniSpriteName = getitem.ItemRes[0];
                        itemFields->UISmallSpriteName = getitem.ItemRes[1];
                        itemFields->UISpriteName = getitem.ItemRes[2];
                    }
                }

                int fireEffectID = 0;
                for (auto asset : weaponAssetGroupInstance)
                {
                    if (!asset)
                        continue;
                    weaponAssetFields = (WeaponAssetGroupFields *)((uintptr_t)asset + 0x40);
                    if (weaponAssetFields && weaponAssetFields->Id == getitem.WeaponAsset[0])
                    {
                        fireEffectID = weaponAssetFields->FireEffectGroupID;
                        break;
                    }
                }

                if (fireEffectID > 0)
                {
                    for (auto fireConf : weaponFireEffectInstance)
                    {
                        if (!fireConf)
                            continue;
                        WeaponFireEffectFields *wfFields = (WeaponFireEffectFields *)((uintptr_t)fireConf + 0x10);
                        if (!Tools::IsPtrValid(wfFields))
                            continue;

                        if (wfFields->Id == fireEffectID)
                        {
                            wfFields->LevelEffectDelayTimeUI = 0.1f;
                            wfFields->LevelEffectDelayTimeUI_King = 0.1f;
                            auto *killCountArray = *(Array<int> **)((uintptr_t)fireConf + 0x118);
                            if (killCountArray && Tools::IsPtrValid(killCountArray))
                            {
                                for (int i = 0; i < killCountArray->getLength(); ++i)
                                {
                                    killCountArray->m_Items[i] = 0;
                                }
                            }
                            auto *killCountArrayKing = *(Array<int> **)((uintptr_t)fireConf + 0x120);
                            if (killCountArrayKing && Tools::IsPtrValid(killCountArrayKing))
                            {
                                for (int i = 0; i < killCountArrayKing->getLength(); ++i)
                                {
                                    killCountArrayKing->m_Items[i] = 0;
                                }
                            }
                            break;
                        }
                    }
                }
            };

            for (const auto& getitem : itemData)
            {
                if (strlen(searchQuery) >= MIN_SEARCH_LENGTH) {
                    std::string nameLower = ToLower(getitem.itemName);
                    if (nameLower.find(searchLower) == std::string::npos)
                        continue;
                }
                if (sBool[getitem.itemName])
                {
                    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8, 8));
                    WeaponSkinCheckbox(getitem.itemName.c_str(), &sBool[getitem.itemName],
                                       [&, getitem]()
                    {
                        std::string currentBase = GetBaseWeaponName(getitem.itemName);
                        for (const auto& other : itemData)
                        {
                            if (other.itemName != getitem.itemName &&
                                    GetBaseWeaponName(other.itemName) == currentBase)
                            {
                                sBool[other.itemName] = false;
                            }
                        }
                        applyWeaponSkin(getitem);
                    });
                    ImGui::PopStyleVar();
                }
            }

            for (const auto& getitem : itemData)
            {
                if (strlen(searchQuery) >= MIN_SEARCH_LENGTH) {
                    std::string nameLower = ToLower(getitem.itemName);
                    if (nameLower.find(searchLower) == std::string::npos)
                        continue;
                }
                if (!sBool[getitem.itemName])
                {
                    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8, 8));
                    WeaponSkinCheckbox(getitem.itemName.c_str(), &sBool[getitem.itemName],
                                       [&, getitem]()
                    {
                        std::string currentBase = GetBaseWeaponName(getitem.itemName);
                        for (const auto& other : itemData)
                        {
                            if (other.itemName != getitem.itemName &&
                                    GetBaseWeaponName(other.itemName) == currentBase)
                            {
                                sBool[other.itemName] = false;
                            }
                        }
                        applyWeaponSkin(getitem);
                    });
                    ImGui::PopStyleVar();
                }
            }
        }
        else
        {
            ImGui::TextColored(ImVec4(1, 0.5f, 0.5f, 1), "No weapon skins loaded");
        }
        break;

    case 5:
        // --- Camo Manager Tab Content ---
        ImGui::TextColored(ImVec4(1, 0.8f, 0, 1), "Inject Camo to Mythic/Legendary Skins");
        ImGui::Dummy(ImVec2(0, 10));

        if (custom::Checkbox("Default / OFF", &camoOff)) {
            if (camoOff) {
                camoDiamond = false;
                camoRedSprite = false;
                for (const auto& getitem : itemData) {
                    if (getitem.itemName.find("[M]") != std::string::npos || getitem.itemName.find("[L]") != std::string::npos) {
                        for (auto conf : weaponConfInstance) {
                            if (!conf) continue;
                            weaponconfFields = (WeaponConfFields*)((uintptr_t)conf + 0x20);
                            if (weaponconfFields->ID == getitem.WeaponConf[2]) weaponconfFields->DefWeaponSkinID = 0;
                        }
                    }
                }
            }
        }

        ImGui::Separator();

        if (custom::Checkbox("Diamond Camo", &camoDiamond)) {
            if (camoDiamond) {
                camoOff = false;
                camoRedSprite = false;
                for (const auto& getitem : itemData) {
                    if (getitem.itemName.find("[M]") != std::string::npos || getitem.itemName.find("[L]") != std::string::npos) {
                        for (auto conf : weaponConfInstance) {
                            if (!conf) continue;
                            weaponconfFields = (WeaponConfFields*)((uintptr_t)conf + 0x20);
                            if (weaponconfFields->ID == getitem.WeaponConf[2]) {
                                weaponconfFields->DefWeaponSkinID = ID_DIAMOND; 
                            }
                        }
                    }
                }
            }
        }

        if (custom::Checkbox("Red Sprite Camo", &camoRedSprite)) {
            if (camoRedSprite) {
                camoOff = false;
                camoDiamond = false;
                for (const auto& getitem : itemData) {
                    if (getitem.itemName.find("[M]") != std::string::npos || getitem.itemName.find("[L]") != std::string::npos) {
                        for (auto conf : weaponConfInstance) {
                            if (!conf) continue;
                            weaponconfFields = (WeaponConfFields*)((uintptr_t)conf + 0x20);
                            if (weaponconfFields->ID == getitem.WeaponConf[2]) {
                                weaponconfFields->DefWeaponSkinID = ID_RED_SPRITE; 
                            }
                        }
                    }
                }
            }
        }
        break;
    case 6:
        if (!snowboardData.empty()) {
            // Selected (ON) first
            for (const auto& sb : snowboardData) {
                if (strlen(searchQuery) >= MIN_SEARCH_LENGTH &&
                    ToLower(sb.skinName).find(searchLower) == std::string::npos)
                    continue;
                if (sBool[sb.skinName]) {
                    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8, 8));
                    bool wasOn = sBool[sb.skinName];
                    
                    // ============ SNOWBOARDS ARE RESTRICTED FOR FREE USERS ============
                    DrawTieredSkinCheckbox(sb.skinName.c_str(), &sBool[sb.skinName], [&, sb]() {
                        SelectSnowboardSkin(sb.skinId);
                        for (const auto& other : snowboardData) {
                            if (other.skinName != sb.skinName)
                                sBool[other.skinName] = false;
                        }
                    }, true); // <-- RESTRICTED FEATURE: true
                    // ============ END SNOWBOARD RESTRICTION ============
                    
                    if (wasOn && !sBool[sb.skinName]) {
                        activeVehicleSkins.erase(31707110);
                        activeVehicleSkinsById.clear();
                        activeVehicleSkinConfs.erase(sb.skinId);
                    }
                    ImGui::PopStyleVar();
                }
            }
            // Unselected (OFF) below
            for (const auto& sb : snowboardData) {
                if (strlen(searchQuery) >= MIN_SEARCH_LENGTH &&
                    ToLower(sb.skinName).find(searchLower) == std::string::npos)
                    continue;
                if (!sBool[sb.skinName]) {
                    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8, 8));
                    
                    // ============ SNOWBOARDS ARE RESTRICTED FOR FREE USERS ============
                    DrawTieredSkinCheckbox(sb.skinName.c_str(), &sBool[sb.skinName], [&, sb]() {
                        SelectSnowboardSkin(sb.skinId);
                        for (const auto& other : snowboardData) {
                            if (other.skinName != sb.skinName)
                                sBool[other.skinName] = false;
                        }
                    }, true); // <-- RESTRICTED FEATURE: true
                    // ============ END SNOWBOARD RESTRICTION ============
                    
                    ImGui::PopStyleVar();
                }
            }
        } else {
            ImGui::TextColored(ImVec4(1, 0.5f, 0.5f, 1), "No snowboard skins loaded");
        }
        break;
    }
    if (showKeyboard) {
        if (activeInputID == "##SearchCustomChar") {
            RenderVirtualKeyboard("##VirtualKeyboard", charSearchQuery, IM_ARRAYSIZE(charSearchQuery), &showKeyboard);
        } else {
            RenderVirtualKeyboard("##VirtualKeyboard", searchQuery, IM_ARRAYSIZE(searchQuery), &showKeyboard);
        }
    }
}

inline void RenderTab4Content() {
    RenderSkinCategoryContent(skinSubTab, true);
}
