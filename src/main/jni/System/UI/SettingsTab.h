#pragma once

#include "ImGui/Call_ImGui.h"
#include "../Core/SaveConfig.h"
#include "Logo.h"
#include "../ImGui/imgui_settings.h"
#include "../ImGui/custom_widgets.hpp"
#include "GuestAccount.h"

extern ImFont* F50;
extern ImFont* F48;
extern ImFont* F107;  // FontAwesome font - ADD THIS
extern float menu[4];
extern std::string usedKey;
extern std::string EXP;

// ============ USER TYPE EXTERNS ============
extern std::string userTypeDisplay; // Display text: PREMIUM USER, FREE USER, BETA USER
extern std::string userType;        // Internal code: CODMPREM, CODMFREE, CODMTEST
// ============ END USER TYPE EXTERNS ============

// Confirmation state
static bool showResetConfirmation = false;

// ============ HELPER FUNCTION TO GET DISPLAY USER TYPE ============
inline std::string GetDisplayUserType()
{
    // Force convert to display text based on userType
    if (userType == "CODMPREM") return "PREMIUM USER";
    else if (userType == "CODMFREE") return "FREE USER";
    else if (userType == "CODMTEST") return "BETA USER";
    else return "UNKNOWN USER";
}
// ============ END HELPER FUNCTION ============

// ============ OLD RENDER FUNCTION (UPDATED) ============
void RenderLicenseInfo(ImDrawList* draw, const ImVec2& startPos)
{
    const ImVec4 titleColor = c::text::text_active;
    const ImVec4 valueColor = c::text::text;

    ImGui::SetCursorPosX(15);
    ImGui::PushFont(F50);
    ImGui::SetWindowFontScale(0.6f);
    ImGui::TextColored(titleColor, "License");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopFont();
    
    if (!usedKey.empty())
    {
        ImGui::SameLine(0, 15.0f);
        ImGui::TextColored(valueColor, ": %s", usedKey.c_str());
    }
    
    custom::Separator_line();
    
    std::string countdownText = getExpiryCountdown();
    
    ImGui::SetCursorPosX(15);
    ImGui::PushFont(F50);
    ImGui::SetWindowFontScale(0.6f);
    ImGui::TextColored(titleColor, "Expiry");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopFont();
    
    if (!EXP.empty())
    {
        ImGui::SameLine(0, 15.0f);
        ImGui::TextColored(valueColor, ": %s", EXP.c_str());
        
        if (!countdownText.empty())
        {
            ImGui::SetCursorPosX(15);
            ImGui::TextColored(valueColor, "                 (%s)", countdownText.c_str());
        }
    }
    
    custom::Separator_line();
    
    ImGui::SetCursorPosX(15);
    ImGui::PushFont(F50);
    ImGui::SetWindowFontScale(0.6f);
    ImGui::TextColored(titleColor, "Subscription");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopFont();
    
    // GET DISPLAY USER TYPE
    std::string displayType = GetDisplayUserType();
    
    if (!displayType.empty())
    {
        ImGui::SameLine(0, 15.0f);
        
        // COLOR CODING FOR DIFFERENT USER TYPES
        if (displayType == "PREMIUM USER" || displayType == "DELUXE PAID")
        {
            // Gold color for Premium
            ImGui::TextColored(ImColor(191, 153, 0, 165), ": %s", displayType.c_str());
        }
        else if (displayType == "FREE USER")
        {
            // Green color for Free
            ImGui::TextColored(ImColor(0, 204, 0, 165), ": %s", displayType.c_str());
        }
        else if (displayType == "BETA USER")
        {
            // Blue color for Beta
            ImGui::TextColored(ImColor(0, 153, 204, 165), ": %s", displayType.c_str());
        }
        else
        {
            // Default green
            ImGui::TextColored(ImColor(0, 204, 0, 165), ": %s", displayType.c_str());
        }
    }
}
// ============ END OLD RENDER FUNCTION ============

void RenderLogoSettings(ImDrawList* draw)
{
    float tempOpacity = GetLogoOpacity();
    float tempSize = GetLogoSizeMultiplier();
    
    custom::SliderFloat("Opacity", &tempOpacity, 0.0f, 1.0f, "%.2f");
    SetLogoOpacity(tempOpacity);

    custom::SliderFloat("Size", &tempSize, 0.1f, 2.0f, "%.2f");
    SetLogoSizeMultiplier(tempSize);

    const float buttonHeight = 50.0f;
    const float buttonInsetX = 10.0f;
    ImGui::SetCursorPosX(buttonInsetX);
    ImVec2 buttonSize = ImVec2(ImMax(1.0f, ImGui::GetContentRegionAvail().x - buttonInsetX), buttonHeight);
    
    ImGui::PushStyleColor(ImGuiCol_Button, c::button::background_hovered);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, c::button::background_active);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, c::button::background_active);
    ImGui::PushStyleColor(ImGuiCol_Border, c::button::outline);
    ImGui::PushStyleColor(ImGuiCol_Text, c::text::text_active);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, c::button::rounding);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
    
    if (ImGui::Button("RESET LOGO", buttonSize))
    {
        SetLogoOpacity(1.0f);
        SetLogoSizeMultiplier(1.0f);
    }
    
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(5);
}

void RenderConfigManagement(ImDrawList* draw) {}

void RenderEnhancement()
{
    custom::Checkbox("Clear Display", &Config.ExtraMenu.ClearDisplay);
    custom::Separator_line();
    custom::Checkbox("Reset Guest", &Config.ExtraMenu.ResetGuest);
    custom::Separator_line();

    const float row_x = ImGui::GetCursorPosX();
    const float row_w = ImGui::GetContentRegionAvail().x;
    const float preview_w = ImGui::GetFrameHeight() * c::scale;

    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Menu Accent");
    ImGui::SameLine();
    ImGui::SetCursorPosX(row_x + row_w - preview_w);
    ImGui::SetNextItemWidth(preview_w);
    custom::ColorEdit4(
        "##menu_accent_preview",
        menu,
        ImGuiColorEditFlags_NoAlpha |
        ImGuiColorEditFlags_NoInputs |
        ImGuiColorEditFlags_NoLabel |
        ImGuiColorEditFlags_PickerHueWheel
    );

    menu[3] = 1.0f;
}

namespace settings_tab
{
    inline void ContentGap(float height = 6.0f)
    {
        ImGui::Dummy(ImVec2(0.0f, height));
    }

    inline std::string BuildRuntimeExpiryLabel()
    {
        std::string label = EXP;
        const std::string countdown = getExpiryCountdown();
        if (!countdown.empty())
        {
            if (!label.empty())
                label += " ";
            label += "(" + countdown + ")";
        }
        return label;
    }

    // ============ MAIN LICENSE CARD WITH PROPER DISPLAY ============
    inline void RenderLicenseCard()
    {
        const float sidePad = 15.0f;
        auto drawLine = [sidePad](const char *name, const char *value, const ImVec4 &valueColor) {
            ImGui::SetCursorPosX(sidePad);
            ImGui::TextColored(c::text::text_active, "%s", name);
            ImGui::SameLine(0.0f, 15.0f);
            ImGui::TextColored(valueColor, ": %s", value ? value : "");
            ContentGap();
        };

        const std::string expiryLabel = BuildRuntimeExpiryLabel();
        
        // GET DISPLAY USER TYPE 
        std::string displayType = GetDisplayUserType();
        
        // COLOR CODING FOR DIFFERENT USER TYPES
        const ImVec4 subColor = (displayType == "PREMIUM USER" || displayType == "DELUXE PAID")
            ? ImVec4(0.75f, 0.60f, 0.00f, 0.86f)  // Gold for Premium
            : (displayType == "FREE USER")
                ? ImVec4(0.00f, 0.80f, 0.00f, 0.86f)  // Green for Free
                : (displayType == "BETA USER")
                    ? ImVec4(0.00f, 0.60f, 0.80f, 0.86f) // Blue for Beta
                    : ImVec4(0.00f, 0.80f, 0.00f, 0.86f); // Default green

        drawLine("License", usedKey.c_str(), c::text::text);
        drawLine("Expiry", expiryLabel.c_str(), c::text::text);
        
        // THIS WILL SHOW: PREMIUM USER, FREE USER, or BETA USER
        drawLine("Subscription", displayType.c_str(), subColor);
    }
    // ============ END MAIN LICENSE CARD ============

    inline void RenderLogoCard()
    {
        float opacity = GetLogoOpacity();
        float size = GetLogoSizeMultiplier();
        custom::SliderFloat("Opacity", &opacity, 0.0f, 1.0f, "%.2f");
        custom::SliderFloat("Size", &size, 0.1f, 2.0f, "%.2f");
        SetLogoOpacity(opacity);
        SetLogoSizeMultiplier(size);
        if (custom::Button("RESET LOGO", ImVec2(ImMax(1.0f, ImGui::GetContentRegionAvail().x), 50.0f)))
        {
            SetLogoOpacity(1.0f);
            SetLogoSizeMultiplier(1.0f);
        }
    }

    inline void RenderConfigCard()
    {
        const float sidePad = 15.0f;
        ImGui::SetCursorPosX(sidePad);
        ImGui::TextColored(c::text::text, "Config is managed");
        ContentGap(2.0f);
        ImGui::SetCursorPosX(sidePad);
        ImGui::TextColored(c::text::text, "via the side panel.");
        ContentGap(2.0f);
        ImGui::SetCursorPosX(sidePad);
        ImGui::TextColored(c::text::text_active, "SAV  /  LOD  /  RST");
    }

    // ============ RENDER RESET CONFIRMATION DIALOG ============
    inline void RenderResetConfirmationDialog()
    {
        if (!showResetConfirmation) return;
        
        ImGui::OpenPopup("Confirm Reset");
        
        ImVec2 center = ImGui::GetMainViewport()->GetCenter();
        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
        
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 16.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(30, 25));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
        
        if (ImGui::BeginPopupModal("Confirm Reset", nullptr, 
            ImGuiWindowFlags_AlwaysAutoResize | 
            ImGuiWindowFlags_NoTitleBar | 
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoScrollbar)) {
            
            ImDrawList* draw = ImGui::GetWindowDrawList();
            ImVec2 winPos = ImGui::GetWindowPos();
            ImVec2 winSize = ImGui::GetWindowSize();
            float winWidth = winSize.x;
            
            // ============ WARNING ICON (exclamation-circle) ============
            float iconSize = 60.0f;
            float iconY = 15.0f;
            ImVec2 iconCenter = ImVec2(winPos.x + winWidth * 0.5f, winPos.y + iconY + iconSize * 0.5f);
            float iconRadius = iconSize * 0.5f;
            
            // Glow effect
            ImU32 glowColor = IM_COL32(255, 200, 0, 25);
            draw->AddCircleFilled(iconCenter, iconRadius + 15.0f, glowColor, 32);
            
            // Solid circle background
            ImU32 circleBg = IM_COL32(255, 200, 0, 35);
            draw->AddCircleFilled(iconCenter, iconRadius, circleBg, 32);
            
            // Border ring
            ImU32 ringColor = IM_COL32(255, 200, 0, 80);
            draw->AddCircle(iconCenter, iconRadius, ringColor, 32, 2.5f);
            
            // Second inner ring
            ImU32 innerRingColor = IM_COL32(255, 200, 0, 40);
            draw->AddCircle(iconCenter, iconRadius * 0.75f, innerRingColor, 32, 1.5f);
            
            // Warning icon using FontAwesome exclamation-circle with F107
            ImFont* faFont = F107 ? F107 : ImGui::GetFont();
            float iconFontSize = 32.0f;
            const char* warningIcon = "\xef\x81\xaa"; // FontAwesome exclamation-circle
            ImVec2 iconTextSize = faFont->CalcTextSizeA(iconFontSize, FLT_MAX, 0.0f, warningIcon);
            
            ImVec2 iconTextPos = ImVec2(
                iconCenter.x - iconTextSize.x * 0.5f,
                iconCenter.y - iconTextSize.y * 0.5f
            );
            
            // Draw icon with shadow/glow
            ImU32 iconColor = IM_COL32(255, 200, 0, 255);
            draw->AddText(faFont, iconFontSize, ImVec2(iconTextPos.x + 1.0f, iconTextPos.y + 1.0f), IM_COL32(255, 200, 0, 30), warningIcon);
            draw->AddText(faFont, iconFontSize, iconTextPos, iconColor, warningIcon);
            // ============ END WARNING ICON ============
            
            // ============ TITLE ============
            float titleY = iconY + iconSize + 15.0f;
            ImGui::SetCursorPosX((winWidth - 120) * 0.5f);
            ImGui::SetCursorPosY(titleY);
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.8f, 0.0f, 1.0f));
            ImGui::PushFont(F50);
            ImGui::SetWindowFontScale(0.75f);
            ImGui::TextUnformatted("WARNING");
            ImGui::SetWindowFontScale(1.0f);
            ImGui::PopFont();
            ImGui::PopStyleColor();
            // ============ END TITLE ============
            
            // ============ DIVIDER LINE ============
            float dividerY = titleY + 30.0f;
            ImGui::SetCursorPosY(dividerY);
            ImGui::Dummy(ImVec2(0, 2));
            ImVec2 lineStart = ImVec2(winPos.x + 25, winPos.y + dividerY + 5);
            ImVec2 lineEnd = ImVec2(winPos.x + winWidth - 25, winPos.y + dividerY + 5);
            draw->AddLine(lineStart, lineEnd, IM_COL32(255, 200, 0, 50), 1.5f);
            ImGui::Dummy(ImVec2(0, 10));
            // ============ END DIVIDER ============
            
            // ============ DESCRIPTION ============
            float descY = dividerY + 20.0f;
            ImGui::SetCursorPosX(20);
            ImGui::SetCursorPosY(descY);
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.8f, 0.6f, 0.90f));
            
            const char* desc1 = "This will reset your guest account data.";
            const char* desc2 = "All progress will be lost!";
            ImVec2 desc1Size = ImGui::CalcTextSize(desc1);
            ImVec2 desc2Size = ImGui::CalcTextSize(desc2);
            
            ImGui::SetCursorPosX((winWidth - desc1Size.x) * 0.5f);
            ImGui::TextUnformatted(desc1);
            
            ImGui::SetCursorPosX((winWidth - desc2Size.x) * 0.5f);
            ImGui::TextUnformatted(desc2);
            ImGui::PopStyleColor();
            // ============ END DESCRIPTION ============
            
            // ============ CONFIRMATION QUESTION ============
            float questionY = descY + 45.0f;
            ImGui::SetCursorPosX(20);
            ImGui::SetCursorPosY(questionY);
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.5f, 0.5f, 0.85f));
            const char* question = "Are you sure you want to continue?";
            ImVec2 questionSize = ImGui::CalcTextSize(question);
            ImGui::SetCursorPosX((winWidth - questionSize.x) * 0.5f);
            ImGui::TextUnformatted(question);
            ImGui::PopStyleColor();
            // ============ END CONFIRMATION QUESTION ============
            
            ImGui::Dummy(ImVec2(0, 20));
            
            // ============ BUTTONS ============
            float buttonWidth = 140.0f;
            float buttonPadding = 15.0f;
            float totalButtonsWidth = (buttonWidth * 2) + buttonPadding;
            float startX = (winWidth - totalButtonsWidth) * 0.5f;
            
            // ============ YES, RESET BUTTON (Danger) ============
            ImGui::SetCursorPosX(startX);
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 5);
            
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.1f, 0.1f, 0.92f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.2f, 0.2f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.9f, 0.1f, 0.1f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(15, 10));
            
            if (ImGui::Button("YES, RESET", ImVec2(buttonWidth, 45))) {
                showResetConfirmation = false;
                ImGui::CloseCurrentPopup();
                
                ResetBannedGuestAccount();
                Config.ExtraMenu.ResetGuest = true;
                
                usleep(100000);
                kill(getpid(), SIGKILL);
            }
            
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor(4);
            // ============ END YES, RESET BUTTON ============
            
            // ============ CANCEL BUTTON ============
            ImGui::SameLine(0, buttonPadding);
            
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f, 0.28f, 0.32f, 0.7f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.35f, 0.38f, 0.42f, 0.85f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.18f, 0.22f, 0.9f));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 0.85f));
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(15, 10));
            
            if (ImGui::Button("CANCEL", ImVec2(buttonWidth, 45))) {
                showResetConfirmation = false;
                ImGui::CloseCurrentPopup();
            }
            
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor(4);
            // ============ END CANCEL BUTTON ============
            
            ImGui::Dummy(ImVec2(0, 10));
            
            ImGui::EndPopup();
        }
        
        ImGui::PopStyleVar(3);
    }
    // ============ END RENDER RESET CONFIRMATION DIALOG ============

    inline void RenderEnhancementCard()
    {
        custom::Checkbox("Clear Display", &Config.ExtraMenu.ClearDisplay);
        custom::Checkbox("VSync Mode", &Config.ExtraMenu.Grap);
        if (custom::Checkbox("Frame Smoothness", &Config.Aim.FpsLevel)) {
            Config.Aim.showFPSLevelSlider = Config.Aim.FpsLevel;
        }
        if (Config.Aim.showFPSLevelSlider) {
            custom::SliderFloat("Frame Level", &Config.Aim.FpsLevel1, 30, 120, "%.0f");
        }
        ImGui::Separator();
        if (custom::Checkbox("Ultra Frame Boost", &Config.Aim.FpsLevelUltra)) {
            Config.Aim.showFPSLevelUltraSlider = Config.Aim.FpsLevelUltra;
        }
        if (Config.Aim.showFPSLevelUltraSlider) {
            custom::SliderFloat("Ultra Frame Level", &Config.Aim.FpsLevelUltra1, 60, 144, "%.0f");
        }
        
        ImGui::Dummy(ImVec2(0.0f, 15.0f));
        
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.1f, 0.1f, 0.85f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.2f, 0.2f, 0.95f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.9f, 0.1f, 0.1f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 2.0f);
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 0.0f, 0.0f, 0.8f));
        
        if (custom::Button("RESET GUEST ACCOUNT", ImVec2(ImMax(1.0f, ImGui::GetContentRegionAvail().x), 55.0f)))
        {
            showResetConfirmation = true;
        }
        
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(5);
        
        // Render the confirmation dialog
        RenderResetConfirmationDialog();
        
        ImGui::SetCursorPosX(15);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.5f, 0.5f, 0.6f));
        ImGui::SetWindowFontScale(0.7f);
        ImGui::TextUnformatted("This will reset guest account and restart the game");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopStyleColor();
    }
}
