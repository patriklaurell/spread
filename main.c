#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"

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

    char* last_whitespace = content;

    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        // TODO: Update your variables here
        //----------------------------------------------------------------------------------

        /* // Draw */
        /* //---------------------------------------------------------------------------------- */


        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}
