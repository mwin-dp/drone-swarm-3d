#ifndef SWARM_H
#define SWARM_H

#include "vector.h"
#include "drone.h"

#define NUM_OBSTACLES 3
#define LEADER_ID 0

typedef struct
{
    Vec3 position;
    double radius;
} Obstacle;

/* Formation types */
// typedef enum
// {
//     FORMATION_GRID,
//     FORMATION_CIRCLE,
//     FORMATION_V,
//     FORMATION_SPHERE
// } FormationType;

extern Obstacle obstacles[NUM_OBSTACLES];

/* Update */
void update_swarm(Drone *drones, int count);

#endif






/* ***************        ******* *************** */


// #ifndef SWARM_H
// #define SWARM_H

// #include "vector.h"
// #include "drone.h"

// #define NUM_OBSTACLES 3

// typedef struct
// {
//     Vec3 position;
//     double radius;
// } Obstacle;

// extern Obstacle obstacles[NUM_OBSTACLES];

// /* Leader index */
// #define LEADER_ID 0

// /* Update */
// void update_swarm(Drone *drones, int count);

// #endif










/**************************   *****   **************************/

// #ifndef SWARM_H
// #define SWARM_H

// #include "vector.h"
// #include "drone.h"


// #define NEIGHBOR_RADIUS 120
// #define SEPARATION_DIST 30
// #define NUM_OBSTACLES 3

// typedef struct
// {
//     Vec3 position;
//     double radius;

// }Obstacle;



// /* Declare the obstacles array for other files - Shared obstacles */
// extern Obstacle obstacles[NUM_OBSTACLES];

// /* Main update function */
// //void swarm_update(Drone drones[], int n);
// void update_swarm(Drone *drones, int count);


// Vec3 swarm_force(Drone *drones, int count, int i);


// #endif









