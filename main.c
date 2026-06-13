#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include "raylib.h"

bool is_whitespace(char c) {
    return c == ' ' || c == '\n';
}

const int FPS = 30;

int get_fpw(int wpm) {
    int fpm = FPS * 60;
    return fpm / wpm;
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("usage: spread <file.txt>\n");
        exit(1);
    }

    char* filename = argv[1];

    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Failed to read file.\n");
        exit(1);
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        printf("Failed to seek EOF.\n");
        fclose(file);
        exit(1);
    }

    long file_size = ftell(file);
    if (file_size < 0) {
        printf("Invalid file size: %d\n", file_size);
        fclose(file);
        exit(1);
    }

    rewind(file);

    char* content = malloc(file_size + 1);
    if (content == NULL) {
        printf("Failed to allocate memory for file content.\n");
        fclose(file);
        exit(1);
    }

    size_t bytes_read = fread(content, 1, file_size, file);
    content[bytes_read + 1] = '\0';

    printf("%s\n", content);

    char* word_start = content;
    int wpm = 200;
    int fps = 30;
    int frame_count = 0;

    bool paused = false;
    int font_size = 20;

    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    SetTargetFPS(fps);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    char *s;
    char* info_text = calloc(100, sizeof(char));
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Find next whitespace
        if (frame_count % get_fpw(wpm) == 0){
            int word_len = 0;
            while (!is_whitespace(*content++)) {
                word_len++;
            }

            s = malloc(word_len + 1);
            memcpy(s, word_start, word_len);
            s[word_len] = '\0';

            word_start = content;
        }

        if (IsKeyDown(KEY_SPACE)) paused = !paused;
        if (IsKeyDown(KEY_K)) {
            wpm += 20;
        }
        if (IsKeyDown(KEY_J)) {
            wpm -= 20;
        }

        BeginDrawing();

            ClearBackground(RAYWHITE);

            int text_width = MeasureText(s, font_size);

            sprintf(info_text, "WPM: %d", wpm);
            int info_width = MeasureText(info_text, 12);
            DrawText(info_text, screenWidth - info_width - 40, 10, 12, LIGHTGRAY);
            DrawText(s, (screenWidth - text_width) / 2, 200, font_size, DARKGRAY);

        EndDrawing();
        //----------------------------------------------------------------------------------

        if (!paused)
            frame_count++;
    }

    free(s);

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}

