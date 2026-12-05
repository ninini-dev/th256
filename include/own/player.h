#pragma once
#define MAX_PL 300
extern float pl_x;
extern float pl_y;
void playerLoop();
namespace Player {
	int collide(float x, float y, float r, int& hp);
}