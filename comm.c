#include <stdlib.h>
#include <math.h>
#include "comm.h"

#define LATENCY_MIN 0.05
#define LATENCY_MAX 0.25
#define PACKET_LOSS_RATE 0.15

#define PREDICTION_LOOKAHEAD 0.2

NetworkState network;

/* Random float */
double randf(double min, double max)
{
    return min + ((double)rand() / RAND_MAX) * (max - min);
}

/* Broadcast */
void broadcast_leader(Vec3 position, double current_time)
{
    double drop = (double)rand() / RAND_MAX;
    if(drop < PACKET_LOSS_RATE)
        return;

    if(network.count >= MAX_QUEUE)
        return;

    Packet p;
    p.position = position;
    p.timestamp = current_time;

    double latency = randf(LATENCY_MIN, LATENCY_MAX);
    p.delivery_time = current_time + latency;

    p.valid = 1;

    network.queue[network.count++] = p;
}

/* Network processing */
void network_update(double current_time)
{
    for(int i = 0; i < network.count; i++)
    {
        Packet *p = &network.queue[i];

        if(p->valid && current_time >= p->delivery_time)
        {
            /* velocity estimation */
            if(network.has_prev)
            {
                double dt = p->timestamp - network.last_timestamp;

                if(dt > 0)
                {
                    network.leader_velocity.x =
                        (p->position.x - network.leader_position.x) / dt;

                    network.leader_velocity.y =
                        (p->position.y - network.leader_position.y) / dt;

                    network.leader_velocity.z =
                        (p->position.z - network.leader_position.z) / dt;
                }
            }

            network.leader_position = p->position;
            network.last_timestamp = p->timestamp;
            network.has_prev = 1;

            p->valid = 0;
        }
    }

    /* compact queue */
    int write = 0;
    for(int i = 0; i < network.count; i++)
    {
        if(network.queue[i].valid)
            network.queue[write++] = network.queue[i];
    }
    network.count = write;
}

/* Prediction */
Vec3 get_predicted_leader(double current_time)
{
    (void)current_time;

    Vec3 predicted;

    predicted.x = network.leader_position.x +
                  network.leader_velocity.x * PREDICTION_LOOKAHEAD;

    predicted.y = network.leader_position.y +
                  network.leader_velocity.y * PREDICTION_LOOKAHEAD;

    predicted.z = network.leader_position.z +
                  network.leader_velocity.z * PREDICTION_LOOKAHEAD;

    return predicted;
}





















// #include <stdlib.h>
// #include <time.h>
// #include "comm.h"

// /* CONFIG — tune these */
// #define LATENCY_MIN 0.05
// #define LATENCY_MAX 0.25
// #define PACKET_LOSS_RATE 0.15   // 15% loss

// NetworkState network;

// /* Random helper */
// double randf(double min, double max)
// {
//     return min + ((double)rand() / RAND_MAX) * (max - min);
// }

// /* Send packet */
// void broadcast_leader(Vec3 position, double current_time)
// {
//     /* Simulate packet loss */
//     double drop = (double)rand() / RAND_MAX;
//     if(drop < PACKET_LOSS_RATE)
//         return;

//     if(network.count >= MAX_QUEUE)
//         return;

//     Packet p;
//     p.position = position;
//     p.timestamp = current_time;

//     /* latency + jitter */
//     double latency = randf(LATENCY_MIN, LATENCY_MAX);
//     p.delivery_time = current_time + latency;

//     p.valid = 1;

//     network.queue[network.count++] = p;
// }

// /* Process network */
// void network_update(double current_time)
// {
//     for(int i = 0; i < network.count; i++)
//     {
//         Packet *p = &network.queue[i];

//         if(p->valid && current_time >= p->delivery_time)
//         {
//             /* deliver packet */
//             network.leader_position = p->position;
//             p->valid = 0;
//         }
//     }

//     /* compact queue */
//     int write = 0;
//     for(int i = 0; i < network.count; i++)
//     {
//         if(network.queue[i].valid)
//         {
//             network.queue[write++] = network.queue[i];
//         }
//     }
//     network.count = write;
// }
















// #include "comm.h"

// NetworkState network;

// void broadcast_leader(Vec3 position)
// {
//     network.leader_position = position;
// }