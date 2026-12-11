#include "camera.h"

#define MIN_DISTANCE 0.5f
#define MAX_DISTANCE 50.0f
// Stop just short of straight up/down, look_at breaks when forward == up
#define MAX_PITCH (89.0f * PI_F / 180.0f)

static const vec3 WORLD_UP = { 0.0f, 1.0f, 0.0f };

static float clampf(float v, float lo, float hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

OrbitCamera camera_orbit_default(void)
{
    OrbitCamera cam;
    cam.target   = vec3_make(0.0f, 0.0f, 0.0f);
    cam.yaw      = 0.6f;
    cam.pitch    = 0.4f;
    cam.distance = 3.0f;
    return cam;
}

void camera_orbit_rotate(OrbitCamera* cam, float dx, float dy, float speed)
{
    // Drag right -> camera goes left, so the scene seems to turn with the mouse
    cam->yaw  -= dx * speed;
    cam->pitch = clampf(cam->pitch + dy * speed, -MAX_PITCH, MAX_PITCH);
}

void camera_orbit_pan(OrbitCamera* cam, float dx, float dy, float speed)
{
    vec3 eye   = camera_orbit_position(cam);
    vec3 fwd   = vec3_normalize(vec3_sub(cam->target, eye));
    vec3 right = vec3_normalize(vec3_cross(fwd, WORLD_UP));
    vec3 up    = vec3_cross(right, fwd);

    // Scale by distance so panning feels the same zoomed in or out
    float k = speed * cam->distance;
    vec3 move = vec3_add(vec3_scale(right, -dx * k), vec3_scale(up, dy * k));
    cam->target = vec3_add(cam->target, move);
}

void camera_orbit_zoom(OrbitCamera* cam, float wheel)
{
    // Multiplicative so each notch is the same relative step
    cam->distance = clampf(cam->distance * powf(0.9f, wheel), MIN_DISTANCE, MAX_DISTANCE);
}

vec3 camera_orbit_position(const OrbitCamera* cam)
{
    float cp = cosf(cam->pitch);
    vec3 offset = vec3_make(cam->distance * cp * sinf(cam->yaw),
                            cam->distance * sinf(cam->pitch),
                            cam->distance * cp * cosf(cam->yaw));
    return vec3_add(cam->target, offset);
}

mat4 camera_orbit_view(const OrbitCamera* cam)
{
    return mat4_look_at(camera_orbit_position(cam), cam->target, WORLD_UP);
}
