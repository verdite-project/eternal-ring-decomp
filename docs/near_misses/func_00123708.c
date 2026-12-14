/*
 * func_00123708 (0x123708): near 51 of 169.
 * Best attempt so far, kept for reference; not part of the build
 * (needs func_00122B68.headers.diff, then func_00123708.headers.diff).
 */
#include "common.h"
#include "game/collision.h"
#include "game/math.h"

void func_00123708(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point, f32 *dir, f32 max_distance) {
    f32 foot[4];
    f32 edge_a[4];
    f32 edge_c[4];
    f32 from_b[4];
    f32 normal[4];
    f32 denominator;
    f32 area;
    f32 edge_a_u;
    f32 edge_a_v;
    f32 edge_c_u;
    f32 edge_c_v;
    f32 from_b_u;
    f32 from_b_v;
    f32 weight_a;
    f32 weight_c;

    COLLISION_RESULT->hit = 0;
    VU0_TRIANGLE_EDGES_NORMAL(edge_a, edge_c, normal, corner_a, corner_b, corner_c);
    denominator = normal[0] * dir[0] + normal[1] * dir[1] + normal[2] * dir[2];
    if (-0.00001f < denominator && denominator < 0.00001f) {
        return;
    }

    denominator = (normal[0] * corner_a[0] + normal[1] * corner_a[1] + normal[2] * corner_a[2] +
                       (-normal[0] * point[0] - normal[1] * point[1] - normal[2] * point[2])) /
               denominator;
    if (denominator < -0.0f) {
        return;
    }

    if (max_distance < denominator) {
        return;
    }

    foot[0] = point[0] + dir[0] * denominator;
    foot[1] = point[1] + dir[1] * denominator;
    foot[2] = point[2] + dir[2] * denominator;
    COLLISION_RESULT->distance = denominator;
    VU0_SQUARE_AND_OFFSET(normal, foot, corner_b, from_b);
    if (normal[1] < normal[0]) {
        if (normal[2] < normal[0]) {
            edge_c_u = edge_c[2];
            edge_a_v = edge_a[1];
            edge_c_v = edge_c[1];
            edge_a_u = edge_a[2];
            area = edge_c_u * edge_a_v;
            from_b_u = from_b[2];
            from_b_v = from_b[1];
        } else {
            goto axis_z;
        }
    } else if (normal[2] < normal[1]) {
        edge_c_u = edge_c[0];
        edge_a_v = edge_a[2];
        edge_c_v = edge_c[2];
        edge_a_u = edge_a[0];
        area = edge_c_u * edge_a_v;
        from_b_u = from_b[0];
        from_b_v = from_b[2];
    } else {
axis_z:
        edge_c_u = edge_c[0];
        edge_a_v = edge_a[1];
        edge_c_v = edge_c[1];
        edge_a_u = edge_a[0];
        area = edge_c_u * edge_a_v;
        from_b_u = from_b[0];
        from_b_v = from_b[1];
    }

    area -= edge_c_v * edge_a_u;
    weight_c = (from_b_u * edge_a_v - from_b_v * edge_a_u) / area;
    weight_a = (from_b_v * edge_c_u - from_b_u * edge_c_v) / area;
    if (weight_c < -0.0f) {
        return;
    }

    if (weight_a < -0.0f) {
        return;
    }

    if (weight_c + weight_a <= 1.0f) {
        COLLISION_RESULT->hit = 1;
        Vector_Copy(COLLISION_RESULT->point, foot);
    }
}
