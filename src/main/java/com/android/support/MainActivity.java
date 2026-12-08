package com.android.support;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.content.pm.PackageManager;
import android.graphics.Color;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.net.Uri;
import android.os.AsyncTask;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.provider.Settings;
import android.util.Log;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.View;
import android.widget.*;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStreamReader;
import java.net.HttpURLConnection;
import java.net.URL;
import java.net.NetworkInterface;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.nio.charset.StandardCharsets;
import java.util.concurrent.atomic.AtomicBoolean;
import java.io.IOException;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;

public class MainActivity extends Activity {

        private static final String CONFIG_URL = "https://pastebin.com/raw/WhRrk8yM";
        private static final String LIB_PREFS = "library_prefs";

        private boolean hasLaunched = false;
        private List<SystemConfig> systemsList = new ArrayList<SystemConfig>();
        private SystemConfig currentSystemConfig;
        private AlertDialog currentDialog;
        private AlertDialog featuresDialog;

        private AlertDialog downloadDialog;
        private TextView progressText;
        private ProgressBar progressBar;
        private TextView fileSizeText;
        private TextView speedText;
        private long downloadStartTime = 0;
        private long downloadedBytes = 0;

        private FileDownloadAndInjectTask downloadTask;
        private AtomicBoolean isLibraryLoaded = new AtomicBoolean(false);
        private Handler mainHandler = new Handler(Looper.getMainLooper());

        // EglBridge (libYhook.so) configuration
        private static final String EGL_LIB_NAME = "libYhook.so";
        private static String sLastEglUrl = "";

        static class SystemConfig {
                String name;
                String status;
                String libName;
                String downloadUrl;
                String gameActivity;
                String lastUpdate;
                String version;
                String features;
                String badge;
                String eglUrl;
                String md5;
                List<String> hookLibs;

                SystemConfig(String name, String status, String libName, String downloadUrl, String gameActivity) {
                        this.name = name;
                        this.status = status;
                        this.libName = libName;
                        this.downloadUrl = downloadUrl;
                        this.gameActivity = gameActivity;
                        this.lastUpdate = null;
                        this.version = "1.0.0";
                        this.features = "";
                        this.badge = "SAFE";
                        this.eglUrl = null;
                        this.md5 = null;
                        this.hookLibs = new ArrayList<>();
                    }
            }

        @Override
        protected void onCreate(Bundle savedInstanceState) {
                super.onCreate(savedInstanceState);
                getWindow().setBackgroundDrawableResource(android.R.color.black);

                if (hasLaunched) {
                        return;
                    }
                hasLaunched = true;

                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
                        if (!Settings.canDrawOverlays(this)) {
                                Intent intent = new Intent(
                                    Settings.ACTION_MANAGE_OVERLAY_PERMISSION,
                                    Uri.parse("package:" + this.getPackageName())
                                );
                                startActivity(intent);
                            }
                    }

                showMainMenu();
            }

        @Override
        protected void onResume() {
                super.onResume();
            }

        @Override
        protected void onDestroy() {
                super.onDestroy();
                if (downloadTask != null) {
                        downloadTask.cancel(true);
                    }
                if (featuresDialog != null && featuresDialog.isShowing()) {
                        featuresDialog.dismiss();
                    }
                if (currentDialog != null && currentDialog.isShowing()) {
                        currentDialog.dismiss();
                    }
                if (downloadDialog != null && downloadDialog.isShowing()) {
                        downloadDialog.dismiss();
                    }
            }

        private void showMainMenu() {
                dismissCurrentDialog();

                LinearLayout dialogView = createGlassContainer();

                LinearLayout headerLayout = new LinearLayout(this);
                headerLayout.setOrientation(LinearLayout.VERTICAL);
                headerLayout.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams headerParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                headerParams.bottomMargin = dpToPx(28);
                headerLayout.setLayoutParams(headerParams);

                TextView titleText = new TextView(this);
                titleText.setText("AstroStar");
                titleText.setTextColor(Color.WHITE);
                titleText.setTextSize(32);
                titleText.setTypeface(Typeface.create("sans-serif-medium", Typeface.BOLD));
                titleText.setGravity(Gravity.CENTER);
                titleText.setLetterSpacing(-0.02f);
                LinearLayout.LayoutParams titleParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                titleParams.bottomMargin = dpToPx(4);
                titleText.setLayoutParams(titleParams);
                headerLayout.addView(titleText);

                TextView subtitleText = new TextView(this);
                subtitleText.setText("Select a system to begin");
                subtitleText.setTextColor(Color.parseColor("#98989E"));
                subtitleText.setTextSize(15);
                subtitleText.setTypeface(Typeface.create("sans-serif", Typeface.NORMAL));
                subtitleText.setGravity(Gravity.CENTER);
                subtitleText.setLetterSpacing(-0.01f);
                headerLayout.addView(subtitleText);

                dialogView.addView(headerLayout);

                LinearLayout statusPill = new LinearLayout(this);
                statusPill.setOrientation(LinearLayout.HORIZONTAL);
                statusPill.setGravity(Gravity.CENTER);
                statusPill.setBackground(createGlassPillDrawable(Color.parseColor("#30FF453A")));
                statusPill.setPadding(dpToPx(12), dpToPx(6), dpToPx(12), dpToPx(6));
                LinearLayout.LayoutParams pillParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.WRAP_CONTENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                pillParams.gravity = Gravity.CENTER;
                pillParams.bottomMargin = dpToPx(24);
                statusPill.setLayoutParams(pillParams);

                TextView greenDot = new TextView(this);
                greenDot.setText("●");
                greenDot.setTextColor(Color.parseColor("#34C759"));
                greenDot.setTextSize(10);
                greenDot.setPadding(0, 0, dpToPx(6), 0);
                statusPill.addView(greenDot);

                TextView statusTextView = new TextView(this);
                statusTextView.setText("Ready");
                statusTextView.setTextColor(Color.parseColor("#34C759"));
                statusTextView.setTextSize(13);
                statusTextView.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                statusPill.addView(statusTextView);

                dialogView.addView(statusPill);

                Button loadButton = createGlassButton("START");
                LinearLayout.LayoutParams loadParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    dpToPx(52)
                );
                loadParams.bottomMargin = dpToPx(16);
                loadButton.setLayoutParams(loadParams);
                loadButton.setOnClickListener(new View.OnClickListener() {
                            @Override
                            public void onClick(View v) {
                                    fetchConfig();
                                }
                        });
                dialogView.addView(loadButton);

                TextView footerText = new TextView(this);
                footerText.setText("Version 2.0 · Astro Star Loader");
                footerText.setTextColor(Color.parseColor("#636366"));
                footerText.setTextSize(12);
                footerText.setTypeface(Typeface.create("sans-serif", Typeface.NORMAL));
                footerText.setGravity(Gravity.CENTER);
                footerText.setLetterSpacing(-0.01f);
                LinearLayout.LayoutParams footerParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                footerParams.topMargin = dpToPx(8);
                footerText.setLayoutParams(footerParams);
                dialogView.addView(footerText);

                AlertDialog.Builder builder = new AlertDialog.Builder(this);
                builder.setView(dialogView);
                builder.setCancelable(false);
                currentDialog = builder.create();
                if (currentDialog.getWindow() != null) {
                        currentDialog.getWindow().setBackgroundDrawableResource(android.R.color.transparent);
                    }
                currentDialog.show();
            }

        private void dismissCurrentDialog() {
                if (currentDialog != null && currentDialog.isShowing()) {
                        currentDialog.dismiss();
                        currentDialog = null;
                    }
            }

        private void fetchConfig() {
                showLoadingDialog("Connecting...");
                new FetchConfigTask().execute(CONFIG_URL);
            }

        private void showLoadingDialog(String message) {
                dismissCurrentDialog();

                LinearLayout dialogView = createGlassContainer();

                TextView loadingText = new TextView(this);
                loadingText.setText(message);
                loadingText.setTextColor(Color.parseColor("#EBEBF0"));
                loadingText.setTextSize(16);
                loadingText.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                loadingText.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams loadingParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                loadingParams.setMargins(0, dpToPx(16), 0, 0);
                loadingText.setLayoutParams(loadingParams);
                dialogView.addView(loadingText);

                ProgressBar progressBar = new ProgressBar(this);
                progressBar.setIndeterminate(true);
                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                        progressBar.setIndeterminateTintList(android.content.res.ColorStateList.valueOf(Color.parseColor("#0A84FF")));
                    }
                LinearLayout.LayoutParams progressParams = new LinearLayout.LayoutParams(dpToPx(32), dpToPx(32));
                progressParams.gravity = Gravity.CENTER;
                progressParams.topMargin = dpToPx(20);
                progressBar.setLayoutParams(progressParams);
                dialogView.addView(progressBar);

                AlertDialog.Builder builder = new AlertDialog.Builder(this);
                builder.setView(dialogView);
                builder.setCancelable(false);
                currentDialog = builder.create();
                if (currentDialog.getWindow() != null) {
                        currentDialog.getWindow().setBackgroundDrawableResource(android.R.color.transparent);
                    }
                currentDialog.show();
            }

        private class FetchConfigTask extends AsyncTask<String, Void, String> {
                @Override
                protected String doInBackground(String... params) {
                        try {
                                URL url = new URL(params[0]);
                                HttpURLConnection connection = (HttpURLConnection) url.openConnection();
                                connection.setRequestMethod("GET");
                                connection.setConnectTimeout(10000);
                                connection.setReadTimeout(10000);

                                if (connection.getResponseCode() == HttpURLConnection.HTTP_OK) {
                                        BufferedReader bufferedReader = new BufferedReader(new InputStreamReader(connection.getInputStream()));
                                        StringBuilder stringBuilder = new StringBuilder();
                                        String line;

                                        while ((line = bufferedReader.readLine()) != null) {
                                                stringBuilder.append(line);
                                            }

                                        bufferedReader.close();
                                        connection.disconnect();

                                        return stringBuilder.toString();
                                    } else {
                                        return null;
                                    }
                            } catch (Exception e) {
                                Log.e("FetchConfig", "Error fetching config", e);
                                return null;
                            }
                    }

                @Override
                protected void onPostExecute(String result) {
                        if (result != null) {
                                parseConfig(result);
                                if (!systemsList.isEmpty()) {
                                        showSystemSelectMenu();
                                    } else {
                                        showErrorDialog("No Systems", "Configuration loaded but no valid systems found.");
                                    }
                            } else {
                                showErrorDialog("Connection Failed", "Unable to load configuration. Check connection and retry.");
                            }
                    }

                private void parseConfig(String json) {
                        systemsList.clear();

                        try {
                                org.json.JSONObject configJson = new org.json.JSONObject(json);
                                if (configJson.has("systems")) {
                                        org.json.JSONArray systemsArray = configJson.getJSONArray("systems");
                                        for (int i = 0; i < systemsArray.length(); i++) {
                                                org.json.JSONObject systemObj = systemsArray.getJSONObject(i);
                                                String libName = systemObj.optString("lib_name", "");
                                                String downloadUrl = systemObj.optString("download_url", "");

                                                if (!libName.isEmpty() && !downloadUrl.isEmpty()) {
                                                        SystemConfig systemConfig = new SystemConfig(
                                                            systemObj.optString("name", "Unknown System"),
                                                            systemObj.optString("status", "OFFLINE"),
                                                            libName,
                                                            downloadUrl,
                                                            systemObj.optString("game_activity", "com.tencent.tmgp.cod.CODMainActivity")
                                                        );
                                                        systemConfig.version = systemObj.optString("version", "1.0.0");
                                                        systemConfig.features = systemObj.optString("features", "");
                                                        systemConfig.badge = systemObj.optString("badge", "SAFE");
                                                        systemConfig.eglUrl = systemObj.optString("egl_url", null);
                                                        systemConfig.md5 = systemObj.optString("md5", null);

                                                        // Parse hook libraries
                                                        if (systemObj.has("hook_libs")) {
                                                                org.json.JSONArray hookArray = systemObj.getJSONArray("hook_libs");
                                                                for (int j = 0; j < hookArray.length(); j++) {
                                                                        systemConfig.hookLibs.add(hookArray.getString(j));
                                                                    }
                                                            }

                                                        systemsList.add(systemConfig);
                                                    }
                                            }
                                    }
                            } catch (Exception e) {
                                Log.e("ParseConfig", "Error parsing config", e);
                            }
                    }
            }

        private void showSystemSelectMenu() {
                dismissCurrentDialog();

                SharedPreferences prefs = getSharedPreferences(LIB_PREFS, Context.MODE_PRIVATE);
                for (SystemConfig systemConfig : systemsList) {
                        String savedTime = prefs.getString(systemConfig.libName + "_last_update_time", null);
                        systemConfig.lastUpdate = savedTime;
                    }

                LinearLayout dialogView = createGlassContainer();

                LinearLayout headerLayout = new LinearLayout(this);
                headerLayout.setOrientation(LinearLayout.VERTICAL);
                headerLayout.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams headerParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                headerParams.bottomMargin = dpToPx(12);
                headerLayout.setLayoutParams(headerParams);

                TextView titleText = new TextView(this);
                titleText.setText("Select System");
                titleText.setTextColor(Color.WHITE);
                titleText.setTextSize(20);
                titleText.setTypeface(Typeface.create("sans-serif-medium", Typeface.BOLD));
                titleText.setGravity(Gravity.CENTER);
                titleText.setLetterSpacing(-0.02f);
                LinearLayout.LayoutParams titleParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                titleParams.bottomMargin = dpToPx(2);
                titleText.setLayoutParams(titleParams);
                headerLayout.addView(titleText);

                TextView subtitleText = new TextView(this);
                subtitleText.setText(systemsList.size() + " system" + (systemsList.size() != 1 ? "s" : "") + " available");
                subtitleText.setTextColor(Color.parseColor("#98989E"));
                subtitleText.setTextSize(12);
                subtitleText.setTypeface(Typeface.create("sans-serif", Typeface.NORMAL));
                subtitleText.setGravity(Gravity.CENTER);
                subtitleText.setLetterSpacing(-0.01f);
                headerLayout.addView(subtitleText);

                dialogView.addView(headerLayout);

                ScrollView scrollView = new ScrollView(this);
                LinearLayout.LayoutParams scrollParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    0
                );
                scrollParams.weight = 1f;
                scrollParams.bottomMargin = dpToPx(16);
                scrollView.setLayoutParams(scrollParams);
                scrollView.setOverScrollMode(ScrollView.OVER_SCROLL_NEVER);

                LinearLayout systemsContainer = new LinearLayout(this);
                systemsContainer.setOrientation(LinearLayout.VERTICAL);
                systemsContainer.setLayoutParams(new LinearLayout.LayoutParams(
                                                     LinearLayout.LayoutParams.MATCH_PARENT,
                                                     LinearLayout.LayoutParams.WRAP_CONTENT
                                                 ));

                for (SystemConfig systemConfig : systemsList) {
                        LinearLayout systemRow = createGlassSystemRow(systemConfig);
                        systemsContainer.addView(systemRow);
                    }

                scrollView.addView(systemsContainer);
                dialogView.addView(scrollView);

                LinearLayout buttonLayout = new LinearLayout(this);
                buttonLayout.setOrientation(LinearLayout.HORIZONTAL);
                buttonLayout.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams buttonLayoutParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                buttonLayoutParams.topMargin = dpToPx(8);
                buttonLayout.setLayoutParams(buttonLayoutParams);

                Button backButton = createGlassButton("Back");
                LinearLayout.LayoutParams backButtonParams = new LinearLayout.LayoutParams(
                    0,
                    dpToPx(40)
                );
                backButtonParams.weight = 1f;
                backButtonParams.rightMargin = dpToPx(6);
                backButton.setLayoutParams(backButtonParams);
                backButton.setTextSize(13);
                backButton.setOnClickListener(new View.OnClickListener() {
                            @Override
                            public void onClick(View v) {
                                    showMainMenu();
                                }
                        });
                buttonLayout.addView(backButton);

                Button refreshButton = createGlassButton("Refresh");
                LinearLayout.LayoutParams refreshButtonParams = new LinearLayout.LayoutParams(
                    0,
                    dpToPx(40)
                );
                refreshButtonParams.weight = 1f;
                refreshButtonParams.leftMargin = dpToPx(6);
                refreshButton.setLayoutParams(refreshButtonParams);
                refreshButton.setTextSize(13);
                refreshButton.setOnClickListener(new View.OnClickListener() {
                            @Override
                            public void onClick(View v) {
                                    fetchConfig();
                                }
                        });
                buttonLayout.addView(refreshButton);

                dialogView.addView(buttonLayout);

                AlertDialog.Builder builder = new AlertDialog.Builder(this);
                builder.setView(dialogView);
                builder.setCancelable(false);
                currentDialog = builder.create();
                if (currentDialog.getWindow() != null) {
                        currentDialog.getWindow().setBackgroundDrawableResource(android.R.color.transparent);
                    }
                currentDialog.show();
            }

        private LinearLayout createGlassSystemRow(final SystemConfig systemConfig) {
                LinearLayout row = new LinearLayout(this);
                LinearLayout.LayoutParams rowParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                rowParams.bottomMargin = dpToPx(8);
                row.setLayoutParams(rowParams);
                row.setOrientation(LinearLayout.HORIZONTAL);
                row.setGravity(Gravity.CENTER_VERTICAL);
                row.setBackground(createGlassCardDrawable());
                row.setPadding(dpToPx(12), dpToPx(8), dpToPx(12), dpToPx(8));

                TextView statusIndicator = new TextView(this);
                statusIndicator.setText("●");
                statusIndicator.setTextColor(getStatusColor(systemConfig.status));
                statusIndicator.setTextSize(10);
                statusIndicator.setShadowLayer(6, 0, 0, getStatusColor(systemConfig.status));
                LinearLayout.LayoutParams statusParams = new LinearLayout.LayoutParams(
                    dpToPx(20),
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                statusIndicator.setLayoutParams(statusParams);
                row.addView(statusIndicator);

                LinearLayout infoContainer = new LinearLayout(this);
                LinearLayout.LayoutParams infoParams = new LinearLayout.LayoutParams(
                    0,
                    LinearLayout.LayoutParams.WRAP_CONTENT,
                    1f
                );
                infoContainer.setLayoutParams(infoParams);
                infoContainer.setOrientation(LinearLayout.VERTICAL);
                infoContainer.setPadding(dpToPx(6), 0, dpToPx(6), 0);

                TextView nameText = new TextView(this);
                nameText.setText(systemConfig.name);
                nameText.setTextColor(Color.WHITE);
                nameText.setTextSize(13);
                nameText.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                nameText.setLetterSpacing(-0.01f);
                nameText.setMaxLines(2);
                nameText.setEllipsize(android.text.TextUtils.TruncateAt.END);
                infoContainer.addView(nameText);

                TextView statusText = new TextView(this);
                statusText.setText(systemConfig.status.toUpperCase());
                statusText.setTextColor(getStatusColor(systemConfig.status));
                statusText.setTextSize(9);
                statusText.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                statusText.setLetterSpacing(0.02f);
                infoContainer.addView(statusText);

                if (systemConfig.lastUpdate != null && !systemConfig.lastUpdate.isEmpty()) {
                        TextView lastUpdateText = new TextView(this);
                        lastUpdateText.setText("Last update: " + systemConfig.lastUpdate);
                        lastUpdateText.setTextColor(Color.parseColor("#8E8E93"));
                        lastUpdateText.setTextSize(9);
                        lastUpdateText.setMaxLines(1);
                        lastUpdateText.setEllipsize(android.text.TextUtils.TruncateAt.END);
                        infoContainer.addView(lastUpdateText);
                    }

                row.addView(infoContainer);

                LinearLayout buttonsContainer = new LinearLayout(this);
                buttonsContainer.setOrientation(LinearLayout.HORIZONTAL);
                buttonsContainer.setGravity(Gravity.CENTER_VERTICAL);
                LinearLayout.LayoutParams buttonsContainerParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.WRAP_CONTENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                buttonsContainer.setLayoutParams(buttonsContainerParams);

                Button updateButton = new Button(this);
                updateButton.setText("UPDATE");
                updateButton.setTextColor(Color.WHITE);
                updateButton.setTextSize(10);
                updateButton.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                updateButton.setBackground(createGlassPillDrawable(Color.parseColor("#AF52DE")));
                updateButton.setPadding(dpToPx(10), dpToPx(4), dpToPx(10), dpToPx(4));
                updateButton.setMinWidth(0);
                updateButton.setMinHeight(0);
                LinearLayout.LayoutParams updateButtonParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.WRAP_CONTENT,
                    dpToPx(28)
                );
                updateButtonParams.rightMargin = dpToPx(4);
                updateButton.setLayoutParams(updateButtonParams);
                updateButton.setOnClickListener(new View.OnClickListener() {
                            @Override
                            public void onClick(View v) {
                                    showFeaturesDialog(systemConfig);
                                }
                        });
                buttonsContainer.addView(updateButton);

                Button injectButton = new Button(this);
                injectButton.setText("INJECT");
                injectButton.setTextColor(Color.WHITE);
                injectButton.setTextSize(10);
                injectButton.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                injectButton.setBackground(createGlassPillDrawable(Color.parseColor("#0A84FF")));
                injectButton.setPadding(dpToPx(10), dpToPx(4), dpToPx(10), dpToPx(4));
                injectButton.setMinWidth(0);
                injectButton.setMinHeight(0);
                LinearLayout.LayoutParams injectButtonParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.WRAP_CONTENT,
                    dpToPx(28)
                );
                injectButton.setLayoutParams(injectButtonParams);
                injectButton.setEnabled(systemConfig.status.toUpperCase().equals("ONLINE"));
                injectButton.setOnClickListener(new View.OnClickListener() {
                            @Override
                            public void onClick(View v) {
                                    currentSystemConfig = systemConfig;
                                    dismissCurrentDialog();
                                    showDownloadDialog();
                                }
                        });

                if (!injectButton.isEnabled()) {
                        injectButton.setAlpha(0.5f);
                    }
                buttonsContainer.addView(injectButton);

                row.addView(buttonsContainer);

                return row;
            }

        private void showFeaturesDialog(SystemConfig systemConfig) {
                if (featuresDialog != null && featuresDialog.isShowing()) {
                        featuresDialog.dismiss();
                    }

                LinearLayout dialogView = createGlassContainer();

                TextView titleText = new TextView(this);
                titleText.setText("Features");
                titleText.setTextColor(Color.WHITE);
                titleText.setTextSize(22);
                titleText.setTypeface(Typeface.create("sans-serif-medium", Typeface.BOLD));
                titleText.setGravity(Gravity.CENTER);
                titleText.setLetterSpacing(-0.02f);
                LinearLayout.LayoutParams titleParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                titleParams.bottomMargin = dpToPx(20);
                titleText.setLayoutParams(titleParams);
                dialogView.addView(titleText);

                View divider = new View(this);
                divider.setBackgroundColor(Color.parseColor("#38383A"));
                LinearLayout.LayoutParams dividerParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    dpToPx(1)
                );
                dividerParams.bottomMargin = dpToPx(16);
                divider.setLayoutParams(dividerParams);
                dialogView.addView(divider);

                ScrollView scrollView = new ScrollView(this);
                LinearLayout.LayoutParams scrollParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    0
                );
                scrollParams.weight = 1f;
                scrollParams.bottomMargin = dpToPx(16);
                scrollView.setLayoutParams(scrollParams);

                LinearLayout featuresContainer = new LinearLayout(this);
                featuresContainer.setOrientation(LinearLayout.VERTICAL);
                featuresContainer.setLayoutParams(new LinearLayout.LayoutParams(
                                                      LinearLayout.LayoutParams.MATCH_PARENT,
                                                      LinearLayout.LayoutParams.WRAP_CONTENT
                                                  ));

                String featuresStr = systemConfig.features;
                if (featuresStr != null && !featuresStr.isEmpty()) {
                        String[] featureLines = featuresStr.split("\n");
                        for (String line : featureLines) {
                                if (line.trim().isEmpty()) continue;

                                TextView featureText = new TextView(this);
                                featureText.setText("• " + line.trim());
                                featureText.setTextColor(Color.parseColor("#EBEBF0"));
                                featureText.setTextSize(15);
                                featureText.setTypeface(Typeface.create("sans-serif", Typeface.NORMAL));
                                featureText.setPadding(0, 0, 0, dpToPx(10));
                                featureText.setLetterSpacing(-0.01f);
                                featuresContainer.addView(featureText);
                            }
                    } else {
                        TextView noFeaturesText = new TextView(this);
                        noFeaturesText.setText("• No features listed");
                        noFeaturesText.setTextColor(Color.parseColor("#8E8E93"));
                        noFeaturesText.setTextSize(15);
                        featuresContainer.addView(noFeaturesText);
                    }

                scrollView.addView(featuresContainer);
                dialogView.addView(scrollView);

                View divider2 = new View(this);
                divider2.setBackgroundColor(Color.parseColor("#38383A"));
                LinearLayout.LayoutParams dividerParams2 = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    dpToPx(1)
                );
                dividerParams2.bottomMargin = dpToPx(12);
                divider2.setLayoutParams(dividerParams2);
                dialogView.addView(divider2);

                LinearLayout versionLayout = new LinearLayout(this);
                versionLayout.setOrientation(LinearLayout.HORIZONTAL);
                versionLayout.setGravity(Gravity.CENTER);
                versionLayout.setLayoutParams(new LinearLayout.LayoutParams(
                                                  LinearLayout.LayoutParams.MATCH_PARENT,
                                                  LinearLayout.LayoutParams.WRAP_CONTENT
                                              ));

                TextView versionText = new TextView(this);
                versionText.setText("Version " + systemConfig.version + " · ");
                versionText.setTextColor(Color.parseColor("#98989E"));
                versionText.setTextSize(13);
                versionLayout.addView(versionText);

                TextView statusBadge = new TextView(this);
                String badgeText = systemConfig.badge;
                int badgeColor;

                if (badgeText == null) badgeText = "SAFE";

                switch (badgeText.toUpperCase()) {
                        case "SAFE":
                            badgeColor = Color.parseColor("#34C759");
                            break;
                        case "RISKY":
                            badgeColor = Color.parseColor("#FF453A");
                            break;
                        case "AVOID":
                            badgeColor = Color.parseColor("#FF9F0A");
                            break;
                        case "REPORT":
                            badgeColor = Color.parseColor("#FF453A");
                            break;
                        case "WARNING":
                            badgeColor = Color.parseColor("#FFD60A");
                            break;
                        default:
                            badgeColor = Color.parseColor("#8E8E93");
                            break;
                    }

                statusBadge.setText(badgeText);
                statusBadge.setTextColor(badgeColor);
                statusBadge.setTextSize(13);
                statusBadge.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                versionLayout.addView(statusBadge);

                dialogView.addView(versionLayout);

                Button doneButton = createGlassButton("Done");
                LinearLayout.LayoutParams doneParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    dpToPx(48)
                );
                doneParams.topMargin = dpToPx(20);
                doneButton.setLayoutParams(doneParams);
                doneButton.setOnClickListener(new View.OnClickListener() {
                            @Override
                            public void onClick(View v) {
                                    if (featuresDialog != null && featuresDialog.isShowing()) {
                                            featuresDialog.dismiss();
                                        }
                                }
                        });
                dialogView.addView(doneButton);

                AlertDialog.Builder builder = new AlertDialog.Builder(this);
                builder.setView(dialogView);
                builder.setCancelable(true);
                featuresDialog = builder.create();
                if (featuresDialog.getWindow() != null) {
                        featuresDialog.getWindow().setBackgroundDrawableResource(android.R.color.transparent);
                    }
                featuresDialog.show();
            }

        private void showDownloadDialog() {
                if (currentSystemConfig == null) return;

                isLibraryLoaded.set(false);

                LinearLayout dialogView = createGlassContainer();

                TextView titleText = new TextView(this);
                titleText.setText("Downloading");
                titleText.setTextColor(Color.WHITE);
                titleText.setTextSize(24);
                titleText.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                titleText.setGravity(Gravity.CENTER);
                titleText.setLetterSpacing(-0.02f);
                LinearLayout.LayoutParams titleParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                titleParams.bottomMargin = dpToPx(8);
                titleText.setLayoutParams(titleParams);
                dialogView.addView(titleText);

                TextView systemName = new TextView(this);
                systemName.setText(currentSystemConfig.name);
                systemName.setTextColor(Color.parseColor("#0A84FF"));
                systemName.setTextSize(16);
                systemName.setTypeface(Typeface.create("sans-serif", Typeface.NORMAL));
                systemName.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams nameParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                nameParams.bottomMargin = dpToPx(24);
                systemName.setLayoutParams(nameParams);
                dialogView.addView(systemName);

                progressText = new TextView(this);
                progressText.setText("Preparing...");
                progressText.setTextColor(Color.parseColor("#EBEBF0"));
                progressText.setTextSize(14);
                progressText.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams progressTextParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                progressTextParams.bottomMargin = dpToPx(20);
                progressText.setLayoutParams(progressTextParams);
                dialogView.addView(progressText);

                progressBar = new ProgressBar(this, null, android.R.attr.progressBarStyleHorizontal);
                progressBar.setMax(100);
                progressBar.setProgress(0);
                LinearLayout.LayoutParams progressBarParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    dpToPx(6)
                );
                progressBarParams.bottomMargin = dpToPx(16);
                progressBar.setLayoutParams(progressBarParams);

                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                        progressBar.setProgressTintList(android.content.res.ColorStateList.valueOf(Color.parseColor("#0A84FF")));
                        progressBar.setProgressBackgroundTintList(android.content.res.ColorStateList.valueOf(Color.parseColor("#3A3A3C")));
                    }
                dialogView.addView(progressBar);

                fileSizeText = new TextView(this);
                fileSizeText.setText("0%");
                fileSizeText.setTextColor(Color.parseColor("#0A84FF"));
                fileSizeText.setTextSize(20);
                fileSizeText.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                fileSizeText.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams fileSizeParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                fileSizeParams.topMargin = dpToPx(8);
                fileSizeParams.bottomMargin = dpToPx(12);
                fileSizeText.setLayoutParams(fileSizeParams);
                dialogView.addView(fileSizeText);

                LinearLayout speedLayout = new LinearLayout(this);
                speedLayout.setOrientation(LinearLayout.HORIZONTAL);
                speedLayout.setGravity(Gravity.CENTER);
                speedLayout.setLayoutParams(new LinearLayout.LayoutParams(
                                                LinearLayout.LayoutParams.MATCH_PARENT,
                                                LinearLayout.LayoutParams.WRAP_CONTENT
                                            ));

                speedText = new TextView(this);
                speedText.setText("0 KB/s");
                speedText.setTextColor(Color.parseColor("#8E8E93"));
                speedText.setTextSize(13);
                speedLayout.addView(speedText);

                dialogView.addView(speedLayout);

                Button cancelButton = createGlassButton("Cancel");
                LinearLayout.LayoutParams cancelParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    dpToPx(48)
                );
                cancelParams.topMargin = dpToPx(20);
                cancelButton.setLayoutParams(cancelParams);
                cancelButton.setOnClickListener(new View.OnClickListener() {
                            @Override
                            public void onClick(View v) {
                                    if (downloadTask != null) {
                                            downloadTask.cancel(true);
                                        }
                                    if (downloadDialog != null && downloadDialog.isShowing()) {
                                            downloadDialog.dismiss();
                                            downloadDialog = null;
                                        }
                                    showMainMenu();
                                }
                        });
                dialogView.addView(cancelButton);

                AlertDialog.Builder builder = new AlertDialog.Builder(this);
                builder.setView(dialogView);
                builder.setCancelable(false);
                downloadDialog = builder.create();
                if (downloadDialog.getWindow() != null) {
                        downloadDialog.getWindow().setBackgroundDrawableResource(android.R.color.transparent);
                    }
                downloadDialog.show();

                startDownload();
            }

        private void startDownload() {
                if (currentSystemConfig == null) return;

                String savepath = getFilesDir().getAbsolutePath() + "/" + currentSystemConfig.libName;

                // Convert hook libraries list to JSON string
                String hookLibsJson = "[]";
                if (currentSystemConfig.hookLibs != null && !currentSystemConfig.hookLibs.isEmpty()) {
                        try {
                                org.json.JSONArray jsonArray = new org.json.JSONArray();
                                for (String url : currentSystemConfig.hookLibs) {
                                        jsonArray.put(url);
                                    }
                                hookLibsJson = jsonArray.toString();
                            } catch (Exception e) {
                                Log.e("Download", "Error creating hook libs JSON", e);
                            }
                    }

                downloadTask = new FileDownloadAndInjectTask();
                downloadTask.execute(
                    currentSystemConfig.downloadUrl, 
                    savepath, 
                    currentSystemConfig.libName, 
                    currentSystemConfig.gameActivity,
                    currentSystemConfig.eglUrl,
                    currentSystemConfig.md5,
                    hookLibsJson
                );
            }

        private void showErrorDialog(String title, String message) {
                dismissCurrentDialog();

                LinearLayout dialogView = createGlassContainer();

                TextView titleView = new TextView(this);
                titleView.setText(title);
                titleView.setTextColor(Color.parseColor("#FF453A"));
                titleView.setTextSize(20);
                titleView.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                titleView.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams titleParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                titleParams.bottomMargin = dpToPx(12);
                titleView.setLayoutParams(titleParams);
                dialogView.addView(titleView);

                TextView messageView = new TextView(this);
                messageView.setText(message);
                messageView.setTextColor(Color.parseColor("#EBEBF0"));
                messageView.setTextSize(15);
                messageView.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams messageParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                messageParams.bottomMargin = dpToPx(24);
                messageView.setLayoutParams(messageParams);
                dialogView.addView(messageView);

                LinearLayout buttonLayout = new LinearLayout(this);
                buttonLayout.setOrientation(LinearLayout.HORIZONTAL);
                buttonLayout.setGravity(Gravity.CENTER);
                buttonLayout.setLayoutParams(new LinearLayout.LayoutParams(
                                                 LinearLayout.LayoutParams.MATCH_PARENT,
                                                 LinearLayout.LayoutParams.WRAP_CONTENT
                                             ));

                Button retryButton = createGlassButton("Retry");
                LinearLayout.LayoutParams retryParams = new LinearLayout.LayoutParams(
                    0,
                    dpToPx(48)
                );
                retryParams.weight = 1f;
                retryParams.rightMargin = dpToPx(8);
                retryButton.setLayoutParams(retryParams);
                retryButton.setOnClickListener(new View.OnClickListener() {
                            @Override
                            public void onClick(View v) {
                                    fetchConfig();
                                }
                        });
                buttonLayout.addView(retryButton);

                Button menuButton = createGlassButton("Menu");
                LinearLayout.LayoutParams menuParams = new LinearLayout.LayoutParams(
                    0,
                    dpToPx(48)
                );
                menuParams.weight = 1f;
                menuParams.leftMargin = dpToPx(8);
                menuButton.setLayoutParams(menuParams);
                menuButton.setOnClickListener(new View.OnClickListener() {
                            @Override
                            public void onClick(View v) {
                                    showMainMenu();
                                }
                        });
                buttonLayout.addView(menuButton);

                dialogView.addView(buttonLayout);

                AlertDialog.Builder builder = new AlertDialog.Builder(this);
                builder.setView(dialogView);
                builder.setCancelable(false);
                currentDialog = builder.create();
                if (currentDialog.getWindow() != null) {
                        currentDialog.getWindow().setBackgroundDrawableResource(android.R.color.transparent);
                    }
                currentDialog.show();
            }

        private class FileDownloadAndInjectTask extends AsyncTask<String, Integer, Boolean> {
                private long serverLastModified = 0;
                private String currentLibName = "";
                private String currentGameActivity = "";
                private String currentEglUrl = null;
                private String currentMd5 = null;
                private List<String> currentHookLibs = new ArrayList<>();
                private long fileSize = 0;
                private boolean isCancelledByUser = false;
                private boolean isDownloaded = false;
                private File downloadedFile = null;

                @Override
                protected void onPreExecute() {
                        downloadStartTime = System.currentTimeMillis();
                        downloadedBytes = 0;
                        isCancelledByUser = false;
                        isDownloaded = false;
                        downloadedFile = null;
                    }

                @Override
                protected Boolean doInBackground(String... strings) {
                        String fileURL = strings[0];
                        String savePath = strings[1];
                        currentLibName = strings[2];
                        currentGameActivity = strings[3];
                        currentEglUrl = strings.length > 4 ? strings[4] : null;
                        currentMd5 = strings.length > 5 ? strings[5] : null;

                        // Parse hook libraries if provided
                        if (strings.length > 6 && strings[6] != null && !strings[6].isEmpty()) {
                                try {
                                        org.json.JSONArray hookArray = new org.json.JSONArray(strings[6]);
                                        for (int i = 0; i < hookArray.length(); i++) {
                                                currentHookLibs.add(hookArray.getString(i));
                                            }
                                        Log.i("Download", "Found " + currentHookLibs.size() + " hook libraries to download");
                                    } catch (Exception e) {
                                        Log.e("Download", "Error parsing hook libs", e);
                                    }
                            }

                        try {
                                // Step 1: Download EglBridge (libYhook.so) if URL provided
                                if (currentEglUrl != null && !currentEglUrl.isEmpty()) {
                                        Log.i("Download", "Downloading EglBridge from: " + currentEglUrl);
                                        boolean eglDownloaded = downloadSingleLibrary(currentEglUrl, EGL_LIB_NAME, "last_modified_egl");
                                        if (!eglDownloaded) {
                                                Log.w("Download", "EglBridge download failed, continuing without it");
                                            } else {
                                                // Load EglBridge immediately after download
                                                File eglFile = new File(getFilesDir(), EGL_LIB_NAME);
                                                if (eglFile.exists() && isValidLibrary(eglFile)) {
                                                        try {
                                                                System.load(eglFile.getAbsolutePath());
                                                                Log.i("LibraryLoad", "EglBridge loaded successfully");
                                                            } catch (Exception e) {
                                                                Log.e("LibraryLoad", "Failed to load EglBridge", e);
                                                            }
                                                    }
                                            }
                                    }

                                // Step 2: Download and LOAD hook libraries (lib4hook.so, libAstxmark.so)
                                for (int i = 0; i < currentHookLibs.size(); i++) {
                                        String hookUrl = currentHookLibs.get(i);
                                        if (hookUrl != null && !hookUrl.isEmpty()) {
                                                String hookLibName = "libhook" + i + ".so";
                                                String prefKey = "last_modified_hook" + i;

                                                Log.i("Download", "Downloading hook library " + i + " from: " + hookUrl);
                                                boolean hookDownloaded = downloadSingleLibrary(hookUrl, hookLibName, prefKey);
                                                if (hookDownloaded) {
                                                        File hookFile = new File(getFilesDir(), hookLibName);
                                                        if (hookFile.exists() && isValidLibrary(hookFile)) {
                                                                try {
                                                                        System.load(hookFile.getAbsolutePath());
                                                                        Log.i("LibraryLoad", "Hook library " + i + " loaded successfully: " + hookLibName);
                                                                    } catch (Exception e) {
                                                                        Log.e("LibraryLoad", "Failed to load hook library " + i, e);
                                                                    }
                                                            }
                                                    } else {
                                                        Log.w("Download", "Hook library " + i + " download failed");
                                                    }
                                            }
                                    }

                                // Step 3: Download main library
                                Log.i("Download", "Downloading main library from: " + fileURL);
                                boolean mainDownloaded = downloadSingleLibrary(fileURL, currentLibName, "last_modified_" + currentLibName);
                                if (!mainDownloaded) {
                                        Log.e("Download", "Main library download failed");
                                        return false;
                                    }

                                isDownloaded = true;
                                Log.i("Download", "All libraries downloaded successfully");
                                return true;

                            } catch (Exception e) {
                                if (!isCancelledByUser) {
                                        Log.e("Download", "Download error", e);
                                    }
                                return false;
                            }
                    }

                private boolean downloadSingleLibrary(String urlStr, String libName, String prefKey) throws IOException {
                        URL url = new URL(urlStr);
                        HttpURLConnection httpConn = (HttpURLConnection) url.openConnection();
                        httpConn.setConnectTimeout(10000);
                        httpConn.setReadTimeout(10000);

                        try {
                                int responseCode = httpConn.getResponseCode();
                                if (responseCode != HttpURLConnection.HTTP_OK) {
                                        Log.e("Download", "Failed to download: " + libName + " - Response: " + responseCode);
                                        return false;
                                    }

                                serverLastModified = httpConn.getLastModified();
                                long storedLastModified = getLastModifiedTimeFromPrefs(prefKey);

                                File libFile = new File(getFilesDir(), libName);

                                // Check if file exists and is up to date
                                if (serverLastModified == storedLastModified && libFile.exists()) {
                                        Log.i("Download", "Library already up to date: " + libName);
                                        downloadedFile = libFile;
                                        publishProgress(100);
                                        return true;
                                    }

                                // Delete old file if exists
                                if (libFile.exists()) {
                                        libFile.delete();
                                    }

                                fileSize = httpConn.getContentLength();
                                byte[] buffer = new byte[8192];
                                int bytesRead;
                                long totalBytesRead = 0;

                                File tempFile = new File(getFilesDir(), libName + ".tmp");
                                if (tempFile.exists()) {
                                        tempFile.delete();
                                    }

                                try {
                                        try (java.io.InputStream inputStream = httpConn.getInputStream();
                                        FileOutputStream outputStream = new FileOutputStream(tempFile)) {

                                                while ((bytesRead = inputStream.read(buffer)) != -1) {
                                                        if (isCancelled()) {
                                                                isCancelledByUser = true;
                                                                tempFile.delete();
                                                                return false;
                                                            }

                                                        outputStream.write(buffer, 0, bytesRead);
                                                        totalBytesRead += bytesRead;
                                                        downloadedBytes = totalBytesRead;

                                                        int progress = fileSize > 0 ? (int) ((totalBytesRead * 100) / fileSize) : 0;
                                                        publishProgress(progress);
                                                    }
                                            }
                                    } catch (IOException e) {
                                        tempFile.delete();
                                        throw e;
                                    }

                                // Rename temp file to final name
                                if (!tempFile.renameTo(libFile)) {
                                        tempFile.delete();
                                        return false;
                                    }

                                downloadedFile = libFile;
                                saveLastModifiedTime(prefKey, serverLastModified);
                                Log.i("Download", "Downloaded successfully: " + libName + " (" + libFile.length() + " bytes)");
                                return true;

                            } finally {
                                httpConn.disconnect();
                            }
                    }

                private String calculateMD5(File file) {
                        try {
                                MessageDigest md = MessageDigest.getInstance("MD5");
                                java.io.FileInputStream fis = new java.io.FileInputStream(file);
                                byte[] buffer = new byte[8192];
                                int bytesRead;
                                while ((bytesRead = fis.read(buffer)) != -1) {
                                        md.update(buffer, 0, bytesRead);
                                    }
                                fis.close();
                                byte[] digest = md.digest();
                                StringBuilder sb = new StringBuilder();
                                for (byte b : digest) {
                                        sb.append(String.format("%02x", b));
                                    }
                                return sb.toString();
                            } catch (Exception e) {
                                Log.e("MD5", "Error calculating MD5", e);
                                return null;
                            }
                    }

                @Override
                protected void onProgressUpdate(Integer... values) {
                        if (downloadDialog == null || !downloadDialog.isShowing() || isCancelled()) {
                                return;
                            }

                        if (values.length > 0 && values[0] != null) {
                                int progress = values[0];
                                progressBar.setProgress(progress);
                                fileSizeText.setText(progress + "%");

                                double elapsedTime = (System.currentTimeMillis() - downloadStartTime) / 1000.0;
                                if (elapsedTime > 0) {
                                        double speed = downloadedBytes / elapsedTime;
                                        String speedTextValue;
                                        if (speed > 1024 * 1024) {
                                                speedTextValue = String.format("%.1f MB/s", speed / (1024.0 * 1024.0));
                                            } else if (speed > 1024) {
                                                speedTextValue = String.format("%.1f KB/s", speed / 1024.0);
                                            } else {
                                                speedTextValue = String.format("%.0f B/s", speed);
                                            }
                                        speedText.setText(speedTextValue);
                                    }

                                String fileSizeMB = String.format("%.2f", fileSize / (1024.0 * 1024.0));
                                String downloadedMB = String.format("%.2f", downloadedBytes / (1024.0 * 1024.0));
                                progressText.setText(downloadedMB + " / " + fileSizeMB + " MB");
                            }
                    }

                @Override
                protected void onPostExecute(Boolean result) {
                        if (currentSystemConfig == null) return;

                        final File libFile = downloadedFile;
                        final File eglFile = new File(getFilesDir(), EGL_LIB_NAME);

                        // Check if download succeeded and file exists
                        if (!result || libFile == null || !libFile.exists()) {
                                if (downloadDialog != null && downloadDialog.isShowing()) {
                                        downloadDialog.dismiss();
                                        downloadDialog = null;
                                    }
                                showErrorDialog("Download Failed", "Library download failed or corrupted. Please try again.");
                                return;
                            }

                        saveLastUpdateTime(currentSystemConfig.libName);

                        try {
                                progressText.setText("Loading libraries...");
                                fileSizeText.setText("100%");
                                speedText.setText("Complete");

                                // Load EGL bridge if available
                                if (eglFile.exists() && isValidLibrary(eglFile)) {
                                        try {
                                                System.load(eglFile.getAbsolutePath());
                                                Log.i("LibraryLoad", "EglBridge loaded successfully");
                                            } catch (Exception e) {
                                                Log.e("LibraryLoad", "Failed to load EglBridge", e);
                                            }
                                    }

                                // Load hook libraries
                                for (int i = 0; i < currentHookLibs.size(); i++) {
                                        File hookFile = new File(getFilesDir(), "libhook" + i + ".so");
                                        if (hookFile.exists() && isValidLibrary(hookFile)) {
                                                try {
                                                        System.load(hookFile.getAbsolutePath());
                                                        Log.i("LibraryLoad", "Hook library " + i + " loaded successfully");
                                                    } catch (Exception e) {
                                                        Log.e("LibraryLoad", "Failed to load hook library " + i, e);
                                                    }
                                            }
                                    }

                                // Validate main library
                                if (!isValidLibrary(libFile)) {
                                        if (downloadDialog != null && downloadDialog.isShowing()) {
                                                downloadDialog.dismiss();
                                                downloadDialog = null;
                                            }
                                        showErrorDialog("Injection Failed", "Library file is corrupted or invalid.");
                                        return;
                                    }

                                // Load main library LAST
                                System.load(libFile.getAbsolutePath());
                                isLibraryLoaded.set(true);

                                // Pass Egl URL to native
                                if (currentEglUrl != null && !currentEglUrl.isEmpty()) {
                                        applyAhookSafetyUrl(currentEglUrl);
                                    }

                                Log.i("LibraryLoad", "Main library loaded successfully: " + libFile.getName());

                                if (downloadDialog != null && downloadDialog.isShowing()) {
                                        downloadDialog.dismiss();
                                        downloadDialog = null;
                                    }

                                // Show success dialog (which will auto-launch)
                                showSuccessDialog(currentSystemConfig.name);

                            } catch (Exception e) {
                                Log.e("LibraryLoad", "Failed to load library", e);
                                isLibraryLoaded.set(false);
                                if (downloadDialog != null && downloadDialog.isShowing()) {
                                        downloadDialog.dismiss();
                                        downloadDialog = null;
                                    }
                                showErrorDialog("Injection Failed", "Failed to load library: " + e.getMessage());
                            }
                    }

                private boolean isValidLibrary(File file) {
                        if (!file.exists() || file.length() == 0) {
                                return false;
                            }

                        // Check if file has proper ELF header (for .so files)
                        try {
                                java.io.RandomAccessFile raf = new java.io.RandomAccessFile(file, "r");
                                byte[] magic = new byte[4];
                                raf.read(magic);
                                raf.close();
                                // ELF magic: 0x7F 'E' 'L' 'F'
                                return magic[0] == 0x7F && magic[1] == 'E' && magic[2] == 'L' && magic[3] == 'F';
                            } catch (Exception e) {
                                return false;
                            }
                    }

                @Override
                protected void onCancelled() {
                        if (downloadDialog != null && downloadDialog.isShowing()) {
                                downloadDialog.dismiss();
                                downloadDialog = null;
                            }
                        showMainMenu();
                    }

                private long getLastModifiedTimeFromPrefs(String key) {
                        SharedPreferences prefs = getSharedPreferences(LIB_PREFS, Context.MODE_PRIVATE);
                        return prefs.getLong(key, 0);
                    }

                private void saveLastModifiedTime(String key, long lastModified) {
                        SharedPreferences prefs = getSharedPreferences(LIB_PREFS, Context.MODE_PRIVATE);
                        SharedPreferences.Editor editor = prefs.edit();
                        editor.putLong(key, lastModified);
                        editor.apply();
                    }

                private void saveLastUpdateTime(String libName) {
                        SharedPreferences prefs = getSharedPreferences(LIB_PREFS, Context.MODE_PRIVATE);
                        SharedPreferences.Editor editor = prefs.edit();

                        java.text.SimpleDateFormat sdf = new java.text.SimpleDateFormat("yyyy-MM-dd hh:mm:ss a", java.util.Locale.getDefault());
                        String currentTime = sdf.format(new java.util.Date());

                        editor.putString(libName + "_last_update_time", currentTime);
                        editor.apply();
                    }
            }

        private void showSuccessDialog(final String systemName) {
                dismissCurrentDialog();

                LinearLayout dialogView = createGlassContainer();

                TextView iconView = new TextView(this);
                iconView.setText("✓");
                iconView.setTextColor(Color.parseColor("#34C759"));
                iconView.setTextSize(48);
                iconView.setTypeface(Typeface.DEFAULT_BOLD);
                iconView.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams iconParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                iconParams.bottomMargin = dpToPx(16);
                iconView.setLayoutParams(iconParams);
                dialogView.addView(iconView);

                TextView titleView = new TextView(this);
                titleView.setText("Success");
                titleView.setTextColor(Color.WHITE);
                titleView.setTextSize(24);
                titleView.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                titleView.setGravity(Gravity.CENTER);
                titleView.setLetterSpacing(-0.02f);
                LinearLayout.LayoutParams titleParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                titleParams.bottomMargin = dpToPx(8);
                titleView.setLayoutParams(titleParams);
                dialogView.addView(titleView);

                TextView messageView = new TextView(this);
                messageView.setText(systemName + " injected successfully");
                messageView.setTextColor(Color.parseColor("#98989E"));
                messageView.setTextSize(15);
                messageView.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams messageParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                messageParams.bottomMargin = dpToPx(28);
                messageView.setLayoutParams(messageParams);
                dialogView.addView(messageView);

                // Add a loading indicator while preparing to launch
                ProgressBar launchProgress = new ProgressBar(this);
                launchProgress.setIndeterminate(true);
                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                        launchProgress.setIndeterminateTintList(android.content.res.ColorStateList.valueOf(Color.parseColor("#0A84FF")));
                    }
                LinearLayout.LayoutParams progressParams = new LinearLayout.LayoutParams(
                    dpToPx(32), 
                    dpToPx(32)
                );
                progressParams.gravity = Gravity.CENTER;
                progressParams.bottomMargin = dpToPx(16);
                launchProgress.setLayoutParams(progressParams);
                dialogView.addView(launchProgress);

                TextView launchStatus = new TextView(this);
                launchStatus.setText("Preparing to launch...");
                launchStatus.setTextColor(Color.parseColor("#98989E"));
                launchStatus.setTextSize(13);
                launchStatus.setGravity(Gravity.CENTER);
                LinearLayout.LayoutParams statusParams = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                statusParams.bottomMargin = dpToPx(20);
                launchStatus.setLayoutParams(statusParams);
                dialogView.addView(launchStatus);

                AlertDialog.Builder builder = new AlertDialog.Builder(this);
                builder.setView(dialogView);
                builder.setCancelable(false);
                currentDialog = builder.create();
                if (currentDialog.getWindow() != null) {
                        currentDialog.getWindow().setBackgroundDrawableResource(android.R.color.transparent);
                    }
                currentDialog.show();

                // Automatically launch after ensuring libraries are loaded
                autoLaunchGame(systemName, launchStatus);
            }

        private void autoLaunchGame(final String systemName, final TextView statusView) {
                // Check if library is loaded immediately
                if (isLibraryLoaded.get()) {
                        statusView.setText("Launching game...");
                        // Small delay to show the status message
                        mainHandler.postDelayed(new Runnable() {
                                    @Override
                                    public void run() {
                                            startGame(currentSystemConfig.gameActivity);
                                        }
                                }, 500);
                        return;
                    }

                // If not loaded yet, wait for it with a timeout
                final int maxAttempts = 50; // 5 seconds (50 * 100ms)
                final int[] attempts = {0};

                mainHandler.post(new Runnable() {
                            @Override
                            public void run() {
                                    if (isLibraryLoaded.get()) {
                                            statusView.setText("Launching game...");
                                            mainHandler.postDelayed(new Runnable() {
                                                        @Override
                                                        public void run() {
                                                                startGame(currentSystemConfig.gameActivity);
                                                            }
                                                    }, 500);
                                        } else if (attempts[0] < maxAttempts) {
                                            attempts[0]++;
                                            statusView.setText("Loading library... (" + (attempts[0] * 100) + "ms)");
                                            mainHandler.postDelayed(this, 100);
                                        } else {
                                            // Timeout - library failed to load
                                            statusView.setTextColor(Color.parseColor("#FF453A"));
                                            statusView.setText("Library load timeout. Please try again.");

                                            // Add a retry button
                                            Button retryButton = createGlassButton("Retry");
                                            LinearLayout.LayoutParams retryParams = new LinearLayout.LayoutParams(
                                                LinearLayout.LayoutParams.MATCH_PARENT,
                                                dpToPx(48)
                                            );
                                            retryParams.topMargin = dpToPx(16);
                                            retryButton.setLayoutParams(retryParams);
                                            retryButton.setOnClickListener(new View.OnClickListener() {
                                                        @Override
                                                        public void onClick(View v) {
                                                                if (currentDialog != null && currentDialog.isShowing()) {
                                                                        currentDialog.dismiss();
                                                                    }
                                                                showMainMenu();
                                                            }
                                                    });

                                            // Add retry button to dialog
                                            if (currentDialog != null && currentDialog.isShowing()) {
                                                    LinearLayout dialogView = (LinearLayout) currentDialog.findViewById(android.R.id.content);
                                                    if (dialogView != null) {
                                                            dialogView.addView(retryButton);
                                                        }
                                                }
                                        }
                                }
                        });
            }

        private void startGame(String gameActivity) {
                try {
                        if (!isLibraryLoaded.get()) {
                                Toast.makeText(this, "Library not loaded. Please wait.", Toast.LENGTH_SHORT).show();
                                return;
                            }

                        try {
                                Intent intent = new Intent();
                                intent.setClassName("com.tencent.tmgp.cod", gameActivity);
                                intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
                                if (getPackageManager().resolveActivity(intent, 0) != null) {
                                        startActivity(intent);
                                        finish();
                                        return;
                                    }
                            } catch (Exception e) {
                                Log.d("StartGame", "Direct launch failed", e);
                            }

                        try {
                                Class<?> activityClass = Class.forName(gameActivity);
                                Intent intent = new Intent(this, activityClass);
                                intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
                                startActivity(intent);
                                finish();
                                return;
                            } catch (ClassNotFoundException e) {
                                Log.d("StartGame", "Class not found via Class.forName");
                            }

                        try {
                                Intent launchIntent = getPackageManager().getLaunchIntentForPackage("com.tencent.tmgp.cod");
                                if (launchIntent != null) {
                                        launchIntent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
                                        startActivity(launchIntent);
                                        finish();
                                        return;
                                    }
                            } catch (Exception e) {
                                Log.d("StartGame", "Package launch failed", e);
                            }

                        try {
                                Intent searchIntent = new Intent(Intent.ACTION_MAIN);
                                searchIntent.addCategory(Intent.CATEGORY_LAUNCHER);
                                searchIntent.setPackage("com.tencent.tmgp.cod");
                                if (getPackageManager().resolveActivity(searchIntent, 0) != null) {
                                        searchIntent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
                                        startActivity(searchIntent);
                                        finish();
                                        return;
                                    }
                            } catch (Exception e) {
                                Log.d("StartGame", "Search launch failed", e);
                            }

                        showErrorDialog("Launch Failed", 
                                        "Game not found. Please make sure the game is installed.");

                    } catch (Exception e) {
                        Log.e("StartGame", "Failed to start game", e);
                        showErrorDialog("Launch Failed", 
                                        "Cannot launch game: " + e.getMessage());
                    }
            }

        // Native method for passing URL to C++
        private static native void applyAhookSafetyUrl(String url);

        // === iOS 26 GLASS UI COMPONENTS ===

        private LinearLayout createGlassContainer() {
                LinearLayout container = new LinearLayout(this);
                container.setOrientation(LinearLayout.VERTICAL);
                LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(
                    dpToPx(300),
                    LinearLayout.LayoutParams.WRAP_CONTENT
                );
                container.setLayoutParams(params);
                container.setPadding(dpToPx(16), dpToPx(20), dpToPx(16), dpToPx(20));
                container.setBackground(createGlassBackgroundDrawable());
                container.setGravity(Gravity.CENTER);
                return container;
            }

        private GradientDrawable createGlassBackgroundDrawable() {
                GradientDrawable drawable = new GradientDrawable();
                drawable.setShape(GradientDrawable.RECTANGLE);

                int[] colors = {
                        Color.parseColor("#E61C1C1E"),
                        Color.parseColor("#E628282A")
                    };
                drawable.setColors(colors);
                drawable.setOrientation(GradientDrawable.Orientation.TOP_BOTTOM);
                drawable.setCornerRadius(dpToPx(20));

                drawable.setStroke(dpToPx(1), Color.parseColor("#40FFFFFF"));

                return drawable;
            }

        private GradientDrawable createGlassCardDrawable() {
                GradientDrawable drawable = new GradientDrawable();
                drawable.setShape(GradientDrawable.RECTANGLE);
                drawable.setColor(Color.parseColor("#1C1C1E"));
                drawable.setCornerRadius(dpToPx(14));
                drawable.setStroke(dpToPx(1), Color.parseColor("#30FFFFFF"));
                return drawable;
            }

        private GradientDrawable createGlassPillDrawable(int color) {
                GradientDrawable drawable = new GradientDrawable();
                drawable.setShape(GradientDrawable.RECTANGLE);
                drawable.setColor(color);
                drawable.setCornerRadius(dpToPx(50));
                return drawable;
            }

        private Button createGlassButton(String text) {
                Button button = new Button(this);
                button.setText(text);
                button.setTextColor(Color.WHITE);
                button.setTextSize(15);
                button.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
                button.setLetterSpacing(-0.01f);
                button.setBackground(createGlassCardDrawable());
                button.setPadding(dpToPx(16), dpToPx(12), dpToPx(16), dpToPx(12));

                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                        button.setStateListAnimator(null);
                        button.setElevation(0);
                    }

                return button;
            }

        private int getStatusColor(String status) {
                String statusUpper = status.toUpperCase();
                if (statusUpper.equals("ONLINE")) {
                        return Color.parseColor("#34C759");
                    } else if (statusUpper.equals("OFFLINE")) {
                        return Color.parseColor("#FF453A");
                    } else if (statusUpper.equals("MAINTENANCE")) {
                        return Color.parseColor("#FF9F0A");
                    } else {
                        return Color.parseColor("#8E8E93");
                    }
            }

        private int dpToPx(int dp) {
                return (int) TypedValue.applyDimension(
                    TypedValue.COMPLEX_UNIT_DIP, 
                    dp, 
                    getResources().getDisplayMetrics()
                );
            }
    }
