#include "raylib.h"
#include "logic.h"
#include <vector>
#include <math.h>
#include "enemy_visuals.h"
#include "player_visuals.h"
#include "menu_visuals.h"

// Definim stările jocului
enum GameState { STATE_MENU, STATE_PLAYING, STATE_GAMEOVER };
GameState currentState = STATE_MENU;

int main() {
    // 1. Aflăm ce rezoluție are monitorul tău ACUM
    int monitor = GetCurrentMonitor();
    int screenWidth = GetMonitorWidth(monitor);
    int screenHeight = GetMonitorHeight(monitor);

    // 2. Deschidem fereastra fix pe mărimea aia
    InitWindow(screenWidth, screenHeight, "BIO-GLITCH: OVERLOAD");

    // 3. Activăm Fullscreen (opțional, dar recomandat pentru imersiune)
    if (!IsWindowFullscreen()) ToggleFullscreen();

    SetTargetFPS(60);

    Player player;
    std::vector<Enemy> enemies;
    std::vector<Bullet> bullets;
    std::vector<Particle> particles;
    std::vector<int> highScores; // Aici stăm cu lista de scoruri

    int score = 0;              // Scorul curent
    float scoreScale = 1.0f;    // O variabilă care va face scorul să "sară" când crește

    float screenShake = 0.0f;

    // Folosim funcțiile Raylib care detectează automat mărimea ecranului tău
    for (int i = 0; i < 20; i++) {
    enemies.push_back({ 
        {(float)GetRandomValue(0, GetScreenWidth()), (float)GetRandomValue(0, GetScreenHeight())}, 
        2.5f, // Viteza puțin mai mare (era 2.0f)
        true 
    });
    }

    Shader shader = LoadShader(0, "background.fs");
    int secondsLoc = GetShaderLocation(shader, "seconds");
    int resLoc = GetShaderLocation(shader, "resolution");
    float res[2] = { (float)GetScreenWidth(), (float)GetScreenHeight() };
    SetShaderValue(shader, resLoc, res, SHADER_UNIFORM_VEC2);

    while (!WindowShouldClose()) {
        float time = (float)GetTime();
        float dt = GetFrameTime();

        // --- 1. LOGICA DE UPDATE (Pe stări) ---
        
        if (currentState == STATE_MENU) {
            if (IsKeyPressed(KEY_ENTER)) {
                // Resetăm variabilele pentru un joc nou
                player.health = 100.0f;
                score = 0;
                bullets.clear();
                particles.clear();
                // Repunem inamicii în poziții noi
                for (auto& e : enemies) {
                    e.pos = {(float)GetRandomValue(0, GetScreenWidth()), (float)GetRandomValue(0, GetScreenHeight())};
                    e.active = true;
                }
                currentState = STATE_PLAYING;
            }
        } 
        else if (currentState == STATE_PLAYING) {
            // --- UPDATE JUCĂTOR ---
            player.pos = GetMousePosition();
            player.fireTimer += dt;
            if (screenShake > 0) screenShake -= 0.1f;
            if (scoreScale > 1.0f) scoreScale -= 0.05f;

            // Tragere automată
            if (player.fireTimer >= player.getFireRate() && !enemies.empty()) {
                bullets.push_back({ player.pos, enemies[0].pos, 10.0f, true });
                player.fireTimer = 0;
            }

            // Update Gloanțe & Coliziuni
            for (auto& b : bullets) {
                if (!b.active) continue;
                float angle = atan2(b.target.y - b.pos.y, b.target.x - b.pos.x);
                b.pos.x += cos(angle) * b.speed;
                b.pos.y += sin(angle) * b.speed;

                for (auto& e : enemies) {
                    if (e.active && CheckCollisionCircles(b.pos, 5, e.pos, 12)) {
                        e.active = false; b.active = false;
                        score += 100;
                        scoreScale = 1.5f;
                        screenShake = 2.0f;
                        for (int i = 0; i < 10; i++) {
                            particles.push_back({ e.pos, {(float)GetRandomValue(-5, 5), (float)GetRandomValue(-5, 5)}, 1.0f, MAROON, true });
                        }
                        e.pos = {(float)GetRandomValue(0, GetScreenWidth()), (float)GetRandomValue(0, GetScreenHeight())};
                        e.active = true;
                    }
                }
            }

            // Update Particule
            for (auto& p : particles) {
                if (p.active) {
                    p.pos.x += p.speed.x; p.pos.y += p.speed.y;
                    p.lifeSpan -= 0.02f;
                    if (p.lifeSpan <= 0) p.active = false;
                }
            }

            // Update Inamici & Lovituri Jucător
            for (auto& e : enemies) {
                if (!e.active) continue;

                // 1. Calculăm viteza nouă (progresivă)
                float speedBonus = (float)(score / 10000) * 0.05f; 
                float finalSpeed = e.speed + speedBonus;
                if (finalSpeed > 4.0f) finalSpeed = 4.0f; // Cap de viteză pentru jucabilitate

                // 2. Calculăm unghiul spre jucător
                float angle = atan2(player.pos.y - e.pos.y, player.pos.x - e.pos.x);
                
                // 3. Aplicăm mișcarea folosind viteza calculată
                e.pos.x += cos(angle) * finalSpeed;
                e.pos.y += sin(angle) * finalSpeed;

                // 4. Verificăm coliziunea
                if (CheckCollisionCircles(player.pos, 15, e.pos, 10)) {
                    player.health -= 1.0f;
                    screenShake = 5.0f; // Shake la damage

                    // --- PUSH-BACK: Inamicul este respins un pic ---
                    // Asta îți dă o șansă să scapi din încercuire
                    e.pos.x -= cos(angle) * 30.0f;
                    e.pos.y -= sin(angle) * 30.0f;
                }
            }

            if (player.health <= 0) {
                highScores.push_back(score); // Salvăm scorul sesiunii curente
                
                // Sortăm descrescător (cel mai mare scor e primul)
                std::sort(highScores.begin(), highScores.end(), std::greater<int>());
                
                currentState = STATE_GAMEOVER;
            }
        }
        else if (currentState == STATE_GAMEOVER) {
            if (IsKeyPressed(KEY_ENTER)) currentState = STATE_MENU;
        }

        // --- 2. RENDER (DESENARE) ---
        
        BeginDrawing();
            ClearBackground(BLACK);

            // Fundalul Shader rulează mereu
            SetShaderValue(shader, secondsLoc, &time, SHADER_UNIFORM_FLOAT);
            BeginShaderMode(shader);
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), WHITE);
            EndShaderMode();

            Vector2 offset = { (float)GetRandomValue(-screenShake, screenShake), (float)GetRandomValue(-screenShake, screenShake) };

            if (currentState == STATE_MENU) {
                // Trimitem: lățimea, înălțimea, timpul și LISTA de scoruri
                DrawCyberMenu(GetScreenWidth(), GetScreenHeight(), time, highScores);
            }
            else if (currentState == STATE_PLAYING) {
                // Desenăm Inamicii
                for (auto& e : enemies) {
                    if (e.active) {
                        float angle = atan2(player.pos.y - e.pos.y, player.pos.x - e.pos.x);
                        DrawCyberEnemy({e.pos.x + offset.x, e.pos.y + offset.y}, angle, time);
                    }
                }

                // Desenăm Gloanțele
                for (auto& b : bullets) {
                    if (b.active) {
                        float angle = atan2(b.target.y - b.pos.y, b.target.x - b.pos.x);
                        Vector2 trailEnd = { b.pos.x - cos(angle) * 16, b.pos.y - sin(angle) * 16 };
                        
                        Vector2 p1 = { b.pos.x + offset.x, b.pos.y + offset.y };
                        Vector2 p2 = { trailEnd.x + offset.x, trailEnd.y + offset.y };

                        DrawLineEx(p1, p2, 3.5f, Fade(YELLOW, 0.3f)); // Aura neon
                        DrawLineEx(p1, p2, 1.0f, WHITE);             // Nucleul laser
                    }
                }

                // Desenăm Particulele
                for (auto& p : particles) {
                    if (p.active) DrawPixelV({p.pos.x + offset.x, p.pos.y + offset.y}, Fade(p.color, p.lifeSpan));
                }

                // Desenăm Jucătorul
                DrawCyberPlayer({player.pos.x + offset.x, player.pos.y + offset.y}, player.health, time);

                // Interfața (UI)
                DrawRectangle(20, 20, 200, 20, DARKGRAY);
                Color barColor = (player.health > 60) ? GREEN : (player.health > 30) ? ORANGE : RED;
                DrawRectangle(20, 20, (int)(player.health * 2), 20, barColor);
                DrawText(TextFormat("SCORE: %06i", score), GetScreenWidth() - 250, 20, 30 * scoreScale, YELLOW);
            } 
            else if (currentState == STATE_GAMEOVER) {
                DrawText("SYSTEM TERMINATED", GetScreenWidth()/2 - 180, GetScreenHeight()/2 - 40, 40, RED);
                DrawText(TextFormat("FINAL SCORE: %i", score), GetScreenWidth()/2 - 100, GetScreenHeight()/2 + 20, 20, YELLOW);
                DrawText("PRESS [ENTER] TO REBOOT", GetScreenWidth()/2 - 120, GetScreenHeight()/2 + 80, 20, GRAY);
            }

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
