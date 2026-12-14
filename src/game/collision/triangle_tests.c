#include "common.h"
#include "include_asm.h"
#include "game/collision.h"
#include "game/math.h"

INCLUDE_ASM(func_00122FD8);

void Collision_TestRayTriangle(
        f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *origin, f32 *dir, f32 max_distance) {
    f32 hit_point[4];
    f32 edge_a[4];
    f32 edge_c[4];
    f32 from_b[4];
    f32 normal[4];
    /* also the area on the dominant-axis plane: separate locals compile differently */
    f32 denominator;
    f32 weight_a;
    f32 weight_c;

    COLLISION_RESULT->hit = 0;
    VU0_TRIANGLE_EDGES_NORMAL(edge_a, edge_c, normal, corner_a, corner_b, corner_c);
    denominator = normal[0] * dir[0] + normal[1] * dir[1] + normal[2] * dir[2];
    if (-0.00001f < denominator && denominator < 0.00001f) {
        return;
    }

    denominator =
            (normal[0] * corner_a[0] + normal[1] * corner_a[1] + normal[2] * corner_a[2] +
                    (-normal[0] * origin[0] - normal[1] * origin[1] - normal[2] * origin[2])) /
            denominator;
    if (denominator < -0.0f) {
        return;
    }

    if (max_distance < denominator) {
        return;
    }

    hit_point[0] = origin[0] + dir[0] * denominator;
    hit_point[1] = origin[1] + dir[1] * denominator;
    hit_point[2] = origin[2] + dir[2] * denominator;
    COLLISION_RESULT->distance = denominator;
    VU0_SQUARE_AND_OFFSET(normal, hit_point, corner_b, from_b);
    if (normal[0] > normal[1]) {
        if (normal[0] > normal[2]) {
            denominator = edge_c[2] * edge_a[1] - edge_c[1] * edge_a[2];
            weight_c = from_b[2] * edge_a[1] - from_b[1] * edge_a[2];
            weight_a = from_b[1] * edge_c[2] - from_b[2] * edge_c[1];
        } else {
            denominator = edge_c[0] * edge_a[1] - edge_c[1] * edge_a[0];
            weight_c = from_b[0] * edge_a[1] - from_b[1] * edge_a[0];
            weight_a = from_b[1] * edge_c[0] - from_b[0] * edge_c[1];
        }
    } else if (normal[1] > normal[2]) {
        denominator = edge_c[0] * edge_a[2] - edge_c[2] * edge_a[0];
        weight_c = from_b[0] * edge_a[2] - from_b[2] * edge_a[0];
        weight_a = from_b[2] * edge_c[0] - from_b[0] * edge_c[2];
    } else {
        denominator = edge_c[0] * edge_a[1] - edge_c[1] * edge_a[0];
        weight_c = from_b[0] * edge_a[1] - from_b[1] * edge_a[0];
        weight_a = from_b[1] * edge_c[0] - from_b[0] * edge_c[1];
    }

    weight_c /= denominator;
    weight_a /= denominator;
    if (weight_c < -0.0f) {
        return;
    }

    if (weight_a < -0.0f) {
        return;
    }

    if (weight_c + weight_a <= 1.0f) {
        COLLISION_RESULT->hit = 1;
        Vector_Copy(COLLISION_RESULT->point, hit_point);
    }
}
