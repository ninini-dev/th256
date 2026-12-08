#include <own/random.h>
#include <random>
float getRandomRange(float min, float max) {
	static std::mt19937 gen(std::random_device{}());
	std::uniform_real_distribution<float> dist(min, max);
	return dist(gen);
}
void getRandomDirection(float& dirX, float& dirY) {
	static std::random_device rd;
	std::mt19937 gen(rd());

	std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * 3.14159265f);

	float angle = angleDist(gen);

	dirX = std::cos(angle);
	dirY = std::sin(angle);
 }