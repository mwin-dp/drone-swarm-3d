#include "drone.h"

#include <stdlib.h>



// void drone_init(Drone *d)
// {
//     d->position.x = (rand() % 20) - 10;
//     d->position.y = (rand() % 20) - 10;

//     d->velocity = (Vec2){0,0};
//     d->acceleration = (Vec2){0,0};

//     d->target = (Vec2){0,0};

//     d->mass = 1.0;
// }



void drone_init(Drone *d)
{
    d->position.x = (rand() % 20) - 10;
    d->position.y = (rand() % 20) - 10;

    // d->velocity = (Vec3){0,0};
    // d->acceleration = (Vec3){0,0};

    //d->target = (Vec3){0,0};

    //d->mass = 1.0;
}





// void drone_update(Drone *d, double dt)
// {
//     d->velocity.x += d->acceleration.x * dt;
//     d->velocity.y += d->acceleration.y * dt;

//     d->position.x += d->velocity.x * dt;
//     d->position.y += d->velocity.y * dt;

//     d->acceleration = (Vec2){0,0};
// }


void drone_update(Drone *d, double dt)
{
    // d->velocity.x += d->acceleration.x * dt;
    // d->velocity.y += d->acceleration.y * dt;

    d->position.x += d->velocity.x * dt;
    d->position.y += d->velocity.y * dt;

    // d->acceleration = (Vec3){0,0};
}