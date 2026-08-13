#include "raylib.h"
#include <stdio.h>

// Target resolutions
#define WINDOW_WIDTH  800
#define WINDOW_HEIGHT 450

#define DESKTOP_WIDTH  1920
#define DESKTOP_HEIGHT 1080

#define FOURK_WIDTH    3840
#define FOURK_HEIGHT   2160

#define PHONE_WIDTH    1080
#define PHONE_HEIGHT   1920

// Procedure declarations
void DrawWallpaperScene(int width, int height);
void ExportWallpaper(int width, int height, const char *filename);
void SaveAllWallpapers(void);

int main(void) {
    // 1. Initialize display window
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Raylib 5.5 Wallpaper Generator");
    SetTargetFPS(60);

    printf("Press [SPACE] in the window to export wallpapers...\n");

    // 2. Main application loop
    while (!WindowShouldClose()) {
        // Handle input
        if (IsKeyPressed(KEY_SPACE)) {
            SaveAllWallpapers();
        }

        // Draw preview to screen
        BeginDrawing();
            ClearBackground(BLACK);
            
            // Draw scene scaled to current window size
            DrawWallpaperScene(WINDOW_WIDTH, WINDOW_HEIGHT);

            // On-screen UI hints
            DrawRectangle(10, 10, 310, 40, Fade(BLACK, 0.6f));
            DrawText("Press SPACE to export wallpapers", 20, 22, 18, RAYWHITE);
        EndDrawing();
    }

    // 3. Clean up resources
    CloseWindow();
    return 0;
}

// Draw procedural artwork based on target dimensions
void DrawWallpaperScene(int width, int height) {
    // Background gradient effect
    Color topColor = (Color){ 25, 30, 55, 255 };
    Color bottomColor = (Color){ 80, 40, 90, 255 };
    DrawRectangleGradientV(0, 0, width, height, topColor, bottomColor);

    // Decorative geometric shapes centered dynamically
    Vector2 center = { (float)width / 2.0f, (float)height / 2.0f };
    float baseSize = (width < height ? width : height) * 0.25f;

    // Glowing circles
    DrawCircleV(center, baseSize * 1.4f, Fade(GOLD, 0.2f));
    DrawCircleV(center, baseSize * 1.1f, Fade(ORANGE, 0.4f));
    DrawCircleV(center, baseSize * 0.8f, RAYWHITE);

    // Decorative ground line
    int lineY = (int)(height * 0.75f);
    DrawLineEx((Vector2){ 0, (float)lineY }, (Vector2){ (float)width, (float)lineY }, 4.0f, VIOLET);
}

// Render the scene off-screen into an image and save it
void ExportWallpaper(int width, int height, const char *filename) {
    // Create an off-screen render texture buffer
    RenderTexture2D target = LoadRenderTexture(width, height);

    BeginTextureMode(target);
        ClearBackground(BLACK);
        DrawWallpaperScene(width, height);
    EndTextureMode();

    // Convert render texture buffer to CPU Image memory
    Image image = LoadImageFromTexture(target.texture);
    
    // Raylib textures are flipped vertically relative to standard image formats
    ImageFlipVertical(&image);

    // Save image to disc
    if (ExportImage(image, filename)) {
        printf("Successfully exported: %s (%dx%d)\n", filename, width, height);
    } else {
        printf("Failed to export: %s\n", filename);
    }

    // Unload RAM/VRAM allocations
    UnloadImage(image);
    UnloadRenderTexture(target);
}

// Helper procedure to trigger all three output formats
void SaveAllWallpapers(void) {
    puts("\n--- Exporting Wallpapers ---");
    ExportWallpaper(DESKTOP_WIDTH, DESKTOP_HEIGHT, "wallpaper_desktop_1080p.png");
    ExportWallpaper(FOURK_WIDTH, FOURK_HEIGHT, "wallpaper_desktop_4k.png");
    ExportWallpaper(PHONE_WIDTH, PHONE_HEIGHT, "wallpaper_phone.png");
    puts("--- Export Complete ---\n");
}