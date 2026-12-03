#include <math.h>
#include <stdint.h>

#include "raylib.h"

#include "network.h"

#define DEFAULT_TITLE "tabletop"
#define DEFAULT_WIDTH 1280
#define DEFAULT_HEIGHT 720
#define DEFAULT_FPS 60
#define DEFAULT_ASPECT_WIDTH 160.0
#define DEFAULT_ASPECT_HEIGHT 90.0

typedef enum State { STATE_MENU, STATE_PLAY, STATE_SETTINGS, STATE_QUIT } State;

typedef struct Window {
    uint16_t width;
    uint16_t height;
    uint16_t scale;
    uint16_t fps;

    char* title;
} Window;

void update_scale(Window* window, int32_t window_width, int32_t window_height) {
    window->width = (uint16_t)window_width;
    window->height = (uint16_t)window_height;

    const float aspect_width = (float)window->width / (float)DEFAULT_ASPECT_WIDTH;
    const float aspect_height = (float)window->height / (float)DEFAULT_ASPECT_HEIGHT;

    window->scale = (uint16_t)floorf(fminf(aspect_width, aspect_height));
}

int main(void) {
    Window window = {DEFAULT_WIDTH, DEFAULT_HEIGHT, 0, DEFAULT_FPS, DEFAULT_TITLE};
    State state = STATE_MENU;

    SetConfigFlags(FLAG_WINDOW_HIGHDPI | FLAG_WINDOW_RESIZABLE);
    InitWindow(window.width, window.height, window.title);
    SetTargetFPS(window.fps);

    init_network();

    update_scale(&window, GetScreenWidth(), GetScreenHeight());

    while (state != STATE_QUIT) {
        if (WindowShouldClose()) {
            state = STATE_QUIT;
        }

        if (IsWindowResized() && !IsWindowFullscreen()) {
            update_scale(&window, GetScreenWidth(), GetScreenHeight());
        }

        switch (state) {
        case STATE_MENU:
            if (IsKeyPressed(KEY_ESCAPE)) {
                state = STATE_QUIT;
            } else if (IsKeyPressed(KEY_S)) {
                state = STATE_SETTINGS;
            } else if (IsKeyPressed(KEY_P)) {
                state = STATE_PLAY;
            }
            break;
        case STATE_PLAY:
            if (IsKeyPressed(KEY_ESCAPE)) {
                state = STATE_MENU;
            }
            break;
        case STATE_SETTINGS:
            if (IsKeyPressed(KEY_ESCAPE)) {
                state = STATE_MENU;
            }
            break;
        case STATE_QUIT:
            break;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        switch (state) {
        case STATE_MENU:
            DrawText("Running", 190, 200, 20, LIGHTGRAY);
            break;
        case STATE_PLAY:
            break;
        case STATE_SETTINGS:
            DrawText("Settings", 190, 200, 20, LIGHTGRAY);
            break;
        case STATE_QUIT:
            break;
        }

        EndDrawing();
    }

    close_network();

    CloseWindow();

    return 0;
}
