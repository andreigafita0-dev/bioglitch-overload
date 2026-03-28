#ifndef MENU_VISUALS_H
#define MENU_VISUALS_H

#include "raylib.h"
#include <vector>
#include <algorithm>
#include <math.h>
#define SILVER (Color){ 192, 192, 192, 255 }

void DrawCyberMenu(int screenWidth, int screenHeight, float time, const std::vector<int>& highScores) {
    // 1. Titlul cu efect de Glitch
    float glitch = sin(time * 50.0f) * 2.0f;
    DrawText("BIO-GLITCH", screenWidth/2 - 180 + glitch, 100, 60, SKYBLUE);
    DrawText("OVERLOAD", screenWidth/2 - 140 - glitch, 160, 40, MAROON);

    // 2. LEADERBOARD (Top 5 Scoruri)
    DrawText("--- TOP LOGS ---", screenWidth/2 - 80, 250, 20, GRAY);
    for (int i = 0; i < highScores.size() && i < 5; i++) {
        Color scoreCol = (i == 0) ? GOLD : (i == 1) ? SILVER : RAYWHITE;
        DrawText(TextFormat("%i. [ %06i ]", i + 1, highScores[i]), 
                 screenWidth/2 - 90, 280 + (i * 30), 20, scoreCol);
    }

    // 3. Instrucțiuni pulsante
    float pulse = abs(sin(time * 3.0f));
    DrawText("PRESS [ENTER] TO START HACKING", screenWidth/2 - 180, screenHeight - 100, 20, Fade(RAYWHITE, pulse));
    
    // Scanline decorativ
    float scanLine = fmod(time * 200.0f, (float)screenHeight);
    DrawRectangle(0, scanLine, screenWidth, 2, Fade(SKYBLUE, 0.2f));
}

#endif
