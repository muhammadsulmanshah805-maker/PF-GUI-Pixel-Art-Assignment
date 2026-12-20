#include "raylib.h"
#include <string>
using namespace std;

// Function for color mapping
Color GetPixelColor(int code)
{
    switch (code)
    {
        case 0: return Color{14, 20, 36, 255};
        case 1: return Color{100, 116, 139, 255};
        case 2: return Color{35, 43, 61, 255};
        case 3: return Color{45, 205, 230, 255};
        case 4: return Color{235, 75, 95, 255};
        case 5: return Color{255, 195, 55, 255};
        case 6: return Color{75, 210, 145, 255};
        case 7: return Color{165, 105, 235, 255};
        case 8: return Color{240, 245, 255, 255};
        default: return BLACK;
    }
}

int main()
{
    const int SIZE = 24;

    // Student information
    string studentName = "Syed Muhammad Sulaman Shah";
    string rollNumber = "260201050";
    string section = "BS CS 07-B";
    string cardLabel = "CARD 01";

    string title = "PIXEL PLAY CONTROLLER";
    string theme = "Retro Gaming Collection";

    // 2D integer array
    int pixels[24][24];

    // 1D string array
    string colorNames[9] = {
        "Midnight Blue",
        "Silver Shell",
        "Dark Shadow",
        "Electric Cyan",
        "Coral Red",
        "Golden Yellow",
        "Mint Green",
        "Royal Purple",
        "Snow White"
    };

    // Color counters
    int colorCount[9] = {0};

    // Initialize grid
    for (int y = 0; y < SIZE; y++)
    {
        for (int x = 0; x < SIZE; x++)
        {
            pixels[y][x] = 0;
        }
    }

    // Controller body
    for (int y = 0; y < SIZE; y++)
    {
        for (int x = 0; x < SIZE; x++)
        {
            if ((x >= 4 && x <= 19 && y >= 7 && y <= 16) ||
                (x >= 2 && x <= 7 && y >= 13 && y <= 20) ||
                (x >= 16 && x <= 21 && y >= 13 && y <= 20))
            {
                pixels[y][x] = 1;
            }
        }
    }

    // Dark controller area
    for (int y = 8; y <= 15; y++)
    {
        for (int x = 5; x <= 18; x++)
        {
            pixels[y][x] = 2;
        }
    }

    // Controller handles
    for (int y = 15; y <= 19; y++)
    {
        for (int x = 3; x <= 6; x++)
        {
            pixels[y][x] = 2;
        }

        for (int x = 17; x <= 20; x++)
        {
            pixels[y][x] = 2;
        }
    }

    // Cyan D-pad
    for (int y = 10; y <= 14; y++)
    {
        pixels[y][8] = 3;
        pixels[y][9] = 3;
    }

    for (int x = 6; x <= 11; x++)
    {
        pixels[12][x] = 3;
        pixels[13][x] = 3;
    }

    // Controller buttons
    pixels[9][15] = 4;
    pixels[9][16] = 4;
    pixels[10][15] = 4;
    pixels[10][16] = 4;

    pixels[11][17] = 5;
    pixels[11][18] = 5;
    pixels[12][17] = 5;
    pixels[12][18] = 5;

    pixels[13][15] = 6;
    pixels[13][16] = 6;
    pixels[14][15] = 6;
    pixels[14][16] = 6;

    pixels[11][13] = 7;
    pixels[11][14] = 7;
    pixels[12][13] = 7;
    pixels[12][14] = 7;

    // White highlights
    pixels[15][10] = 8;
    pixels[15][11] = 8;
    pixels[8][10] = 8;
    pixels[8][11] = 8;

    // Dynamic pixel counting
    for (int y = 0; y < SIZE; y++)
    {
        for (int x = 0; x < SIZE; x++)
        {
            colorCount[pixels[y][x]]++;
        }
    }

    int totalPixels = 0;

    for (int i = 1; i < 9; i++)
    {
        totalPixels += colorCount[i];
    }

    // Create window
    InitWindow(1100, 760, "Pixel Art Gallery Card");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(Color{10, 15, 28, 255});

        // BOX 1: Outer frame
        DrawRectangleLinesEx(
            Rectangle{20, 20, 1060, 720},
            3, Color{85, 110, 145, 255}
        );

        // BOX 2: Header
        DrawRectangle(40, 40, 1020, 95,
                      Color{29, 40, 61, 255});

        DrawText(title.c_str(), 65, 55, 30, WHITE);
        DrawText(theme.c_str(), 67, 100, 17, SKYBLUE);

        // BOX 3: Pixel art canvas
        DrawRectangle(40, 155, 390, 440,
                      Color{24, 34, 52, 255});

        DrawRectangleLines(40, 155, 390, 440, SKYBLUE);

        DrawText("24 x 24 PIXEL ART", 70, 177, 18, WHITE);

        int cellSize = 14;
        int startX = 75;
        int startY = 215;

        for (int y = 0; y < SIZE; y++)
        {
            for (int x = 0; x < SIZE; x++)
            {
                DrawRectangle(
                    startX + x * cellSize,
                    startY + y * cellSize,
                    cellSize,
                    cellSize,
                    GetPixelColor(pixels[y][x])
                );

                DrawRectangleLines(
                    startX + x * cellSize,
                    startY + y * cellSize,
                    cellSize,
                    cellSize,
                    Color{48, 58, 78, 255}
                );
            }
        }

        // BOX 4: Color legend
        DrawRectangle(450, 155, 610, 440,
                      Color{24, 34, 52, 255});

        DrawRectangleLines(450, 155, 610, 440, SKYBLUE);

        DrawText("COLOR LEGEND", 480, 177, 22, WHITE);
        DrawText("COLOR NAME", 530, 205, 15, SKYBLUE);
        DrawText("PIXELS", 880, 205, 15, SKYBLUE);

        for (int i = 0; i < 9; i++)
        {
            int rowY = 232 + i * 30;

            DrawRectangle(485, rowY, 22, 22,
                          GetPixelColor(i));

            DrawRectangleLines(485, rowY, 22, 22, WHITE);

            DrawText(colorNames[i].c_str(),
                     530, rowY + 2, 17, WHITE);

            DrawText(TextFormat("%d px", colorCount[i]),
                     880, rowY + 2, 17, SKYBLUE);
        }

        DrawLine(480, 510, 1025, 510, GRAY);

        DrawText(TextFormat("Total Artwork Pixels: %d", totalPixels),
                 485, 525, 18, WHITE);

        DrawText(TextFormat("Background Pixels: %d", colorCount[0]),
                 485, 550, 18, LIGHTGRAY);

        DrawText("Colors Used: 8 Artwork Colors + Background",
                 485, 573, 16, SKYBLUE);

        // BOX 5: Student footer
        DrawRectangle(40, 615, 1020, 100,
                      Color{29, 40, 61, 255});

        DrawRectangleLines(40, 615, 1020, 100, SKYBLUE);

        string studentInfo =
            "Student: " + studentName +
            "  |  Roll No: " + rollNumber +
            "  |  Section: " + section;

        DrawText(studentInfo.c_str(), 60, 645, 17, WHITE);
        DrawText(cardLabel.c_str(), 880, 675, 18, SKYBLUE);

        DrawText("ORIGINAL PIXEL ART PROJECT",
                 60, 675, 14, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}