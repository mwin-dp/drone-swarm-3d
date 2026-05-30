#include <math.h>
#include <stdlib.h>
#include "swarm.h"
#include "drone.h"
#include "vector.h"
#include "comm.h"

#define MAX_SPEED 3.0
#define DT 0.1

/* -----------------------------
   Obstacles
----------------------------- */
Obstacle obstacles[NUM_OBSTACLES] =
{
    {{200, 0, 0}, 80},
    {{-200, 100, 0}, 70},
    {{0, -200, 50}, 90}
};

/* -----------------------------
   FORMATION TYPES
----------------------------- */
typedef enum
{
    FORMATION_CIRCLE,
    FORMATION_LINE,
    FORMATION_V,
    FORMATION_GRID
} FormationType;

static FormationType currentFormation = FORMATION_CIRCLE;

/* -----------------------------
   FORMATION GENERATORS
----------------------------- */

/* Circle */
Vec3 formation_circle(int i, int count)
{
    double angle = (2 * M_PI * i) / count;
    return (Vec3){
        120 * cos(angle),
        120 * sin(angle),
        0
    };
}

/* Line */
Vec3 formation_line(int i, int count)
{
    return (Vec3){
        (i - count / 2) * 25,
        0,
        0
    };
}

/* V-shape */
Vec3 formation_v(int i, int count)
{
    int mid = count / 2;
    int offset = i - mid;

    return (Vec3){
        offset * 20,
        abs(offset) * 20,
        0
    };
}

/* Grid */
Vec3 formation_grid(int i, int count)
{
    int size = (int)sqrt(count);
    int row = i / size;
    int col = i % size;

    return (Vec3){
        (col - size / 2) * 40,
        (row - size / 2) * 40,
        0
    };
}

/* -----------------------------
   SELECT FORMATION
----------------------------- */
Vec3 get_formation_offset(int i, int count)
{
    switch(currentFormation)
    {
        case FORMATION_CIRCLE:
            return formation_circle(i, count);

        case FORMATION_LINE:
            return formation_line(i, count);

        case FORMATION_V:
            return formation_v(i, count);

        case FORMATION_GRID:
            return formation_grid(i, count);

        default:
            return formation_circle(i, count);
    }
}

/* -----------------------------
   FORMATION SWITCHING
----------------------------- */
void update_formation(double t)
{
    int phase = ((int)(t / 10)) % 4;

    switch(phase)
    {
        case 0: currentFormation = FORMATION_CIRCLE; break;
        case 1: currentFormation = FORMATION_LINE;   break;
        case 2: currentFormation = FORMATION_V;      break;
        case 3: currentFormation = FORMATION_GRID;   break;
    }
}

/* -----------------------------
   SWARM UPDATE
----------------------------- */
void update_swarm(Drone *drones, int count)
{
    static double t = 0;
    t += 0.02;

    network_update(t);

    /* Switch formation over time */
    update_formation(t);

    /* -----------------------------
       Leader Motion (3D path)
    ----------------------------- */
    drones[LEADER_ID].position.x = 200 * cos(t);
    drones[LEADER_ID].position.y = 200 * sin(t);
    drones[LEADER_ID].position.z = 60 * sin(t * 0.5);

    /* Broadcast leader */
    broadcast_leader(drones[LEADER_ID].position, t);

    /* -----------------------------
       Followers
    ----------------------------- */
    for(int i = 0; i < count; i++)
    {
        if(i == LEADER_ID) continue;

        Vec3 leader_pos = get_predicted_leader(t);

        /* Formation offset */
        Vec3 offset = get_formation_offset(i, count);
        Vec3 target = vec_add(leader_pos, offset);

        /* PID control */
        double vx = pid_update(&drones[i].pid_x, target.x, drones[i].position.x, DT);
        double vy = pid_update(&drones[i].pid_y, target.y, drones[i].position.y, DT);
        double vz = pid_update(&drones[i].pid_z, target.z, drones[i].position.z, DT);

        drones[i].velocity = (Vec3){vx, vy, vz};

        /* -----------------------------
           Obstacle Avoidance
        ----------------------------- */
        for(int k = 0; k < NUM_OBSTACLES; k++)
        {
            Vec3 diff = vec_sub(drones[i].position, obstacles[k].position);
            double dist = vec_length(diff);

            if(dist < obstacles[k].radius + 60 && dist > 0)
            {
                Vec3 push = vec_scale(diff, 1.0 / dist);
                drones[i].velocity =
                    vec_add(drones[i].velocity, vec_scale(push, 1.5));
            }
        }

        /* Limit speed */
        drones[i].velocity =
            vec_limit(drones[i].velocity, MAX_SPEED);

        /* Integrate position */
        drones[i].position =
            vec_add(drones[i].position, drones[i].velocity);
    }
}



























// #include <math.h>
// #include <stdlib.h>
// #include "swarm.h"
// #include "drone.h"
// #include "vector.h"
// #include "comm.h"

// #define MAX_SPEED 3.0
// #define DT 0.1

// /* -----------------------------
//    Obstacles
// ----------------------------- */
// Obstacle obstacles[NUM_OBSTACLES] =
// {
//     {{200, 0, 0}, 80},
//     {{-200, 100, 0}, 70},
//     {{0, -200, 50}, 90}
// };

// /* -----------------------------
//    FORMATION TYPES
// ----------------------------- */
// typedef enum
// {
//     FORMATION_CIRCLE,
//     FORMATION_LINE,
//     FORMATION_V,
//     FORMATION_GRID
// } FormationType;

// static FormationType currentFormation = FORMATION_CIRCLE;

// /* -----------------------------
//    FORMATION GENERATORS
// ----------------------------- */

// /* Circle */
// Vec3 formation_circle(int i, int count)
// {
//     double angle = (2 * M_PI * i) / count;
//     return (Vec3){
//         120 * cos(angle),
//         120 * sin(angle),
//         0
//     };
// }

// /* Line */
// Vec3 formation_line(int i, int count)
// {
//     return (Vec3){
//         (i - count / 2) * 25,
//         0,
//         0
//     };
// }

// /* V-shape */
// Vec3 formation_v(int i, int count)
// {
//     int mid = count / 2;
//     int offset = i - mid;

//     return (Vec3){
//         offset * 20,
//         abs(offset) * 20,
//         0
//     };
// }

// /* Grid */
// Vec3 formation_grid(int i, int count)
// {
//     int size = (int)sqrt(count);
//     int row = i / size;
//     int col = i % size;

//     return (Vec3){
//         (col - size / 2) * 40,
//         (row - size / 2) * 40,
//         0
//     };
// }

// /* -----------------------------
//    SELECT FORMATION
// ----------------------------- */
// Vec3 get_formation_offset(int i, int count)
// {
//     switch(currentFormation)
//     {
//         case FORMATION_CIRCLE:
//             return formation_circle(i, count);

//         case FORMATION_LINE:
//             return formation_line(i, count);

//         case FORMATION_V:
//             return formation_v(i, count);

//         case FORMATION_GRID:
//             return formation_grid(i, count);

//         default:
//             return formation_circle(i, count);
//     }
// }

// /* -----------------------------
//    FORMATION SWITCHING
// ----------------------------- */
// void update_formation(double t)
// {
//     int phase = ((int)(t / 10)) % 4;

//     switch(phase)
//     {
//         case 0: currentFormation = FORMATION_CIRCLE; break;
//         case 1: currentFormation = FORMATION_LINE;   break;
//         case 2: currentFormation = FORMATION_V;      break;
//         case 3: currentFormation = FORMATION_GRID;   break;
//     }
// }

// /* -----------------------------
//    SWARM UPDATE
// ----------------------------- */
// void update_swarm(Drone *drones, int count)
// {
//     static double t = 0;
//     t += 0.02;

//     network_update(t);

//     /* Switch formation over time */
//     update_formation(t);

//     /* -----------------------------
//        Leader Motion (3D path)
//     ----------------------------- */
//     drones[LEADER_ID].position.x = 200 * cos(t);
//     drones[LEADER_ID].position.y = 200 * sin(t);
//     drones[LEADER_ID].position.z = 60 * sin(t * 0.5);

//     /* Broadcast leader */
//     broadcast_leader(drones[LEADER_ID].position, t);

//     /* -----------------------------
//        Followers
//     ----------------------------- */
//     for(int i = 0; i < count; i++)
//     {
//         if(i == LEADER_ID) continue;

//         Vec3 leader_pos = network.leader_position;

//         /* Formation offset */
//         Vec3 offset = get_formation_offset(i, count);
//         Vec3 target = vec_add(leader_pos, offset);

//         /* PID control */
//         double vx = pid_update(&drones[i].pid_x, target.x, drones[i].position.x, DT);
//         double vy = pid_update(&drones[i].pid_y, target.y, drones[i].position.y, DT);
//         double vz = pid_update(&drones[i].pid_z, target.z, drones[i].position.z, DT);

//         drones[i].velocity = (Vec3){vx, vy, vz};

//         /* -----------------------------
//            Obstacle Avoidance
//         ----------------------------- */
//         for(int k = 0; k < NUM_OBSTACLES; k++)
//         {
//             Vec3 diff = vec_sub(drones[i].position, obstacles[k].position);
//             double dist = vec_length(diff);

//             if(dist < obstacles[k].radius + 60 && dist > 0)
//             {
//                 Vec3 push = vec_scale(diff, 1.0 / dist);
//                 drones[i].velocity =
//                     vec_add(drones[i].velocity, vec_scale(push, 1.5));
//             }
//         }

//         /* Limit speed */
//         drones[i].velocity =
//             vec_limit(drones[i].velocity, MAX_SPEED);

//         /* Integrate position */
//         drones[i].position =
//             vec_add(drones[i].position, drones[i].velocity);
//     }
// }
























// #include <math.h>
// #include <stdlib.h>
// #include "swarm.h"
// #include "drone.h"
// #include "vector.h"
// #include "comm.h"

// #define MAX_SPEED 3.0
// #define DT 0.1

// /* -----------------------------
//    Obstacles
// ----------------------------- */
// Obstacle obstacles[NUM_OBSTACLES] =
// {
//     {{200, 0, 0}, 80},
//     {{-200, 100, 0}, 70},
//     {{0, -200, 50}, 90}
// };

// /* -----------------------------
//    FORMATION TYPES
// ----------------------------- */
// typedef enum
// {
//     FORMATION_CIRCLE,
//     FORMATION_LINE,
//     FORMATION_V,
//     FORMATION_GRID
// } FormationType;

// static FormationType currentFormation = FORMATION_CIRCLE;

// /* -----------------------------
//    FORMATION GENERATORS
// ----------------------------- */

// /* Circle */
// Vec3 formation_circle(int i, int count)
// {
//     double angle = (2 * M_PI * i) / count;
//     return (Vec3){
//         120 * cos(angle),
//         120 * sin(angle),
//         0
//     };
// }

// /* Line */
// Vec3 formation_line(int i, int count)
// {
//     return (Vec3){
//         (i - count / 2) * 25,
//         0,
//         0
//     };
// }

// /* V-shape */
// Vec3 formation_v(int i, int count)
// {
//     int mid = count / 2;
//     int offset = i - mid;

//     return (Vec3){
//         offset * 20,
//         abs(offset) * 20,
//         0
//     };
// }

// /* Grid */
// Vec3 formation_grid(int i, int count)
// {
//     int size = (int)sqrt(count);
//     int row = i / size;
//     int col = i % size;

//     return (Vec3){
//         (col - size / 2) * 40,
//         (row - size / 2) * 40,
//         0
//     };
// }

// /* -----------------------------
//    SELECT FORMATION
// ----------------------------- */
// Vec3 get_formation_offset(int i, int count)
// {
//     switch(currentFormation)
//     {
//         case FORMATION_CIRCLE:
//             return formation_circle(i, count);

//         case FORMATION_LINE:
//             return formation_line(i, count);

//         case FORMATION_V:
//             return formation_v(i, count);

//         case FORMATION_GRID:
//             return formation_grid(i, count);

//         default:
//             return formation_circle(i, count);
//     }
// }

// /* -----------------------------
//    FORMATION SWITCHING
// ----------------------------- */
// void update_formation(double t)
// {
//     int phase = ((int)(t / 10)) % 4;

//     switch(phase)
//     {
//         case 0: currentFormation = FORMATION_CIRCLE; break;
//         case 1: currentFormation = FORMATION_LINE;   break;
//         case 2: currentFormation = FORMATION_V;      break;
//         case 3: currentFormation = FORMATION_GRID;   break;
//     }
// }

// /* -----------------------------
//    SWARM UPDATE
// ----------------------------- */
// void update_swarm(Drone *drones, int count)
// {
//     static double t = 0;
//     t += 0.02;

//     /* Switch formation over time */
//     update_formation(t);

//     /* -----------------------------
//        Leader Motion (3D path)
//     ----------------------------- */
//     drones[LEADER_ID].position.x = 200 * cos(t);
//     drones[LEADER_ID].position.y = 200 * sin(t);
//     drones[LEADER_ID].position.z = 60 * sin(t * 0.5);

//     /* Broadcast leader */
//     broadcast_leader(drones[LEADER_ID].position);

//     /* -----------------------------
//        Followers
//     ----------------------------- */
//     for(int i = 0; i < count; i++)
//     {
//         if(i == LEADER_ID) continue;

//         Vec3 leader_pos = network.leader_position;

//         /* Formation offset */
//         Vec3 offset = get_formation_offset(i, count);
//         Vec3 target = vec_add(leader_pos, offset);

//         /* PID control */
//         double vx = pid_update(&drones[i].pid_x, target.x, drones[i].position.x, DT);
//         double vy = pid_update(&drones[i].pid_y, target.y, drones[i].position.y, DT);
//         double vz = pid_update(&drones[i].pid_z, target.z, drones[i].position.z, DT);

//         drones[i].velocity = (Vec3){vx, vy, vz};

//         /* -----------------------------
//            Obstacle Avoidance
//         ----------------------------- */
//         for(int k = 0; k < NUM_OBSTACLES; k++)
//         {
//             Vec3 diff = vec_sub(drones[i].position, obstacles[k].position);
//             double dist = vec_length(diff);

//             if(dist < obstacles[k].radius + 60 && dist > 0)
//             {
//                 Vec3 push = vec_scale(diff, 1.0 / dist);
//                 drones[i].velocity =
//                     vec_add(drones[i].velocity, vec_scale(push, 1.5));
//             }
//         }

//         /* Limit speed */
//         drones[i].velocity =
//             vec_limit(drones[i].velocity, MAX_SPEED);

//         /* Integrate position */
//         drones[i].position =
//             vec_add(drones[i].position, drones[i].velocity);
//     }
// }













/***************************************************************************** */


// #include <math.h>
// #include "swarm.h"
// #include "drone.h"
// #include "vector.h"
// #include "comm.h"

// #define MAX_SPEED 3.0
// #define DT 0.1

// Obstacle obstacles[NUM_OBSTACLES] =
// {
//     {{200, 0, 0}, 80},
//     {{-200, 100, 0}, 70},
//     {{0, -200, 50}, 90}
// };



// /* -----------------------------
//    FORMATION GENERATORS
//    ----------------------------- */

// Vec3 formation_grid(int i)
// {
//     int row = i / 5;
//     int col = i % 5;

//     return (Vec3){
//         (col - 2) * 50,
//         (row - 2) * 50,
//         0
//     };
// }



// Vec3 formation_v(int i)
// {
//     int side = (i % 2 == 0) ? 1 : -1;
//     int step = (i + 1) / 2;

//     return (Vec3){
//         side * step * 40,
//         step * 40,
//         0
//     };
// }



// Vec3 formation_sphere(int i, int count)
// {
//     double phi = acos(1 - 2.0 * (i + 0.5) / count);
//     double theta = M_PI * (1 + sqrt(5)) * (i + 0.5);

//     double r = 120;

//     return (Vec3){
//         r * sin(phi) * cos(theta),
//         r * sin(phi) * sin(theta),
//         r * cos(phi)
//     };
// }



// /* Formation (same as before) */
// Vec3 formation_circle(int i, int count)
// {
//     double angle = (2 * M_PI * i) / count;
//     return (Vec3){120*cos(angle), 120*sin(angle), 0};
// }




// /* -----------------------------
//    Get current formation
//    ----------------------------- */
// Vec3 get_formation_offset(FormationType type, int i, int count)
// {
//     switch(type)
//     {
//         case FORMATION_GRID:
//             return formation_grid(i);

//         case FORMATION_CIRCLE:
//             return formation_circle(i, count);

//         case FORMATION_V:
//             return formation_v(i);

//         case FORMATION_SPHERE:
//             return formation_sphere(i, count);
//     }

//     return (Vec3){0,0,0};
// }



// void update_swarm(Drone *drones, int count)
// {
//     static double t = 0;
//     t += 0.02;

//     /* Leader motion */
//     drones[LEADER_ID].position.x = 200 * cos(t);
//     drones[LEADER_ID].position.y = 200 * sin(t);
//     drones[LEADER_ID].position.z = 60 * sin(t * 0.5);

//     /* IMPORTANT: broadcast */
//     broadcast_leader(drones[LEADER_ID].position);

//     /* Followers */
//     for(int i = 0; i < count; i++)
//     {
//         if(i == LEADER_ID) continue;

//         /* Read from "network" instead of leader directly */
//         Vec3 leader_pos = network.leader_position;

//         Vec3 offset = formation_circle(i, count);
//         Vec3 target = vec_add(leader_pos, offset);

//         double vx = pid_update(&drones[i].pid_x, target.x, drones[i].position.x, DT);
//         double vy = pid_update(&drones[i].pid_y, target.y, drones[i].position.y, DT);
//         double vz = pid_update(&drones[i].pid_z, target.z, drones[i].position.z, DT);

//         drones[i].velocity = (Vec3){vx, vy, vz};

//         /* obstacle avoidance */
//         for(int k = 0; k < NUM_OBSTACLES; k++)
//         {
//             Vec3 diff = vec_sub(drones[i].position, obstacles[k].position);
//             double dist = vec_length(diff);

//             if(dist < obstacles[k].radius + 60 && dist > 0)
//             {
//                 Vec3 push = vec_scale(diff, 1.0 / dist);
//                 drones[i].velocity = vec_add(drones[i].velocity, vec_scale(push, 1.5));
//             }
//         }

//         drones[i].velocity = vec_limit(drones[i].velocity, MAX_SPEED);
//         drones[i].position = vec_add(drones[i].position, drones[i].velocity);
//     }
// }












/***************************************************************************** */







// #include <math.h>
// #include "swarm.h"
// #include "drone.h"
// #include "vector.h"

// #define MAX_SPEED 3.0
// #define DT 0.1

// Obstacle obstacles[NUM_OBSTACLES] =
// {
//     {{200, 0, 0}, 80},
//     {{-200, 100, 0}, 70},
//     {{0, -200, 50}, 90}
// };

// /* -----------------------------
//    FORMATION GENERATORS
//    ----------------------------- */

// Vec3 formation_grid(int i)
// {
//     int row = i / 5;
//     int col = i % 5;

//     return (Vec3){
//         (col - 2) * 50,
//         (row - 2) * 50,
//         0
//     };
// }

// Vec3 formation_circle(int i, int count)
// {
//     double angle = (2 * M_PI * i) / count;
//     double radius = 120;

//     return (Vec3){
//         radius * cos(angle),
//         radius * sin(angle),
//         0
//     };
// }

// Vec3 formation_v(int i)
// {
//     int side = (i % 2 == 0) ? 1 : -1;
//     int step = (i + 1) / 2;

//     return (Vec3){
//         side * step * 40,
//         step * 40,
//         0
//     };
// }

// Vec3 formation_sphere(int i, int count)
// {
//     double phi = acos(1 - 2.0 * (i + 0.5) / count);
//     double theta = M_PI * (1 + sqrt(5)) * (i + 0.5);

//     double r = 120;

//     return (Vec3){
//         r * sin(phi) * cos(theta),
//         r * sin(phi) * sin(theta),
//         r * cos(phi)
//     };
// }

// /* -----------------------------
//    Get current formation
//    ----------------------------- */
// Vec3 get_formation_offset(FormationType type, int i, int count)
// {
//     switch(type)
//     {
//         case FORMATION_GRID:
//             return formation_grid(i);

//         case FORMATION_CIRCLE:
//             return formation_circle(i, count);

//         case FORMATION_V:
//             return formation_v(i);

//         case FORMATION_SPHERE:
//             return formation_sphere(i, count);
//     }

//     return (Vec3){0,0,0};
// }

// /* -----------------------------
//    Swarm update
//    ----------------------------- */
// void update_swarm(Drone *drones, int count)
// {
//     static double t = 0;
//     t += 0.02;

//     /* Leader motion */
//     drones[LEADER_ID].position.x = 200 * cos(t);
//     drones[LEADER_ID].position.y = 200 * sin(t);
//     drones[LEADER_ID].position.z = 60 * sin(t * 0.5);

//     /* -----------------------------
//        Formation switching (every ~5 sec)
//        ----------------------------- */
//     static int mode = 0;
//     static int counter = 0;

//     counter++;
//     if(counter > 300) // adjust speed of switching
//     {
//         counter = 0;
//         mode = (mode + 1) % 4;
//     }

//     FormationType current = (FormationType)mode;

//     /* -----------------------------
//        Followers
//        ----------------------------- */
//     for(int i = 0; i < count; i++)
//     {
//         if(i == LEADER_ID) continue;

//         Vec3 offset = get_formation_offset(current, i, count);
//         Vec3 target = vec_add(drones[LEADER_ID].position, offset);

//         /* PID per axis */
//         double vx = pid_update(&drones[i].pid_x,
//                                target.x,
//                                drones[i].position.x,
//                                DT);

//         double vy = pid_update(&drones[i].pid_y,
//                                target.y,
//                                drones[i].position.y,
//                                DT);

//         double vz = pid_update(&drones[i].pid_z,
//                                target.z,
//                                drones[i].position.z,
//                                DT);

//         drones[i].velocity.x = vx;
//         drones[i].velocity.y = vy;
//         drones[i].velocity.z = vz;

//         /* Obstacle avoidance */
//         for(int k = 0; k < NUM_OBSTACLES; k++)
//         {
//             Vec3 diff = vec_sub(drones[i].position, obstacles[k].position);
//             double dist = vec_length(diff);

//             if(dist < obstacles[k].radius + 60 && dist > 0)
//             {
//                 Vec3 push = vec_scale(diff, 1.0 / dist);
//                 drones[i].velocity = vec_add(drones[i].velocity,
//                                              vec_scale(push, 1.5));
//             }
//         }

//         /* Limit speed */
//         drones[i].velocity = vec_limit(drones[i].velocity, MAX_SPEED);

//         /* Update position */
//         drones[i].position = vec_add(drones[i].position,
//                                     drones[i].velocity);
//     }
// }







/* ***************        ***********      *************** */




// #include <math.h>
// #include "swarm.h"
// #include "drone.h"
// #include "vector.h"

// #define MAX_SPEED 3.0
// #define DT 0.1

// Obstacle obstacles[NUM_OBSTACLES] =
// {
//     {{200, 0, 0}, 80},
//     {{-200, 100, 0}, 70},
//     {{0, -200, 50}, 90}
// };

// /* Formation */
// Vec3 get_formation_offset(int index)
// {
//     int row = index / 5;
//     int col = index % 5;

//     return (Vec3){
//         (col - 2) * 50,
//         (row - 2) * 50,
//         0
//     };
// }

// void update_swarm(Drone *drones, int count)
// {
//     static double t = 0;
//     t += 0.02;

//     /* Leader trajectory */
//     drones[LEADER_ID].position.x = 200 * cos(t);
//     drones[LEADER_ID].position.y = 200 * sin(t);
//     drones[LEADER_ID].position.z = 60 * sin(t * 0.5);

//     for(int i = 0; i < count; i++)
//     {
//         if(i == LEADER_ID) continue;

//         /* -----------------------------
//            TARGET (leader + formation)
//            ----------------------------- */
//         Vec3 offset = get_formation_offset(i);
//         Vec3 target = vec_add(drones[LEADER_ID].position, offset);

//         /* -----------------------------
//            PID CONTROL PER AXIS
//            ----------------------------- */
//         double vx = pid_update(&drones[i].pid_x,
//                                target.x,
//                                drones[i].position.x,
//                                DT);

//         double vy = pid_update(&drones[i].pid_y,
//                                target.y,
//                                drones[i].position.y,
//                                DT);

//         double vz = pid_update(&drones[i].pid_z,
//                                target.z,
//                                drones[i].position.z,
//                                DT);

//         drones[i].velocity.x = vx;
//         drones[i].velocity.y = vy;
//         drones[i].velocity.z = vz;

//         /* -----------------------------
//            OBSTACLE AVOIDANCE (additive)
//            ----------------------------- */
//         for(int k = 0; k < NUM_OBSTACLES; k++)
//         {
//             Vec3 diff = vec_sub(drones[i].position, obstacles[k].position);
//             double dist = vec_length(diff);

//             if(dist < obstacles[k].radius + 60 && dist > 0)
//             {
//                 Vec3 push = vec_scale(diff, 1.0 / dist);
//                 drones[i].velocity = vec_add(drones[i].velocity,
//                                              vec_scale(push, 1.5));
//             }
//         }

//         /* Limit speed */
//         drones[i].velocity = vec_limit(drones[i].velocity, MAX_SPEED);

//         /* Update position */
//         drones[i].position = vec_add(drones[i].position,
//                                     drones[i].velocity);
//     }
// }















/**********************     *******      ******************* */








// #include <math.h>
// #include "swarm.h"
// #include "drone.h"
// #include "vector.h"

// #define MAX_SPEED 2.5

// /* -----------------------------
//    Obstacles
//    ----------------------------- */
// Obstacle obstacles[NUM_OBSTACLES] =
// {
//     {{200, 0, 0}, 80},
//     {{-200, 100, 0}, 70},
//     {{0, -200, 50}, 90}
// };

// /* -----------------------------
//    Formation offsets (grid)
//    ----------------------------- */
// Vec3 get_formation_offset(int index)
// {
//     int row = index / 5;
//     int col = index % 5;

//     return (Vec3){
//         (col - 2) * 40,   // spread X
//         (row - 2) * 40,   // spread Y
//         0                 // flat formation (change later if needed)
//     };
// }

// /* -----------------------------
//    Swarm update
//    ----------------------------- */
// void update_swarm(Drone *drones, int count)
// {
//     /* -----------------------------
//        1. LEADER MOTION (circular path)
//        ----------------------------- */
//     static double t = 0;
//     t += 0.02;

//     drones[LEADER_ID].position.x = 200 * cos(t);
//     drones[LEADER_ID].position.y = 200 * sin(t);
//     drones[LEADER_ID].position.z = 50 * sin(t * 0.5);

//     drones[LEADER_ID].velocity.x = -200 * sin(t) * 0.02;
//     drones[LEADER_ID].velocity.y =  200 * cos(t) * 0.02;
//     drones[LEADER_ID].velocity.z =  25 * cos(t * 0.5) * 0.02;

//     /* -----------------------------
//        2. FOLLOWERS
//        ----------------------------- */
//     for(int i = 0; i < count; i++)
//     {
//         if(i == LEADER_ID) continue;

//         /* -----------------------------
//            Formation target
//            ----------------------------- */
//         Vec3 offset = get_formation_offset(i);
//         Vec3 target = vec_add(drones[LEADER_ID].position, offset);

//         /* -----------------------------
//            Move toward formation position
//            ----------------------------- */
//         Vec3 to_target = vec_sub(target, drones[i].position);
//         Vec3 follow_force = vec_scale(to_target, 0.02);

//         /* -----------------------------
//            Separation (avoid crowding)
//            ----------------------------- */
//         Vec3 separation = {0, 0, 0};

//         for(int j = 0; j < count; j++)
//         {
//             if(i == j) continue;

//             Vec3 diff = vec_sub(drones[i].position, drones[j].position);
//             double dist = vec_length(diff);

//             if(dist < 40 && dist > 0)
//             {
//                 separation = vec_add(separation, vec_scale(diff, 1.0 / dist));
//             }
//         }

//         separation = vec_scale(separation, 0.08);

//         /* -----------------------------
//            Obstacle avoidance
//            ----------------------------- */
//         Vec3 obstacle_force = {0, 0, 0};

//         for(int k = 0; k < NUM_OBSTACLES; k++)
//         {
//             Vec3 diff = vec_sub(drones[i].position, obstacles[k].position);
//             double dist = vec_length(diff);

//             if(dist < obstacles[k].radius + 50 && dist > 0)
//             {
//                 obstacle_force = vec_add(
//                     obstacle_force,
//                     vec_scale(diff, 1.0 / dist)
//                 );
//             }
//         }

//         obstacle_force = vec_scale(obstacle_force, 0.15);

//         /* -----------------------------
//            Combine forces
//            ----------------------------- */
//         drones[i].velocity = vec_add(drones[i].velocity, follow_force);
//         drones[i].velocity = vec_add(drones[i].velocity, separation);
//         drones[i].velocity = vec_add(drones[i].velocity, obstacle_force);

//         /* Limit speed */
//         drones[i].velocity = vec_limit(drones[i].velocity, MAX_SPEED);

//         /* Update position */
//         drones[i].position = vec_add(drones[i].position, drones[i].velocity);
//     }
// }










/* ***************************   ********   ************************************* */



// #include "swarm.h"
// #include "vector.h"
// #include "drone.h"
// #include <math.h>



// #define WORLD_SIZE 600
// #define NUM_OBSTACLES 3

// #define MAX_SPEED 2.0

// /* -----------------------------
//    Obstacles (defined here ONLY)
//    ----------------------------- */
// Obstacle obstacles[NUM_OBSTACLES] =
// {
//     {{200, 0, 0}, 50},
//     {{-200, 100, 0}, 50},
//     {{0, -200, 50}, 50}
// };



// /* -----------------------------
//    Swarm update logic
//    ----------------------------- */
// void update_swarm(Drone *drones, int count)
// {
//     Vec3 center = {0, 0, 0};

//     for(int i = 0; i < count; i++)
//     {
//         /* -----------------------------
//            1. CENTERING FORCE
//            ----------------------------- */
//         Vec3 to_center = vec_sub(center, drones[i].position);
//         Vec3 center_force = vec_scale(to_center, 0.01);

//         /* -----------------------------
//            2. COHESION (move toward swarm)
//            ----------------------------- */
//         Vec3 avg_position = {0, 0, 0};

//         for(int j = 0; j < count; j++)
//         {
//             if(i != j)
//                 avg_position = vec_add(avg_position, drones[j].position);
//         }

//         avg_position = vec_scale(avg_position, 1.0 / (count - 1));

//         Vec3 cohesion = vec_sub(avg_position, drones[i].position);
//         cohesion = vec_scale(cohesion, 0.005);

//         /* -----------------------------
//            3. SEPARATION (avoid crowding)
//            ----------------------------- */
//         Vec3 separation = {0, 0, 0};

//         for(int j = 0; j < count; j++)
//         {
//             if(i == j) continue;

//             Vec3 diff = vec_sub(drones[i].position, drones[j].position);
//             double dist = vec_length(diff);

//             if(dist < 50 && dist > 0)
//             {
//                 separation = vec_add(separation, vec_scale(diff, 1.0 / dist));
//             }
//         }

//         separation = vec_scale(separation, 0.05);

//         /* -----------------------------
//            4. OBSTACLE AVOIDANCE
//            ----------------------------- */
//         Vec3 obstacle_force = {0, 0, 0};

//         for(int k = 0; k < NUM_OBSTACLES; k++)
//         {
//             Vec3 diff = vec_sub(drones[i].position, obstacles[k].position);
//             double dist = vec_length(diff);

//             if(dist < obstacles[k].radius + 50 && dist > 0)
//             {
//                 obstacle_force = vec_add(
//                     obstacle_force,
//                     vec_scale(diff, 1.0 / dist)
//                 );
//             }
//         }

//         obstacle_force = vec_scale(obstacle_force, 0.1);

//         /* -----------------------------
//            5. COMBINE FORCES
//            ----------------------------- */
//         drones[i].velocity = vec_add(drones[i].velocity, center_force);
//         drones[i].velocity = vec_add(drones[i].velocity, cohesion);
//         drones[i].velocity = vec_add(drones[i].velocity, separation);
//         drones[i].velocity = vec_add(drones[i].velocity, obstacle_force);

//         /* -----------------------------
//            6. LIMIT SPEED
//            ----------------------------- */
//         drones[i].velocity = vec_limit(drones[i].velocity, MAX_SPEED);

//         /* -----------------------------
//            7. UPDATE POSITION
//            ----------------------------- */
//         drones[i].position = vec_add(drones[i].position, drones[i].velocity);
//     }
// }









// Vec3 swarm_force(Drone *drones, int count, int i)
// {
//     Vec3 separation = {0,0,0};
//     Vec3 alignment = {0,0,0};
//     Vec3 cohesion = {0,0,0};

//     int neighbors = 0;

//     for(int j = 0; j < count; j++)
//     {
//         if(i == j) continue;

//         Vec3 diff = vec_sub(drones[j].position,
//                             drones[i].position);

//         double dist = vec_length(diff);

//         if(dist < NEIGHBOR_RADIUS)
//         {
//             neighbors++;

//             alignment = vec_add(alignment,
//                                 drones[j].velocity);

//             cohesion = vec_add(cohesion,
//                                drones[j].position);

//             if(dist < SEPARATION_DIST)
//             {
//                 separation =
//                     vec_sub(separation, diff);
//             }
//         }
//     }

//     if(neighbors > 0)
//     {
//         alignment = vec_scale(alignment,
//                               1.0/neighbors);

//         alignment =
//             vec_sub(alignment,
//                     drones[i].velocity);

//         cohesion = vec_scale(cohesion,
//                              1.0/neighbors);

//         cohesion =
//             vec_sub(cohesion,
//                     drones[i].position);
//     }

//     Vec3 force = {0,0,0};

//     force = vec_add(force,
//                     vec_scale(separation, 1.2));

//     force = vec_add(force,
//                     vec_scale(alignment, 0.6));

//     force = vec_add(force,
//                     vec_scale(cohesion, 0.3));

//     return force;
// }




/* ***************************   ********   ************************************* */







// void swarm_update(Drone drones[], int n)
// {
//     for(int i=0;i<n;i++)
//     {
//         Vec2 diff = vec_sub(drones[i].target,
//                             drones[i].position);

//         Vec2 force = vec_scale(diff, 0.1);

//         drones[i].acceleration =
//             vec_add(drones[i].acceleration, force);
//     }
// }




// void swarm_update(Drone drones[], int n)
// {
//     for(int i=0;i<n;i++)
//     {
//         Vec2 diff = vec_sub(drones[i].target,
//                     drones[i].position);

//         Vec2 spring = vec_scale(diff, 0.5);

//         /* damping */

//         Vec2 damping = vec_scale(drones[i].velocity, -0.3);

//         drones[i].acceleration =
//             vec_add(drones[i].acceleration, spring);

//         drones[i].acceleration =
//             vec_add(drones[i].acceleration, damping);   
//     }
// }


// void swarm_update(Drone *drones, int count)
// {
//     for(int i = 0; i < count; i++)
//     {
//         //drones[i].target = (Vec3){0,0,0};

//         double angle = (double)i / count * 6.28318;

//         drones[i].target = (Vec3){
//             200*cos(angle),
//             200*sin(angle),
//             100*sin(angle*2)
//         };

//         Vec3 diff = vec_sub(drones[i].target,
//                             drones[i].position);

//         Vec3 steering = vec_scale(diff, 0.4);

//         drones[i].acceleration =
//             vec_add(drones[i].acceleration, steering);
//     }
// }





// void swarm_update(Drone *drones, int count)
// {
//     for(int i = 0; i < count; i++)
//     {
//         Vec3 force =
//             swarm_force(drones, count, i);

//         drones[i].acceleration =
//             vec_add(drones[i].acceleration,
//                     force);

//         Vec3 center_force =
//         vec_scale(vec_sub((Vec3){0,0,0},
//                         drones[i].position), 0.02);

//         drones[i].acceleration =
//             vec_add(drones[i].acceleration, center_force);
//     }
// }






// void swarm_update(Drone *drones, int count)
// {
//     for(int i = 0; i < count; i++)
//     {
//         Vec3 force = {0,0,0};

//         /* -------------------------
//            BOIDS FLOCKING FORCE
//            ------------------------- */

//         Vec3 flock = swarm_force(drones, count, i);

//         force = vec_add(force, flock);


//         /* -------------------------
//            OBSTACLE AVOIDANCE
//            ------------------------- */

//         Vec3 avoid = {0,0,0};

//         for(int k = 0; k < NUM_OBSTACLES; k++)
//         {
//             Vec3 diff =
//                 vec_sub(drones[i].position,
//                         obstacles[k].position);

//             double dist = vec_length(diff);

//             if(dist < obstacles[k].radius + 60)
//             {
//                 Vec3 push =
//                     vec_scale(diff, 2.0 / dist);

//                 avoid = vec_add(avoid, push);
//             }
//         }

//         force = vec_add(force, avoid);


//         /* -------------------------
//            WORLD BOUNDARY STEERING
//            ------------------------- */

//         Vec3 bound = {0,0,0};

//         if(drones[i].position.x > WORLD_SIZE) bound.x = -50;
//         if(drones[i].position.x < -WORLD_SIZE) bound.x = 50;

//         if(drones[i].position.y > WORLD_SIZE) bound.y = -50;
//         if(drones[i].position.y < -WORLD_SIZE) bound.y = 50;

//         if(drones[i].position.z > WORLD_SIZE) bound.z = -50;
//         if(drones[i].position.z < -WORLD_SIZE) bound.z = 50;

//         force = vec_add(force, bound);


//         /* -------------------------
//            APPLY FINAL FORCE
//            ------------------------- */

//         drones[i].acceleration =
//             vec_add(drones[i].acceleration, force);
//     }
// }

