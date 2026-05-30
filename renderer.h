#ifndef RENDERER_H
#define RENDERER_H

#include "drone.h"
#include "swarm.h"


typedef struct
{
    double yaw;
    double pitch;
    double distance;
} Camera;

// void draw_drones(Drone *drones, int count);
// void draw_velocity_vectors(Drone *drones, int count);
// void draw_obstacles(Obstacle *obstacles, int num_obstacles);

void draw_circle(int cx, int cy, int r);
void draw_arrow(Vec3 from, Vec3 vel, int is_leader);
void draw_obstacles(Obstacle *obs, int count);
void draw_drones(Drone *drones, int count);
void renderer_draw(Drone *drones, int count);

int project_y(Vec3 p);
int project_x(Vec3 p);

// int renderer_init();
// int renderer_events();

// void renderer_shutdown();
// void renderer_draw(Drone *drones, int drone_count);
// void renderer_draw(Drone *drones, int drone_count);
//void draw_drones(Drone *drones, int count);
// int project_x(Vec3 p);
// int project_y(Vec3 p);
// Vec3 camera_transform(Vec3 p);


#endif