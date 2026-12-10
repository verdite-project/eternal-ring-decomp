/* Scripted entity/math opcodes and CD archive initialization/read helpers. */
#ifndef ER_SAVE_SAVE_CARD_B_H
#define ER_SAVE_SAVE_CARD_B_H

#include "common.h"
#include "save/save_ui_a.h"
#include "ui/ui_ops.h"

extern f32 sin_cos_table[];
extern sceCdRMode D_001F6BB0[];

void save_card_b_rotate_entity_yaw(ScriptCmd *cmd);
void save_card_b_get_entity_bone_pos(ScriptCmd *cmd);
void save_card_b_eval_sin(ScriptCmd *cmd);
void save_card_b_eval_cos(ScriptCmd *cmd);
s32 save_card_b_cd_search_file(const s8 *archive_path);
void save_card_b_cd_seek_last(void);
#endif
