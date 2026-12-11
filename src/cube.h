#ifndef CUBE_H
#define CUBE_H

#include "math3d.h"

// Call once after the OpenGL context exists
void cube_init(void);
void cube_shutdown(void);

// Call every frame, after the screen is cleared
void cube_draw(mat4 model, mat4 view, mat4 proj);

#endif
