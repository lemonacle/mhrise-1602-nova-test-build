.text
.balign 16
.global original_loading_start
.hidden original_loading_start
.type original_loading_start, %function
original_loading_start:
    .inst 0x6db923e9, 0xa9016ffc, 0xa90267fa, 0xa9035ff8
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #58608
    movk x17, #700, lsl #16
    add x16, x16, x17
    br x16
.size original_loading_start, .-original_loading_start
.balign 16
.global original_dialog_start
.hidden original_dialog_start
.type original_dialog_start, %function
original_dialog_start:
    .inst 0xd10103ff, 0xa90157f6, 0xa9024ff4, 0xa9037bfd
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #31744
    movk x17, #1653, lsl #16
    add x16, x16, x17
    br x16
.size original_dialog_start, .-original_dialog_start
.balign 16
.global original_dialog_open
.hidden original_dialog_open
.type original_dialog_open, %function
original_dialog_open:
    .inst 0xa9be4ff4, 0xa9017bfd, 0x910043fd, 0xaa0103f4
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #30544
    movk x17, #54, lsl #16
    add x16, x16, x17
    br x16
.size original_dialog_open, .-original_dialog_open
.balign 16
.global original_lobby_start
.hidden original_lobby_start
.type original_lobby_start, %function
original_lobby_start:
    .inst 0xa9bb67fa, 0xa9015ff8, 0xa90257f6, 0xa9034ff4
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #57624
    movk x17, #753, lsl #16
    add x16, x16, x17
    br x16
.size original_lobby_start, .-original_lobby_start
.balign 16
.global original_lobby_open
.hidden original_lobby_open
.type original_lobby_open, %function
original_lobby_open:
    .inst 0xf81b0ff9, 0xa9015ff8, 0xa90257f6, 0xa9034ff4
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #224
    movk x17, #754, lsl #16
    add x16, x16, x17
    br x16
.size original_lobby_open, .-original_lobby_open
.balign 16
.global original_quest_map_start
.hidden original_quest_map_start
.type original_quest_map_start, %function
original_quest_map_start:
    .inst 0xa9bd57f6, 0xa9014ff4, 0xa9027bfd, 0x910083fd
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #25580
    movk x17, #116, lsl #16
    add x16, x16, x17
    br x16
.size original_quest_map_start, .-original_quest_map_start
.balign 16
.global original_quest_map_open
.hidden original_quest_map_open
.type original_quest_map_open, %function
original_quest_map_open:
    .inst 0xf81c0ff7, 0xa90157f6, 0xa9024ff4, 0xa9037bfd
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #51348
    movk x17, #1548, lsl #16
    add x16, x16, x17
    br x16
.size original_quest_map_open, .-original_quest_map_open
.balign 16
.global original_results_start
.hidden original_results_start
.type original_results_start, %function
original_results_start:
    .inst 0xd101c3ff, 0xa9016ffc, 0xa90267fa, 0xa9035ff8
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #25548
    movk x17, #646, lsl #16
    add x16, x16, x17
    br x16
.size original_results_start, .-original_results_start
.balign 16
.global original_results_update
.hidden original_results_update
.type original_results_update, %function
original_results_update:
    .inst 0xa9bd57f6, 0xa9014ff4, 0xa9027bfd, 0x910083fd
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #31712
    movk x17, #646, lsl #16
    add x16, x16, x17
    br x16
.size original_results_update, .-original_results_update
.balign 16
.global original_map_position
.hidden original_map_position
.type original_map_position, %function
original_map_position:
    .inst 0xd10183ff, 0x6d012beb, 0x6d0223e9, 0xa90357f6
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #23568
    movk x17, #1549, lsl #16
    add x16, x16, x17
    br x16
.size original_map_position, .-original_map_position
.balign 16
.global original_hud_update
.hidden original_hud_update
.type original_hud_update, %function
original_hud_update:
    .inst 0xa9bd57f6, 0xa9014ff4, 0xa9027bfd, 0x910083fd
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #26892
    movk x17, #702, lsl #16
    add x16, x16, x17
    br x16
.size original_hud_update, .-original_hud_update
.balign 16
.global original_hud_open_weapon
.hidden original_hud_open_weapon
.type original_hud_open_weapon, %function
original_hud_open_weapon:
    .inst 0xf81c0ff7, 0xa90157f6, 0xa9024ff4, 0xa9037bfd
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #5740
    movk x17, #704, lsl #16
    add x16, x16, x17
    br x16
.size original_hud_open_weapon, .-original_hud_open_weapon
.balign 16
.global original_hud_add
.hidden original_hud_add
.type original_hud_add, %function
original_hud_add:
    .inst 0xd10183ff, 0xa9025ff8, 0xa90357f6, 0xa9044ff4
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #26600
    movk x17, #704, lsl #16
    add x16, x16, x17
    br x16
.size original_hud_add, .-original_hud_add
.balign 16
.global original_intro_update
.hidden original_intro_update
.type original_intro_update, %function
original_intro_update:
    .inst 0xa9be4ff4, 0xa9017bfd, 0x910043fd, 0xaa0103f4
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #62092
    movk x17, #1292, lsl #16
    add x16, x16, x17
    br x16
.size original_intro_update, .-original_intro_update
.balign 16
.global original_intro_noise
.hidden original_intro_noise
.type original_intro_noise, %function
original_intro_noise:
    .inst 0xf81c0ff7, 0xa90157f6, 0xa9024ff4, 0xa9037bfd
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #62164
    movk x17, #1292, lsl #16
    add x16, x16, x17
    br x16
.size original_intro_noise, .-original_intro_noise
.balign 16
.global original_intro_paper
.hidden original_intro_paper
.type original_intro_paper, %function
original_intro_paper:
    .inst 0xf81c0ff7, 0xa90157f6, 0xa9024ff4, 0xa9037bfd
    adrp x16, game_base
    ldr x16, [x16, :lo12:game_base]
    movz x17, #62484
    movk x17, #1292, lsl #16
    add x16, x16, x17
    br x16
.size original_intro_paper, .-original_intro_paper
