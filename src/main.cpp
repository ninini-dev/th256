#include <own/laser.h>
#include <own/shader.h>
#include <iostream>
#include <vector>
#include <chrono>
#include <glm/glm.hpp>
#include <own/render.h>
#include <own/bullet.h>
#include <own/player.h>
#include <own/enemy.h>
#include <own/glindex.h>
#include <own/drop.h>

using namespace std;
using namespace glm;

float time_step = 1.0 / 60.0;

bool gameLoop() {
	static auto lastTime = chrono::steady_clock::now();

	auto currentTime = chrono::steady_clock::now();
	if (chrono::duration<double>(currentTime - lastTime).count() >= time_step) {
		//std::cout << "\033[H\033[2J" << std::flush;

		GLFrame();

		glUseProgram(SpriteRender::SHAD);
		glBindVertexArray(SpriteRender::VAO);
		glBindBuffer(GL_ARRAY_BUFFER, SpriteRender::VBO);
		
		bulletLoop();
		playerLoop();
		enemyLoop();
		dropLoop();

		//laserUpdate();

		lastTime = chrono::steady_clock::now();

		return 1;
	}
	return 0;
}
int main() {

	GLFWStart();

	while (IsWindowOpen()) {
		GLFWInput();
		if (gameLoop()) {
			GLFWFrame();
		}
	}
	GLFWShutdown();

	return 0;
}