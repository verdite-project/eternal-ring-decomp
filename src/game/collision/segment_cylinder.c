#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/collision.h"
#include "game/math.h"

void Collision_TestSegmentCylinder(
        f32 *base, f32 *origin, f32 *dir, f32 radius, f32 height, f32 length) {
    f32 start[4];
    f32 end[4];
    f32 delta[4];
    f32 offset[4];
    f32 flat_dir[4];
    f32 closest[4];
    f32 radius_squared;
    f32 along;
    f32 fraction;
    f32 distance_squared;
    f32 side_x;
    f32 side_z;
    f32 dx;
    f32 dz;

    radius_squared = radius * radius;
    COLLISION_HIT = 0;
    Vector_Copy(start, origin);
    end[0] = origin[0] + dir[0] * length;
    end[1] = origin[1] + dir[1] * length;
    end[2] = origin[2] + dir[2] * length;
    if (base[1] < end[1] && base[1] < start[1]) {
        return;
    }

    if (end[1] < base[1] - height && start[1] < base[1] - height) {
        return;
    }

    Vector_Subtract(delta, end, start);
    flat_dir[0] = delta[0];
    flat_dir[1] = 0.0f;
    flat_dir[2] = delta[2];
    if (radius_squared + length * length < delta[0] * delta[0] + delta[2] * delta[2]) {
        return;
    }

    sceVu0Normalize(flat_dir, flat_dir);
    along = flat_dir[0] * delta[0] + flat_dir[1] * delta[1] + flat_dir[2] * delta[2];
    if (-0.000001f < along && along < 0.000001f) {
        closest[0] = start[0];
        closest[1] = base[1];
        closest[2] = start[2];
        Vector_Subtract(delta, base, closest);
        distance_squared = delta[0] * delta[0] + delta[2] * delta[2];
        if (!(distance_squared <= radius_squared)) {
            return;
        }

        COLLISION_HIT = 1;
        COLLISION_POINT(0) = closest[0];
        COLLISION_POINT(1) = closest[1];
        COLLISION_POINT(2) = closest[2];

        return;
    }

    along = 1.0f / along;
    fraction = flat_dir[0] * base[0] + flat_dir[1] * base[1] + flat_dir[2] * base[2];
    fraction += -flat_dir[0] * start[0] - flat_dir[1] * start[1] - flat_dir[2] * start[2];
    fraction *= along;
    closest[0] = start[0] + delta[0] * fraction;
    closest[1] = start[1] + delta[1] * fraction;
    closest[2] = start[2] + delta[2] * fraction;
    if (fraction < -0.0f) {
        Vector_Subtract(offset, base, start);
        distance_squared = offset[0] * offset[0] + offset[2] * offset[2];
        if (!(distance_squared <= radius_squared)) {
            return;
        }

        side_x = closest[0] - base[0];
        side_z = closest[2] - base[2];
        side_z = side_x * side_x + side_z * side_z;
        side_x = sqrtf(radius_squared - side_z);
        side_x -= sqrtf(distance_squared - side_z);
        side_z = sqrtf(delta[0] * delta[0] + delta[2] * delta[2]);
        COLLISION_HIT = 1;
        COLLISION_DISTANCE = length * (side_z - side_x) / side_z;
        COLLISION_POINT(0) = closest[0];
        COLLISION_POINT(1) = closest[1];
        COLLISION_POINT(2) = closest[2];

        return;
    }

    if (1.0f < fraction) {
        Vector_Subtract(offset, base, end);
        distance_squared = offset[0] * offset[0] + offset[2] * offset[2];
        if (!(distance_squared <= radius_squared)) {
            return;
        }

        side_x = closest[0] - base[0];
        side_z = closest[2] - base[2];
        side_z = side_x * side_x + side_z * side_z;
        side_x = sqrtf(radius_squared - side_z);
        side_x -= sqrtf(distance_squared - side_z);
        side_z = sqrtf(delta[0] * delta[0] + delta[2] * delta[2]);
        COLLISION_HIT = 1;
        COLLISION_DISTANCE = length * (side_z - side_x) / side_z;
        COLLISION_POINT(0) = closest[0];
        COLLISION_POINT(1) = closest[1];
        COLLISION_POINT(2) = closest[2];

        return;
    }

    Vector_Subtract(offset, base, closest);
    distance_squared = offset[0] * offset[0] + offset[2] * offset[2];
    if (!(distance_squared <= radius_squared)) {
        return;
    }

    if (!(closest[1] <= base[1])) {
        return;
    }

    if (!(base[1] - height <= closest[1])) {
        return;
    }

    dx = base[0] - start[0];
    dz = base[2] - start[2];
    dx = dx * dx + dz * dz;
    if (dx < radius_squared) {
        COLLISION_DISTANCE = 0.0f;
        COLLISION_POINT(0) = start[0];
        COLLISION_POINT(1) = start[1];
        COLLISION_POINT(2) = start[2];
    } else {
        distance_squared = sqrtf(radius_squared - distance_squared);
        Vector_Subtract(offset, closest, start);
        COLLISION_DISTANCE =
                sqrtf(offset[0] * offset[0] + offset[2] * offset[2]) - distance_squared;
        COLLISION_POINT(0) = closest[0];
        COLLISION_POINT(1) = closest[1];
        COLLISION_POINT(2) = closest[2];
    }

    COLLISION_HIT = 1;
}
