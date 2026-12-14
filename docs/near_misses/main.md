# main (0x1000C0)

State: draft, 172 off on an opcode-aligned diff (731 against 732 instructions). Needs
`main.headers.diff` (three `GameWork` members); `McSaveWork` is 8-aligned in the tree.

What it does, in order:

- Boot: the frame counter, `Boot_InitHardware`, `Display_Init`, the texture flush,
  `Boot_InitSubsystems`, the pad, two vertical syncs.
- Memory card check: clears `mc_save_work`, polls `McSave_WatchPorts` until the port scan is
  done, and if neither card has data with 100 KB free, runs a prompt loop (two layouts,
  chosen by whether a card has data) where the cross button counts up and the circle button
  counts down; the loop leaves at 4 or -4 and goes back to the card check when the
  result is negative.
- Title: `Texture_PreloadArea`, then the title sequence (func_00101F20) with a mode that is 1
  after the ending or after a ring menu session from the title. Result 1 opens the ring menu
  (load game); any other result starts a new game (stage 0x47, the opening movie, the first
  stage data and the camera anchor).
- Stage load: player render reset, `current_stage_id` from the camera anchor, the arena
  layout, the HUD, the stage load (func_00116450) repeated until it returns an arena pointer,
  the stage sound banks, `Stage_BeginPlay`, one search for the streamed sound file.
- Frame loop: entered at its end (the delay counter and `Display_SwapBuffers`), runs until
  `cam_anchor_flag_b` is 1 (and the 0x170 halfword of the player render work is clear) or 3
  or 4. Per frame: pads, the start-button quick bar close, the world update (skipped while
  `cam_anchor_flag_b` is set), the stage draw (func_00117630, func_00117FC0), the save and
  shop menus driven by `menu_request` (1, 2, 0xA, 0x14), the message window, the ring menu
  when `unk_26C` reaches 3, else the CD read step and the counters.
- After the loop: stage change (flag 1; flag 1 with anchor 1000 plays the ending and returns
  to the title), return to the title (3), reload (4), or new game.

Found in this draft:

- The memory card test reads the two `slot_has_data` bytes with one `ld` and a 0xFFFF << 32
  mask: two byte tests in one condition fold into one load whose width follows the alignment
  of the record, so retail's `McSaveWork` is 8-aligned (now in `game/save.h`; some member of the
  original record is a 64-bit type).
- The frame loop is a `do`/`while` entered with a `goto` to its end; with `while (1)` and a
  `break` the pad block moves to the end of the function.
- The pad edge tests are separate `if`s; the range tests of the prompt (`>= 4`, `< -3`) and
  the two exit values of the frame loop (4, 3) are separate statements too (one condition
  folds them into a range test).
- `RingMenu_Run` gets a mode local set by an `if`, not the comparison.
- `menu_request` is read again after it is set to 2.

What still differs: register choice (the constant 1 and the work-record bases), the order of
the camera anchor stores in the new-game path, the reads of `GameWork` 0x200/0x204/0x290
(still padding in the header, read here through casts).

The six strings the function uses are its own (a retail file of its own, see the row); the
draft declares them instead of defining them.

## Last pass

241 to 172:

- no `stage` local: `Stage_CullModelsByArea` called unprototyped with `current_stage_id` (213);
- the code after the frame loop as an `if`/`else if` chain, with the ending path (state 1000) at
  the end of the loop body (178);
- `GameWork` members at 0x200, 0x204 and 0x290 instead of padding (174, `main.headers.diff`);
- `RingMenu_Run` called in each arm, so the arms cross-jump as in retail (172).

Left: retail rebuilds the `mc_save_work` and `game_work_state` addresses where the draft keeps
the hoisted high parts in registers, and the registers that follow.

## Third pass (no change kept, 172)

- The new-game flag stores through the item and ring icon flag arrays (`item_icon_flags[1]`, `ring_icon_flags[1]`) instead of two byte externs: 730 instructions, same 172 on the row's measure (a few fewer on a plain opcode diff); not kept.
- Tried, worse: a `McSaveWork *` local for the card checks (213 to 248), the frame loop as a `goto` loop (246), a `GameWork *` local in the state blocks (250 to 281).
- Left: retail keeps only the high parts of `mc_save_work` and `game_work_state` in saved registers from the prologue and adds the low part at each use; the draft hoists the full addresses.

This function has had its three hand passes; no further hand pass is planned.
