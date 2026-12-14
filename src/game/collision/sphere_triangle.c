#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/math.h"

void Collision_TestSphereTriangle(
        f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *centre, f32 radius) {
    f32 foot[4];
    f32 edge_a[4];
    f32 edge_c[4];
    f32 from_b[4];
    f32 normal[4];
    /* also the edge c weight and the edge lengths: separate locals compile differently */
    f32 distance;
    f32 area;
    f32 weight_a;

    COLLISION_RESULT->hit = 0;
    VU0_TRIANGLE_EDGES_NORMAL(edge_a, edge_c, normal, corner_a, corner_b, corner_c);
    sceVu0Normalize(normal, normal);
    distance = normal[0] * corner_a[0] + normal[1] * corner_a[1] + normal[2] * corner_a[2];
    distance += -normal[0] * centre[0] - normal[1] * centre[1] - normal[2] * centre[2];
    if (distance < -0.0f) {
        normal[0] = -normal[0];
        normal[1] = -normal[1];
        normal[2] = -normal[2];
        distance = -distance;
    }

    if (radius <= distance) {
        return;
    }

    Vector_Scale(foot, normal, distance);
    Vector_Subtract(foot, centre, foot);
    Vector_Subtract(from_b, foot, corner_b);
    COLLISION_RESULT->distance = distance;
    VU0_VECTOR_SQUARE_XYZ(normal);
    if (normal[0] > normal[1]) {
        if (normal[0] > normal[2]) {
            area = edge_c[2] * edge_a[1] - edge_c[1] * edge_a[2];
            distance = from_b[2] * edge_a[1] - from_b[1] * edge_a[2];
            weight_a = from_b[1] * edge_c[2] - from_b[2] * edge_c[1];
        } else {
            area = edge_c[0] * edge_a[1] - edge_c[1] * edge_a[0];
            distance = from_b[0] * edge_a[1] - from_b[1] * edge_a[0];
            weight_a = from_b[1] * edge_c[0] - from_b[0] * edge_c[1];
        }
    } else if (normal[1] > normal[2]) {
        area = edge_c[0] * edge_a[2] - edge_c[2] * edge_a[0];
        distance = from_b[0] * edge_a[2] - from_b[2] * edge_a[0];
        weight_a = from_b[2] * edge_c[0] - from_b[0] * edge_c[2];
    } else {
        area = edge_c[0] * edge_a[1] - edge_c[1] * edge_a[0];
        distance = from_b[0] * edge_a[1] - from_b[1] * edge_a[0];
        weight_a = from_b[1] * edge_c[0] - from_b[0] * edge_c[1];
    }

    distance /= area;
    weight_a /= area;
    if (distance < -0.0f) {
        return;
    }

    if (weight_a < -0.0f) {
        return;
    }

    if (distance + weight_a <= 1.0f) {
        COLLISION_RESULT->hit = 1;
        Vector_Copy(COLLISION_RESULT->point, foot);

        return;
    }

    radius = radius * radius;
    distance = edge_a[0] * edge_a[0] + edge_a[1] * edge_a[1] + edge_a[2] * edge_a[2];
    distance = sqrtf(distance);
    sceVu0DivVectorXYZ(edge_a, edge_a, distance);
    core_w45_h_test_point_capsule(centre, radius, corner_b, edge_a, distance);
    if (COLLISION_RESULT->hit != 0) {
        return;
    }

    distance = edge_c[0] * edge_c[0] + edge_c[1] * edge_c[1] + edge_c[2] * edge_c[2];
    distance = sqrtf(distance);
    sceVu0DivVectorXYZ(edge_c, edge_c, distance);
    core_w45_h_test_point_capsule(centre, radius, corner_b, edge_c, distance);
    if (COLLISION_RESULT->hit != 0) {
        return;
    }

    Vector_Subtract(edge_a, corner_c, corner_a);
    distance = edge_a[0] * edge_a[0] + edge_a[1] * edge_a[1] + edge_a[2] * edge_a[2];
    distance = sqrtf(distance);
    sceVu0DivVectorXYZ(edge_a, edge_a, distance);
    core_w45_h_test_point_capsule(centre, radius, corner_a, edge_a, distance);
}
