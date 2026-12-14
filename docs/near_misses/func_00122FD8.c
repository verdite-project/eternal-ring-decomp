/*
 * func_00122FD8 (0x122FD8): near 176 of 460 (48 after an opcode alignment).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "game/collision.h"
#include "game/math.h"
#include "sdk/libvu0.h"


/* The edges a - b and c - b of a triangle, and its unit normal written to two places. */
#define VU0_TRIANGLE_EDGES_UNIT_NORMAL(edge_a, edge_c, normal, normal_copy, a, b, c) \
    __asm__ volatile("lqc2 $vf16, 0(%4)\n"                                         \
                     "lqc2 $vf17, 0(%5)\n"                                         \
                     "lqc2 $vf18, 0(%6)\n"                                         \
                     "vnop\n"                                                      \
                     "vnop\n"                                                      \
                     "vsub.xyz $vf19, $vf16, $vf17\n"                              \
                     "vsub.xyz $vf20, $vf18, $vf17\n"                              \
                     "vnop\n"                                                      \
                     "vnop\n"                                                      \
                     "vnop\n"                                                      \
                     "vopmula.xyz ACC, $vf19, $vf20\n"                             \
                     "vopmsub.xyz $vf16, $vf20, $vf19\n"                           \
                     "sqc2 $vf19, 0(%0)\n"                                         \
                     "sqc2 $vf20, 0(%1)\n"                                         \
                     "vnop\n"                                                      \
                     "vmul.xyz $vf17, $vf16, $vf16\n"                              \
                     "vaddx.xyz $vf17, $vf17, $vf17x\n"                            \
                     "vaddy.xyz $vf17, $vf17, $vf17y\n"                            \
                     "vrsqrt Q, $vf0w, $vf17z\n"                                   \
                     "vwaitq\n"                                                    \
                     "vmulq.xyz $vf16, $vf16, Q\n"                                 \
                     "sqc2 $vf16, 0(%2)\n"                                         \
                     "sqc2 $vf16, 0(%3)\n"                                         \
            :                                                                      \
            : "r"(edge_a), "r"(edge_c), "r"(normal), "r"(normal_copy), "r"(a), "r"(b), "r"(c) \
            : "memory")

#define COLLISION_NORMAL ((f32 *)0x70000030)

void func_00122FD8(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *base, f32 radius, f32 height) {
    f32 point[4];
    f32 edge[4];
    f32 dir[4];
    f32 middle[4];
    f32 normal[4];
    f32 start[4];
    f32 from[4];
    f32 to[4];
    f32 best;
    f32 distance;
    f32 along;
    f32 dot;
    f32 t;
    s32 i;

    COLLISION_HIT = 0;
    VU0_TRIANGLE_EDGES_UNIT_NORMAL(edge, dir, normal, COLLISION_NORMAL, corner_a, corner_b, corner_c);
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

        dot = 1.0f / dot;
        t = (dir[0] * base[0] + dir[1] * base[1] + dir[2] * base[2] +
                    (-dir[0] * to[0] - dir[1] * to[1] - dir[2] * to[2])) *
                dot;
        if (t < -0.0f) {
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
        } else if (1.00001f < t) {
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
            point[0] = to[0] + edge[0] * t;
            point[1] = to[1] + edge[1] * t;
            point[2] = to[2] + edge[2] * t;
            Vector_Subtract(edge, base, point);
            distance = edge[0] * edge[0] + edge[2] * edge[2];
            if (distance <= radius && distance <= best && point[1] <= base[1] && base[1] - height <= point[1]) {
                best = distance;
                COLLISION_HIT = 1;
                COLLISION_POINT(0) = point[0];
                COLLISION_POINT(1) = point[1];
                COLLISION_POINT(2) = point[2];
            }
        }
    }
}
