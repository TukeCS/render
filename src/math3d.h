#ifndef MATH3D_H
#define MATH3D_H

#include <math.h>

// Strict C99 has no M_PI
#define PI_F 3.14159265358979323846f

// 4x4 matrix, column-major like OpenGL wants:
// element (row r, column c) is m[c * 4 + r]
typedef struct { float m[16]; } mat4;

static inline mat4 mat4_identity(void)
{
    mat4 r = { { 1, 0, 0, 0,
                 0, 1, 0, 0,
                 0, 0, 1, 0,
                 0, 0, 0, 1 } };
    return r;
}

// r = a * b, so b gets applied first, then a
static inline mat4 mat4_mul(mat4 a, mat4 b)
{
    mat4 r;
    for (int c = 0; c < 4; c++)
        for (int row = 0; row < 4; row++)
        {
            float sum = 0.0f;
            for (int k = 0; k < 4; k++)
                sum += a.m[k * 4 + row] * b.m[c * 4 + k];
            r.m[c * 4 + row] = sum;
        }
    return r;
}

static inline mat4 mat4_translate(float x, float y, float z)
{
    mat4 r = mat4_identity();
    r.m[12] = x;
    r.m[13] = y;
    r.m[14] = z;
    return r;
}

// Angles in radians
static inline mat4 mat4_rotate_x(float a)
{
    mat4 r = mat4_identity();
    r.m[5] = cosf(a);  r.m[9]  = -sinf(a);
    r.m[6] = sinf(a);  r.m[10] =  cosf(a);
    return r;
}

static inline mat4 mat4_rotate_y(float a)
{
    mat4 r = mat4_identity();
    r.m[0] =  cosf(a); r.m[8]  = sinf(a);
    r.m[2] = -sinf(a); r.m[10] = cosf(a);
    return r;
}

// fov_y in radians, depth mapped to OpenGL's -1..1
static inline mat4 mat4_perspective(float fov_y, float aspect, float znear, float zfar)
{
    float f = 1.0f / tanf(fov_y * 0.5f);
    mat4 r = { { 0 } };
    r.m[0]  = f / aspect;
    r.m[5]  = f;
    r.m[10] = (zfar + znear) / (znear - zfar);
    r.m[11] = -1.0f;
    r.m[14] = (2.0f * zfar * znear) / (znear - zfar);
    return r;
}

#endif
