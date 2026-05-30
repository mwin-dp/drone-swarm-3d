// #include <math.h>
// #include "vector.h"

// Vec2 vec_add(Vec2 a, Vec2 b)
// {
//     return (Vec2){a.x + b.x, a.y + b.y};
// }

// Vec2 vec_sub(Vec2 a, Vec2 b)
// {
//     return (Vec2){a.x - b.x, a.y - b.y};
// }

// Vec2 vec_scale(Vec2 v, double s)
// {
//     return (Vec2){v.x * s, v.y * s};
// }

// double vec_length(Vec2 v)
// {
//     return sqrt(v.x*v.x + v.y*v.y);
// }



#include <math.h>
#include "vector.h"

Vec3 vec_add(Vec3 a, Vec3 b)
{
    Vec3 r = {a.x + b.x, a.y + b.y, a.z + b.z};
    return r;
}

Vec3 vec_sub(Vec3 a, Vec3 b)
{
    Vec3 r = {a.x - b.x, a.y - b.y, a.z - b.z};
    return r;
}

Vec3 vec_scale(Vec3 v, double s)
{
    Vec3 r = {v.x * s, v.y * s, v.z * s};
    return r;
}

double vec_length(Vec3 v)
{
    return sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
}


Vec3 vec_limit(Vec3 v, double max)
{
    double len = vec_length(v);

    if(len > max)
        return vec_scale(v, max/len);

    return v;
}