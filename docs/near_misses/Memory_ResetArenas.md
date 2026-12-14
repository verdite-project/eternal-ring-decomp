# Memory_ResetArenas (0x101270)

State: exact, blocked by rule (see [../NEAR_MISSES.md](../NEAR_MISSES.md)).

The last two instructions are the order of the `primary_base` and `primary_cursor` stores.
Retail stores `primary_base` first. With `MemoryArena.primary_base` declared `void *` the
scheduler moves that store after the `u8 *` stores whatever the source order; it keeps the
order when the store is made through a `u8 *` lvalue:

- `*(u8 **)&arena->primary_base = cursor;` before `arena->primary_cursor = cursor;`: exact
  (a raw cast, not committed).
- `MemoryArena.primary_base` declared `u8 *` and stored first: exact, but then
  `func_00125A38` (`stage_model_color.c`) and `map/stage_init_particles.c` no longer
  build: their load of `ModelInstance.omd_packet_end` (`u8 *`) can no longer be scheduled
  above the `primary_base` store. Retail's types for these members are not settled.

Tried without effect: both store orders and every chain of the two stores, with `void *`;
`u32` for the member (4 off); a `(void *)` cast on the stored value.
