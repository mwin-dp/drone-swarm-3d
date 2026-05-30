// renderer.c
#include <SDL2/SDL.h>
#include <math.h>
#include "swarm.h"
#include "drone.h"
#include "vector.h"

extern SDL_Renderer *renderer;

/* -----------------------------
   Projection
   ----------------------------- */
int project_x(Vec3 p)
{
    double perspective = 400 / (400 + p.z);
    return (int)(p.x * perspective + 400);
}

int project_y(Vec3 p)
{
    double perspective = 400 / (400 + p.z);
    return (int)(p.y * perspective + 300);
}

/* -----------------------------
   Draw filled circle
   ----------------------------- */
void draw_circle(int cx, int cy, int r)
{
    for(int w = -r; w <= r; w++)
    {
        for(int h = -r; h <= r; h++)
        {
            if(w*w + h*h <= r*r)
                SDL_RenderDrawPoint(renderer, cx + w, cy + h);
        }
    }
}

/* -----------------------------
   Draw arrow (used for both leader + followers)
   ----------------------------- */
void draw_arrow(Vec3 from, Vec3 vel, int is_leader)
{
    int x1 = project_x(from);
    int y1 = project_y(from);

    int x2 = project_x((Vec3){
        from.x + vel.x * 15,
        from.y + vel.y * 15,
        from.z + vel.z * 15
    });

    int y2 = project_y((Vec3){
        from.x + vel.x * 15,
        from.y + vel.y * 15,
        from.z + vel.z * 15
    });

    if(is_leader)
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); // yellow
    else
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);   // green

    SDL_RenderDrawLine(renderer, x1, y1, x2, y2);

    // arrowhead
    int dx = x2 - x1;
    int dy = y2 - y1;
    double len = sqrt(dx*dx + dy*dy);

    if(len > 0)
    {
        double ux = dx / len;
        double uy = dy / len;

        int size = 6;

        int lx = x2 - (int)(ux * size + uy * size);
        int ly = y2 - (int)(uy * size - ux * size);

        int rx = x2 - (int)(ux * size - uy * size);
        int ry = y2 - (int)(uy * size + ux * size);

        SDL_RenderDrawLine(renderer, x2, y2, lx, ly);
        SDL_RenderDrawLine(renderer, x2, y2, rx, ry);
    }
}

/* -----------------------------
   Draw obstacles
   ----------------------------- */
void draw_obstacles(Obstacle *obs, int count)
{
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

    for(int i = 0; i < count; i++)
    {
        int x = project_x(obs[i].position);
        int y = project_y(obs[i].position);
        int r = (int)(obs[i].radius * (400 / (400 + obs[i].position.z)));

        draw_circle(x, y, r);
    }
}

/* -----------------------------
   Draw drones
   ----------------------------- */
void draw_drones(Drone *drones, int count)
{
    for(int i = 0; i < count; i++)
    {
        int x = project_x(drones[i].position);
        int y = project_y(drones[i].position);

        if(i == LEADER_ID)
            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); // leader
        else
            SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);   // followers

        draw_circle(x, y, 4);

        // ALWAYS draw arrow now (fixes your issue)
        draw_arrow(drones[i].position, drones[i].velocity, i == LEADER_ID);
    }
}

/* -----------------------------
   Main render
   ----------------------------- */
void renderer_draw(Drone *drones, int count)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

//    draw_obstacles(obstacles, NUM_OBSTACLES);
    draw_drones(drones, count);

    SDL_RenderPresent(renderer);
}
























/* *******************      ***********     ******************* */




// // renderer.c
// #include <SDL2/SDL.h>
// #include "swarm.h"
// #include "drone.h"
// #include "vector.h"
// #include "renderer.h"



// #define WIDTH 1200
// #define HEIGHT 1200

// SDL_Window *window;
// SDL_Renderer *renderer;


// int renderer_init()
// {
//     if (SDL_Init(SDL_INIT_VIDEO) < 0)
//         return -1;

//     window = SDL_CreateWindow(
//         "Drone Swarm Simulator",
//         SDL_WINDOWPOS_CENTERED,
//         SDL_WINDOWPOS_CENTERED,
//         WIDTH,
//         HEIGHT,
//         0);

//     renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

//     return 0;
// }



// // Global SDL_Renderer pointer from main.c
// extern SDL_Renderer *renderer;


// /* ----- Camera ------- */
// Camera camera = {0.0, 0.3, 600};

// /* -----------------------------
//    3D to 2D projection helpers
//    ----------------------------- */
// int project_x(Vec3 p)
// {
//     p = camera_transform(p);

//     double perspective = 400 / (400 + p.z);
//     return (int)(p.x * perspective + 400); // screen center X = 400
// }

// int project_y(Vec3 p)
// {
//     p = camera_transform(p);

//     double perspective = 400 / (400 + p.z);
//     return (int)(p.y * perspective + 300); // screen center Y = 300
// }

// /* -----------------------------
//    Draw obstacles as red circles
//    ----------------------------- */
// void draw_obstacles(Obstacle *obstacles, int num_obstacles)
// {
//     SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // red

//     for(int i = 0; i < num_obstacles; i++)
//     {
//         int x = project_x(obstacles[i].position);
//         int y = project_y(obstacles[i].position);
//         int r = (int)(obstacles[i].radius * (100 / (100 + obstacles[i].position.z)));

//         // Filled circle
//         for(int w = -r; w <= r; w++)
//         {
//             for(int h = -r; h <= r; h++)
//             {
//                 if(w*w + h*h <= r*r)
//                     SDL_RenderDrawPoint(renderer, x + w, y + h);
//             }
//         }
//     }
// }

// /* -----------------------------
//    Draw drones as blue circles
//    ----------------------------- */
// void draw_drones(Drone *drones, int count)
// {
//     SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // blue

//     for(int i = 0; i < count; i++)
//     {
//         int x = project_x(drones[i].position);
//         int y = project_y(drones[i].position);

//         int r = 3; // radius of drone in pixels

//         if(i == LEADER_ID)
//             SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); // yellow leader
//         else
//             SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);   // blue followers

//         // Filled circle
//         for(int w = -r; w <= r; w++)
//         {
//             for(int h = -r; h <= r; h++)
//             {
//                 if(w*w + h*h <= r*r)
//                     SDL_RenderDrawPoint(renderer, x + w, y + h);
//             }
//         }
//     }
// }

// /* -----------------------------
//    Draw drone velocity vectors (green)
//    ----------------------------- */
// void draw_velocity_vectors(Drone *drones, int count)
// {
//     SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); // green

//     for(int i = 0; i < count; i++)
//     {
//         int x = project_x(drones[i].position);
//         int y = project_y(drones[i].position);

//         // Scale vector for visualization
//         int vx = x + (int)(drones[i].velocity.x * 2);
//         int vy = y + (int)(drones[i].velocity.y * 2);

//         SDL_RenderDrawLine(renderer, x, y, vx, vy);
//     }
// }



// // Draw a 3D arrow pointing from drone position to target
// void draw_velocity_arrow(Vec3 from, Vec3 to)
// {
//     int x1 = project_x(from);
//     int y1 = project_y(from);

//     int x2 = project_x(to);
//     int y2 = project_y(to);

//     // Draw main line
//     SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
//     SDL_RenderDrawLine(renderer, x1, y1, x2, y2);

//     // Draw a simple arrowhead
//     int dx = x2 - x1;
//     int dy = y2 - y1;
//     double len = sqrt(dx*dx + dy*dy);
//     if(len > 0)
//     {
//         double ux = dx / len;
//         double uy = dy / len;
//         double size = 6; // arrowhead size in pixels

//         int left_x  = x2 - (int)(ux * size + uy * size);
//         int left_y  = y2 - (int)(uy * size - ux * size);

//         int right_x = x2 - (int)(ux * size - uy * size);
//         int right_y = y2 - (int)(uy * size + ux * size);

//         SDL_RenderDrawLine(renderer, x2, y2, left_x, left_y);
//         SDL_RenderDrawLine(renderer, x2, y2, right_x, right_y);
//     }
// }






// /* -----------------------------
//    Main render function
//    ----------------------------- */
// void renderer_draw(Drone *drones, int drone_count)
// {
//     // Clear screen
//     SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
//     SDL_RenderClear(renderer);

//     // Draw everything in order
//     draw_obstacles(obstacles, NUM_OBSTACLES);   // red obstacles
//     draw_drones(drones, drone_count);           // blue drones
//     // draw_velocity_vectors(drones, drone_count); // green velocity lines

//     for(int i = 0; i < drone_count; i++)
//     {
//         Vec3 target_point = {
//             drones[i].position.x + drones[i].velocity.x * 10, 
//             drones[i].position.y + drones[i].velocity.y * 10, 
//             drones[i].position.z + drones[i].velocity.z * 10
//         };

//         draw_velocity_arrow(drones[i].position, target_point);
//     }

//     SDL_RenderPresent(renderer);
// }




// int renderer_events()
// {
//     SDL_Event e;

//     while(SDL_PollEvent(&e))
//     {
//         if(e.type == SDL_QUIT)
//             return 0;

//         if(e.type == SDL_MOUSEMOTION)
//         {
//             if(e.motion.state & SDL_BUTTON_LMASK)
//             {
//                 camera.yaw   += e.motion.xrel * 0.005;
//                 camera.pitch += e.motion.yrel * 0.005;
//             }
//         }

//         if(e.type == SDL_MOUSEWHEEL)
//         {
//             camera.distance -= e.wheel.y * 20;

//             if(camera.distance < 100)
//                 camera.distance = 100;
//         }        
//     }

//     return 1;
// }




// Vec3 camera_transform(Vec3 p)
// {
//     /* YAW rotation (around vertical axis) */

//     double cosy = cos(camera.yaw);
//     double siny = sin(camera.yaw);

//     double x = p.x * cosy - p.z * siny;
//     double z = p.x * siny + p.z * cosy;

//     p.x = x;
//     p.z = z;

//     /* PITCH rotation (tilt up/down) */

//     double cosp = cos(camera.pitch);
//     double sinp = sin(camera.pitch);

//     double y = p.y * cosp - p.z * sinp;
//     z = p.y * sinp + p.z * cosp;

//     p.y = y;
//     p.z = z;

//     return p;
// }



// void renderer_shutdown()
// {
//     SDL_DestroyRenderer(renderer);
//     SDL_DestroyWindow(window);
//     SDL_Quit();
// }


