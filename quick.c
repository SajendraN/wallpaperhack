#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Preview window size
#define WINDOW_WIDTH  800
#define WINDOW_HEIGHT 450

// Export resolution targets
#define DESKTOP_WIDTH  1920
#define DESKTOP_HEIGHT 1080
#define FOURK_WIDTH    3840
#define FOURK_HEIGHT   2160
#define PHONE_WIDTH    1080
#define PHONE_HEIGHT   1920

// Weather parameters struct
typedef struct WeatherData {
    float temp_f;       // Drives color warmth (cool dawn blues to warm sunset amber)
    float wind_speed;   // Drives ribbon turbulence and blade bending
    float humidity;     // Drives mist density, rain intensity, and cloud volume
} WeatherData;

// Function declarations
WeatherData LoadWeatherData(void);
void DrawArtwork(int width, int height, WeatherData weather);
void DrawSkyAndCelestialGlow(int width, int height, WeatherData weather);
void DrawMistAndClouds(int width, int height, WeatherData weather);
void DrawMountainRidges(int width, int height, WeatherData weather);
void DrawReflectiveRiver(int width, int height, WeatherData weather);
void DrawWindRibbons(int width, int height, WeatherData weather);
void DrawRainOverlay(int width, int height, WeatherData weather);
void DrawForegroundReeds(int width, int height, WeatherData weather);
void ExportWallpaper(int width, int height, const char *filename, WeatherData weather);
void SaveAllWallpapers(WeatherData weather);

int main(void) {
    // 1. Fetch current weather data via Python script
    puts("Calling Python script to fetch local weather...");
    int status = system("python weather.py");
    if (status != 0) {
        puts("Notice: weather.py failed or not found. Falling back to default weather.");
    }

    WeatherData weather = LoadWeatherData();
    printf("Loaded Weather -> Temp: %.1f F | Wind: %.1f mph | Humidity: %.1f%%\n",
           weather.temp_f, weather.wind_speed, weather.humidity);

    // 2. Initialize Raylib window
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Weather as a Pattern - Raylib 5.5");
    SetTargetFPS(60);

    // 3. Application loop
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_SPACE)) {
            SaveAllWallpapers(weather);
        }

        BeginDrawing();
            ClearBackground(BLACK);

            // Render complete artistic composition
            DrawArtwork(WINDOW_WIDTH, WINDOW_HEIGHT, weather);

            // Interface overlay
            DrawRectangle(15, 15, 340, 50, Fade(BLACK, 0.55f));
            DrawText("WEATHER AS A PATTERN", 25, 22, 16, RAYWHITE);
            DrawText("Press [SPACE] to export 1080p, 4K & Phone wallpapers", 25, 42, 11, GOLD);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// Read weather parameters exported by Python or fall back to defaults
WeatherData LoadWeatherData(void) {
    WeatherData weather = { 84.0f, 7.5f, 78.0f }; // Defaults
    FILE *file = fopen("weather.txt", "r");
    if (file != NULL) {
        if (fscanf(file, "%f,%f,%f", &weather.temp_f, &weather.wind_speed, &weather.humidity) != 3) {
            puts("Error parsing weather.txt. Using fallback values.");
        }
        fclose(file);
    } else {
        puts("weather.txt not found. Using fallback values.");
    }
    return weather;
}

// Master rendering function composing all atmospheric layers top-to-bottom
void DrawArtwork(int width, int height, WeatherData weather) {
    DrawSkyAndCelestialGlow(width, height, weather);
    DrawMistAndClouds(width, height, weather);
    DrawMountainRidges(width, height, weather);
    DrawReflectiveRiver(width, height, weather);
    DrawWindRibbons(width, height, weather);
    DrawRainOverlay(width, height, weather);
    DrawForegroundReeds(width, height, weather);
}

// 1. SKY & CELESTIAL GLOW: Soft gradient sky transitioning with temperature
void DrawSkyAndCelestialGlow(int width, int height, WeatherData weather) {
    float warmth = (weather.temp_f - 30.0f) / 70.0f; // Normalized [0.0 - 1.0]
    if (warmth < 0.0f) warmth = 0.0f;
    if (warmth > 1.0f) warmth = 1.0f;

    Color topSky = {
        (unsigned char)(15 + 120 * warmth),
        (unsigned char)(25 + 65 * warmth),
        (unsigned char)(85 - 20 * warmth),
        255
    };
    Color bottomSky = {
        (unsigned char)(210 + 45 * warmth),
        (unsigned char)(110 + 75 * warmth),
        (unsigned char)(70 + 80 * warmth),
        255
    };

    DrawRectangleGradientV(0, 0, width, height, topSky, bottomSky);

    // Sun / Celestial disk sitting near the horizon
    float scale = (float)height / 450.0f;
    Vector2 sunCenter = { width * 0.28f, height * 0.44f };
    float sunRadius = 30.0f * scale;

    DrawCircleGradient((int)sunCenter.x, (int)sunCenter.y, sunRadius * 3.5f, Fade(GOLD, 0.35f), Fade(ORANGE, 0.0f));
    DrawCircleGradient((int)sunCenter.x, (int)sunCenter.y, sunRadius * 1.8f, RAYWHITE, Fade(GOLD, 0.7f));
    DrawCircleV(sunCenter, sunRadius * 0.85f, WHITE);
}

// 2. MIST & CLOUDS: Soft atmospheric mist clusters driven by humidity
void DrawMistAndClouds(int width, int height, WeatherData weather) {
    float scale = (float)height / 450.0f;
    int cloudCount = 6 + (int)(weather.humidity / 12.0f);

    for (int i = 0; i < cloudCount; i++) {
        float cx = fmodf((i * 210.0f) + width * 0.15f, (float)width);
        float cy = (height * 0.18f) + sinf(i * 1.4f) * (25.0f * scale);
        float rx = (100.0f + (i % 4) * 35.0f) * scale;
        float ry = (22.0f + (i % 3) * 8.0f) * scale;

        Color cloudColor = Fade(RAYWHITE, 0.05f + (weather.humidity * 0.0012f));
        DrawEllipse((int)cx, (int)cy, rx, ry, cloudColor);
    }
}

// 3. MOUNTAIN RIDGES: Overlapping mountain silhouettes with atmospheric depth
void DrawMountainRidges(int width, int height, WeatherData weather) {
    float scale = (float)height / 450.0f;
    int layers = 5;

    for (int l = 0; l < layers; l++) {
        float depth = (float)l / layers;
        int baseY = (int)(height * (0.42f + depth * 0.14f));

        Color mountainColor = {
            (unsigned char)(85 - l * 14),
            (unsigned char)(50 + l * 8),
            (unsigned char)(100 - l * 12),
            255
        };

        int xStep = (int)(3 * scale + 1);
        for (int x = 0; x < width; x += xStep) {
            float h = sinf(x * (0.004f / scale) + l * 2.1f) * (55.0f * scale) +
                      sinf(x * (0.012f / scale) + l) * (20.0f * scale);
            int peakY = baseY + (int)h;

            DrawRectangle(x, peakY, xStep + 1, height - peakY, mountainColor);
        }

        // Soft inter-ridge haze fog
        Color haze = { 220, 215, 230, (unsigned char)(weather.humidity * 0.35f) };
        DrawRectangle(0, baseY - 4, width, (int)(20 * scale), Fade(haze, 0.10f));
    }
}

// 4. REFLECTIVE RIVER: Water channel reflecting sky warmth and wind ripples
void DrawReflectiveRiver(int width, int height, WeatherData weather) {
    int horizonY = (int)(height * 0.54f);
    float scale = (float)height / 450.0f;

    for (int y = horizonY; y < height; y++) {
        float progress = (float)(y - horizonY) / (float)(height - horizonY);

        float centerX = width * 0.46f + sinf(progress * 3.8f) * (width * 0.15f);
        float riverWidth = (10.0f * scale) + powf(progress, 2.0f) * (width * 0.55f);

        float ripple = sinf(y * 0.08f) * (weather.wind_speed * 0.5f * scale);
        int leftX = (int)(centerX - riverWidth * 0.5f + ripple);
        int rightX = (int)(centerX + riverWidth * 0.5f + ripple);

        Color waterColor = ColorAlphaBlend(
            (Color){ 235, 155, 95, 255 },  // Sunset reflection
            (Color){ 45, 105, 185, 220 },  // Deep water indigo
            Fade(WHITE, progress * 0.5f)
        );

        DrawLine(leftX, y, rightX, y, waterColor);
    }
}

// 5. WIND RIBBONS: Smooth flowing wind currents weaving through the landscape
void DrawWindRibbons(int width, int height, WeatherData weather) {
    if (weather.wind_speed < 1.0f) return;

    float scale = (float)height / 450.0f;
    int ribbons = 5 + (int)(weather.wind_speed * 0.5f);

    for (int r = 0; r < ribbons; r++) {
        float startY = height * 0.14f + (r * 24.0f * scale);
        Vector2 prev = { -20.0f, startY };

        for (int x = 0; x <= width + 20; x += (int)(15 * scale + 1)) {
            float wave = sinf(x * 0.007f + r * 1.4f) * (15.0f + weather.wind_speed * 1.8f) * scale;
            Vector2 curr = { (float)x, startY + wave };

            Color ribbonColor = ColorFromHSV(fmodf(190.0f + r * 15.0f, 360.0f), 0.6f, 0.9f);
            DrawLineEx(prev, curr, (2.0f + (r % 2)) * scale, Fade(ribbonColor, 0.16f));
            prev = curr;
        }
    }
}

// 6. RAIN OVERLAY: Soft slanted rain needles driven by wind and humidity
void DrawRainOverlay(int width, int height, WeatherData weather) {
    if (weather.humidity < 40.0f) return;

    float scale = (float)height / 450.0f;
    int dropCount = (int)(weather.humidity * 2.0f);
    float windAngle = (10.0f + weather.wind_speed * 1.5f) * scale;
    float dropLength = (14.0f + weather.humidity * 0.12f) * scale;

    for (int i = 0; i < dropCount; i++) {
        float x = (float)((i * 137) % width);
        float y = (float)((i * 59) % (int)(height * 0.72f));

        DrawLineEx(
            (Vector2){ x, y },
            (Vector2){ x - windAngle, y + dropLength },
            1.3f * scale,
            Fade(SKYBLUE, 0.28f)
        );
    }
}

// 7. FOREGROUND REEDS: Organic botanical stalks leaning in the breeze
void DrawForegroundReeds(int width, int height, WeatherData weather) {
    float scale = (float)height / 450.0f;
    int groundY = (int)(height * 0.68f);

    // Dark foreground earth bank
    for (int y = groundY; y < height; y++) {
        float progress = (float)(y - groundY) / (float)(height - groundY);
        float bankEdge = width * 0.38f - (progress * width * 0.22f);

        Color earthColor = { 25, 30, 25, 255 };
        DrawLine(0, y, (int)bankEdge, y, earthColor);
    }

    // Reed stalks swaying with wind speed
    int stalks = 38;
    float windLean = (2.0f + weather.wind_speed * 1.2f) * scale;

    for (int i = 0; i < stalks; i++) {
        float x = (float)(i * 11) * scale;
        float y = height - (float)(i % 5) * 6.0f * scale;
        float stalkHeight = (28.0f + (i % 4) * 8.0f) * scale;

        Vector2 start = { x, y };
        Vector2 end = { x + windLean, y - stalkHeight };

        DrawLineEx(start, end, 1.8f * scale, Fade(DARKGREEN, 0.75f));
        DrawCircleV(end, 3.0f * scale, (i % 2 == 0) ? GOLD : VIOLET);
    }
}

// Render off-screen buffer and export to PNG file
void ExportWallpaper(int width, int height, const char *filename, WeatherData weather) {
    RenderTexture2D target = LoadRenderTexture(width, height);

    BeginTextureMode(target);
        ClearBackground(BLACK);
        DrawArtwork(width, height, weather);
    EndTextureMode();

    Image image = LoadImageFromTexture(target.texture);
    ImageFlipVertical(&image); // Raylib textures render flipped relative to PNG files

    if (ExportImage(image, filename)) {
        printf("Successfully exported: %s (%dx%d)\n", filename, width, height);
    } else {
        printf("Failed to export: %s\n", filename);
    }

    UnloadImage(image);
    UnloadRenderTexture(target);
}

// Export standard desktop 1080p, 4K, and phone resolution wallpapers
void SaveAllWallpapers(WeatherData weather) {
    puts("\n--- Exporting Weather Wallpapers ---");
    ExportWallpaper(DESKTOP_WIDTH, DESKTOP_HEIGHT, "weather_desktop_1080p.png", weather);
    ExportWallpaper(FOURK_WIDTH, FOURK_HEIGHT, "weather_desktop_4k.png", weather);
    ExportWallpaper(PHONE_WIDTH, PHONE_HEIGHT, "weather_phone.png", weather);
    puts("--- Export Complete ---\n");
}