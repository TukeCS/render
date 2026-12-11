#include <stdio.h>

#include "window.h"
#include "renderer.h"
#include "gui.h"
#include "cube.h"
#include "camera.h"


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

    // Orbit camera: left drag orbits, right drag pans, scroll zooms
    OrbitCamera cam = camera_orbit_default();
    float drag_speed = 0.01f;     // radians per pixel
    float pan_speed  = 0.0015f;   // world units per pixel, per unit of distance
    double last_x, last_y;
    glfwGetCursorPos(window, &last_x, &last_y);

    // Keep running until I close the window
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);

        // Mouse drives the camera, unless the mouse is over an imgui window.
        // Scroll comes from imgui's io (its glfw backend owns the scroll callback).
        double mx, my;
        glfwGetCursorPos(window, &mx, &my);
        float dx = (float)(mx - last_x), dy = (float)(my - last_y);
        ImGuiIO* io = igGetIO_Nil();
        if (!io->WantCaptureMouse)
        {
            if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
                camera_orbit_rotate(&cam, dx, dy, drag_speed);
            else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
                camera_orbit_pan(&cam, dx, dy, pan_speed);
            if (io->MouseWheel != 0.0f)
                camera_orbit_zoom(&cam, io->MouseWheel);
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
        igText("LMB orbit, RMB pan, wheel zoom");
        igSliderFloat("Distance", &cam.distance, 0.5f, 50.0f, "%.2f", ImGuiSliderFlags_Logarithmic);
        igSliderFloat("Drag speed", &drag_speed, 0.001f, 0.05f, "%.3f", 0);
        igSliderFloat("Pan speed", &pan_speed, 0.0002f, 0.01f, "%.4f", 0);
        igText("Yaw %.2f  Pitch %.2f", cam.yaw, cam.pitch);
        igText("Target %.2f %.2f %.2f", cam.target.x, cam.target.y, cam.target.z);
        vec3 eye = camera_orbit_position(&cam);
        igText("Eye    %.2f %.2f %.2f", eye.x, eye.y, eye.z);
        if (igButton("Reset camera", (ImVec2_c){ 0, 0 }))
            cam = camera_orbit_default();
        igEnd();



        if (show_demo)
            igShowDemoWindow(&show_demo);

        // Scene first, then imgui on top
        renderer_begin_frame(width, height, clear_color);

        // model: cube sits still at the origin, the camera moves instead
        mat4 model = mat4_identity();
        // view: look_at from the orbit position towards the target
        mat4 view = camera_orbit_view(&cam);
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
