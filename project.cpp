#include <raylib.h>
#include <cmath>

const int screenwidth  = 900;
const int screenheight = 900;

class rectangle {
public:
    float h       = 120;
    float w       = 20;
    float speedy2 = 5.0f;
    float rx;
    float ry;

    rectangle(float startX) {
        rx = startX;
        ry = screenheight / 2.0f - 60;
    }

    void drawr() {
        DrawRectangle(rx, ry, w, h, BLUE);
    }

    void rposition() {
        if (IsKeyDown(KEY_W)) ry -= speedy2;
        if (IsKeyDown(KEY_S)) ry += speedy2;
        if (ry <= 0)               ry = 0;
        if (ry >= screenheight - h) ry = screenheight - h;
    }

    void rposition2() {
        if (IsKeyDown(KEY_UP))   ry -= speedy2;
        if (IsKeyDown(KEY_DOWN)) ry += speedy2;
        if (ry <= 0)               ry = 0;
        if (ry >= screenheight - h) ry = screenheight - h;
    }
};

rectangle player1(10);
rectangle player2(screenwidth - 30);

class ball {
private:
    int   r      = 20;
    float speedx = 3.0f;
    float speedy = 4.01f;
    float cx     = screenwidth  / 2.0f;
    float cy     = screenheight / 2.0f;

public:
    int scorex = 0;   // player1 scores when ball passes player2
    int scorey = 0;   // player2 scores when ball passes player1

    void drawb() {
        DrawCircle(cx, cy, r, BLACK);
    }

    void sposition() {
        cx += speedx;
        cy += speedy;
    }

    // bounce off top and bottom walls
    void bounce() {
        if (cy <= r || cy >= screenheight - r)
            speedy *= -1;
    }

    // scoring: ball exits left or right side
    void rbounce() {
        if (cx <= 0) {
            scorey++;                          // player2 scores
            cx = screenwidth  / 2.0f;
            cy = screenheight / 2.0f;
            speedx =  3.0f;
        }
        if (cx >= screenwidth) {
            scorex++;                          // player1 scores
            cx = screenwidth  / 2.0f;
            cy = screenheight / 2.0f;
            speedx = -3.0f;
        }
    }

    // bounce off paddles
    void paddleBounce() {
        if (CheckCollisionCircleRec(Vector2{cx, cy}, r,
            Rectangle{player1.rx, player1.ry, player1.w, player1.h})) {
            speedx = fabs(speedx);             // always send right
        }
        if (CheckCollisionCircleRec(Vector2{cx, cy}, r,
            Rectangle{player2.rx, player2.ry, player2.w, player2.h})) {
            speedx = -fabs(speedx);            // always send left
        }
    }
};

ball b;

int main() {
    Color green = {0, 228, 48, 255};

    InitWindow(screenwidth, screenheight, "Pong");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        // --- update ---
        player1.rposition();
        player2.rposition2();
        b.sposition();
        b.bounce();
        b.rbounce();
        b.paddleBounce();

        // --- draw ---
        BeginDrawing();
        ClearBackground(green);

        DrawLine(screenwidth / 2, 0, screenwidth / 2, screenheight, WHITE);

        player1.drawr();
        player2.drawr();
        b.drawb();

        // scores — right score width measured so it stays flush
        DrawText(TextFormat("Score:%d", b.scorex), 10, 10, 40, WHITE);
        const char* rightText = TextFormat("Score:%d", b.scorey);
        DrawText(rightText,
                 screenwidth - MeasureText(rightText, 40) - 20,
                 10, 40, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
