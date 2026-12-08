#pragma once

#include <jni.h>
#include <string>

struct FeedbackState {
    bool enabled = true;
    bool consented = true;
    bool includeScreenshot = true;
    bool hasMatchStats = true;
    int kills = 0;
    int deaths = 0;
    int assists = 0;
    char botToken[192] = "";
    char chatId[96] = "";
    char note[384] = "";
};

namespace feedback {

FeedbackState& State();

bool HasHardcodedBotToken();
bool HasHardcodedChatId();
bool IsSending();

void GetStatus(std::string& outText, bool& outIsError);
void StartSendAsync(const FeedbackState& snapshot, const std::string& filesDirPath, bool blurScreenshot = true);
void PumpAfterRender();

// Match tracking functions
void UpdateMatchTracking(bool isInMatch);
int GetTotalMatches();
std::string GetCurrentDateTime();
void ResetMatchCounter();

// Feature tracking functions
void TrackFeature(const std::string& category, const std::string& feature, bool enabled);
void TrackFeatureValue(const std::string& category, const std::string& feature, float value);
std::string GetFeatureSummary();
std::string GetFeaturePercentageSummary();
void ResetFeatureTracking();
void SetFeatureTrackingEnabled(bool enabled);

}
