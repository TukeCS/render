#include <stdio.h>

#include "window.h"

static void error_callback(int error, const char* description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    // Escape closes the window
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
}

GLFWwindow* window_create(int width, int height, const char* title)
{
    // Set this before glfwInit so we actually see the errors
    glfwSetErrorCallback(error_callback);

    if (!glfwInit())
    {
        // Could not initialise glfw
        return NULL;
    }

    // OpenGL 3.3 core so I can use shaders, VAOs etc
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (!window)
    {
        // Window or OpenGL context creation failed
        glfwTerminate();
        return NULL;
    }

    // Making an OpenGL context to start using OpenGL
    glfwMakeContextCurrent(window);

    // Vsync on
    glfwSwapInterval(1);

    // Imgui chains onto callbacks that are already set, so set mine first
    glfwSetKeyCallback(window, key_callback);

    return window;
}

void window_destroy(GLFWwindow* window)
{
    glfwDestroyWindow(window);
    glfwTerminate();
}
