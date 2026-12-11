#ifndef RENDERER_H
#define RENDERER_H

#include <GL/gl.h>
#include <GL/glext.h>

void renderer_init(void);
void renderer_shutdown(void);

// Clears the screen, this is where the cubes will get drawn later
void renderer_begin_frame(int width, int height, const float clear_color[3]);

#endif
