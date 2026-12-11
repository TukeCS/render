#ifndef MATH3D_H
#define MATH3D_H

#include <math.h>

// Strict C99 has no M_PI
#define PI_F 3.14159265358979323846f

typedef struct { float x, y, z; } vec3;

static inline vec3 vec3_make(float x, float y, float z)
{
    vec3 r = { x, y, z };
    return r;
}

static inline vec3 vec3_add(vec3 a, vec3 b)    { return vec3_make(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline vec3 vec3_sub(vec3 a, vec3 b)    { return vec3_make(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline vec3 vec3_scale(vec3 a, float s) { return vec3_make(a.x * s, a.y * s, a.z * s); }
static inline float vec3_dot(vec3 a, vec3 b)   { return a.x * b.x + a.y * b.y + a.z * b.z; }

static inline vec3 vec3_cross(vec3 a, vec3 b)
{
    return vec3_make(a.y * b.z - a.z * b.y,
                     a.z * b.x - a.x * b.z,
                     a.x * b.y - a.y * b.x);
}

static inline vec3 vec3_normalize(vec3 a)
{
    float len = sqrtf(vec3_dot(a, a));
    return len > 0.0f ? vec3_scale(a, 1.0f / len) : a;
}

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

// View matrix for a camera at eye looking at target (right-handed, like gluLookAt).
// Rows are the camera's right / up / back axes, then the eye is moved to the origin.
static inline mat4 mat4_look_at(vec3 eye, vec3 target, vec3 up)
{
    vec3 f = vec3_normalize(vec3_sub(target, eye)); // forward
    vec3 s = vec3_normalize(vec3_cross(f, up));     // right
    vec3 u = vec3_cross(s, f);                      // true up

    mat4 r = mat4_identity();
    r.m[0] =  s.x; r.m[4] =  s.y; r.m[8]  =  s.z;
    r.m[1] =  u.x; r.m[5] =  u.y; r.m[9]  =  u.z;
    r.m[2] = -f.x; r.m[6] = -f.y; r.m[10] = -f.z;
    r.m[12] = -vec3_dot(s, eye);
    r.m[13] = -vec3_dot(u, eye);
    r.m[14] =  vec3_dot(f, eye);
    return r;
}

#endif
