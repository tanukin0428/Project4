#include <iostream>
#include <raylib.h>
#include <raymath.h>

const int screenWidth = 1280;
const int screenHeight = 720;
float dt;
bool gameover = false;
int enemycount = 100;

struct Player {
	Vector2 pos = { float(screenWidth / 2) , float(screenHeight / 2) };
	float radius = 20;
	float speed = 130;
	float HP = 100;
	float InvincibleTime = 0;
	Color color = BLUE;
};
Player player;

struct Enemy {
	Vector2 pos = {};
	float radius = 15;
	float speed = 100;
	Color color = RED;
};
Enemy enemy[100];

int main() {
	InitWindow(screenWidth,screenHeight, "ダダサバイバー");
	SetTargetFPS(60);

	for (int i = 0; i < enemycount; i++) {
		enemy[i].pos = { (float)GetRandomValue(0, screenWidth), (float)GetRandomValue(0, screenHeight) };
	}

	while (!WindowShouldClose()) {
		dt = GetFrameTime();
		if (!gameover) {
			if (IsKeyDown(KEY_W)) { player.pos.y -= player.speed * dt; }
			if (IsKeyDown(KEY_S)) { player.pos.y += player.speed * dt; }
			if (IsKeyDown(KEY_A)) { player.pos.x -= player.speed * dt; }
			if (IsKeyDown(KEY_D)) { player.pos.x += player.speed * dt; }

			for (int i = 0; i < enemycount; i++) {
				Vector2 dir = Vector2Subtract(player.pos, enemy[i].pos);

				if (Vector2Length(dir) > 0) {
					dir = Vector2Normalize(dir);
					enemy[i].pos = Vector2Add(enemy[i].pos, Vector2Scale(dir, enemy[i].speed * dt));
				}

				if (CheckCollisionCircles(player.pos, player.radius, enemy[i].pos, enemy[i].radius) && player.InvincibleTime <= 0) {
					player.HP -= 10;
					player.InvincibleTime = 2.0f;
				}
			}
			if (player.InvincibleTime > 0) {
				player.InvincibleTime -= dt;
			}
			if (player.HP <= 0) {
				gameover = true;
			}
		}
		BeginDrawing();
		ClearBackground(WHITE);
		if (player.InvincibleTime <= 0 || (int)(player.InvincibleTime * 10) % 2 == 0) {
			DrawCircleV(player.pos, player.radius, player.color);
		}
		else {
			DrawCircleV(player.pos, player.radius, Fade(player.color, 0.5f));
		}
		DrawText(TextFormat("HP: %.0f", player.HP), 20, 20, 30, BLACK);
		for (int i = 0; i < enemycount; i++) {
			DrawCircleV(enemy[i].pos, enemy[i].radius, enemy[i].color);
		}
		EndDrawing();
	}
	CloseWindow();
	return 0;
}