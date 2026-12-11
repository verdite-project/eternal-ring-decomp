/*
 * func_001627A0 (0x1627A0): near 67 of 92.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_001627A0(Particle *particle) {
    s32 roll;
    s32 phase;
    f32 shade;
    f32 rise;

    roll = rand();
    phase = (PARTICLE_WORK(particle, ParticleWorkEmber)->phase +
                    ((particle->duration / 4) + (roll % particle->duration))) &
            0xFFF;
    PARTICLE_WORK(particle, ParticleWorkEmber)->phase = phase;
    rise = PARTICLE_WORK(particle, ParticleWorkEmber)->rise;
    particle->pos[1] += rise;
    particle->pos[0] -= PARTICLE_WORK(particle, ParticleWorkEmber)->sway_x * sin_cos_table[phase];
    particle->pos[2] -= PARTICLE_WORK(particle, ParticleWorkEmber)->sway_z * sin_cos_table[phase];
    PARTICLE_WORK(particle, ParticleWorkEmber)->rise = rise + 0.02;
    if (particle->timer >= 180) {
        shade = ((f32)(240 - particle->timer) / 60.0f) * 128.0f;
    } else if (particle->timer < 60) {
        shade = ((f32)particle->timer / 60.0f) * 128.0f;
    } else {
        shade = 128.0f;
    }

    particle->color[0] = shade;
    particle->color[2] = shade;
    particle->color[1] = shade;
}
