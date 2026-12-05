#include <own/input.h>


namespace Input {

    constexpr int KEY_COUNT = GLFW_KEY_LAST + 1;

    bool current[KEY_COUNT] = {};
    bool previous[KEY_COUNT] = {};

    void update(GLFWwindow* window) {
        for (int i = 0; i < KEY_COUNT; i++) {
            previous[i] = current[i];
            current[i] = glfwGetKey(window, i) == GLFW_PRESS;
        }
    }

    // Mantener presionado
    bool down(int key) {
        return current[key];
    }

    // Se acaba de presionar
    bool pressed(int key) {
        return current[key] && !previous[key];
    }

    // Se acaba de soltar
    bool released(int key) {
        return !current[key] && previous[key];
    }
}