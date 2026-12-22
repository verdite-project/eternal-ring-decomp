#include "common.h"
#include "game/collision.h"
#include "game/math.h"

void Collision_TestCylinderTriangle(
        f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *base, f32 radius, f32 height) {
    sceVu0FVECTOR point;
    sceVu0FVECTOR edge;
    sceVu0FVECTOR dir;
    sceVu0FVECTOR middle;
    sceVu0FVECTOR normal;
    sceVu0FVECTOR start;
    sceVu0FVECTOR from;
    sceVu0FVECTOR to;
    f32 best;
    f32 distance;
    /* Also holds the initial distance limit and the projected edge parameter. */
    f32 along;
    f32 dot;
    f32 dir_x;
    f32 neg_dir_x;
    s32 i;

    COLLISION_HIT = 0;
    VU0_TRIANGLE_EDGES_UNIT_NORMAL(
            edge, dir, normal, COLLISION_RESULT->normal, corner_a, corner_b, corner_c);
    middle[0] = base[0];
    along = radius * radius + height * height * 0.25f;
    distance = normal[0] * corner_b[0] + normal[1] * corner_b[1] + normal[2] * corner_b[2];
    middle[1] = base[1] - height * 0.5f;
    middle[2] = base[2];
    best = -normal[0] * middle[0] - normal[1] * middle[1] - normal[2] * middle[2] + distance;
    distance = distance + (-normal[0] * base[0] - normal[1] * base[1] - normal[2] * base[2]);
    if (along < best * best) {
        return;
    }

    along = -normal[1];
    if (-0.0001f < along && along < 0.0001f) {
        if (radius < distance) {
            return;
        }

        normal[1] = 0.0f;
        sceVu0Normalize(normal, normal);
        if (distance < -0.0f) {
            normal[0] = -normal[0];
            normal[2] = -normal[2];
        }

        start[0] = base[0];
        start[1] = base[1];
        start[2] = base[2];
        Collision_TestRayTriangle(corner_a, corner_b, corner_c, start, normal, radius);
        if (COLLISION_HIT != 0) {
            return;
        }

        start[1] = base[1] - height;
        Collision_TestRayTriangle(corner_a, corner_b, corner_c, start, normal, radius);
        if (COLLISION_HIT != 0) {
            return;
        }
    } else {
        along = distance / along;
        if (along < -0.0f) {
            normal[1] = 0.0f;
            sceVu0Normalize(normal, normal);
            if (distance < -0.0f) {
                normal[0] = -normal[0];
                normal[2] = -normal[2];
            }

            Collision_TestRayTriangle(corner_a, corner_b, corner_c, base, normal, radius);
            if (COLLISION_HIT != 0) {
                return;
            }
        } else if (height < along) {
            start[0] = base[0];
            start[1] = base[1] - height;
            start[2] = base[2];
            normal[1] = 0.0f;
            sceVu0Normalize(normal, normal);
            if (distance < -0.0f) {
                normal[0] = -normal[0];
                normal[2] = -normal[2];
            }

            Collision_TestRayTriangle(corner_a, corner_b, corner_c, start, normal, radius);
            if (COLLISION_HIT != 0) {
                return;
            }
        }
    }

    radius *= radius;
    best = 16777216.0f;
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            Vector_Copy(from, corner_a);
            Vector_Copy(to, corner_b);
        } else if (i == 1) {
            Vector_Copy(from, corner_b);
            Vector_Copy(to, corner_c);
        } else {
            Vector_Copy(from, corner_c);
            Vector_Copy(to, corner_a);
        }

        if (to[1] > base[1] && from[1] > base[1]) {
            continue;
        }

        if (to[1] < base[1] - height && from[1] < base[1] - height) {
            continue;
        }

        Vector_Subtract(edge, from, to);
        dir[0] = edge[0];
        dir[2] = edge[2];
        dir[1] = 0.0f;
        sceVu0Normalize(dir, dir);
        dot = dir[0] * edge[0] + dir[1] * edge[1] + dir[2] * edge[2];
        if (-0.000001f < dot && dot < 0.000001f) {
            point[0] = to[0];
            point[1] = base[1];
            point[2] = to[2];
            Vector_Subtract(edge, base, point);
            distance = edge[0] * edge[0] + edge[2] * edge[2];
            if (distance <= radius && distance <= best) {
                best = distance;
                COLLISION_HIT = 1;
                COLLISION_POINT(0) = point[0];
                COLLISION_POINT(1) = point[1];
                COLLISION_POINT(2) = point[2];
            }

            continue;
        }

        dir_x = dir[0];
        dot = 1.0f / dot;
        neg_dir_x = -dir_x;
        along = dir_x * base[0] + dir[1] * base[1] + dir[2] * base[2];
        along += neg_dir_x * to[0] - dir[1] * to[1] - dir[2] * to[2];
        along *= dot;
        if (along < -0.0f) {
            point[0] = to[0];
            point[1] = base[1];
            point[2] = to[2];
            Vector_Subtract(edge, base, point);
            distance = edge[0] * edge[0] + edge[2] * edge[2];
            if (distance <= radius && distance <= best) {
                best = distance;
                COLLISION_HIT = 1;
                COLLISION_POINT(0) = point[0];
                COLLISION_POINT(1) = point[1];
                COLLISION_POINT(2) = point[2];
            }
        } else if (1.00001f < along) {
            point[0] = from[0];
            point[1] = base[1];
            point[2] = from[2];
            Vector_Subtract(edge, base, point);
            distance = edge[0] * edge[0] + edge[2] * edge[2];
            if (distance <= radius && distance <= best) {
                best = distance;
                COLLISION_HIT = 1;
                COLLISION_POINT(0) = point[0];
                COLLISION_POINT(1) = point[1];
                COLLISION_POINT(2) = point[2];
            }
        } else {
            point[0] = to[0] + edge[0] * along;
            point[1] = to[1] + edge[1] * along;
            point[2] = to[2] + edge[2] * along;
            Vector_Subtract(edge, base, point);
            distance = edge[0] * edge[0] + edge[2] * edge[2];
            if (distance <= radius && distance <= best && point[1] <= base[1] &&
                    base[1] - height <= point[1]) {
                best = distance;
                COLLISION_HIT = 1;
                COLLISION_POINT(0) = point[0];
                COLLISION_POINT(1) = point[1];
                COLLISION_POINT(2) = point[2];
            }
        }
    }
}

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
