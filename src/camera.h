#ifndef CAMERA_H
#define CAMERA_H

#include "math3d.h"

// Camera that orbits around a target point on a sphere.
// yaw spins around the world Y axis, pitch tilts up/down (radians).
typedef struct
{
    vec3  target;
    float yaw;
    float pitch;
    float distance;
} OrbitCamera;

OrbitCamera camera_orbit_default(void);

// Input, deltas in pixels / wheel notches
void camera_orbit_rotate(OrbitCamera* cam, float dx, float dy, float speed);
void camera_orbit_pan(OrbitCamera* cam, float dx, float dy, float speed);
void camera_orbit_zoom(OrbitCamera* cam, float wheel);

vec3 camera_orbit_position(const OrbitCamera* cam);
mat4 camera_orbit_view(const OrbitCamera* cam);

#endif
