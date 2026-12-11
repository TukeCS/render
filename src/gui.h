#ifndef GUI_H
#define GUI_H

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#define CIMGUI_DEFINE_ENUMS_AND_STRUCTS
#include "cimgui.h"

void gui_init(GLFWwindow* window);
void gui_shutdown(void);

// Call gui_begin_frame before any ig* calls and gui_end_frame after them
void gui_begin_frame(void);
void gui_end_frame(void);

#endif
