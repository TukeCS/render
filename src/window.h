#ifndef WINDOW_H
#define WINDOW_H

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

// Makes the glfw window and the OpenGL 3.3 core context, returns NULL if it fails
GLFWwindow* window_create(int width, int height, const char* title);
void window_destroy(GLFWwindow* window);

#endif
