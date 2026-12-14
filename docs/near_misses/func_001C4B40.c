/*
 * func_001C4B40 (0x1C4B40): exact, blocked by rule; waits on func_001C3118.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_001C4B40.headers.diff.
 */
void func_001C4B40(void) {
    char *names[3] = {"ETERNAL.ICO", "ETERNAL.ICO", "ETERNAL.ICO"};
    sceVu0IVECTOR bg_color[4] = {{0x80, 0, 0, 0}, {0, 0x80, 0, 0}, {0, 0, 0x80, 0}, {0x80, 0x80, 0x80, 0}};
    sceVu0FVECTOR light_dir[3] = {{0.5f, 0.5f, 0.5f, 0.0f}, {0.0f, -0.4f, -0.1f, 0.0f}, {-0.5f, -0.5f, 0.5f, 0.0f}};
    sceVu0FVECTOR light_color[3] = {{0.48f, 0.48f, 0.03f, 0.0f}, {0.5f, 0.33f, 0.2f, 0.0f}, {0.14f, 0.14f, 0.38f, 0.0f}};
    sceVu0FVECTOR ambient = {0.5f, 0.5f, 0.5f, 0.0f};
    void *buf = stage_asset_buf_a;
    sceMcIconSys *icon = buf;
    s32 i;

    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(icon, 0xF4);
    { const char *head = "PS2D"; *(u32 *)icon->Head = *(const u32 *)head; ((u8 *)icon)[4] = ((const u8 *)head)[4]; }
    D_0034CFC0[0x1F] = mc_save_work.slot_to_dir[mc_save_work.active_slot] + 0x50;
    D_0034CFC0[0x27] = game_work_state.level / 10 + 0x4F;
    D_0034CFC0[0x29] = game_work_state.level % 10 + 0x4F;
    D_0034CFC0[0x3F] = game_work_state.dialog_id;
    COPY_WORDS(icon->TitleName, D_0034CFC0, 17);
    icon->OffsLF = 0x20;
    icon->TransRate = 0x60;
    for (i = 0; i < 4; i++) {
        Vector_CopyQuadword(icon->BgColor[i], bg_color[i]);
    }

    for (i = 0; i < 3; i++) {
        Vector_Copy(icon->LightDir[i], light_dir[i]);
    }

    for (i = 0; i < 3; i++) {
        Vector_Copy(icon->LightColor[i], light_color[i]);
    }

    Vector_Copy(icon->Ambient, ambient);
    strcpy((char *)icon->FnameView, names[0]);
    strcpy((char *)icon->FnameCopy, names[1]);
    strcpy((char *)icon->FnameDel, names[2]);
}
