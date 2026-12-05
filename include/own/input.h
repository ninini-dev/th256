#pragma once
#include <GLFW/glfw3.h>

namespace Input {
	void update(GLFWwindow* window);
	bool down(int key);
	bool pressed(int key);
	bool released(int key);
}