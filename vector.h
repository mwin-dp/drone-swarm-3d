#ifndef VECTOR_H
#define VECTOR_H

typedef struct
{
    double x;
    double y;
    double z;
} Vec3;

Vec3 vec_add(Vec3 a, Vec3 b);
Vec3 vec_sub(Vec3 a, Vec3 b);
Vec3 vec_scale(Vec3 v, double s);
Vec3 vec_limit(Vec3 v, double max);

double vec_length(Vec3 v);

#endif






// #ifndef VECTOR_H
// #define VECTOR_H

// typedef struct {
//     double x;
//     double y;
// } Vec2;

// Vec2 vec_add(Vec2 a, Vec2 b);
// Vec2 vec_sub(Vec2 a, Vec2 b);
// Vec2 vec_scale(Vec2 v, double s);
// double vec_length(Vec2 v);

// #endif
