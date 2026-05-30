#include "physics.h"

#define MAX_SPEED 120

// void physics_step(Drone drones[], int n, double dt)
// {
//     for(int i=0;i<n;i++)
//         drone_update(&drones[i], dt);
// }




// void physics_step(Drone *drones, int count, double dt)
// {
//     for(int i = 0; i < count; i++)
//     {
//         drones[i].velocity =
//             vec_add(drones[i].velocity,
//                     vec_scale(drones[i].acceleration, dt));

//         /* LIMIT SPEED HERE */

//         drones[i].velocity =
//             vec_limit(drones[i].velocity, MAX_SPEED);

//         drones[i].position =
//             vec_add(drones[i].position,
//                     vec_scale(drones[i].velocity, dt));

//         drones[i].acceleration = (Vec3){0,0,0};
//     }
// }