#include "raylib.h"
#include <ctype.h>
// const KeyboardKey RAY_SPACE = KEY_SPACE;
#include <stdio.h>
#include <unistd.h>

int press();

#define ERROR_CHECK(x)                                                         \
    do {                                                                       \
        int err_rc_ = (x);                                                     \
        if (err_rc_ != 0) {                                                    \
            fprintf(stderr, "Err: %s:%d: %s\n", __FILE__, __LINE__, #x);       \
        }                                                                      \
    } while (0)

int main(void) {
    int width = 800;
    int height = 450;
    const int split = 11;
    // SetConfigFlags(FLAG_MSAA_4X_HINT);
    SetConfigFlags(FLAG_WINDOW_TRANSPARENT | FLAG_BORDERLESS_WINDOWED_MODE | FLAG_WINDOW_TOPMOST);
    InitWindow(width, height, "gansless");
    const int monitor = GetCurrentMonitor();
    width = GetMonitorWidth(monitor);
    height = GetMonitorHeight(monitor);
    Vector2 pos = GetMonitorPosition(monitor);
    SetWindowSize(width, height);
    SetWindowPosition(pos.x, pos.y);
    SetWindowState(FLAG_WINDOW_UNDECORATED);

    const int cellWidth = width / split;
    const int cellHeight = height / split;
    const int textOffsetX = (cellWidth - MeasureText("A B", 20)) / 2;
    const int textOffsetY = cellHeight / 2 - 10;

    SetTargetFPS(60);

    char text[4] = "A B";
    char verticalCharMap[] = "QWERTYUIOP[";
    char horizontalCharMap[] = "ASDFGHJKL;'";
    char cellCharMap[] = "ZXCVBNM,.";
    const int cellTextOffset = MeasureText(cellCharMap, 16) / 18;
    // printf("cellTextOffset: %d", cellTextOffset);
    bool press_requested = false;

    while (!WindowShouldClose()) {

        if (IsKeyDown(KEY_SPACE)) {
            press_requested = true;
            break;
        }

        BeginDrawing();
        ClearBackground((Color){0, 20, 20, 20});
        int pressed = toupper(GetCharPressed());
        Vector2 mousePos = GetMousePosition();
        Font font = GetFontDefault();

        for (int i = 0; i < split; i++) {
            for (int j = 0; j < split; j++) {
                if (CheckCollisionPointRec(
                        mousePos, (Rectangle){i * cellWidth, j * cellHeight,
                                              cellWidth, cellHeight})) {
                    for (int k = 0; k < 3; k++) {
                        for (int l = 0; l < 3; l++) {
                            char current = cellCharMap[k * 3 + l];
                            Vector2 pos =
                                (Vector2){i * cellWidth + k * cellWidth / 3 +
                                              cellWidth / 6,
                                          j * cellHeight + l * cellHeight / 3 +
                                              cellHeight / 6};

                            if (pressed == current) {
                                SetMousePosition(pos.x, pos.y);
                            }

                            pos.x -= cellTextOffset;
                            pos.y -= 8;
                            DrawTextCodepoint(font, current, pos, 16, WHITE);
                            // DrawLineV(
                            //     (Vector2){i * cellWidth + k * cellWidth / 3,
                            //               j * cellHeight},
                            //     (Vector2){i * cellWidth + k * cellWidth / 3,
                            //               (j + 1) * cellHeight},
                            //     WHITE);
                        }
                    }
                } else {
                    text[0] = horizontalCharMap[i];
                    text[2] = verticalCharMap[j];
                    DrawText(text, i * cellWidth + textOffsetX,
                             j * cellHeight + textOffsetY, 20, WHITE);

                    if (pressed == text[0]) {
                        SetMousePosition(i * cellWidth + cellWidth / 2,
                                         mousePos.y);
                    } else if (pressed == text[2]) {
                        SetMousePosition(mousePos.x,
                                         j * cellHeight + cellHeight / 2);
                    }
                }
            }

            DrawLineV((Vector2){i * cellWidth, 0.0f},
                      (Vector2){i * cellWidth, height}, WHITE);
        }

        for (int i = 0; i < split; i++) {
            DrawLineV((Vector2){0.0f, i * cellHeight},
                      (Vector2){width, i * cellHeight}, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();

    if (press_requested) {
        return press();
    }

    return 0;
}
