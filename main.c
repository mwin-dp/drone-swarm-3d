// main.c
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include "drone.h"
#include "swarm.h"
#include "renderer.h"

/* GLOBAL RENDERER (FIXES YOUR LINKER ERROR) */
SDL_Renderer *renderer = NULL;

/* CONFIG */
#define NUM_DRONES 13

int main(int argc, char *argv[])
{
    /* -----------------------------
       SDL INIT
    ----------------------------- */
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("SDL Init Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Drone Swarm",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1200,
        1200,
        0
    );

    if (!window)
    {
        printf("Window Error: %s\n", SDL_GetError());
        return 1;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if (!renderer)
    {
        printf("Renderer Error: %s\n", SDL_GetError());
        return 1;
    }

    /* -----------------------------
       SWARM INIT
    ----------------------------- */
    Drone drones[NUM_DRONES];

    srand(time(NULL));

    for (int i = 0; i < NUM_DRONES; i++)
    {
        drones[i].position = (Vec3){0, 0, 0};
        drones[i].velocity = (Vec3){0, 0, 0};

        /* PID init (tuned baseline) */
        drones[i].pid_x = (PID){0.12, 0.0008, 0.04, 0, 0};  // (PID){0.08, 0.0005, 0.03, 0, 0};
        drones[i].pid_y = (PID){0.12, 0.0008, 0.04, 0, 0};  // (PID){0.08, 0.0005, 0.03, 0, 0};
        drones[i].pid_z = (PID){0.12, 0.0008, 0.04, 0, 0};  // (PID){0.08, 0.0005, 0.03, 0, 0};
    }

    /* -----------------------------
       MAIN LOOP
    ----------------------------- */
    bool running = true;
    SDL_Event event;

    while (running)
    {
        /* HANDLE EVENTS */
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;
        }

        /* UPDATE SWARM */
        update_swarm(drones, NUM_DRONES);

        /* RENDER */
        renderer_draw(drones, NUM_DRONES);

        /* FRAME CAP (~60 FPS) */
        SDL_Delay(16);
    }

    /* -----------------------------
       CLEANUP
    ----------------------------- */
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
















// #include <stdio.h>
// #include "drone.h"
// #include "swarm.h"
// #include "physics.h"
// #include "renderer.h"
// #include <SDL2/SDL.h>


// #define NUM_DRONES 100
// #define SIM_DT 0.02


// Drone swarm[NUM_DRONES];

// SDL_Renderer *renderer = NULL;


// int main()
// {
    
//     SDL_Window *window = SDL_CreateWindow(
//         "Drone Swarm",
//         SDL_WINDOWPOS_CENTERED,
//         SDL_WINDOWPOS_CENTERED,
//         800, 600,
//         0
//     );

   

//     renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
//     // renderer_init();

//     for(int i = 0; i < NUM_DRONES; i++)
//     {
//         pid_init(&swarm[i].pid_x, 0.1, 0.001, 0.05);
//         pid_init(&swarm[i].pid_y, 0.1, 0.001, 0.05);
//         pid_init(&swarm[i].pid_z, 0.1, 0.001, 0.05);
//     }

//     int running = 1;


//     while(running)
//     {
//         // running = renderer_events();

//         //draw_drone(swarm);

//         update_swarm(swarm, NUM_DRONES);

//        // physics_step(swarm, NUM_DRONES, SIM_DT);

//         draw_obstacles(obstacles, NUM_OBSTACLES);

//         renderer_draw(swarm, NUM_DRONES);

//         SDL_Delay(16);
//     }

//     // renderer_shutdown();

//     return 0;
// }

























// #include <stdio.h>
// #include "drone.h"
// #include "swarm.h"
// #include "physics.h"
// #include "renderer.h"
// #include <SDL2/SDL.h>


// #define NUM_DRONES 100
// #define SIM_DT 0.02


// Drone swarm[NUM_DRONES];




// int main()
// {
    
    
//     renderer_init();

//     for(int i = 0; i < NUM_DRONES; i++)
//         drone_init(&swarm[i]);


//     int running = 1;


//     while(running)
//     {
//         running = renderer_events();

//         //draw_drone(swarm);

//         update_swarm(swarm, NUM_DRONES);

//         physics_step(swarm, NUM_DRONES, SIM_DT);

//         draw_obstacles(obstacles, NUM_OBSTACLES);

//         renderer_draw(swarm, NUM_DRONES);

//         SDL_Delay(16);
//     }

//     renderer_shutdown();

//     return 0;
// }














// int main()
// {
//     for(int i=0;i<NUM_DRONES;i++)
//         drone_init(&swarm[i]);

//     for(int step=0; step<100; step++)
//     {
//         swarm_update(swarm, NUM_DRONES);

//         physics_step(swarm, NUM_DRONES, SIM_DT);

//         for(int i=0;i<NUM_DRONES;i++)
//         {
//             printf("Drone %d: %.2f %.2f\n",
//                    i,
//                    swarm[i].position.x,
//                    swarm[i].position.y);
//         }

//         printf("\n");
//     }

//     return 0;
// }
