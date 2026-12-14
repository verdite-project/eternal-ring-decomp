/*
 * func_00122B68 (0x122B68): near 31 of 283 (retail 281).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it). Needs func_00122B68.headers.diff.
 */
#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/math.h"

void func_00122B68(f32 *a, f32 *b, f32 *c, f32 *point, f32 radius) {
    f32 foot[4];
    f32 edge_a[4];
    f32 edge_c[4];
    f32 rel[4];
    f32 normal[4];
    f32 dist;
    f32 den;
    f32 weight_c;
    f32 ea1;
    f32 ea2;
    f32 ec1;
    f32 ec2;
    f32 r1;
    f32 r2;

    COLLISION_RESULT->hit = 0;
    VU0_TRIANGLE_EDGES_NORMAL(edge_a, edge_c, normal, a, b, c);
    sceVu0Normalize(normal, normal);
    dist = normal[0] * a[0] + normal[1] * a[1] + normal[2] * a[2];
    dist += -normal[0] * point[0] - normal[1] * point[1] - normal[2] * point[2];
    if (dist < -0.0f) {
        normal[0] = -normal[0];
        normal[1] = -normal[1];
        normal[2] = -normal[2];
        dist = -dist;
    }
    if (radius <= dist) {
        return;
    }
    Vector_Scale(foot, normal, dist);
    Vector_Subtract(foot, point, foot);
    Vector_Subtract(rel, foot, b);
    COLLISION_RESULT->distance = dist;
    VU0_VECTOR_SQUARE_XYZ(normal);
    if (normal[0] > normal[1]) {
        if (normal[0] > normal[2]) {
            ec2 = edge_c[2];
            ea1 = edge_a[1];
            ec1 = edge_c[1];
            ea2 = edge_a[2];
            den = ec2 * ea1;
            r2 = rel[2];
            r1 = rel[1];
        } else {
            goto axis_z;
        }
    } else if (normal[1] > normal[2]) {
        ec2 = edge_c[0];
        ea1 = edge_a[2];
        ec1 = edge_c[2];
        ea2 = edge_a[0];
        den = ec2 * ea1;
        r2 = rel[0];
        r1 = rel[2];
    } else {
axis_z:
        ec2 = edge_c[0];
        ea1 = edge_a[1];
        ec1 = edge_c[1];
        ea2 = edge_a[0];
        den = ec2 * ea1;
        r2 = rel[0];
        r1 = rel[1];
    }
    den -= ec1 * ea2;
    weight_c = (r1 * ec2 - r2 * ec1) / den;
    dist = (r2 * ea1 - r1 * ea2) / den;
    if (dist < -0.0f) {
        return;
    }
    if (weight_c < -0.0f) {
        return;
    }
    if (dist + weight_c <= 1.0f) {
        COLLISION_RESULT->hit = 1;
        Vector_Copy(COLLISION_RESULT->point, foot);
        return;
    }
    radius = radius * radius;
    dist = edge_a[0] * edge_a[0] + edge_a[1] * edge_a[1] + edge_a[2] * edge_a[2];
    dist = sqrtf(dist);
    sceVu0DivVectorXYZ(edge_a, edge_a, dist);
    core_w45_h_test_point_capsule(point, radius, b, edge_a, dist);
    if (COLLISION_RESULT->hit != 0) {
        return;
    }
    dist = edge_c[0] * edge_c[0] + edge_c[1] * edge_c[1] + edge_c[2] * edge_c[2];
    dist = sqrtf(dist);
    sceVu0DivVectorXYZ(edge_c, edge_c, dist);
    core_w45_h_test_point_capsule(point, radius, b, edge_c, dist);
    if (COLLISION_RESULT->hit != 0) {
        return;
    }
    Vector_Subtract(edge_a, c, a);
    dist = edge_a[0] * edge_a[0] + edge_a[1] * edge_a[1] + edge_a[2] * edge_a[2];
    dist = sqrtf(dist);
    sceVu0DivVectorXYZ(edge_a, edge_a, dist);
    core_w45_h_test_point_capsule(point, radius, a, edge_a, dist);
}
