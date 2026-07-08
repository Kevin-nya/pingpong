#include "raylib.h"

class Ball
{
public:
    int x, y;
    int r;
    int speedx, speedy;
    int userscore = 0;
    int compscore = 0;

    void Draw()
    {
        DrawCircle(x, y, r, RED);
    }

    void update()
    {
        x += speedx;
        y += speedy;

        if (y + r >= GetScreenHeight() || y - r <= 0)
        {
            speedy *= -1;
        }

        if (x <= 0)
        {
            resetball();
            userscore++;
        }

        if (x >= GetScreenWidth())
        {
            resetball();
            compscore++;
        }
    }

    void resetball()
    {
        x = GetScreenWidth() / 2;
        y = GetScreenHeight() / 2;

        int change[2] = { -1, 1 };
        speedx *= change[GetRandomValue(0, 1)];
        speedy *= change[GetRandomValue(0, 1)];
    }
};

class urec
{
public:
    float x;
    float y;
    float w;
    float h;
    float speed;

    void Draw()
    {
        DrawRectangle(x, y, w, h, BLUE);
    }

    void update()
    {
        Vector2 mousePos = GetMousePosition();
        y = mousePos.y;

        limit();
    }

    void limit()
    {
        if (y + h >= GetScreenHeight())
            y = GetScreenHeight() - h;

        if (y <= 0)
            y = 0;
    }
};

class crec : public urec
{
public:
    void update(int ballY)
    {
        if (y + h / 2 > ballY)
            y -= speed;

        if (y + h / 2 < ballY)
            y += speed;
    }
};

int main()
{
    const int SW = 1200;
    const int SH = 600;

    InitWindow(SW, SH, "Ping Pong");
    InitAudioDevice();
    SetTargetFPS(60);

    Ball b;
    b.x = SW / 2;
    b.y = SH / 2;
    b.r = 50;
    b.speedx = 5;
    b.speedy = 5;

    urec u;
    u.x = SW - 100;
    u.y = SH / 2;
    u.w = 20;
    u.h = 100;
    u.speed = 5;

    crec c;
    c.x = 100;
    c.y = SH / 2;
    c.w = 20;
    c.h = 100;
    c.speed = 3;      // Slightly slower than player

    bool gameover = false;

    Sound gamedown =LoadSound("/home/kevin/Downloads/pingpong/sound/gameover.mp3");

    Sound impactSound = LoadSound("/home/kevin/Downloads/pingpong/sound/ballimpact.mp3");

    while (!WindowShouldClose())
    {
        // ---------------- UPDATE ----------------

        if (!gameover)
        {
            b.update();
            u.update();
            c.update(b.y);

            if (CheckCollisionCircleRec(
                    {(float)b.x, (float)b.y},
                    b.r,
                    {u.x, u.y, u.w, u.h}))
            {
                b.speedx *= -1;
                PlaySound(impactSound);
            }

            if (CheckCollisionCircleRec(
                    {(float)b.x, (float)b.y},
                    b.r,
                    {c.x, c.y, c.w, c.h}))
            {
                b.speedx *= -1;
                PlaySound(impactSound);
            }

            if (b.userscore >= 3 || b.compscore >= 3)
            {
                PlaySound(gamedown);
                gameover = true;
            }
        }

        // ---------------- DRAW ----------------

        BeginDrawing();
        ClearBackground(GRAY);

        DrawLine(SW / 2, 0, SW / 2, SH, WHITE);

        b.Draw();
        u.Draw();
        c.Draw();

        DrawText(TextFormat("%i", b.compscore), 100, 100, 40, WHITE);
        DrawText(TextFormat("%i", b.userscore), SW - 200, 100, 40, WHITE);

        if (gameover)
        {
            
            const char* msg =
                (b.compscore >= 3) ? "Computer Wins!" : "Player Wins!";

            int textWidth = MeasureText(msg, 40);

            DrawText(
                msg,
                SW / 2 - textWidth / 2,
                SH / 2 - 40,
                40,
                RED);

            DrawText(
                "Press R to Restart",
                SW / 2 - MeasureText("Press R to Restart", 20) / 2,
                SH / 2 + 20,
                20,
                WHITE);

            if (IsKeyPressed(KEY_R))
            {
                b.userscore = 0;
                b.compscore = 0;

                b.speedx = 5;
                b.speedy = 5;

                b.resetball();

                gameover = false;
            }
        }

        EndDrawing();
    }

    UnloadSound(impactSound);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}