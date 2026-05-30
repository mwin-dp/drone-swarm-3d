#ifndef DRONE_H
#define DRONE_H

#include "vector.h"
#include "pid.h"

typedef struct
{
    Vec3 position;
    Vec3 velocity;

    /* PID controllers per axis */
    PID pid_x;
    PID pid_y;
    PID pid_z;

} Drone;

#endif














// #ifndef DRONE_H
// #define DRONE_H

// #include "vector.h"

// typedef struct {

//     Vec2 position;
//     Vec2 velocity;
//     Vec2 acceleration;

//     Vec2 target;

//     double mass;

// } Drone;

// void drone_init(Drone *d);
// void drone_update(Drone *d, double dt);

// #endif









// #ifndef DRONE_H
// #define DRONE_H

// #include "vector.h"

// typedef struct
// {
//     Vec3 position;
//     Vec3 velocity;
//     Vec3 acceleration;
//     Vec3 target;

//     double mass;


// } Drone;

// void drone_init(Drone *d);
// void drone_update(Drone *d, double dt);

// #endif