#ifndef COMM_H
#define COMM_H

#include "vector.h"

#define MAX_QUEUE 128

typedef struct
{
    Vec3 position;
    double timestamp;
    double delivery_time;
    int valid;
} Packet;

typedef struct
{
    Packet queue[MAX_QUEUE];
    int count;

    Vec3 leader_position;
    Vec3 leader_velocity;

    double last_timestamp;
    int has_prev;
} NetworkState;

extern NetworkState network;

/* Broadcast */
void broadcast_leader(Vec3 position, double current_time);

/* Network update */
void network_update(double current_time);

/* Prediction */
Vec3 get_predicted_leader(double current_time);

#endif























// #ifndef COMM_H
// #define COMM_H

// #include "vector.h"

// #define MAX_QUEUE 128

// typedef struct
// {
//     Vec3 position;
//     double timestamp;
//     double delivery_time;
//     int valid;
// } Packet;

// typedef struct
// {
//     Packet queue[MAX_QUEUE];
//     int count;

//     Vec3 leader_position;  // last received valid packet
// } NetworkState;

// extern NetworkState network;

// /* Leader sends */
// void broadcast_leader(Vec3 position, double current_time);

// /* Network processes packets */
// void network_update(double current_time);

// #endif







// #ifndef COMM_H
// #define COMM_H

// #include "vector.h"

// typedef struct
// {
//     Vec3 leader_position;
// } NetworkState;

// /* Global network */
// extern NetworkState network;

// /* Broadcast from leader */
// void broadcast_leader(Vec3 position);

// #endif