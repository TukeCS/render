#include "gui.h"

#define CIMGUI_USE_GLFW
#define CIMGUI_USE_OPENGL3
#include "cimgui_impl.h"

void gui_init(GLFWwindow* window)
{
    igCreateContext(NULL);

    ImGuiIO* io = igGetIO_Nil();
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    igStyleColorsDark(NULL);

    // Load the default font myself, otherwise imgui guesses and asserts
    // if the window scale changes between init and the first frames
    ImFontAtlas_AddFontDefaultVector(io->Fonts, NULL);

    // true = imgui installs its own glfw callbacks (and calls mine after)
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");
}

void gui_shutdown(void)
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    igDestroyContext(NULL);
}

void gui_begin_frame(void)
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    igNewFrame();
}

void gui_end_frame(void)
{
    // Imgui gets drawn last so it sits on top of the scene
    igRender();
    ImGui_ImplOpenGL3_RenderDrawData(igGetDrawData());
}
