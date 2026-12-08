#ifndef GUEST_ACCOUNT_RESET_H
#define GUEST_ACCOUNT_RESET_H

#include <cstring>
#include <dirent.h>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <android/log.h>

// Logging macros for debugging
#define LOG_TAG "GuestReset"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)

static const char* guestAccountPaths[] = {
    // Mobile Survive paths
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/lastUserId.xml",
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/gsdk_prefs.xml",
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/MFILE.xml",
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/apm_cfg.xml",
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/appsflyer-data.xml",
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/buglySdkInfos.xml",
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/CentauriHTTPSP.xml",
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/CentauriOverseaIP.xml",
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm.PayCachePreference_crypto.xml",
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm_preferences.xml",
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm.v2.playerprefs.xml",
    "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs/com.garena.msdk.persist.fallback.xml",
    
    // Samsung Mobile paths
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/lastUserId.xml",
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/gsdk_prefs.xml",
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/MFILE.xml",
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/apm_cfg.xml",
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/appsflyer-data.xml",
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/buglySdkInfos.xml",
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/CentauriHTTPSP.xml",
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/CentauriOverseaIP.xml",
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm.PayCachePreference_crypto.xml",
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm_preferences.xml",
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm.v2.playerprefs.xml",
    "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs/com.garena.msdk.persist.fallback.xml",
    
    // Clone App paths
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/lastUserId.xml",
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/gsdk_prefs.xml",
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/MFILE.xml",
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/apm_cfg.xml",
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/appsflyer-data.xml",
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/buglySdkInfos.xml",
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/CentauriHTTPSP.xml",
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/CentauriOverseaIP.xml",
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm.PayCachePreference_crypto.xml",
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm_preferences.xml",
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm.v2.playerprefs.xml",
    "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs/com.garena.msdk.persist.fallback.xml",
    
    // User 0 paths
    "/data/user/0/com.garena.game.codm/shared_prefs/lastUserId.xml",
    "/data/user/0/com.garena.game.codm/shared_prefs/gsdk_prefs.xml",
    "/data/user/0/com.garena.game.codm/shared_prefs/MFILE.xml",
    "/data/user/0/com.garena.game.codm/shared_prefs/apm_cfg.xml",
    "/data/user/0/com.garena.game.codm/shared_prefs/appsflyer-data.xml",
    "/data/user/0/com.garena.game.codm/shared_prefs/buglySdkInfos.xml",
    "/data/user/0/com.garena.game.codm/shared_prefs/CentauriHTTPSP.xml",
    "/data/user/0/com.garena.game.codm/shared_prefs/CentauriOverseaIP.xml",
    "/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm.PayCachePreference_crypto.xml",
    "/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm_preferences.xml",
    "/data/user/0/com.garena.game.codm/shared_prefs/com.garena.game.codm.v2.playerprefs.xml",
    "/data/user/0/com.garena.game.codm/shared_prefs/com.garena.msdk.persist.fallback.xml",
    
    // Main game paths
    "/data/data/com.garena.game.codm/shared_prefs/lastUserId.xml",
    "/data/data/com.garena.game.codm/shared_prefs/gsdk_prefs.xml",
    "/data/data/com.garena.game.codm/shared_prefs/MFILE.xml",
    "/data/data/com.garena.game.codm/shared_prefs/apm_cfg.xml",
    "/data/data/com.garena.game.codm/shared_prefs/appsflyer-data.xml",
    "/data/data/com.garena.game.codm/shared_prefs/buglySdkInfos.xml",
    "/data/data/com.garena.game.codm/shared_prefs/CentauriHTTPSP.xml",
    "/data/data/com.garena.game.codm/shared_prefs/CentauriOverseaIP.xml",
    "/data/data/com.garena.game.codm/shared_prefs/com.garena.game.codm.PayCachePreference_crypto.xml",
    "/data/data/com.garena.game.codm/shared_prefs/com.garena.game.codm_preferences.xml",
    "/data/data/com.garena.game.codm/shared_prefs/com.garena.game.codm.v2.playerprefs.xml",
    "/data/data/com.garena.game.codm/shared_prefs/com.garena.msdk.persist.fallback.xml"
};

static inline bool DeleteGuestFile(const char* path) {
    if (!path || !path[0]) return false;
    
    bool success = true;
    if (unlink(path) != 0) {
        LOGE("Failed to delete: %s", path);
        success = false;
    } else {
        LOGI("Deleted: %s", path);
    }
    
    // Delete backup file if exists
    std::string backup = std::string(path) + ".bak";
    if (unlink(backup.c_str()) == 0) {
        LOGI("Deleted backup: %s", backup.c_str());
    }
    
    return success;
}

static inline void DeleteDirectoryRecursive(const char* path) {
    DIR* dir = opendir(path);
    if (!dir) {
        LOGW("Cannot open directory: %s", path);
        return;
    }

    struct dirent* entry = nullptr;
    while ((entry = readdir(dir)) != nullptr) {
        if (std::strcmp(entry->d_name, ".") == 0 || std::strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        std::string fullPath = std::string(path) + "/" + entry->d_name;
        struct stat info {};
        if (stat(fullPath.c_str(), &info) != 0) {
            continue;
        }

        if (S_ISDIR(info.st_mode)) {
            DeleteDirectoryRecursive(fullPath.c_str());
        } else {
            if (unlink(fullPath.c_str()) == 0) {
                LOGI("Deleted file: %s", fullPath.c_str());
            } else {
                LOGE("Failed to delete file: %s", fullPath.c_str());
            }
        }
    }

    closedir(dir);
    if (rmdir(path) == 0) {
        LOGI("Deleted directory: %s", path);
    } else {
        LOGW("Failed to delete directory: %s", path);
    }
}

static inline void ResetBannedGuestAccount() {
    LOGI("========== STARTING GUEST ACCOUNT RESET ==========");
    int deletedCount = 0;
    int failedCount = 0;
    
    // Delete individual files
    for (const char* path : guestAccountPaths) {
        if (DeleteGuestFile(path)) {
            deletedCount++;
        } else {
            failedCount++;
        }
    }
    
    LOGI("Deleted %d files, %d failed", deletedCount, failedCount);

    // Delete directories
    static const char* const prefsDirs[] = {
        "/data/data/com.garena.game.codm/shared_prefs",
        "/data/user/0/com.garena.game.codm/shared_prefs",
        "/data/data/com.mobile.survive/virtual/data/user/0/com.garena.game.codm/shared_prefs",
        "/data/data/com.samsung.mobile/virtual/data/user/0/com.garena.game.codm/shared_prefs",
        "/data/data/com.pengyou.cloneapp/chaos/data/user/0/com.garena.game.codm/shared_prefs"
    };

    for (const char* dir : prefsDirs) {
        DeleteDirectoryRecursive(dir);
    }

    LOGI("========== GUEST ACCOUNT RESET COMPLETED ==========");
    usleep(200000); // Wait 200ms for operations to complete
}

#endif
