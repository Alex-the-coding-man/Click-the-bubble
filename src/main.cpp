#include "raylib.h"
#include <vector>
#include <iostream>

using namespace std;

class Bubble {
private:
    Vector2 position;
    float radius;
    Color color;
    bool active;

public:
    Bubble() {
        radius = (float)GetRandomValue(15, 40);
        position.x = (float)GetRandomValue(radius, 800 - radius);
        position.y = (float)GetRandomValue(radius, 450 - radius);
        color = ColorFromHSV((float)GetRandomValue(0, 360), 0.7f, 0.9f); 
        active = true;
    }

    void Draw() {
        if (active) {
            DrawCircleV(position, radius, color);
            DrawCircleLinesV(position, radius, DARKGRAY); 
        }
    }

    bool IsClicked(Vector2 mousePos) {
        if (active && CheckCollisionPointCircle(mousePos, position, radius)) {
            active = false;
            return true;
        }
        return false;
    }
};

int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "EX06 - Click the Bubble");
    
    vector<Bubble> bubbles;
    int score = 0;
    
    for (int i = 0; i < 5; i++) {
        bubbles.push_back(Bubble());
    }

    SetTargetFPS(60);

    while (!WindowShouldClose()) {        
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 mousePos = GetMousePosition();
            
            for (int i = 0; i < bubbles.size(); i++) {
                if (bubbles[i].IsClicked(mousePos)) {
                    score += 10;
                    
                    bubbles.push_back(Bubble());
                    break; 
                }
            }
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);

            for (int i = 0; i < bubbles.size(); i++) {
                bubbles[i].Draw();
            }

            DrawText(TextFormat("SCORE: %i", score), 20, 20, 30, BLACK);
            DrawText("Click the bubbles!", 20, 60, 20, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
