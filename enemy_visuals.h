#ifndef ENEMY_VISUALS_H
#define ENEMY_VISUALS_H

#include "raylib.h"
#include <math.h>

// Funcție care desenează un inamic complex
void DrawCyberEnemy(Vector2 pos, float rotation, float time) {
    // 1. Calculăm un efect de "levitație" (aripile pulsează ușor)
    float pulse = sin(time * 10.0f) * 3.0f;
    
    // 2. Desenăm aura de lumină (Glow)
    DrawCircleGradient(pos.x, pos.y, 15.0f + pulse, Fade(MAROON, 0.4f), BLANK);

    // 3. Desenăm aripile mecanice (Triunghiuri rotite)
    // Aripa stângă
    Vector2 v1 = { pos.x + cos(rotation + 2.5f) * (15 + pulse), pos.y + sin(rotation + 2.5f) * (15 + pulse) };
    Vector2 v2 = { pos.x + cos(rotation + 3.0f) * 10, pos.y + sin(rotation + 3.0f) * 10 };
    Vector2 v3 = { pos.x + cos(rotation + 2.0f) * 10, pos.y + sin(rotation + 2.0f) * 10 };
    DrawTriangle(v1, v2, v3, MAROON);
    DrawTriangleLines(v1, v2, v3, RED);

    // Aripa dreaptă (simetrică)
    Vector2 v4 = { pos.x + cos(rotation - 2.5f) * (15 + pulse), pos.y + sin(rotation - 2.5f) * (15 + pulse) };
    Vector2 v5 = { pos.x + cos(rotation - 3.0f) * 10, pos.y + sin(rotation - 3.0f) * 10 };
    Vector2 v6 = { pos.x + cos(rotation - 2.0f) * 10, pos.y + sin(rotation - 2.0f) * 10 };
    DrawTriangle(v4, v5, v6, MAROON);
    DrawTriangleLines(v4, v5, v6, RED);

    // 4. Nucleul central (Ochiul virusului)
    DrawCircleV(pos, 4, WHITE);
    DrawCircleLines(pos.x, pos.y, 5, RED);
}

#endif
