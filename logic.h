#ifndef LOGIC_H
#define LOGIC_H

#include "raylib.h"
#include <vector>
#include <cmath>
#include <algorithm>

struct Particle {
    Vector2 pos;
    Vector2 speed;
    float lifeSpan; // Cât timp rămâne pe ecran (transparență)
    Color color;
    bool active;
};

struct Player {
    Vector2 pos;
    float health = 100.0f;
    float fireTimer = 0.0f;
    
    float getFireRate() {
        // Overload: cu cat viata e mai mica, trage mai des
        float factor = health / 100.0f;
        return std::max(0.1f, 0.4f * factor); 
    }
};

struct Bullet {
    Vector2 pos;
    Vector2 target;
    float speed = 7.0f;
    bool active = true;
};

struct Enemy {
    Vector2 pos;
    float speed = 2.0f;
    bool active = true;
};

#endif