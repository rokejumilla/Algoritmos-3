// main_sprites_en_accion_msvc.cpp
#include "raylib.h"
#include <math.h>
#include <stdio.h>

struct SpriteState {
    Vector2 pos;
    float scale;
    float rotation;
    Color tint;
    Vector2 velocity;
};

static float Clampf(float v, float a, float b) { if (v < a) return a; if (v > b) return b; return v; }

int main(void)
{
    InitWindow(800, 600, "Sprites en accion - MSVC compatible");
    SetTargetFPS(60);

    const char* path = "sprite.png"; // coloca tu PNG junto al ejecutable o ajusta la ruta
    Texture2D tex = LoadTexture(path);
    if (tex.id == 0) {
        path = "C:/Users/santino/Music/Raylib-vs2022 Limpio (2)/Raylib-vs2022 Limpio/source/purepng.com-sunsunlightrayssolar-1411527180926csoj9.png";
        tex = LoadTexture(path);
    }
    if (tex.id == 0) { printf("ERROR: No se pudo cargar la textura desde: %s\n", path); CloseWindow(); return -1; }

    SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);

    // Inicializar s1 manualmente (sin compound literals)
    SpriteState s1;
    s1.pos.x = 150.0f; s1.pos.y = 200.0f;
    s1.scale = 1.2f;
    s1.rotation = 0.0f;
    s1.tint = WHITE;
    s1.velocity.x = 60.0f; s1.velocity.y = 0.0f;

    SpriteState s2;
    s2.pos.x = 450.0f; s2.pos.y = 120.0f;
    s2.scale = 0.8f;
    s2.rotation = 15.0f;
    s2.tint = Fade(GOLD, 0.9f);
    s2.velocity.x = -40.0f; s2.velocity.y = 0.0f;

    // Guardados para swap reversible
    SpriteState saved_s1 = s1;
    SpriteState saved_s2 = s2;
    bool swapped = false;

    Color bg;
    bg.r = 110; bg.g = 100; bg.b = 215; bg.a = 255; // evitar (Color){...} para MSVC

    float timeElapsed = 0.0f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        timeElapsed += dt;

        // Controles: mover sprite1 con flechas
        const float speed = 200.0f;
        if (IsKeyDown(KEY_RIGHT)) s1.pos.x += speed * dt;
        if (IsKeyDown(KEY_LEFT))  s1.pos.x -= speed * dt;
        if (IsKeyDown(KEY_UP))    s1.pos.y -= speed * dt;
        if (IsKeyDown(KEY_DOWN))  s1.pos.y += speed * dt;

        // Escalado via Z/X (con clamp)
        if (IsKeyDown(KEY_Z)) s1.scale += 0.7f * dt;
        if (IsKeyDown(KEY_X)) s1.scale -= 0.7f * dt;
        s1.scale = Clampf(s1.scale, 0.2f, 4.0f);

        // Movimiento automático sprite2 con rebote (considerando ancho)
        s2.pos.x += s2.velocity.x * dt;
        float halfW2 = (tex.width * s2.scale) * 0.5f;
        if ((s2.pos.x - halfW2 < 0.0f) || (s2.pos.x + halfW2 > (float)GetScreenWidth())) {
            s2.velocity.x *= -1.0f;
        }

        // Rotaciones
        s1.rotation = 10.0f * sinf(timeElapsed * 1.2f);
        s2.rotation += 30.0f * dt;

        // Swap reversible con SPACE (guardamos/restauramos)
        if (IsKeyPressed(KEY_SPACE)) {
            if (!swapped) {
                saved_s1 = s1;
                saved_s2 = s2;
                // intercambiamos escala y color
                float tmpScale = s1.scale; s1.scale = s2.scale; s2.scale = tmpScale;
                Color tmpCol = s1.tint; s1.tint = s2.tint; s2.tint = tmpCol;
                swapped = true;
            }
            else {
                s1 = saved_s1;
                s2 = saved_s2;
                swapped = false;
            }
        }

        // Reset con R (asignaciones explícitas)
        if (IsKeyPressed(KEY_R)) {
            s1.pos.x = 150.0f; s1.pos.y = 200.0f; s1.scale = 1.2f; s1.rotation = 0.0f; s1.tint = WHITE; s1.velocity.x = 60.0f; s1.velocity.y = 0.0f;
            s2.pos.x = 450.0f; s2.pos.y = 120.0f; s2.scale = 0.8f; s2.rotation = 15.0f; s2.tint = Fade(GOLD, 0.9f); s2.velocity.x = -40.0f; s2.velocity.y = 0.0f;
            saved_s1 = s1; saved_s2 = s2; swapped = false; timeElapsed = 0.0f;
        }

        // Dibujo (DrawTexturePro para rotar alrededor del centro)
        BeginDrawing();
        ClearBackground(bg);

        Rectangle src = { 0.0f, 0.0f, (float)tex.width, (float)tex.height };

        Rectangle dest1;
        dest1.width = tex.width * s1.scale;
        dest1.height = tex.height * s1.scale;
        dest1.x = s1.pos.x - dest1.width * 0.5f;
        dest1.y = s1.pos.y - dest1.height * 0.5f;
        Vector2 origin1; origin1.x = dest1.width * 0.5f; origin1.y = dest1.height * 0.5f;
        DrawTexturePro(tex, src, dest1, origin1, s1.rotation, s1.tint);

        Rectangle dest2;
        dest2.width = tex.width * s2.scale;
        dest2.height = tex.height * s2.scale;
        dest2.x = s2.pos.x - dest2.width * 0.5f;
        dest2.y = s2.pos.y - dest2.height * 0.5f;
        Vector2 origin2; origin2.x = dest2.width * 0.5f; origin2.y = dest2.height * 0.5f;
        DrawTexturePro(tex, src, dest2, origin2, s2.rotation, s2.tint);

        char info[256];
        sprintf_s(info, sizeof(info), "Sprite1 - Pos(%.0f,%.0f) Scale: %.2f Rot: %.1f Color: RGBA(%d,%d,%d,%d)",
            s1.pos.x, s1.pos.y, s1.scale, s1.rotation, s1.tint.r, s1.tint.g, s1.tint.b, s1.tint.a);
        DrawText(info, 10, 10, 18, BLACK);

        sprintf_s(info, sizeof(info), "Sprite2 - Pos(%.0f,%.0f) Scale: %.2f Rot: %.1f Color: RGBA(%d,%d,%d,%d)",
            s2.pos.x, s2.pos.y, s2.scale, s2.rotation, s2.tint.r, s2.tint.g, s2.tint.b, s2.tint.a);
        DrawText(info, 10, 34, 18, BLACK);

        DrawText("Flechas: mover Sprite1 | Z/X escalar | SPACE: swap reversible | R: reset", 10, GetScreenHeight() - 28, 16, DARKGRAY);
        EndDrawing();
    }

    UnloadTexture(tex);
    CloseWindow();
    return 0;
}
