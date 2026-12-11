#include <stdio.h>

#include "window.h"
#include "renderer.h"
#include "gui.h"
#include "cube.h"


int main(void)
{
    GLFWwindow* window = window_create(1280, 720, "Render");
    if (!window)
    {
        fprintf(stderr, "Failed to create window\n");
        return 1;
    }

    printf("OpenGL %s\n", glGetString(GL_VERSION));

    renderer_init();
    gui_init(window);
    cube_init();

    float clear_color[3] = { 0.1f, 0.1f, 0.12f };
    bool show_demo = false;

    // Cube rotation in radians, changed by dragging with the left mouse button
    float yaw = 0.6f, pitch = 0.4f;
    float distance = 3.0f;        // how far the camera sits from the cube
    float drag_speed = 0.01f;     // radians per pixel
    double last_x, last_y;
    glfwGetCursorPos(window, &last_x, &last_y);

    // Keep running until I close the window
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);

        // Mouse drag rotates the cube, unless the mouse is over an imgui window
        double mx, my;
        glfwGetCursorPos(window, &mx, &my);
        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS
            && !igGetIO_Nil()->WantCaptureMouse)
        {
            yaw   += (float)(mx - last_x) * drag_speed;
            pitch += (float)(my - last_y) * drag_speed;
        }
        last_x = mx;
        last_y = my;

        gui_begin_frame();

        // Debug panel (testing rn)
        igBegin("Debug", NULL, 0);
        igText("%.1f FPS (%.3f ms)", igGetIO_Nil()->Framerate, 1000.0f / igGetIO_Nil()->Framerate);
        igColorEdit3("Clear color", clear_color, 0);
        igCheckbox("Demo window", &show_demo);
        igSeparator();
        igText("Drag with left mouse to rotate");
        igSliderFloat("Distance", &distance, 1.5f, 10.0f, "%.1f", 0);
        igSliderFloat("Drag speed", &drag_speed, 0.001f, 0.05f, "%.3f", 0);
        igText("Yaw %.2f  Pitch %.2f", yaw, pitch);
        if (igButton("Reset rotation", (ImVec2_c){ 0, 0 }))
            yaw = pitch = 0.0f;
        igEnd();



        if (show_demo)
            igShowDemoWindow(&show_demo);

        // Scene first, then imgui on top
        renderer_begin_frame(width, height, clear_color);

        // model: spin the cube, pitch applied after yaw so up/down drag
        // always tilts towards you no matter how far it's turned
        mat4 model = mat4_mul(mat4_rotate_x(pitch), mat4_rotate_y(yaw));
        // view: move the world away from the camera (camera looks down -Z)
        mat4 view = mat4_translate(0.0f, 0.0f, -distance);
        // proj: 60 degree field of view, aspect from the framebuffer
        float aspect = height > 0 ? (float)width / (float)height : 1.0f;
        mat4 proj = mat4_perspective(60.0f * PI_F / 180.0f, aspect, 0.1f, 100.0f);
        cube_draw(model, view, proj);

        gui_end_frame();

        glfwSwapBuffers(window);
    }

    // End everything or pc kaput
    cube_shutdown();
    gui_shutdown();
    renderer_shutdown();
    window_destroy(window);
    return 0;
}
