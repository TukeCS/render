#include "renderer.h"

void renderer_init(void)
{
    // Needed for 3D so things in front hide things behind 
    glEnable(GL_DEPTH_TEST);
}

void renderer_shutdown(void)
{
    // your pc kaboom please use this
}

void renderer_begin_frame(int width, int height, const float clear_color[3])
{
    glViewport(0, 0, width, height);
    glClearColor(clear_color[0], clear_color[1], clear_color[2], 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
