#ifndef PLAYER_VISUALS_H
#define PLAYER_VISUALS_H
#include "raylib.h"
#include <math.h>

// 1. MUTĂM ASTA AICI (SUS)
inline void DrawRectangleCentered(float x, float y, float w, float h, float rot, Color col) {
    Rectangle rect = { x, y, w, h };
    Vector2 origin = { w/2, h/2 };
    DrawRectanglePro(rect, origin, rot, col);
}

// 2. ACUM PUTEM FOLOSI FUNCȚIA MAI JOS
void DrawCyberPlayer(Vector2 pos, float health, float time) {
    float pulse = sin(time * 5.0f) * 5.0f;
    float alertPulse = (health < 30) ? sin(time * 20.0f) * 10.0f : 0;
    
    DrawCircleGradient(pos.x, pos.y, 30 + pulse + alertPulse, Fade(SKYBLUE, 0.3f), BLANK);

    DrawCircleV(pos, 15, SKYBLUE);
    DrawCircleV(pos, 8, WHITE); 

    for (int i = 0; i < 3; i++) {
        float orbitAngle = time * 3.0f + (i * 2.1f);
        Vector2 bitPos = { 
            pos.x + cos(orbitAngle) * (25 + pulse), 
            pos.y + sin(orbitAngle) * (25 + pulse) 
        };
        // Acum compilatorul știe ce e asta!
        DrawRectangleCentered(bitPos.x, bitPos.y, 6, 6, orbitAngle * 50, WHITE);
    }
}

#endif
