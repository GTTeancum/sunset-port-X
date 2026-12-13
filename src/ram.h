/**
 *    Name:        ram.h
 *    Description: the game's variables, tables, board registers and structures
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    12-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#ifndef SSRIDERS_RAM_H
#define SSRIDERS_RAM_H

/* the game's variables in work RAM (104000-107FFF) */
#define test_area_start_ADDRESS 0x104000u
#define test_area_start RAM8(test_area_start_ADDRESS)
#define game_mode_ADDRESS 0x104001u
#define game_mode RAM8(game_mode_ADDRESS)
#define mode_step_ADDRESS 0x104002u
#define mode_step RAM16(mode_step_ADDRESS)
#define mode_timer_ADDRESS 0x104004u
#define mode_timer RAM8(mode_timer_ADDRESS)
#define game_scene_ADDRESS 0x104005u
#define game_scene RAM8(game_scene_ADDRESS)
#define scene_timer_ADDRESS 0x104006u
#define scene_timer RAM8(scene_timer_ADDRESS)
#define scene_step_ADDRESS 0x104007u
#define scene_step RAM8(scene_step_ADDRESS)
#define step_timer_ADDRESS 0x104008u
#define step_timer RAM8(step_timer_ADDRESS)
#define scene_substep_ADDRESS 0x104009u
#define scene_substep RAM8(scene_substep_ADDRESS)
#define substep_timer_ADDRESS 0x10400Au
#define substep_timer RAM8(substep_timer_ADDRESS)
#define scene_subsubstep_ADDRESS 0x10400Bu
#define scene_subsubstep RAM8(scene_subsubstep_ADDRESS)
#define subsubstep_timer_ADDRESS 0x10400Cu
#define subsubstep_timer RAM8(subsubstep_timer_ADDRESS)
#define scene_minor_step_ADDRESS 0x10400Du
#define scene_minor_step RAM8(scene_minor_step_ADDRESS)
#define minor_step_timer_ADDRESS 0x10400Eu
#define minor_step_timer RAM8(minor_step_timer_ADDRESS)
#define scene_last_step_ADDRESS 0x10400Fu
#define scene_last_step RAM8(scene_last_step_ADDRESS)
#define job_queue_write_ADDRESS 0x104010u
#define job_queue_write RAM32(job_queue_write_ADDRESS)
#define job_queue_read_ADDRESS 0x104014u
#define job_queue_read RAM32(job_queue_read_ADDRESS)
#define sound_queue_write_ADDRESS 0x104018u
#define sound_queue_write RAM32(sound_queue_write_ADDRESS)
#define sound_queue_read_ADDRESS 0x10401Cu
#define sound_queue_read RAM32(sound_queue_read_ADDRESS)
#define slot_1_first_coins_ADDRESS 0x104021u
#define slot_1_first_coins RAM8(slot_1_first_coins_ADDRESS)
#define slot_1_first_credits_ADDRESS 0x104022u
#define slot_1_first_credits RAM8(slot_1_first_credits_ADDRESS)
#define slot_1_coins_per_credit_ADDRESS 0x104023u
#define slot_1_coins_per_credit RAM8(slot_1_coins_per_credit_ADDRESS)
#define slot_1_credits_per_coins_ADDRESS 0x104024u
#define slot_1_credits_per_coins RAM8(slot_1_credits_per_coins_ADDRESS)
#define slot_2_first_coins_ADDRESS 0x104026u
#define slot_2_first_coins RAM8(slot_2_first_coins_ADDRESS)
#define slot_2_first_credits_ADDRESS 0x104027u
#define slot_2_first_credits RAM8(slot_2_first_credits_ADDRESS)
#define slot_2_coins_per_credit_ADDRESS 0x104028u
#define slot_2_coins_per_credit RAM8(slot_2_coins_per_credit_ADDRESS)
#define slot_2_credits_per_coins_ADDRESS 0x104029u
#define slot_2_credits_per_coins RAM8(slot_2_credits_per_coins_ADDRESS)
#define slot_3_first_coins_ADDRESS 0x10402Bu
#define slot_3_first_coins RAM8(slot_3_first_coins_ADDRESS)
#define slot_3_first_credits_ADDRESS 0x10402Cu
#define slot_3_first_credits RAM8(slot_3_first_credits_ADDRESS)
#define slot_3_coins_per_credit_ADDRESS 0x10402Du
#define slot_3_coins_per_credit RAM8(slot_3_coins_per_credit_ADDRESS)
#define slot_3_credits_per_coins_ADDRESS 0x10402Eu
#define slot_3_credits_per_coins RAM8(slot_3_credits_per_coins_ADDRESS)
#define slot_4_first_coins_ADDRESS 0x104030u
#define slot_4_first_coins RAM8(slot_4_first_coins_ADDRESS)
#define slot_4_first_credits_ADDRESS 0x104031u
#define slot_4_first_credits RAM8(slot_4_first_credits_ADDRESS)
#define slot_4_coins_per_credit_ADDRESS 0x104032u
#define slot_4_coins_per_credit RAM8(slot_4_coins_per_credit_ADDRESS)
#define slot_4_credits_per_coins_ADDRESS 0x104033u
#define slot_4_credits_per_coins RAM8(slot_4_credits_per_coins_ADDRESS)
#define coin_counter_1_on_ADDRESS 0x104034u
#define coin_counter_1_on RAM8(coin_counter_1_on_ADDRESS)
#define coin_counter_1_pulses_ADDRESS 0x104035u
#define coin_counter_1_pulses RAM8(coin_counter_1_pulses_ADDRESS)
#define coin_counter_2_on_ADDRESS 0x104037u
#define coin_counter_2_on RAM8(coin_counter_2_on_ADDRESS)
#define coin_inputs_ADDRESS 0x104040u
#define coin_inputs RAM8(coin_inputs_ADDRESS)
#define coin_inputs_last_ADDRESS 0x104041u
#define coin_inputs_last RAM8(coin_inputs_last_ADDRESS)
#define coin_inputs_before_ADDRESS 0x104042u
#define coin_inputs_before RAM8(coin_inputs_before_ADDRESS)
#define coin_inputs_oldest_ADDRESS 0x104043u
#define coin_inputs_oldest RAM8(coin_inputs_oldest_ADDRESS)
#define p1_credits_ADDRESS 0x104044u
#define p1_credits RAM8(p1_credits_ADDRESS)
#define p2_credits_ADDRESS 0x104046u
#define p2_credits RAM8(p2_credits_ADDRESS)
#define p3_credits_ADDRESS 0x104048u
#define p3_credits RAM8(p3_credits_ADDRESS)
#define p4_credits_ADDRESS 0x10404Au
#define p4_credits RAM8(p4_credits_ADDRESS)
#define credits_this_frame_ADDRESS 0x10404Cu
#define credits_this_frame RAM8(credits_this_frame_ADDRESS)
#define players_in_game_ADDRESS 0x10404Du
#define players_in_game RAM8(players_in_game_ADDRESS)
#define new_coins_ADDRESS 0x10404Eu
#define new_coins RAM8(new_coins_ADDRESS)
#define slots_credited_ADDRESS 0x10404Fu
#define slots_credited RAM8(slots_credited_ADDRESS)
#define boot_cleared_byte_ADDRESS 0x104050u
#define boot_cleared_byte RAM8(boot_cleared_byte_ADDRESS)
#define boot_marker_ADDRESS 0x104051u
#define boot_marker RAM8(boot_marker_ADDRESS)
#define boot_cleared_byte_2_ADDRESS 0x104052u
#define boot_cleared_byte_2 RAM8(boot_cleared_byte_2_ADDRESS)
#define system_inputs_ADDRESS 0x104054u
#define system_inputs RAM8(system_inputs_ADDRESS)
#define system_inputs_last_ADDRESS 0x104055u
#define system_inputs_last RAM8(system_inputs_last_ADDRESS)
#define system_inputs_before_ADDRESS 0x104056u
#define system_inputs_before RAM8(system_inputs_before_ADDRESS)
#define system_inputs_oldest_ADDRESS 0x104057u
#define system_inputs_oldest RAM8(system_inputs_oldest_ADDRESS)
#define p1_controls_ADDRESS 0x104058u
#define p1_controls RAM8(p1_controls_ADDRESS)
#define p2_controls_ADDRESS 0x104059u
#define p2_controls RAM8(p2_controls_ADDRESS)
#define p3_controls_ADDRESS 0x10405Au
#define p3_controls RAM8(p3_controls_ADDRESS)
#define p4_controls_ADDRESS 0x10405Bu
#define p4_controls RAM8(p4_controls_ADDRESS)
#define p1_controls_last_ADDRESS 0x10405Cu
#define p1_controls_last RAM8(p1_controls_last_ADDRESS)
#define p2_controls_last_ADDRESS 0x10405Du
#define p2_controls_last RAM8(p2_controls_last_ADDRESS)
#define p3_controls_last_ADDRESS 0x10405Eu
#define p3_controls_last RAM8(p3_controls_last_ADDRESS)
#define p4_controls_last_ADDRESS 0x10405Fu
#define p4_controls_last RAM8(p4_controls_last_ADDRESS)
#define controls_two_frames_ago_ADDRESS 0x104060u
#define controls_two_frames_ago RAM32(controls_two_frames_ago_ADDRESS)
#define controls_three_frames_ago_ADDRESS 0x104064u
#define controls_three_frames_ago RAM32(controls_three_frames_ago_ADDRESS)
#define p1_game_controls_ADDRESS 0x104068u
#define p1_game_controls RAM8(p1_game_controls_ADDRESS)
#define p2_game_controls_ADDRESS 0x104069u
#define p2_game_controls RAM8(p2_game_controls_ADDRESS)
#define p3_game_controls_ADDRESS 0x10406Au
#define p3_game_controls RAM8(p3_game_controls_ADDRESS)
#define p4_game_controls_ADDRESS 0x10406Bu
#define p4_game_controls RAM8(p4_game_controls_ADDRESS)
#define p1_game_controls_last_ADDRESS 0x10406Cu
#define p1_game_controls_last RAM8(p1_game_controls_last_ADDRESS)
#define p2_game_controls_last_ADDRESS 0x10406Du
#define p2_game_controls_last RAM8(p2_game_controls_last_ADDRESS)
#define p3_game_controls_last_ADDRESS 0x10406Eu
#define p3_game_controls_last RAM8(p3_game_controls_last_ADDRESS)
#define p4_game_controls_last_ADDRESS 0x10406Fu
#define p4_game_controls_last RAM8(p4_game_controls_last_ADDRESS)
#define board_inputs_ADDRESS 0x104070u
#define board_inputs RAM8(board_inputs_ADDRESS)
#define board_inputs_last_ADDRESS 0x104071u
#define board_inputs_last RAM8(board_inputs_last_ADDRESS)
#define board_inputs_before_ADDRESS 0x104072u
#define board_inputs_before RAM8(board_inputs_before_ADDRESS)
#define board_inputs_oldest_ADDRESS 0x104073u
#define board_inputs_oldest RAM8(board_inputs_oldest_ADDRESS)
#define layer_a_x_older_ADDRESS 0x104080u
#define layer_a_x_older RAM32(layer_a_x_older_ADDRESS)
#define layer_a_y_older_ADDRESS 0x104084u
#define layer_a_y_older RAM32(layer_a_y_older_ADDRESS)
#define layer_b_x_older_ADDRESS 0x104088u
#define layer_b_x_older RAM32(layer_b_x_older_ADDRESS)
#define layer_b_y_older_ADDRESS 0x10408Cu
#define layer_b_y_older RAM32(layer_b_y_older_ADDRESS)
#define third_layer_x_older_ADDRESS 0x104090u
#define third_layer_x_older RAM32(third_layer_x_older_ADDRESS)
#define third_layer_y_older_ADDRESS 0x104094u
#define third_layer_y_older RAM32(third_layer_y_older_ADDRESS)
#define board_output_ADDRESS 0x1040A0u
#define board_output RAM8(board_output_ADDRESS)
#define tile_chip_control_ADDRESS 0x1040A1u
#define tile_chip_control RAM8(tile_chip_control_ADDRESS)
#define tile_rom_banks_ADDRESS 0x1040A4u
#define tile_rom_banks RAM16(tile_rom_banks_ADDRESS)
#define tile_flip_latch_ADDRESS 0x1040A7u
#define tile_flip_latch RAM8(tile_flip_latch_ADDRESS)
#define sprite_control_latch_ADDRESS 0x1040ACu
#define sprite_control_latch RAM8(sprite_control_latch_ADDRESS)
#define eeprom_port_latch_ADDRESS 0x1040ADu
#define eeprom_port_latch RAM8(eeprom_port_latch_ADDRESS)
#define layer_a_scroll_x_high_ADDRESS 0x1040C8u
#define layer_a_scroll_x_high RAM8(layer_a_scroll_x_high_ADDRESS)
#define layer_a_scroll_x_low_ADDRESS 0x1040C9u
#define layer_a_scroll_x_low RAM8(layer_a_scroll_x_low_ADDRESS)
#define layer_a_scroll_y_ADDRESS 0x1040CCu
#define layer_a_scroll_y RAM32(layer_a_scroll_y_ADDRESS)
#define layer_b_scroll_x_ADDRESS 0x1040D0u
#define layer_b_scroll_x RAM32(layer_b_scroll_x_ADDRESS)
#define layer_b_scroll_y_ADDRESS 0x1040D4u
#define layer_b_scroll_y RAM32(layer_b_scroll_y_ADDRESS)
#define third_scroll_x_ADDRESS 0x1040D8u
#define third_scroll_x RAM32(third_scroll_x_ADDRESS)
#define third_scroll_y_ADDRESS 0x1040DCu
#define third_scroll_y RAM32(third_scroll_y_ADDRESS)
#define layer_a_last_x_ADDRESS 0x1040E0u
#define layer_a_last_x RAM32(layer_a_last_x_ADDRESS)
#define layer_a_last_y_ADDRESS 0x1040E4u
#define layer_a_last_y RAM32(layer_a_last_y_ADDRESS)
#define layer_b_last_x_ADDRESS 0x1040E8u
#define layer_b_last_x RAM32(layer_b_last_x_ADDRESS)
#define layer_b_last_y_ADDRESS 0x1040ECu
#define layer_b_last_y RAM32(layer_b_last_y_ADDRESS)
#define third_layer_last_x_ADDRESS 0x1040F0u
#define third_layer_last_x RAM32(third_layer_last_x_ADDRESS)
#define third_layer_last_y_ADDRESS 0x1040F4u
#define third_layer_last_y RAM32(third_layer_last_y_ADDRESS)
#define layer_a_speed_x_ADDRESS 0x1040F8u
#define layer_a_speed_x RAM32S(layer_a_speed_x_ADDRESS)
#define layer_a_speed_y_ADDRESS 0x1040FCu
#define layer_a_speed_y RAM32S(layer_a_speed_y_ADDRESS)
#define layer_b_speed_x_ADDRESS 0x104100u
#define layer_b_speed_x RAM32S(layer_b_speed_x_ADDRESS)
#define layer_b_speed_y_ADDRESS 0x104104u
#define layer_b_speed_y RAM32(layer_b_speed_y_ADDRESS)
#define third_layer_speed_x_ADDRESS 0x104108u
#define third_layer_speed_x RAM32(third_layer_speed_x_ADDRESS)
#define third_layer_speed_y_ADDRESS 0x10410Cu
#define third_layer_speed_y RAM32(third_layer_speed_y_ADDRESS)
#define layer_a_moved_x_ADDRESS 0x104110u
#define layer_a_moved_x RAM16S(layer_a_moved_x_ADDRESS)
#define layer_a_moved_y_ADDRESS 0x104112u
#define layer_a_moved_y RAM16(layer_a_moved_y_ADDRESS)
#define layer_b_moved_x_ADDRESS 0x104114u
#define layer_b_moved_x RAM16(layer_b_moved_x_ADDRESS)
#define layer_b_moved_y_ADDRESS 0x104116u
#define layer_b_moved_y RAM16(layer_b_moved_y_ADDRESS)
#define third_layer_moved_x_ADDRESS 0x104118u
#define third_layer_moved_x RAM16(third_layer_moved_x_ADDRESS)
#define third_layer_moved_y_ADDRESS 0x10411Au
#define third_layer_moved_y RAM16(third_layer_moved_y_ADDRESS)
#define top_score_ADDRESS 0x104120u
#define top_score RAM32(top_score_ADDRESS)
#define digit_colour_ADDRESS 0x104130u
#define digit_colour RAM8(digit_colour_ADDRESS)
#define digit_fill_ADDRESS 0x104131u
#define digit_fill RAM8(digit_fill_ADDRESS)
#define display_list_cursor_ADDRESS 0x104132u
#define display_list_cursor RAM32(display_list_cursor_ADDRESS)
#define jobs_pending_ADDRESS 0x104136u
#define jobs_pending RAM8(jobs_pending_ADDRESS)
#define text_display_mode_ADDRESS 0x104138u
#define text_display_mode RAM8(text_display_mode_ADDRESS)
#define region_variant_ADDRESS 0x104160u
#define region_variant RAM8(region_variant_ADDRESS)
#define demo_recording_ADDRESS 0x104161u
#define demo_recording RAM8(demo_recording_ADDRESS)
#define vblank_cleared_hold_ADDRESS 0x104162u
#define vblank_cleared_hold RAM8(vblank_cleared_hold_ADDRESS)
#define power_on_shown_ADDRESS 0x104164u
#define power_on_shown RAM8(power_on_shown_ADDRESS)
#define players_playing_ADDRESS 0x104170u
#define players_playing RAM8(players_playing_ADDRESS)
#define gameplay_started_ADDRESS 0x104171u
#define gameplay_started RAM8(gameplay_started_ADDRESS)
#define players_entering_ADDRESS 0x104172u
#define players_entering RAM8(players_entering_ADDRESS)
#define players_spawning_ADDRESS 0x104173u
#define players_spawning RAM8(players_spawning_ADDRESS)
#define players_dying_ADDRESS 0x104174u
#define players_dying RAM8(players_dying_ADDRESS)
#define players_continuing_ADDRESS 0x104175u
#define players_continuing RAM8(players_continuing_ADDRESS)
#define vblank_count_ADDRESS 0x104176u
#define vblank_count RAM16(vblank_count_ADDRESS)
#define p1_demo_hold_ADDRESS 0x104178u
#define p1_demo_hold RAM8(p1_demo_hold_ADDRESS)
#define p2_demo_hold_ADDRESS 0x104179u
#define p2_demo_hold RAM8(p2_demo_hold_ADDRESS)
#define p3_demo_hold_ADDRESS 0x10417Au
#define p3_demo_hold RAM8(p3_demo_hold_ADDRESS)
#define p4_demo_hold_ADDRESS 0x10417Bu
#define p4_demo_hold RAM8(p4_demo_hold_ADDRESS)
#define p1_demo_stream_ADDRESS 0x10417Cu
#define p1_demo_stream RAM32(p1_demo_stream_ADDRESS)
#define p2_demo_stream_ADDRESS 0x104180u
#define p2_demo_stream RAM32(p2_demo_stream_ADDRESS)
#define p3_demo_stream_ADDRESS 0x104184u
#define p3_demo_stream RAM32(p3_demo_stream_ADDRESS)
#define p4_demo_stream_ADDRESS 0x104188u
#define p4_demo_stream RAM32(p4_demo_stream_ADDRESS)
#define game_on_ADDRESS 0x10418Cu
#define game_on RAM8(game_on_ADDRESS)
#define random_value_ADDRESS 0x104190u
#define random_value RAM16(random_value_ADDRESS)
#define random_state_ADDRESS 0x104192u
#define random_state RAM16(random_state_ADDRESS)
#define random_input_mix_ADDRESS 0x104194u
#define random_input_mix RAM8(random_input_mix_ADDRESS)
#define demo_number_ADDRESS 0x104195u
#define demo_number RAM8(demo_number_ADDRESS)
#define display_list_bits_ADDRESS 0x10419Au
#define display_list_bits RAM8(display_list_bits_ADDRESS)
#define tile_slot_bits_ADDRESS 0x10419Bu
#define tile_slot_bits RAM8(tile_slot_bits_ADDRESS)
#define map_command_bits_ADDRESS 0x10419Cu
#define map_command_bits RAM8(map_command_bits_ADDRESS)
#define players_dying_copy_ADDRESS 0x10419Fu
#define players_dying_copy RAM8(players_dying_copy_ADDRESS)
#define continues_closed_ADDRESS 0x1041A0u
#define continues_closed RAM8(continues_closed_ADDRESS)
#define player_count_ADDRESS 0x1041A1u
#define player_count RAM8(player_count_ADDRESS)
#define status_screen_shown_ADDRESS 0x1041A2u
#define status_screen_shown RAM8(status_screen_shown_ADDRESS)
#define p1_character_ADDRESS 0x1041A4u
#define p1_character RAM8(p1_character_ADDRESS)
#define p2_character_ADDRESS 0x1041A5u
#define p2_character RAM8(p2_character_ADDRESS)
#define p3_character_ADDRESS 0x1041A6u
#define p3_character RAM8(p3_character_ADDRESS)
#define p4_character_ADDRESS 0x1041A7u
#define p4_character RAM8(p4_character_ADDRESS)
#define exception_pending_ADDRESS 0x1041B0u
#define exception_pending RAM8(exception_pending_ADDRESS)
#define start_pressed_ADDRESS 0x1041E0u
#define start_pressed RAM8(start_pressed_ADDRESS)
#define p1_lives_ADDRESS 0x104200u
#define p1_lives RAM8(p1_lives_ADDRESS)
#define p1_next_extend_ADDRESS 0x104202u
#define p1_next_extend RAM32(p1_next_extend_ADDRESS)
#define p1_score_ADDRESS 0x104206u
#define p1_score RAM32(p1_score_ADDRESS)
#define p1_extends_ADDRESS 0x10420Au
#define p1_extends RAM8(p1_extends_ADDRESS)
#define p1_continue_timer_ADDRESS 0x10420Bu
#define p1_continue_timer RAM8(p1_continue_timer_ADDRESS)
#define p1_exit_state_ADDRESS 0x104211u
#define p1_exit_state RAM8(p1_exit_state_ADDRESS)
#define p1_exit_step_ADDRESS 0x104212u
#define p1_exit_step RAM8(p1_exit_step_ADDRESS)
#define p2_lives_ADDRESS 0x104240u
#define p2_lives RAM8(p2_lives_ADDRESS)
#define p2_next_extend_ADDRESS 0x104242u
#define p2_next_extend RAM32(p2_next_extend_ADDRESS)
#define p2_score_ADDRESS 0x104246u
#define p2_score RAM32(p2_score_ADDRESS)
#define p2_extends_ADDRESS 0x10424Au
#define p2_extends RAM8(p2_extends_ADDRESS)
#define p2_continue_timer_ADDRESS 0x10424Bu
#define p2_continue_timer RAM8(p2_continue_timer_ADDRESS)
#define p2_exit_state_ADDRESS 0x104251u
#define p2_exit_state RAM8(p2_exit_state_ADDRESS)
#define p2_exit_step_ADDRESS 0x104252u
#define p2_exit_step RAM8(p2_exit_step_ADDRESS)
#define p3_lives_ADDRESS 0x104280u
#define p3_lives RAM8(p3_lives_ADDRESS)
#define p3_next_extend_ADDRESS 0x104282u
#define p3_next_extend RAM32(p3_next_extend_ADDRESS)
#define p3_score_ADDRESS 0x104286u
#define p3_score RAM32(p3_score_ADDRESS)
#define p3_extends_ADDRESS 0x10428Au
#define p3_extends RAM8(p3_extends_ADDRESS)
#define p3_continue_timer_ADDRESS 0x10428Bu
#define p3_continue_timer RAM8(p3_continue_timer_ADDRESS)
#define p3_exit_state_ADDRESS 0x104291u
#define p3_exit_state RAM8(p3_exit_state_ADDRESS)
#define p3_exit_step_ADDRESS 0x104292u
#define p3_exit_step RAM8(p3_exit_step_ADDRESS)
#define p4_lives_ADDRESS 0x1042C0u
#define p4_lives RAM8(p4_lives_ADDRESS)
#define p4_next_extend_ADDRESS 0x1042C2u
#define p4_next_extend RAM32(p4_next_extend_ADDRESS)
#define p4_score_ADDRESS 0x1042C6u
#define p4_score RAM32(p4_score_ADDRESS)
#define p4_extends_ADDRESS 0x1042CAu
#define p4_extends RAM8(p4_extends_ADDRESS)
#define p4_continue_timer_ADDRESS 0x1042CBu
#define p4_continue_timer RAM8(p4_continue_timer_ADDRESS)
#define p4_exit_state_ADDRESS 0x1042D1u
#define p4_exit_state RAM8(p4_exit_state_ADDRESS)
#define p4_exit_step_ADDRESS 0x1042D2u
#define p4_exit_step RAM8(p4_exit_step_ADDRESS)
#define stage_number_ADDRESS 0x104300u
#define stage_number RAM8(stage_number_ADDRESS)
#define stage_area_ADDRESS 0x104301u
#define stage_area RAM8(stage_area_ADDRESS)
#define section_flags_ADDRESS 0x104302u
#define section_flags RAM8(section_flags_ADDRESS)
#define round_flags_ADDRESS 0x104303u
#define round_flags RAM8(round_flags_ADDRESS)
#define round_marker_ADDRESS 0x104304u
#define round_marker RAM8(round_marker_ADDRESS)
#define stage_music_ADDRESS 0x104305u
#define stage_music RAM8(stage_music_ADDRESS)
#define status_advanced_ADDRESS 0x104307u
#define status_advanced RAM8(status_advanced_ADDRESS)
#define boss_defeated_ADDRESS 0x104308u
#define boss_defeated RAM8(boss_defeated_ADDRESS)
#define rider_timer_expired_ADDRESS 0x104309u
#define rider_timer_expired RAM8(rider_timer_expired_ADDRESS)
#define second_loop_ADDRESS 0x10430Bu
#define second_loop RAM8(second_loop_ADDRESS)
#define p1_lives_lost_ADDRESS 0x10430Cu
#define p1_lives_lost RAM8(p1_lives_lost_ADDRESS)
#define p2_lives_lost_ADDRESS 0x10430Du
#define p2_lives_lost RAM8(p2_lives_lost_ADDRESS)
#define p3_lives_lost_ADDRESS 0x10430Eu
#define p3_lives_lost RAM8(p3_lives_lost_ADDRESS)
#define p4_lives_lost_ADDRESS 0x10430Fu
#define p4_lives_lost RAM8(p4_lives_lost_ADDRESS)
#define difficulty_rank_ADDRESS 0x104310u
#define difficulty_rank RAM8(difficulty_rank_ADDRESS)
#define spawn_clock_ADDRESS 0x104314u
#define spawn_clock RAM16(spawn_clock_ADDRESS)
#define sprite_tile_mode_ADDRESS 0x104316u
#define sprite_tile_mode RAM8(sprite_tile_mode_ADDRESS)
#define boss_death_cleanup_ADDRESS 0x104317u
#define boss_death_cleanup RAM8(boss_death_cleanup_ADDRESS)
#define boss_active_ADDRESS 0x104318u
#define boss_active RAM8(boss_active_ADDRESS)
#define spawn_camera_x_ADDRESS 0x104326u
#define spawn_camera_x RAM16(spawn_camera_x_ADDRESS)
#define timed_spawns_halted_ADDRESS 0x10432Bu
#define timed_spawns_halted RAM8(timed_spawns_halted_ADDRESS)
#define bounty_index_ADDRESS 0x10432Cu
#define bounty_index RAM8(bounty_index_ADDRESS)
#define free_play_ADDRESS 0x104380u
#define free_play RAM8(free_play_ADDRESS)
#define first_credit_extra_coins_ADDRESS 0x104381u
#define first_credit_extra_coins RAM8(first_credit_extra_coins_ADDRESS)
#define coins_per_credit_ADDRESS 0x104382u
#define coins_per_credit RAM8(coins_per_credit_ADDRESS)
#define credits_per_coins_ADDRESS 0x104383u
#define credits_per_coins RAM8(credits_per_coins_ADDRESS)
#define status_setting_ADDRESS 0x104386u
#define status_setting RAM8(status_setting_ADDRESS)
#define lives_per_credit_ADDRESS 0x104390u
#define lives_per_credit RAM8(lives_per_credit_ADDRESS)
#define demo_sounds_ADDRESS 0x104391u
#define demo_sounds RAM8(demo_sounds_ADDRESS)
#define difficulty_in_use_ADDRESS 0x104393u
#define difficulty_in_use RAM8(difficulty_in_use_ADDRESS)
#define power_on_sound_setting_ADDRESS 0x104394u
#define power_on_sound_setting RAM8(power_on_sound_setting_ADDRESS)
#define further_extends_on_ADDRESS 0x104395u
#define further_extends_on RAM8(further_extends_on_ADDRESS)
#define further_extend_top_ADDRESS 0x104396u
#define further_extend_top RAM8(further_extend_top_ADDRESS)
#define further_extend_high_ADDRESS 0x104397u
#define further_extend_high RAM8(further_extend_high_ADDRESS)
#define further_extend_mid_ADDRESS 0x104398u
#define further_extend_mid RAM8(further_extend_mid_ADDRESS)
#define further_extend_low_ADDRESS 0x104399u
#define further_extend_low RAM8(further_extend_low_ADDRESS)
#define first_extend_at_ADDRESS 0x10439Au
#define first_extend_at RAM32(first_extend_at_ADDRESS)
#define flip_screen_ADDRESS 0x10439Eu
#define flip_screen RAM8(flip_screen_ADDRESS)
#define vblank_busy_ADDRESS 0x10473Eu
#define vblank_busy RAM8(vblank_busy_ADDRESS)
#define palette_load_step_ADDRESS 0x105800u
#define palette_load_step RAM8(palette_load_step_ADDRESS)
#define screen_flash_timer_ADDRESS 0x105801u
#define screen_flash_timer RAM8(screen_flash_timer_ADDRESS)
#define palette_blend_steps_ADDRESS 0x105802u
#define palette_blend_steps RAM16(palette_blend_steps_ADDRESS)
#define object_script_continue_ADDRESS 0x105804u
#define object_script_continue RAM8(object_script_continue_ADDRESS)
#define screen_flash_hold_ADDRESS 0x105805u
#define screen_flash_hold RAM8(screen_flash_hold_ADDRESS)
#define map_lookup_y_ADDRESS 0x105806u
#define map_lookup_y RAM16(map_lookup_y_ADDRESS)
#define bounty_winner_bit_ADDRESS 0x105810u
#define bounty_winner_bit RAM8(bounty_winner_bit_ADDRESS)
#define bounty_tick_delay_ADDRESS 0x105812u
#define bounty_tick_delay RAM8(bounty_tick_delay_ADDRESS)
#define bounty_ticks_left_ADDRESS 0x105814u
#define bounty_ticks_left RAM16(bounty_ticks_left_ADDRESS)
#define map_lookup_x_ADDRESS 0x105818u
#define map_lookup_x RAM16(map_lookup_x_ADDRESS)
#define timed_spawn_count_ADDRESS 0x10581Au
#define timed_spawn_count RAM8(timed_spawn_count_ADDRESS)
#define timed_spawn_delay_ADDRESS 0x10581Bu
#define timed_spawn_delay RAM8(timed_spawn_delay_ADDRESS)
#define timed_spawn_cursor_ADDRESS 0x10581Cu
#define timed_spawn_cursor RAM32(timed_spawn_cursor_ADDRESS)
#define bonus_hits_p1_ADDRESS 0x105820u
#define bonus_hits_p1 RAM8(bonus_hits_p1_ADDRESS)
#define bonus_hits_p2_ADDRESS 0x105821u
#define bonus_hits_p2 RAM8(bonus_hits_p2_ADDRESS)
#define bonus_hits_p3_ADDRESS 0x105822u
#define bonus_hits_p3 RAM8(bonus_hits_p3_ADDRESS)
#define bonus_hits_p4_ADDRESS 0x105823u
#define bonus_hits_p4 RAM8(bonus_hits_p4_ADDRESS)
#define bonus_payout_p1_ADDRESS 0x105824u
#define bonus_payout_p1 RAM16(bonus_payout_p1_ADDRESS)
#define bonus_payout_p2_ADDRESS 0x105826u
#define bonus_payout_p2 RAM16(bonus_payout_p2_ADDRESS)
#define bonus_payout_p3_ADDRESS 0x105828u
#define bonus_payout_p3 RAM16(bonus_payout_p3_ADDRESS)
#define bonus_payout_p4_ADDRESS 0x10582Au
#define bonus_payout_p4 RAM16(bonus_payout_p4_ADDRESS)
#define animation_phase_skip_ADDRESS 0x10582Cu
#define animation_phase_skip RAM8(animation_phase_skip_ADDRESS)
#define boss_phase_armed_ADDRESS 0x105830u
#define boss_phase_armed RAM8(boss_phase_armed_ADDRESS)
#define object_block_flags_ADDRESS 0x105841u
#define object_block_flags RAM8(object_block_flags_ADDRESS)
#define object_block_x_ADDRESS 0x105844u
#define object_block_x RAM32(object_block_x_ADDRESS)
#define object_block_y_ADDRESS 0x105848u
#define object_block_y RAM32(object_block_y_ADDRESS)
#define part_spawn_index_ADDRESS 0x105850u
#define part_spawn_index RAM8(part_spawn_index_ADDRESS)
#define part_release_latch_ADDRESS 0x105851u
#define part_release_latch RAM8(part_release_latch_ADDRESS)
#define player_carrier_object_ADDRESS 0x105852u
#define player_carrier_object RAM32(player_carrier_object_ADDRESS)
#define stage_target_matched_ADDRESS 0x105856u
#define stage_target_matched RAM8(stage_target_matched_ADDRESS)
#define scene_timeout_ADDRESS 0x105858u
#define scene_timeout RAM16(scene_timeout_ADDRESS)
#define boss_damage_p1_ADDRESS 0x10585Au
#define boss_damage_p1 RAM16(boss_damage_p1_ADDRESS)
#define boss_damage_p2_ADDRESS 0x10585Cu
#define boss_damage_p2 RAM16(boss_damage_p2_ADDRESS)
#define boss_damage_p3_ADDRESS 0x10585Eu
#define boss_damage_p3 RAM16(boss_damage_p3_ADDRESS)
#define boss_damage_p4_ADDRESS 0x105860u
#define boss_damage_p4 RAM16(boss_damage_p4_ADDRESS)
#define bounty_share_p1_ADDRESS 0x105862u
#define bounty_share_p1 RAM16(bounty_share_p1_ADDRESS)
#define bounty_share_p2_ADDRESS 0x105864u
#define bounty_share_p2 RAM16(bounty_share_p2_ADDRESS)
#define bounty_share_p3_ADDRESS 0x105866u
#define bounty_share_p3 RAM16(bounty_share_p3_ADDRESS)
#define bounty_share_p4_ADDRESS 0x105868u
#define bounty_share_p4 RAM16(bounty_share_p4_ADDRESS)
#define bounty_share_floor_ADDRESS 0x10586Au
#define bounty_share_floor RAM16(bounty_share_floor_ADDRESS)
#define hiscore_rank_p1_ADDRESS 0x105880u
#define hiscore_rank_p1 RAM8(hiscore_rank_p1_ADDRESS)
#define hiscore_rank_p2_ADDRESS 0x105881u
#define hiscore_rank_p2 RAM8(hiscore_rank_p2_ADDRESS)
#define hiscore_rank_p3_ADDRESS 0x105882u
#define hiscore_rank_p3 RAM8(hiscore_rank_p3_ADDRESS)
#define hiscore_rank_p4_ADDRESS 0x105883u
#define hiscore_rank_p4 RAM8(hiscore_rank_p4_ADDRESS)
#define score_label_text_ADDRESS 0x105884u
#define score_label_text(index) RAM8(score_label_text_ADDRESS + (index))
#define initials_entry_p1_ADDRESS 0x105888u
#define initials_entry_p1 RAM8S(initials_entry_p1_ADDRESS)
#define initials_entry_p2_ADDRESS 0x105890u
#define initials_entry_p2 RAM8S(initials_entry_p2_ADDRESS)
#define initials_entry_p3_ADDRESS 0x105898u
#define initials_entry_p3 RAM8S(initials_entry_p3_ADDRESS)
#define initials_entry_p4_ADDRESS 0x1058A0u
#define initials_entry_p4 RAM8S(initials_entry_p4_ADDRESS)
#define initials_entry_active_ADDRESS 0x1058A8u
#define initials_entry_active RAM8(initials_entry_active_ADDRESS)
#define protection_command_ADDRESS 0x1058FCu
#define protection_command RAM16(protection_command_ADDRESS)
#define map_command_delay_ADDRESS 0x105900u
#define map_command_delay RAM16(map_command_delay_ADDRESS)
#define map_command_base_ADDRESS 0x105902u
#define map_command_base RAM32(map_command_base_ADDRESS)
#define map_command_cursor_ADDRESS 0x105906u
#define map_command_cursor RAM32(map_command_cursor_ADDRESS)
#define spawn_list_front_ADDRESS 0x105A00u
#define spawn_list_front RAM32(spawn_list_front_ADDRESS)
#define spawn_list_back_ADDRESS 0x105A04u
#define spawn_list_back RAM32(spawn_list_back_ADDRESS)
#define spawn_shift_front_ADDRESS 0x105A08u
#define spawn_shift_front RAM8(spawn_shift_front_ADDRESS)
#define spawn_shift_back_ADDRESS 0x105A09u
#define spawn_shift_back RAM8(spawn_shift_back_ADDRESS)
#define protection_argument_ADDRESS 0x105A0Au
#define protection_argument RAM16(protection_argument_ADDRESS)
#define sprite_table_loaded_ADDRESS 0x105C10u
#define sprite_table_loaded RAM8(sprite_table_loaded_ADDRESS)
#define sprite_table_count_ADDRESS 0x105C12u
#define sprite_table_count RAM16(sprite_table_count_ADDRESS)
#define enemy_group_counts_ADDRESS 0x105CA0u
#define enemy_group_counts(index) RAM8(enemy_group_counts_ADDRESS + (index))
#define group1_enemy_count_ADDRESS 0x105CA1u
#define group1_enemy_count RAM8(group1_enemy_count_ADDRESS)
#define group2_enemy_count_ADDRESS 0x105CA2u
#define group2_enemy_count RAM8(group2_enemy_count_ADDRESS)
#define group3_enemy_count_ADDRESS 0x105CA3u
#define group3_enemy_count RAM8(group3_enemy_count_ADDRESS)
#define group4_enemy_count_ADDRESS 0x105CA4u
#define group4_enemy_count RAM8(group4_enemy_count_ADDRESS)
#define group5_enemy_count_ADDRESS 0x105CA5u
#define group5_enemy_count RAM8(group5_enemy_count_ADDRESS)
#define group6_enemy_count_ADDRESS 0x105CA6u
#define group6_enemy_count RAM8(group6_enemy_count_ADDRESS)
#define group7_enemy_count_ADDRESS 0x105CA7u
#define group7_enemy_count RAM8(group7_enemy_count_ADDRESS)
#define map_lookup_scroll_ADDRESS 0x105CB0u
#define map_lookup_scroll RAM16(map_lookup_scroll_ADDRESS)
#define colour_editor_page_ADDRESS 0x105D02u
#define colour_editor_page RAM16(colour_editor_page_ADDRESS)
#define colour_editor_repeat_ADDRESS 0x105D04u
#define colour_editor_repeat RAM16(colour_editor_repeat_ADDRESS)
#define colour_editor_area_ADDRESS 0x105D06u
#define colour_editor_area RAM16(colour_editor_area_ADDRESS)
#define colour_editor_palette_ADDRESS 0x105D08u
#define colour_editor_palette RAM16(colour_editor_palette_ADDRESS)
#define colour_editor_entry_ADDRESS 0x105D0Au
#define colour_editor_entry RAM16(colour_editor_entry_ADDRESS)
#define colour_editor_red_ADDRESS 0x105D0Cu
#define colour_editor_red RAM16(colour_editor_red_ADDRESS)
#define colour_editor_green_ADDRESS 0x105D0Eu
#define colour_editor_green RAM16(colour_editor_green_ADDRESS)
#define colour_editor_blue_ADDRESS 0x105D10u
#define colour_editor_blue RAM16(colour_editor_blue_ADDRESS)
#define sprite_editor_page_ADDRESS 0x105D22u
#define sprite_editor_page RAM16(sprite_editor_page_ADDRESS)
#define sprite_editor_repeat_ADDRESS 0x105D24u
#define sprite_editor_repeat RAM16(sprite_editor_repeat_ADDRESS)
#define sprite_editor_opened_ADDRESS 0x105D26u
#define sprite_editor_opened RAM16(sprite_editor_opened_ADDRESS)
#define sprite_editor_index_ADDRESS 0x105D28u
#define sprite_editor_index RAM16(sprite_editor_index_ADDRESS)
#define sprite_editor_priority_ADDRESS 0x105D2Au
#define sprite_editor_priority RAM16(sprite_editor_priority_ADDRESS)
#define sprite_editor_attributes_ADDRESS 0x105D2Cu
#define sprite_editor_attributes RAM16(sprite_editor_attributes_ADDRESS)
#define sprite_editor_code_ADDRESS 0x105D2Eu
#define sprite_editor_code RAM16(sprite_editor_code_ADDRESS)
#define sprite_editor_colour_ADDRESS 0x105D30u
#define sprite_editor_colour RAM16(sprite_editor_colour_ADDRESS)
#define sprite_editor_x_ADDRESS 0x105D32u
#define sprite_editor_x RAM16(sprite_editor_x_ADDRESS)
#define sprite_editor_y_ADDRESS 0x105D34u
#define sprite_editor_y RAM16(sprite_editor_y_ADDRESS)
#define sprite_editor_zoom_y_ADDRESS 0x105D36u
#define sprite_editor_zoom_y RAM16(sprite_editor_zoom_y_ADDRESS)
#define sprite_editor_zoom_x_ADDRESS 0x105D38u
#define sprite_editor_zoom_x RAM16(sprite_editor_zoom_x_ADDRESS)
#define sprite_editor_effect_ADDRESS 0x105D3Au
#define sprite_editor_effect RAM16(sprite_editor_effect_ADDRESS)
#define sprite_editor_code_step_ADDRESS 0x105D3Cu
#define sprite_editor_code_step RAM16(sprite_editor_code_step_ADDRESS)
#define sprite_editor_flags_ADDRESS 0x105D3Eu
#define sprite_editor_flags RAM8(sprite_editor_flags_ADDRESS)
#define sprite_editor_blink_ADDRESS 0x105D40u
#define sprite_editor_blink RAM16(sprite_editor_blink_ADDRESS)
#define sprite_rom_sum_a_ADDRESS 0x105E00u
#define sprite_rom_sum_a RAM16(sprite_rom_sum_a_ADDRESS)
#define sprite_rom_sum_b_ADDRESS 0x105E02u
#define sprite_rom_sum_b RAM16(sprite_rom_sum_b_ADDRESS)
#define tile_rom_sum_a_ADDRESS 0x105E04u
#define tile_rom_sum_a RAM16(tile_rom_sum_a_ADDRESS)
#define tile_rom_sum_b_ADDRESS 0x105E06u
#define tile_rom_sum_b RAM16(tile_rom_sum_b_ADDRESS)
#define rom_check_running_ADDRESS 0x105E08u
#define rom_check_running RAM8(rom_check_running_ADDRESS)
#define rom_check_abort_ADDRESS 0x105E09u
#define rom_check_abort RAM8(rom_check_abort_ADDRESS)
#define push_speed_x_ADDRESS 0x106000u
#define push_speed_x RAM16S(push_speed_x_ADDRESS)
#define push_speed_y_ADDRESS 0x106002u
#define push_speed_y RAM16S(push_speed_y_ADDRESS)
#define push_speed_spare_x_ADDRESS 0x106004u
#define push_speed_spare_x RAM16(push_speed_spare_x_ADDRESS)
#define push_speed_spare_y_ADDRESS 0x106006u
#define push_speed_spare_y RAM16(push_speed_spare_y_ADDRESS)
#define layer_control_flags_ADDRESS 0x106008u
#define layer_control_flags RAM8(layer_control_flags_ADDRESS)
#define scroll_direction_flags_ADDRESS 0x106009u
#define scroll_direction_flags RAM8(scroll_direction_flags_ADDRESS)
#define layer_a_tile_setting_ADDRESS 0x10600Au
#define layer_a_tile_setting RAM16(layer_a_tile_setting_ADDRESS)
#define layer_a_map_rows_ADDRESS 0x10600Cu
#define layer_a_map_rows RAM8(layer_a_map_rows_ADDRESS)
#define layer_b_tile_setting_ADDRESS 0x10600Eu
#define layer_b_tile_setting RAM16(layer_b_tile_setting_ADDRESS)
#define layer_b_map_rows_ADDRESS 0x106010u
#define layer_b_map_rows RAM16(layer_b_map_rows_ADDRESS)
#define layer_a_x_ADDRESS 0x106012u
#define layer_a_x RAM32(layer_a_x_ADDRESS)
#define layer_a_y_ADDRESS 0x106016u
#define layer_a_y RAM32(layer_a_y_ADDRESS)
#define layer_b_x_ADDRESS 0x10601Au
#define layer_b_x RAM32(layer_b_x_ADDRESS)
#define layer_b_y_ADDRESS 0x10601Eu
#define layer_b_y RAM32(layer_b_y_ADDRESS)
#define layer_a_prev_x_ADDRESS 0x106022u
#define layer_a_prev_x RAM32(layer_a_prev_x_ADDRESS)
#define layer_a_prev_y_ADDRESS 0x106026u
#define layer_a_prev_y RAM32(layer_a_prev_y_ADDRESS)
#define layer_b_prev_x_ADDRESS 0x10602Au
#define layer_b_prev_x RAM32(layer_b_prev_x_ADDRESS)
#define layer_b_prev_y_ADDRESS 0x10602Eu
#define layer_b_prev_y RAM32(layer_b_prev_y_ADDRESS)
#define layer_a_progress_ADDRESS 0x106032u
#define layer_a_progress RAM16(layer_a_progress_ADDRESS)
#define layer_b_progress_ADDRESS 0x106036u
#define layer_b_progress RAM32(layer_b_progress_ADDRESS)
#define layer_a_map_data_ADDRESS 0x10603Au
#define layer_a_map_data RAM32(layer_a_map_data_ADDRESS)
#define layer_b_map_data_ADDRESS 0x10603Eu
#define layer_b_map_data RAM32(layer_b_map_data_ADDRESS)
#define stage_intro_step_ADDRESS 0x106042u
#define stage_intro_step RAM8(stage_intro_step_ADDRESS)
#define stage_intro_active_ADDRESS 0x106043u
#define stage_intro_active RAM8(stage_intro_active_ADDRESS)
#define camera_end_progress_ADDRESS 0x106044u
#define camera_end_progress RAM16(camera_end_progress_ADDRESS)
#define scroll_pass_spare_one_ADDRESS 0x10604Au
#define scroll_pass_spare_one RAM8(scroll_pass_spare_one_ADDRESS)
#define scroll_pass_spare_two_ADDRESS 0x10604Bu
#define scroll_pass_spare_two RAM8(scroll_pass_spare_two_ADDRESS)
#define stage_record_spare_one_ADDRESS 0x10604Cu
#define stage_record_spare_one RAM32(stage_record_spare_one_ADDRESS)
#define stage_record_spare_two_ADDRESS 0x106050u
#define stage_record_spare_two RAM32(stage_record_spare_two_ADDRESS)
#define scroll_pass_spare_three_ADDRESS 0x106054u
#define scroll_pass_spare_three RAM8(scroll_pass_spare_three_ADDRESS)
#define scroll_pass_state_ADDRESS 0x106055u
#define scroll_pass_state RAM8(scroll_pass_state_ADDRESS)
#define a_row_vram_ADDRESS 0x106056u
#define a_row_vram RAM32(a_row_vram_ADDRESS)
#define b_row_vram_ADDRESS 0x10605Au
#define b_row_vram RAM32(b_row_vram_ADDRESS)
#define a_column_vram_ADDRESS 0x10605Eu
#define a_column_vram RAM32(a_column_vram_ADDRESS)
#define b_column_vram_ADDRESS 0x106062u
#define b_column_vram RAM32(b_column_vram_ADDRESS)
#define a_row_map_cursor_ADDRESS 0x106066u
#define a_row_map_cursor RAM32(a_row_map_cursor_ADDRESS)
#define a_column_map_cursor_ADDRESS 0x10606Au
#define a_column_map_cursor RAM32(a_column_map_cursor_ADDRESS)
#define a_row_source_ADDRESS 0x10606Eu
#define a_row_source RAM32(a_row_source_ADDRESS)
#define b_row_source_ADDRESS 0x106072u
#define b_row_source RAM32(b_row_source_ADDRESS)
#define a_column_source_ADDRESS 0x106076u
#define a_column_source RAM32(a_column_source_ADDRESS)
#define b_column_source_ADDRESS 0x10607Au
#define b_column_source RAM32(b_column_source_ADDRESS)
#define a_row_tile_ADDRESS 0x10607Eu
#define a_row_tile RAM8(a_row_tile_ADDRESS)
#define b_row_tile_ADDRESS 0x10607Fu
#define b_row_tile RAM8(b_row_tile_ADDRESS)
#define a_column_tile_ADDRESS 0x106080u
#define a_column_tile RAM8(a_column_tile_ADDRESS)
#define b_column_tile_ADDRESS 0x106081u
#define b_column_tile RAM8(b_column_tile_ADDRESS)
#define layer_a_block_table_ADDRESS 0x106082u
#define layer_a_block_table RAM32(layer_a_block_table_ADDRESS)
#define layer_b_block_table_ADDRESS 0x106086u
#define layer_b_block_table RAM32(layer_b_block_table_ADDRESS)
#define layer_a_camera_keys_ADDRESS 0x10608Au
#define layer_a_camera_keys RAM32(layer_a_camera_keys_ADDRESS)
#define layer_b_camera_keys_ADDRESS 0x10608Eu
#define layer_b_camera_keys RAM32(layer_b_camera_keys_ADDRESS)
#define stage_record_spare_three_ADDRESS 0x106092u
#define stage_record_spare_three RAM32(stage_record_spare_three_ADDRESS)
#define stage_record_spare_four_ADDRESS 0x106096u
#define stage_record_spare_four RAM32(stage_record_spare_four_ADDRESS)
#define layer_a_start_x_ADDRESS 0x10609Au
#define layer_a_start_x RAM32(layer_a_start_x_ADDRESS)
#define layer_b_start_x_ADDRESS 0x10609Eu
#define layer_b_start_x RAM32(layer_b_start_x_ADDRESS)
#define layer_a_rate_x_ADDRESS 0x1060A2u
#define layer_a_rate_x RAM32(layer_a_rate_x_ADDRESS)
#define layer_b_rate_x_ADDRESS 0x1060A6u
#define layer_b_rate_x RAM32(layer_b_rate_x_ADDRESS)
#define prescroll_frames_ADDRESS 0x1060AAu
#define prescroll_frames RAM8(prescroll_frames_ADDRESS)
#define saved_layer_control_ADDRESS 0x1060ABu
#define saved_layer_control RAM8(saved_layer_control_ADDRESS)
#define screen_building_ADDRESS 0x1060ACu
#define screen_building RAM8(screen_building_ADDRESS)
#define camera_stopped_ADDRESS 0x1060ADu
#define camera_stopped RAM8(camera_stopped_ADDRESS)
#define layer_a_rate_y_ADDRESS 0x1060AEu
#define layer_a_rate_y RAM32(layer_a_rate_y_ADDRESS)
#define layer_b_rate_y_ADDRESS 0x1060B2u
#define layer_b_rate_y RAM32(layer_b_rate_y_ADDRESS)
#define a_row_offset_ADDRESS 0x1060B6u
#define a_row_offset RAM8(a_row_offset_ADDRESS)
#define b_row_offset_ADDRESS 0x1060B7u
#define b_row_offset RAM8(b_row_offset_ADDRESS)
#define a_column_offset_ADDRESS 0x1060B8u
#define a_column_offset RAM8(a_column_offset_ADDRESS)
#define b_column_offset_ADDRESS 0x1060B9u
#define b_column_offset RAM8(b_column_offset_ADDRESS)
#define a_row_flags_ADDRESS 0x1060BAu
#define a_row_flags RAM8(a_row_flags_ADDRESS)
#define a_column_flags_ADDRESS 0x1060BCu
#define a_column_flags RAM8(a_column_flags_ADDRESS)
#define strip_count_save_ADDRESS 0x1060BEu
#define strip_count_save RAM32(strip_count_save_ADDRESS)
#define strip_fill_save_ADDRESS 0x1060E2u
#define strip_fill_save RAM32(strip_fill_save_ADDRESS)
#define layer_a_palette_base_ADDRESS 0x1060E6u
#define layer_a_palette_base RAM32(layer_a_palette_base_ADDRESS)
#define layer_b_palette_base_ADDRESS 0x1060EAu
#define layer_b_palette_base RAM32(layer_b_palette_base_ADDRESS)
#define layer_a_tile_base_ADDRESS 0x1060EEu
#define layer_a_tile_base RAM32(layer_a_tile_base_ADDRESS)
#define layer_b_tile_base_ADDRESS 0x1060F2u
#define layer_b_tile_base RAM32(layer_b_tile_base_ADDRESS)
#define a_row_attribute_ADDRESS 0x1060F6u
#define a_row_attribute RAM8(a_row_attribute_ADDRESS)
#define b_row_attribute_ADDRESS 0x1060F7u
#define b_row_attribute RAM8(b_row_attribute_ADDRESS)
#define layer_a_wrap_one_ADDRESS 0x1060F8u
#define layer_a_wrap_one RAM8(layer_a_wrap_one_ADDRESS)
#define layer_a_wrap_two_ADDRESS 0x1060F9u
#define layer_a_wrap_two RAM8(layer_a_wrap_two_ADDRESS)
#define layer_a_wrap_three_ADDRESS 0x1060FAu
#define layer_a_wrap_three RAM8(layer_a_wrap_three_ADDRESS)
#define layer_a_wrap_four_ADDRESS 0x1060FBu
#define layer_a_wrap_four RAM8(layer_a_wrap_four_ADDRESS)
#define layer_b_wrap_one_ADDRESS 0x1060FCu
#define layer_b_wrap_one RAM8(layer_b_wrap_one_ADDRESS)
#define layer_b_wrap_two_ADDRESS 0x1060FDu
#define layer_b_wrap_two RAM8(layer_b_wrap_two_ADDRESS)
#define layer_b_wrap_three_ADDRESS 0x1060FEu
#define layer_b_wrap_three RAM8(layer_b_wrap_three_ADDRESS)
#define layer_b_wrap_four_ADDRESS 0x1060FFu
#define layer_b_wrap_four RAM8(layer_b_wrap_four_ADDRESS)
#define active_wrap_one_ADDRESS 0x106100u
#define active_wrap_one RAM8(active_wrap_one_ADDRESS)
#define active_wrap_two_ADDRESS 0x106101u
#define active_wrap_two RAM8(active_wrap_two_ADDRESS)
#define active_wrap_three_ADDRESS 0x106102u
#define active_wrap_three RAM8(active_wrap_three_ADDRESS)
#define active_wrap_four_ADDRESS 0x106103u
#define active_wrap_four RAM8(active_wrap_four_ADDRESS)
#define push_scroll_mode_ADDRESS 0x106104u
#define push_scroll_mode RAM8(push_scroll_mode_ADDRESS)
#define tile_fetch_step_ADDRESS 0x106106u
#define tile_fetch_step RAM16(tile_fetch_step_ADDRESS)
#define tile_fetch_offset_ADDRESS 0x106108u
#define tile_fetch_offset RAM16(tile_fetch_offset_ADDRESS)
#define layer_a_animated_tile_list_ADDRESS 0x10610Cu
#define layer_a_animated_tile_list RAM32(layer_a_animated_tile_list_ADDRESS)
#define layer_b_animated_tile_list_ADDRESS 0x106110u
#define layer_b_animated_tile_list RAM32(layer_b_animated_tile_list_ADDRESS)
#define layer_a_rate_step_ADDRESS 0x106114u
#define layer_a_rate_step RAM16S(layer_a_rate_step_ADDRESS)
#define layer_b_rate_step_ADDRESS 0x106116u
#define layer_b_rate_step RAM16S(layer_b_rate_step_ADDRESS)
#define layer_a_scroll_flags_ADDRESS 0x106118u
#define layer_a_scroll_flags RAM8(layer_a_scroll_flags_ADDRESS)
#define layer_b_scroll_flags_ADDRESS 0x106119u
#define layer_b_scroll_flags RAM8(layer_b_scroll_flags_ADDRESS)
#define layer_a_rate_target_ADDRESS 0x10611Au
#define layer_a_rate_target RAM16(layer_a_rate_target_ADDRESS)
#define layer_b_rate_target_ADDRESS 0x10611Cu
#define layer_b_rate_target RAM16(layer_b_rate_target_ADDRESS)
#define horse_dismount_request_ADDRESS 0x10611Eu
#define horse_dismount_request RAM8(horse_dismount_request_ADDRESS)
#define go_prompt_timer_ADDRESS 0x10611Fu
#define go_prompt_timer RAM8(go_prompt_timer_ADDRESS)
#define go_prompt_ready_ADDRESS 0x106120u
#define go_prompt_ready RAM8(go_prompt_ready_ADDRESS)
#define parallax_rows_one_ADDRESS 0x106121u
#define parallax_rows_one RAM8(parallax_rows_one_ADDRESS)
#define a_parallax_one_ADDRESS 0x106122u
#define a_parallax_one RAM32(a_parallax_one_ADDRESS)
#define b_parallax_one_ADDRESS 0x106126u
#define b_parallax_one RAM32(b_parallax_one_ADDRESS)
#define a_parallax_divisor_one_ADDRESS 0x10612Au
#define a_parallax_divisor_one RAM16(a_parallax_divisor_one_ADDRESS)
#define a_parallax_divisor_two_ADDRESS 0x10612Cu
#define a_parallax_divisor_two RAM16(a_parallax_divisor_two_ADDRESS)
#define b_parallax_divisor_one_ADDRESS 0x10612Eu
#define b_parallax_divisor_one RAM16(b_parallax_divisor_one_ADDRESS)
#define b_parallax_divisor_two_ADDRESS 0x106130u
#define b_parallax_divisor_two RAM16(b_parallax_divisor_two_ADDRESS)
#define a_band_one_scroll_ADDRESS 0x106132u
#define a_band_one_scroll RAM32(a_band_one_scroll_ADDRESS)
#define a_band_one_delayed_ADDRESS 0x106136u
#define a_band_one_delayed RAM32(a_band_one_delayed_ADDRESS)
#define a_band_one_delayed_more_ADDRESS 0x10613Au
#define a_band_one_delayed_more RAM32(a_band_one_delayed_more_ADDRESS)
#define b_band_one_scroll_ADDRESS 0x10613Eu
#define b_band_one_scroll RAM32(b_band_one_scroll_ADDRESS)
#define b_band_one_delayed_ADDRESS 0x106142u
#define b_band_one_delayed RAM32(b_band_one_delayed_ADDRESS)
#define b_band_one_delayed_more_ADDRESS 0x106146u
#define b_band_one_delayed_more RAM32(b_band_one_delayed_more_ADDRESS)
#define shake_offset_a_ADDRESS 0x10614Au
#define shake_offset_a RAM16(shake_offset_a_ADDRESS)
#define shake_offset_b_ADDRESS 0x10614Eu
#define shake_offset_b RAM16(shake_offset_b_ADDRESS)
#define shake_step_a_ADDRESS 0x106150u
#define shake_step_a RAM32(shake_step_a_ADDRESS)
#define shake_step_b_ADDRESS 0x106154u
#define shake_step_b RAM16(shake_step_b_ADDRESS)
#define go_prompt_count_ADDRESS 0x106156u
#define go_prompt_count RAM8(go_prompt_count_ADDRESS)
#define boss_encounter_state_ADDRESS 0x106157u
#define boss_encounter_state RAM8(boss_encounter_state_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define shared_object_ADDRESS 0x10615Cu
#define shared_object RAM32(shared_object_ADDRESS)
#define tile_fetch_line_ADDRESS 0x106160u
#define tile_fetch_line RAM16(tile_fetch_line_ADDRESS)
#define shake_step_timer_ADDRESS 0x106162u
#define shake_step_timer RAM8(shake_step_timer_ADDRESS)
#define parallax_rows_two_ADDRESS 0x106163u
#define parallax_rows_two RAM8(parallax_rows_two_ADDRESS)
#define a_parallax_two_ADDRESS 0x106164u
#define a_parallax_two RAM32(a_parallax_two_ADDRESS)
#define b_parallax_two_ADDRESS 0x106168u
#define b_parallax_two RAM32(b_parallax_two_ADDRESS)
#define a_band_two_scroll_ADDRESS 0x10616Cu
#define a_band_two_scroll RAM32(a_band_two_scroll_ADDRESS)
#define a_band_two_delayed_ADDRESS 0x106170u
#define a_band_two_delayed RAM32(a_band_two_delayed_ADDRESS)
#define a_band_two_delayed_more_ADDRESS 0x106174u
#define a_band_two_delayed_more RAM32(a_band_two_delayed_more_ADDRESS)
#define b_band_two_scroll_ADDRESS 0x106178u
#define b_band_two_scroll RAM32(b_band_two_scroll_ADDRESS)
#define b_band_two_delayed_ADDRESS 0x10617Cu
#define b_band_two_delayed RAM32(b_band_two_delayed_ADDRESS)
#define b_band_two_delayed_more_ADDRESS 0x106180u
#define b_band_two_delayed_more RAM32(b_band_two_delayed_more_ADDRESS)
#define shake_phase_ADDRESS 0x106184u
#define shake_phase RAM8(shake_phase_ADDRESS)
#define boss_helper_count_ADDRESS 0x106185u
#define boss_helper_count RAM8(boss_helper_count_ADDRESS)
#define layer_a_base_y_ADDRESS 0x106186u
#define layer_a_base_y RAM32(layer_a_base_y_ADDRESS)
#define layer_b_base_y_ADDRESS 0x10618Au
#define layer_b_base_y RAM32(layer_b_base_y_ADDRESS)
#define layer_a_step_x_ADDRESS 0x10618Eu
#define layer_a_step_x RAM16S(layer_a_step_x_ADDRESS)
#define layer_b_step_x_ADDRESS 0x106190u
#define layer_b_step_x RAM16S(layer_b_step_x_ADDRESS)
#define layer_a_step_y_ADDRESS 0x106192u
#define layer_a_step_y RAM16S(layer_a_step_y_ADDRESS)
#define layer_b_step_y_ADDRESS 0x106194u
#define layer_b_step_y RAM16S(layer_b_step_y_ADDRESS)
#define next_scroll_direction_ADDRESS 0x106196u
#define next_scroll_direction RAM8(next_scroll_direction_ADDRESS)
#define next_camera_control_ADDRESS 0x106197u
#define next_camera_control RAM8(next_camera_control_ADDRESS)
#define screen_command_a_ADDRESS 0x106198u
#define screen_command_a RAM8(screen_command_a_ADDRESS)
#define screen_command_b_ADDRESS 0x106199u
#define screen_command_b RAM8(screen_command_b_ADDRESS)
#define screen_command_arg_a_ADDRESS 0x10619Au
#define screen_command_arg_a RAM8(screen_command_arg_a_ADDRESS)
#define screen_command_arg_b_ADDRESS 0x10619Bu
#define screen_command_arg_b RAM8(screen_command_arg_b_ADDRESS)
#define camera_stop_pending_ADDRESS 0x10619Cu
#define camera_stop_pending RAM8(camera_stop_pending_ADDRESS)
#define shake_timer_ADDRESS 0x10619Du
#define shake_timer RAM8(shake_timer_ADDRESS)
#define scene_spare_word_ADDRESS 0x10619Eu
#define scene_spare_word RAM16(scene_spare_word_ADDRESS)
#define parallax_divisor_step_ADDRESS 0x1061A0u
#define parallax_divisor_step RAM16(parallax_divisor_step_ADDRESS)
#define rider_wave_lock_ADDRESS 0x1061A2u
#define rider_wave_lock RAM8(rider_wave_lock_ADDRESS)
#define test_menu_cursor_ADDRESS 0x1061A3u
#define test_menu_cursor RAM8(test_menu_cursor_ADDRESS)
#define test_pressed_inputs_ADDRESS 0x1061A4u
#define test_pressed_inputs RAM8(test_pressed_inputs_ADDRESS)
#define test_item_cursor_ADDRESS 0x1061A5u
#define test_item_cursor RAM8(test_item_cursor_ADDRESS)
#define sound_test_mode_ADDRESS 0x1061A6u
#define sound_test_mode RAM8(sound_test_mode_ADDRESS)
#define sound_test_sent_ADDRESS 0x1061A7u
#define sound_test_sent RAM8(sound_test_sent_ADDRESS)
#define sound_test_code_ADDRESS 0x1061A8u
#define sound_test_code RAM8(sound_test_code_ADDRESS)
#define sound_test_repeat_ADDRESS 0x1061A9u
#define sound_test_repeat RAM8(sound_test_repeat_ADDRESS)
#define carried_part_flags_ADDRESS 0x1061AAu
#define carried_part_flags RAM8(carried_part_flags_ADDRESS)
#define screen_fill_done_ADDRESS 0x1061ABu
#define screen_fill_done RAM8(screen_fill_done_ADDRESS)
#define bonus_stage_timer_ADDRESS 0x1061ACu
#define bonus_stage_timer RAM16S(bonus_stage_timer_ADDRESS)
#define boss_objects_ADDRESS 0x1061C0u
#define boss_objects(index) RAM32(boss_objects_ADDRESS + (index) * 4u)
#define animated_tile_slots_ADDRESS 0x1061D8u
#define animated_tile_slots RAM8(animated_tile_slots_ADDRESS)
#define settings_write_status_ADDRESS 0x106200u
#define settings_write_status RAM8(settings_write_status_ADDRESS)
#define settings_write_wait_ADDRESS 0x106201u
#define settings_write_wait RAM8(settings_write_wait_ADDRESS)
#define settings_changed_ADDRESS 0x106202u
#define settings_changed RAM8(settings_changed_ADDRESS)
#define sound_wave_block_ADDRESS 0x106400u
#define sound_wave_block(index) RAM8(sound_wave_block_ADDRESS + (index))
#define start_coins_extra_ADDRESS 0x106401u
#define start_coins_extra RAM8(start_coins_extra_ADDRESS)
#define coin_a_coins_ADDRESS 0x106402u
#define coin_a_coins RAM8(coin_a_coins_ADDRESS)
#define coin_a_credits_ADDRESS 0x106403u
#define coin_a_credits RAM8(coin_a_credits_ADDRESS)
#define coin_b_coins_ADDRESS 0x106404u
#define coin_b_coins RAM8(coin_b_coins_ADDRESS)
#define coin_b_credits_ADDRESS 0x106405u
#define coin_b_credits RAM8(coin_b_credits_ADDRESS)
#define coin_slots_linked_ADDRESS 0x106406u
#define coin_slots_linked RAM8(coin_slots_linked_ADDRESS)
#define coin_a_setting_ADDRESS 0x106407u
#define coin_a_setting RAM8(coin_a_setting_ADDRESS)
#define coin_b_setting_ADDRESS 0x106408u
#define coin_b_setting RAM8(coin_b_setting_ADDRESS)
#define coin_settings_tail_ADDRESS 0x10640Cu
#define coin_settings_tail RAM32(coin_settings_tail_ADDRESS)
#define option_zero_value_ADDRESS 0x106410u
#define option_zero_value RAM8(option_zero_value_ADDRESS)
#define option_six_switch_ADDRESS 0x106411u
#define option_six_switch RAM8(option_six_switch_ADDRESS)
#define option_three_value_ADDRESS 0x106412u
#define option_three_value RAM8(option_three_value_ADDRESS)
#define difficulty_setting_ADDRESS 0x106413u
#define difficulty_setting RAM8(difficulty_setting_ADDRESS)
#define option_five_switch_ADDRESS 0x106414u
#define option_five_switch RAM8(option_five_switch_ADDRESS)
#define first_extend_score_ADDRESS 0x106416u
#define first_extend_score RAM32(first_extend_score_ADDRESS)
#define next_extend_score_ADDRESS 0x10641Au
#define next_extend_score RAM32(next_extend_score_ADDRESS)
#define option_four_switch_ADDRESS 0x10641Eu
#define option_four_switch RAM8(option_four_switch_ADDRESS)
#define option_three_extra_ADDRESS 0x10641Fu
#define option_three_extra RAM8(option_three_extra_ADDRESS)
#define option_eight_switch_ADDRESS 0x106420u
#define option_eight_switch RAM8(option_eight_switch_ADDRESS)
#define option_seven_switch_ADDRESS 0x106421u
#define option_seven_switch RAM8(option_seven_switch_ADDRESS)
#define extend_setting_ADDRESS 0x106422u
#define extend_setting RAM8(extend_setting_ADDRESS)
#define option_three_choice_ADDRESS 0x106423u
#define option_three_choice RAM8(option_three_choice_ADDRESS)
#define settings_tail_one_ADDRESS 0x106424u
#define settings_tail_one RAM32(settings_tail_one_ADDRESS)
#define settings_tail_two_ADDRESS 0x106428u
#define settings_tail_two RAM32(settings_tail_two_ADDRESS)
#define settings_tail_three_ADDRESS 0x10642Cu
#define settings_tail_three RAM32(settings_tail_three_ADDRESS)
#define input_log_p1_ADDRESS 0x107000u
#define input_log_p1 RAM32(input_log_p1_ADDRESS)
#define input_log_p2_ADDRESS 0x107400u
#define input_log_p2 RAM32(input_log_p2_ADDRESS)
#define input_log_p3_ADDRESS 0x107800u
#define input_log_p3 RAM32(input_log_p3_ADDRESS)
#define input_log_p4_ADDRESS 0x107C00u
#define input_log_p4 RAM32(input_log_p4_ADDRESS)

/* work RAM as one family of functions uses it */
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define shared_object_ADDRESS 0x10615Cu
#define shared_object RAM32(shared_object_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define shared_object_ADDRESS 0x10615Cu
#define shared_object RAM32(shared_object_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define shared_object_ADDRESS 0x10615Cu
#define shared_object RAM32(shared_object_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define shared_object_ADDRESS 0x10615Cu
#define shared_object RAM32(shared_object_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define shared_object_ADDRESS 0x10615Cu
#define shared_object RAM32(shared_object_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)
#define shared_object_ADDRESS 0x10615Cu
#define shared_object RAM32(shared_object_ADDRESS)
#define featured_object_ADDRESS 0x106158u
#define featured_object RAM32(featured_object_ADDRESS)

/* the program's data the code reads by name, which the game loads from its assets */
#define code_table_00158e_ADDRESS 0x00158Eu
extern const void *code_table_00158e_data;
#define code_table_00158e ((const uint32_t *)code_table_00158e_data)
#define eeprom_signature_entries_ADDRESS 0x001DC6u
extern const void *eeprom_signature_entries_data;
#define eeprom_signature_entries (*(const uint8_t *)eeprom_signature_entries_data)
#define eeprom_signature_bytes_ADDRESS 0x001DC7u
extern const void *eeprom_signature_bytes_data;
#define eeprom_signature_bytes ((const uint8_t *)eeprom_signature_bytes_data)
#define star_scale_x_steps_ADDRESS 0x003012u
extern const void *star_scale_x_steps_data;
#define star_scale_x_steps ((const uint16_t *)star_scale_x_steps_data)
#define star_scale_y_steps_ADDRESS 0x003042u
extern const void *star_scale_y_steps_data;
#define star_scale_y_steps ((const uint16_t *)star_scale_y_steps_data)
#define demos_ADDRESS 0x00324Au
extern const void *demos_data;
#define demos ((const uint32_t *)demos_data)
#define demo_inputs_ADDRESS 0x003266u
extern const void *demo_inputs_data;
#define demo_inputs ((const uint32_t *)demo_inputs_data)
#define demo_input_stream_pointers_ADDRESS 0x00326Au
extern const void *demo_input_stream_pointers_data;
#define demo_input_stream_pointers ((const uint32_t *)demo_input_stream_pointers_data)
#define player_credits_addresses_ADDRESS 0x004834u
extern const void *player_credits_addresses_data;
#define player_credits_addresses ((const uint32_t *)player_credits_addresses_data)
#define code_table_004844_ADDRESS 0x004844u
extern const void *code_table_004844_data;
#define code_table_004844 ((const uint32_t *)code_table_004844_data)
#define player_join_text_tile_addresses_ADDRESS 0x0049E8u
extern const void *player_join_text_tile_addresses_data;
#define player_join_text_tile_addresses ((const uint32_t *)player_join_text_tile_addresses_data)
#define area_bytes_004cf4_ADDRESS 0x004CF4u
extern const void *area_bytes_004cf4_data;
#define area_bytes_004cf4 ((const uint8_t *)area_bytes_004cf4_data)
#define sprite_list_table_004cfc_ADDRESS 0x004CFCu
extern const void *sprite_list_table_004cfc_data;
#define sprite_list_table_004cfc ((const uint32_t *)sprite_list_table_004cfc_data)
#define bounty_winner_player_text_index_ADDRESS 0x0054E4u
extern const void *bounty_winner_player_text_index_data;
#define bounty_winner_player_text_index ((const uint8_t *)bounty_winner_player_text_index_data)
#define tally_player_texts_ADDRESS 0x0054F4u
extern const void *tally_player_texts_data;
#define tally_player_texts ((const uint32_t *)tally_player_texts_data)
#define bounty_winner_name_record_offset_ADDRESS 0x00552Cu
extern const void *bounty_winner_name_record_offset_data;
#define bounty_winner_name_record_offset ((const uint32_t *)bounty_winner_name_record_offset_data)
#define tally_name_texts_ADDRESS 0x00553Cu
extern const void *tally_name_texts_data;
#define tally_name_texts ((const uint32_t *)tally_name_texts_data)
#define tally_reward_texts_ADDRESS 0x00558Cu
extern const void *tally_reward_texts_data;
#define tally_reward_texts ((const uint32_t *)tally_reward_texts_data)
#define bounty_stage_reward_codes_ADDRESS 0x005720u
extern const void *bounty_stage_reward_codes_data;
#define bounty_stage_reward_codes ((const uint8_t *)bounty_stage_reward_codes_data)
#define bonus_hits_1up_text_ADDRESS 0x006DDCu
extern const void *bonus_hits_1up_text_data;
#define bonus_hits_1up_text (*(const uint32_t *)bonus_hits_1up_text_data)
#define bonus_hits_p1_text_priority_ADDRESS 0x006DE0u
extern const void *bonus_hits_p1_text_priority_data;
#define bonus_hits_p1_text_priority ((const uint8_t *)bonus_hits_p1_text_priority_data)
#define bonus_hits_2up_text_ADDRESS 0x006DEAu
extern const void *bonus_hits_2up_text_data;
#define bonus_hits_2up_text (*(const uint32_t *)bonus_hits_2up_text_data)
#define bonus_hits_p2_text_priority_ADDRESS 0x006DEEu
extern const void *bonus_hits_p2_text_priority_data;
#define bonus_hits_p2_text_priority ((const uint8_t *)bonus_hits_p2_text_priority_data)
#define bonus_hits_3up_text_ADDRESS 0x006DF8u
extern const void *bonus_hits_3up_text_data;
#define bonus_hits_3up_text (*(const uint32_t *)bonus_hits_3up_text_data)
#define bonus_hits_p3_text_priority_ADDRESS 0x006DFCu
extern const void *bonus_hits_p3_text_priority_data;
#define bonus_hits_p3_text_priority ((const uint8_t *)bonus_hits_p3_text_priority_data)
#define bonus_hits_4up_text_ADDRESS 0x006E06u
extern const void *bonus_hits_4up_text_data;
#define bonus_hits_4up_text (*(const uint32_t *)bonus_hits_4up_text_data)
#define bonus_hits_p4_text_priority_ADDRESS 0x006E0Au
extern const void *bonus_hits_p4_text_priority_data;
#define bonus_hits_p4_text_priority ((const uint8_t *)bonus_hits_p4_text_priority_data)
#define appear_position_tables_ADDRESS 0x0076F4u
extern const void *appear_position_tables_data;
#define appear_position_tables ((const uint32_t *)appear_position_tables_data)
#define object_appear_position_index_ADDRESS 0x0077CEu
extern const void *object_appear_position_index_data;
#define object_appear_position_index ((const uint8_t *)object_appear_position_index_data)
#define bonus_hit_counters_ADDRESS 0x0078C6u
extern const void *bonus_hit_counters_data;
#define bonus_hit_counters ((const uint32_t *)bonus_hit_counters_data)
#define object_by_status_ADDRESS 0x0078D6u
extern const void *object_by_status_data;
#define object_by_status ((const uint32_t *)object_by_status_data)
#define object_transition_scale_by_index_ADDRESS 0x0078E6u
extern const void *object_transition_scale_by_index_data;
#define object_transition_scale_by_index ((const uint8_t *)object_transition_scale_by_index_data)
#define object_transition_x_by_angle_ADDRESS 0x0078ECu
extern const void *object_transition_x_by_angle_data;
#define object_transition_x_by_angle ((const uint16_t *)object_transition_x_by_angle_data)
#define transition_object_y_by_angle_ADDRESS 0x0078EEu
extern const void *transition_object_y_by_angle_data;
#define transition_object_y_by_angle ((const uint16_t *)transition_object_y_by_angle_data)
#define transition_position_tables_ADDRESS 0x0079A8u
extern const void *transition_position_tables_data;
#define transition_position_tables ((const uint32_t *)transition_position_tables_data)
#define horse_rider_colour_by_target_angle_ADDRESS 0x007B42u
extern const void *horse_rider_colour_by_target_angle_data;
#define horse_rider_colour_by_target_angle ((const uint8_t *)horse_rider_colour_by_target_angle_data)
#define horse_rider_colour_bits_by_angle_ADDRESS 0x007B46u
extern const void *horse_rider_colour_bits_by_angle_data;
#define horse_rider_colour_bits_by_angle ((const uint8_t *)horse_rider_colour_bits_by_angle_data)
#define horse_rider_draw_order_by_angle_ADDRESS 0x007B4Eu
extern const void *horse_rider_draw_order_by_angle_data;
#define horse_rider_draw_order_by_angle ((const uint8_t *)horse_rider_draw_order_by_angle_data)
#define horse_rider_status_by_angle_ADDRESS 0x007B56u
extern const void *horse_rider_status_by_angle_data;
#define horse_rider_status_by_angle ((const uint8_t *)horse_rider_status_by_angle_data)
#define horse_rider_scale_by_status_ADDRESS 0x007B5Eu
extern const void *horse_rider_scale_by_status_data;
#define horse_rider_scale_by_status ((const uint8_t *)horse_rider_scale_by_status_data)
#define horse_rider_y_speed_by_angle_ADDRESS 0x007B64u
extern const void *horse_rider_y_speed_by_angle_data;
#define horse_rider_y_speed_by_angle ((const uint16_t *)horse_rider_y_speed_by_angle_data)
#define horse_rider_x_by_angle_ADDRESS 0x007B74u
extern const void *horse_rider_x_by_angle_data;
#define horse_rider_x_by_angle ((const uint16_t *)horse_rider_x_by_angle_data)
#define horse_rider_start_y_by_angle_ADDRESS 0x007B76u
extern const void *horse_rider_start_y_by_angle_data;
#define horse_rider_start_y_by_angle ((const uint16_t *)horse_rider_start_y_by_angle_data)
#define horse_rider_phase_timers_by_angle_ADDRESS 0x007BD4u
extern const void *horse_rider_phase_timers_by_angle_data;
#define horse_rider_phase_timers_by_angle ((const uint8_t *)horse_rider_phase_timers_by_angle_data)
#define boss_score_places_ADDRESS 0x007CEAu
extern const void *boss_score_places_data;
#define boss_score_places ((const uint32_t *)boss_score_places_data)
#define code_table_0087a6_ADDRESS 0x0087A6u
extern const void *code_table_0087a6_data;
#define code_table_0087a6 ((const uint32_t *)code_table_0087a6_data)
#define rom_test_texts_7_ADDRESS 0x008FB4u
extern const void *rom_test_texts_7_data;
#define rom_test_texts_7 (*(const uint32_t *)rom_test_texts_7_data)
#define first_extend_line_tile_position_ADDRESS 0x008FD4u
extern const void *first_extend_line_tile_position_data;
#define first_extend_line_tile_position ((const uint32_t *)first_extend_line_tile_position_data)
#define font_table_0090e4_ADDRESS 0x0090E4u
extern const void *font_table_0090e4_data;
#define font_table_0090e4 ((const uint32_t *)font_table_0090e4_data)
#define text_colour_pairs_ADDRESS 0x009858u
extern const void *text_colour_pairs_data;
#define text_colour_pairs ((const uint8_t *)text_colour_pairs_data)
#define char_group_background_fill_bytes_ADDRESS 0x009859u
extern const void *char_group_background_fill_bytes_data;
#define char_group_background_fill_bytes ((const uint8_t *)char_group_background_fill_bytes_data)
#define continue_panel_tile_addresses_ADDRESS 0x009940u
extern const void *continue_panel_tile_addresses_data;
#define continue_panel_tile_addresses ((const uint32_t *)continue_panel_tile_addresses_data)
#define big_digit_tile_codes_ADDRESS 0x00995Au
extern const void *big_digit_tile_codes_data;
#define big_digit_tile_codes ((const uint8_t *)big_digit_tile_codes_data)
#define game_texts_ADDRESS 0x00999Au
extern const void *game_texts_data;
#define game_texts ((const uint32_t *)game_texts_data)
#define score_points_bcd_amounts_ADDRESS 0x009B8Eu
extern const void *score_points_bcd_amounts_data;
#define score_points_bcd_amounts ((const uint32_t *)score_points_bcd_amounts_data)
#define rom_test_texts_ADDRESS 0x009C0Au
extern const void *rom_test_texts_data;
#define rom_test_texts ((const uint32_t *)rom_test_texts_data)
#define rom_test_texts_0_ADDRESS 0x009C4Au
extern const void *rom_test_texts_0_data;
#define rom_test_texts_0 (*(const uint32_t *)rom_test_texts_0_data)
#define stage_texts_ADDRESS 0x009D74u
extern const void *stage_texts_data;
#define stage_texts ((const uint32_t *)stage_texts_data)
#define stage_texts_2_ADDRESS 0x009E22u
extern const void *stage_texts_2_data;
#define stage_texts_2 (*(const uint32_t *)stage_texts_2_data)
#define stage_header_text_attribute_ADDRESS 0x009E26u
extern const void *stage_header_text_attribute_data;
#define stage_header_text_attribute ((const uint8_t *)stage_header_text_attribute_data)
#define stage_texts_33_ADDRESS 0x009F94u
extern const void *stage_texts_33_data;
#define stage_texts_33 ((const uint32_t *)stage_texts_33_data)
#define p1_rank_label_tile_position_ADDRESS 0x00A768u
extern const void *p1_rank_label_tile_position_data;
#define p1_rank_label_tile_position (*(const uint32_t *)p1_rank_label_tile_position_data)
#define p2_rank_label_tile_position_ADDRESS 0x00A76Cu
extern const void *p2_rank_label_tile_position_data;
#define p2_rank_label_tile_position (*(const uint32_t *)p2_rank_label_tile_position_data)
#define p3_rank_label_tile_position_ADDRESS 0x00A770u
extern const void *p3_rank_label_tile_position_data;
#define p3_rank_label_tile_position (*(const uint32_t *)p3_rank_label_tile_position_data)
#define p4_rank_label_tile_position_ADDRESS 0x00A774u
extern const void *p4_rank_label_tile_position_data;
#define p4_rank_label_tile_position (*(const uint32_t *)p4_rank_label_tile_position_data)
#define ranking_texts_ADDRESS 0x00A778u
extern const void *ranking_texts_data;
#define ranking_texts ((const uint32_t *)ranking_texts_data)
#define p1_score_display_tile_position_ADDRESS 0x00A7DCu
extern const void *p1_score_display_tile_position_data;
#define p1_score_display_tile_position (*(const uint32_t *)p1_score_display_tile_position_data)
#define p2_score_display_tile_position_ADDRESS 0x00A7E0u
extern const void *p2_score_display_tile_position_data;
#define p2_score_display_tile_position (*(const uint32_t *)p2_score_display_tile_position_data)
#define p3_score_display_tile_position_ADDRESS 0x00A7E4u
extern const void *p3_score_display_tile_position_data;
#define p3_score_display_tile_position (*(const uint32_t *)p3_score_display_tile_position_data)
#define p4_score_display_tile_position_ADDRESS 0x00A7E8u
extern const void *p4_score_display_tile_position_data;
#define p4_score_display_tile_position (*(const uint32_t *)p4_score_display_tile_position_data)
#define initials_accept_sound_by_player_ADDRESS 0x00AA52u
extern const void *initials_accept_sound_by_player_data;
#define initials_accept_sound_by_player ((const uint16_t *)initials_accept_sound_by_player_data)
#define initials_countdown_display_tile_position_ADDRESS 0x00AA68u
extern const void *initials_countdown_display_tile_position_data;
#define initials_countdown_display_tile_position (*(const uint32_t *)initials_countdown_display_tile_position_data)
#define p1_initials_display_tile_position_ADDRESS 0x00AA6Cu
extern const void *p1_initials_display_tile_position_data;
#define p1_initials_display_tile_position (*(const uint32_t *)p1_initials_display_tile_position_data)
#define p2_initials_display_tile_position_ADDRESS 0x00AA70u
extern const void *p2_initials_display_tile_position_data;
#define p2_initials_display_tile_position (*(const uint32_t *)p2_initials_display_tile_position_data)
#define p3_initials_display_tile_position_ADDRESS 0x00AA74u
extern const void *p3_initials_display_tile_position_data;
#define p3_initials_display_tile_position (*(const uint32_t *)p3_initials_display_tile_position_data)
#define p4_initials_display_tile_position_ADDRESS 0x00AA78u
extern const void *p4_initials_display_tile_position_data;
#define p4_initials_display_tile_position (*(const uint32_t *)p4_initials_display_tile_position_data)
#define initials_letter_font_map_ADDRESS 0x00AA7Cu
extern const void *initials_letter_font_map_data;
#define initials_letter_font_map ((const uint8_t *)initials_letter_font_map_data)
#define default_best_high_score_ADDRESS 0x00AC80u
extern const void *default_best_high_score_data;
#define default_best_high_score ((const uint32_t *)default_best_high_score_data)
#define high_score_texts_ADDRESS 0x00AF0Au
extern const void *high_score_texts_data;
#define high_score_texts ((const uint32_t *)high_score_texts_data)
#define colour_editor_palette_field_position_ADDRESS 0x00B8B2u
extern const void *colour_editor_palette_field_position_data;
#define colour_editor_palette_field_position (*(const uint32_t *)colour_editor_palette_field_position_data)
#define colour_editor_entry_field_position_ADDRESS 0x00B8B6u
extern const void *colour_editor_entry_field_position_data;
#define colour_editor_entry_field_position (*(const uint32_t *)colour_editor_entry_field_position_data)
#define colour_editor_red_field_position_ADDRESS 0x00B8BAu
extern const void *colour_editor_red_field_position_data;
#define colour_editor_red_field_position (*(const uint32_t *)colour_editor_red_field_position_data)
#define colour_editor_green_field_position_ADDRESS 0x00B8BEu
extern const void *colour_editor_green_field_position_data;
#define colour_editor_green_field_position (*(const uint32_t *)colour_editor_green_field_position_data)
#define colour_editor_blue_field_position_ADDRESS 0x00B8C2u
extern const void *colour_editor_blue_field_position_data;
#define colour_editor_blue_field_position (*(const uint32_t *)colour_editor_blue_field_position_data)
#define colour_editor_test_label_ADDRESS 0x00B8C6u
extern const void *colour_editor_test_label_data;
#define colour_editor_test_label (*(const uint32_t *)colour_editor_test_label_data)
#define sprite_editor_index_field_position_ADDRESS 0x00C2B8u
extern const void *sprite_editor_index_field_position_data;
#define sprite_editor_index_field_position (*(const uint32_t *)sprite_editor_index_field_position_data)
#define sprite_editor_priority_field_position_ADDRESS 0x00C2BCu
extern const void *sprite_editor_priority_field_position_data;
#define sprite_editor_priority_field_position (*(const uint32_t *)sprite_editor_priority_field_position_data)
#define sprite_editor_attributes_field_position_ADDRESS 0x00C2C0u
extern const void *sprite_editor_attributes_field_position_data;
#define sprite_editor_attributes_field_position (*(const uint32_t *)sprite_editor_attributes_field_position_data)
#define sprite_editor_code_field_position_ADDRESS 0x00C2C4u
extern const void *sprite_editor_code_field_position_data;
#define sprite_editor_code_field_position (*(const uint32_t *)sprite_editor_code_field_position_data)
#define sprite_editor_colour_field_position_ADDRESS 0x00C2C8u
extern const void *sprite_editor_colour_field_position_data;
#define sprite_editor_colour_field_position (*(const uint32_t *)sprite_editor_colour_field_position_data)
#define sprite_editor_x_field_position_ADDRESS 0x00C2CCu
extern const void *sprite_editor_x_field_position_data;
#define sprite_editor_x_field_position (*(const uint32_t *)sprite_editor_x_field_position_data)
#define sprite_editor_y_field_position_ADDRESS 0x00C2D0u
extern const void *sprite_editor_y_field_position_data;
#define sprite_editor_y_field_position (*(const uint32_t *)sprite_editor_y_field_position_data)
#define sprite_editor_zoom_y_field_position_ADDRESS 0x00C2D4u
extern const void *sprite_editor_zoom_y_field_position_data;
#define sprite_editor_zoom_y_field_position (*(const uint32_t *)sprite_editor_zoom_y_field_position_data)
#define sprite_editor_zoom_x_field_position_ADDRESS 0x00C2D8u
extern const void *sprite_editor_zoom_x_field_position_data;
#define sprite_editor_zoom_x_field_position (*(const uint32_t *)sprite_editor_zoom_x_field_position_data)
#define sprite_editor_effect_field_position_ADDRESS 0x00C2DCu
extern const void *sprite_editor_effect_field_position_data;
#define sprite_editor_effect_field_position (*(const uint32_t *)sprite_editor_effect_field_position_data)
#define sprite_editor_code_step_field_position_ADDRESS 0x00C2E0u
extern const void *sprite_editor_code_step_field_position_data;
#define sprite_editor_code_step_field_position (*(const uint32_t *)sprite_editor_code_step_field_position_data)
#define tile_row_base_offsets_ADDRESS 0x00C6C4u
extern const void *tile_row_base_offsets_data;
#define tile_row_base_offsets ((const uint32_t *)tile_row_base_offsets_data)
#define countdown_digit_vram_base_ADDRESS 0x00CA54u
extern const void *countdown_digit_vram_base_data;
#define countdown_digit_vram_base (*(const uint32_t *)countdown_digit_vram_base_data)
#define palette_banks_00ce52_ADDRESS 0x00CE52u
extern const void *palette_banks_00ce52_data;
#define palette_banks_00ce52 ((const uint32_t *)palette_banks_00ce52_data)
#define palette_step_bits_00d000_ADDRESS 0x00D000u
extern const void *palette_step_bits_00d000_data;
#define palette_step_bits_00d000 ((const uint16_t *)palette_step_bits_00d000_data)
#define palette_step_bits_00d046_ADDRESS 0x00D046u
extern const void *palette_step_bits_00d046_data;
#define palette_step_bits_00d046 ((const uint16_t *)palette_step_bits_00d046_data)
#define palette_table_00d16a_ADDRESS 0x00D16Au
extern const void *palette_table_00d16a_data;
#define palette_table_00d16a ((const uint32_t *)palette_table_00d16a_data)
#define palette_table_00d18a_ADDRESS 0x00D18Au
extern const void *palette_table_00d18a_data;
#define palette_table_00d18a ((const uint32_t *)palette_table_00d18a_data)
#define palette_table_00d3c2_ADDRESS 0x00D3C2u
extern const void *palette_table_00d3c2_data;
#define palette_table_00d3c2 ((const uint32_t *)palette_table_00d3c2_data)
#define palette_table_00d8e2_ADDRESS 0x00D8E2u
extern const void *palette_table_00d8e2_data;
#define palette_table_00d8e2 ((const uint32_t *)palette_table_00d8e2_data)
#define rank_bases_ADDRESS 0x011D8Cu
extern const void *rank_bases_data;
#define rank_bases ((const uint8_t *)rank_bases_data)
#define rank_steps_ADDRESS 0x011D94u
extern const void *rank_steps_data;
#define rank_steps ((const uint32_t *)rank_steps_data)
#define area_bytes_012fbc_ADDRESS 0x012FBCu
extern const void *area_bytes_012fbc_data;
#define area_bytes_012fbc ((const uint8_t *)area_bytes_012fbc_data)
#define scale_table_ADDRESS 0x0134C0u
extern const void *scale_table_data;
#define scale_table ((const uint16_t *)scale_table_data)
#define code_table_013956_ADDRESS 0x013956u
extern const void *code_table_013956_data;
#define code_table_013956 ((const uint32_t *)code_table_013956_data)
#define object_slot_run_starts_ADDRESS 0x013FB4u
extern const void *object_slot_run_starts_data;
#define object_slot_run_starts ((const uint32_t *)object_slot_run_starts_data)
#define object_slot_run_ends_ADDRESS 0x013FB8u
extern const void *object_slot_run_ends_data;
#define object_slot_run_ends ((const uint32_t *)object_slot_run_ends_data)
#define damage_player_by_hit_mask_ADDRESS 0x014132u
extern const void *damage_player_by_hit_mask_data;
#define damage_player_by_hit_mask ((const uint8_t *)damage_player_by_hit_mask_data)
#define player_object_addresses_ADDRESS 0x0146ACu
extern const void *player_object_addresses_data;
#define player_object_addresses ((const uint32_t *)player_object_addresses_data)
#define angle_table_ADDRESS 0x0147FAu
extern const void *angle_table_data;
#define angle_table ((const uint8_t *)angle_table_data)
#define object_part_counts_ADDRESS 0x015128u
extern const void *object_part_counts_data;
#define object_part_counts ((const uint8_t *)object_part_counts_data)
#define wave_scripts_ADDRESS 0x015FECu
extern const void *wave_scripts_data;
#define wave_scripts ((const uint32_t *)wave_scripts_data)
#define code_table_0179ca_ADDRESS 0x0179CAu
extern const void *code_table_0179ca_data;
#define code_table_0179ca ((const uint32_t *)code_table_0179ca_data)
#define code_table_0179e8_ADDRESS 0x0179E8u
extern const void *code_table_0179e8_data;
#define code_table_0179e8 ((const uint32_t *)code_table_0179e8_data)
#define code_table_017aea_ADDRESS 0x017AEAu
extern const void *code_table_017aea_data;
#define code_table_017aea ((const uint32_t *)code_table_017aea_data)
#define code_table_017b24_ADDRESS 0x017B24u
extern const void *code_table_017b24_data;
#define code_table_017b24 ((const uint32_t *)code_table_017b24_data)
#define code_table_017c8c_ADDRESS 0x017C8Cu
extern const void *code_table_017c8c_data;
#define code_table_017c8c ((const uint32_t *)code_table_017c8c_data)
#define difficulty_level_font_pointers_ADDRESS 0x017ED0u
extern const void *difficulty_level_font_pointers_data;
#define difficulty_level_font_pointers ((const uint32_t *)difficulty_level_font_pointers_data)
#define test_mode_item_handlers_ADDRESS 0x01800Cu
extern const void *test_mode_item_handlers_data;
#define test_mode_item_handlers ((const uint32_t *)test_mode_item_handlers_data)
#define extend_setting_scores_ADDRESS 0x0180B4u
extern const void *extend_setting_scores_data;
#define extend_setting_scores ((const uint32_t *)extend_setting_scores_data)
#define first_extend_score_by_setting_ADDRESS 0x0180B8u
extern const void *first_extend_score_by_setting_data;
#define first_extend_score_by_setting ((const uint32_t *)first_extend_score_by_setting_data)
#define cabinet_type_option_values_ADDRESS 0x01814Cu
extern const void *cabinet_type_option_values_data;
#define cabinet_type_option_values ((const uint8_t *)cabinet_type_option_values_data)
#define fourth_option_extra_values_ADDRESS 0x01814Du
extern const void *fourth_option_extra_values_data;
#define fourth_option_extra_values ((const uint8_t *)fourth_option_extra_values_data)
#define code_table_01821c_ADDRESS 0x01821Cu
extern const void *code_table_01821c_data;
#define code_table_01821c ((const uint32_t *)code_table_01821c_data)
#define code_table_018686_ADDRESS 0x018686u
extern const void *code_table_018686_data;
#define code_table_018686 ((const uint32_t *)code_table_018686_data)
#define coin_setting_coins_credits_ADDRESS 0x01879Eu
extern const void *coin_setting_coins_credits_data;
#define coin_setting_coins_credits ((const uint16_t *)coin_setting_coins_credits_data)
#define code_table_018a58_ADDRESS 0x018A58u
extern const void *code_table_018a58_data;
#define code_table_018a58 ((const uint32_t *)code_table_018a58_data)
#define code_table_018aa6_ADDRESS 0x018AA6u
extern const void *code_table_018aa6_data;
#define code_table_018aa6 ((const uint32_t *)code_table_018aa6_data)
#define code_table_018ae2_ADDRESS 0x018AE2u
extern const void *code_table_018ae2_data;
#define code_table_018ae2 ((const uint32_t *)code_table_018ae2_data)
#define joystick_pattern_tile_addresses_ADDRESS 0x018C50u
extern const void *joystick_pattern_tile_addresses_data;
#define joystick_pattern_tile_addresses ((const uint32_t *)joystick_pattern_tile_addresses_data)
#define code_table_018e5a_ADDRESS 0x018E5Au
extern const void *code_table_018e5a_data;
#define code_table_018e5a ((const uint32_t *)code_table_018e5a_data)
#define code_table_018f50_ADDRESS 0x018F50u
extern const void *code_table_018f50_data;
#define code_table_018f50 ((const uint32_t *)code_table_018f50_data)
#define code_table_019384_ADDRESS 0x019384u
extern const void *code_table_019384_data;
#define code_table_019384 ((const uint32_t *)code_table_019384_data)
#define code_table_019394_ADDRESS 0x019394u
extern const void *code_table_019394_data;
#define code_table_019394 ((const uint32_t *)code_table_019394_data)
#define code_table_0193a4_ADDRESS 0x0193A4u
extern const void *code_table_0193a4_data;
#define code_table_0193a4 ((const uint32_t *)code_table_0193a4_data)
#define code_table_0193b4_ADDRESS 0x0193B4u
extern const void *code_table_0193b4_data;
#define code_table_0193b4 ((const uint32_t *)code_table_0193b4_data)
#define factory_defaults_last_word_ADDRESS 0x019AD0u
extern const void *factory_defaults_last_word_data;
#define factory_defaults_last_word (*(const uint8_t *)factory_defaults_last_word_data)
#define eeprom_image_checksum_last_byte_ADDRESS 0x019AD1u
extern const void *eeprom_image_checksum_last_byte_data;
#define eeprom_image_checksum_last_byte ((const uint8_t *)eeprom_image_checksum_last_byte_data)
#define text_block_pointers_ADDRESS 0x019AD2u
extern const void *text_block_pointers_data;
#define text_block_pointers ((const uint32_t *)text_block_pointers_data)
#define bit_masks_01e57a_ADDRESS 0x01E57Au
extern const void *bit_masks_01e57a_data;
#define bit_masks_01e57a ((const uint16_t *)bit_masks_01e57a_data)
#define player_slot_addresses_ADDRESS 0x01E910u
extern const void *player_slot_addresses_data;
#define player_slot_addresses ((const uint32_t *)player_slot_addresses_data)
#define blink_visibility_mask_ADDRESS 0x0203A2u
extern const void *blink_visibility_mask_data;
#define blink_visibility_mask ((const uint16_t *)blink_visibility_mask_data)
#define code_table_020f52_ADDRESS 0x020F52u
extern const void *code_table_020f52_data;
#define code_table_020f52 ((const uint32_t *)code_table_020f52_data)
#define boss_substep_by_player_count_ADDRESS 0x0210A0u
extern const void *boss_substep_by_player_count_data;
#define boss_substep_by_player_count ((const uint8_t *)boss_substep_by_player_count_data)
#define code_table_021a86_ADDRESS 0x021A86u
extern const void *code_table_021a86_data;
#define code_table_021a86 ((const uint32_t *)code_table_021a86_data)
#define code_table_0222be_ADDRESS 0x0222BEu
extern const void *code_table_0222be_data;
#define code_table_0222be ((const uint32_t *)code_table_0222be_data)
#define target_search_window_x_ADDRESS 0x0225A0u
extern const void *target_search_window_x_data;
#define target_search_window_x ((const uint16_t *)target_search_window_x_data)
#define target_search_window_offsets_ADDRESS 0x0225A2u
extern const void *target_search_window_offsets_data;
#define target_search_window_offsets ((const uint16_t *)target_search_window_offsets_data)
#define walk_countdown_by_difficulty_ADDRESS 0x02269Eu
extern const void *walk_countdown_by_difficulty_data;
#define walk_countdown_by_difficulty ((const uint8_t *)walk_countdown_by_difficulty_data)
#define enemy_walk_fall_probe_x_ADDRESS 0x02279Au
extern const void *enemy_walk_fall_probe_x_data;
#define enemy_walk_fall_probe_x (*(const uint16_t *)enemy_walk_fall_probe_x_data)
#define enemy_walk_fall_probe_offsets_ADDRESS 0x02279Cu
extern const void *enemy_walk_fall_probe_offsets_data;
#define enemy_walk_fall_probe_offsets ((const uint16_t *)enemy_walk_fall_probe_offsets_data)
#define dynamite_hit_countdown_tables_ADDRESS 0x022900u
extern const void *dynamite_hit_countdown_tables_data;
#define dynamite_hit_countdown_tables ((const uint32_t *)dynamite_hit_countdown_tables_data)
#define boss_wave_probe_x_ADDRESS 0x022A62u
extern const void *boss_wave_probe_x_data;
#define boss_wave_probe_x (*(const uint16_t *)boss_wave_probe_x_data)
#define boss_wave_probe_offsets_ADDRESS 0x022A64u
extern const void *boss_wave_probe_offsets_data;
#define boss_wave_probe_offsets ((const uint16_t *)boss_wave_probe_offsets_data)
#define code_table_023080_ADDRESS 0x023080u
extern const void *code_table_023080_data;
#define code_table_023080 ((const uint32_t *)code_table_023080_data)
#define enemy_aim_pattern_tables_ADDRESS 0x023282u
extern const void *enemy_aim_pattern_tables_data;
#define enemy_aim_pattern_tables ((const uint32_t *)enemy_aim_pattern_tables_data)
#define enemy_sprite_frame_pointers_ADDRESS 0x0232A2u
extern const void *enemy_sprite_frame_pointers_data;
#define enemy_sprite_frame_pointers ((const uint32_t *)enemy_sprite_frame_pointers_data)
#define enemy_aim_angle_lookup_ADDRESS 0x0232DEu
extern const void *enemy_aim_angle_lookup_data;
#define enemy_aim_angle_lookup ((const uint8_t *)enemy_aim_angle_lookup_data)
#define code_table_023352_ADDRESS 0x023352u
extern const void *code_table_023352_data;
#define code_table_023352 ((const uint32_t *)code_table_023352_data)
#define enemy_pattern_init_angles_ADDRESS 0x0234EEu
extern const void *enemy_pattern_init_angles_data;
#define enemy_pattern_init_angles ((const uint8_t *)enemy_pattern_init_angles_data)
#define scale_steps_0238d2_ADDRESS 0x0238D2u
extern const void *scale_steps_0238d2_data;
#define scale_steps_0238d2 ((const uint8_t *)scale_steps_0238d2_data)
#define pick_random_x_range_base_values_ADDRESS 0x0246C8u
extern const void *pick_random_x_range_base_values_data;
#define pick_random_x_range_base_values ((const uint16_t *)pick_random_x_range_base_values_data)
#define random_x_band_ends_ADDRESS 0x0246CAu
extern const void *random_x_band_ends_data;
#define random_x_band_ends ((const uint16_t *)random_x_band_ends_data)
#define palette_flash_colour_entries_ADDRESS 0x02711Cu
extern const void *palette_flash_colour_entries_data;
#define palette_flash_colour_entries ((const uint32_t *)palette_flash_colour_entries_data)
#define code_table_0276a6_ADDRESS 0x0276A6u
extern const void *code_table_0276a6_data;
#define code_table_0276a6 ((const uint32_t *)code_table_0276a6_data)
#define code_table_02794c_ADDRESS 0x02794Cu
extern const void *code_table_02794c_data;
#define code_table_02794c ((const uint32_t *)code_table_02794c_data)
#define code_table_02879c_ADDRESS 0x02879Cu
extern const void *code_table_02879c_data;
#define code_table_02879c ((const uint32_t *)code_table_02879c_data)
#define brother_spawn_delay_table_ADDRESS 0x02895Eu
extern const void *brother_spawn_delay_table_data;
#define brother_spawn_delay_table ((const uint8_t *)brother_spawn_delay_table_data)
#define code_table_0292ba_ADDRESS 0x0292BAu
extern const void *code_table_0292ba_data;
#define code_table_0292ba ((const uint32_t *)code_table_0292ba_data)
#define spawned_object_default_flags_ADDRESS 0x029990u
extern const void *spawned_object_default_flags_data;
#define spawned_object_default_flags (*(const uint16_t *)spawned_object_default_flags_data)
#define spawned_object_rest_y_ADDRESS 0x029992u
extern const void *spawned_object_rest_y_data;
#define spawned_object_rest_y ((const uint16_t *)spawned_object_rest_y_data)
#define code_table_029b1c_ADDRESS 0x029B1Cu
extern const void *code_table_029b1c_data;
#define code_table_029b1c ((const uint32_t *)code_table_029b1c_data)
#define scale_step_table_04133c_ADDRESS 0x04133Cu
extern const void *scale_step_table_04133c_data;
#define scale_step_table_04133c ((const uint32_t *)scale_step_table_04133c_data)
#define scenery_zoom_wobble_indexes_ADDRESS 0x041348u
extern const void *scenery_zoom_wobble_indexes_data;
#define scenery_zoom_wobble_indexes ((const uint8_t *)scenery_zoom_wobble_indexes_data)
#define code_table_0416ba_ADDRESS 0x0416BAu
extern const void *code_table_0416ba_data;
#define code_table_0416ba ((const uint32_t *)code_table_0416ba_data)
#define object_color_cycle_values_ADDRESS 0x04175Eu
extern const void *object_color_cycle_values_data;
#define object_color_cycle_values ((const uint8_t *)object_color_cycle_values_data)
#define part_group_y_offsets_ADDRESS 0x04246Cu
extern const void *part_group_y_offsets_data;
#define part_group_y_offsets ((const uint8_t *)part_group_y_offsets_data)
#define part_release_timer_reload_values_ADDRESS 0x0424B6u
extern const void *part_release_timer_reload_values_data;
#define part_release_timer_reload_values ((const uint8_t *)part_release_timer_reload_values_data)
#define child_script_table_0428a8_ADDRESS 0x0428A8u
extern const void *child_script_table_0428a8_data;
#define child_script_table_0428a8 ((const uint32_t *)child_script_table_0428a8_data)
#define start_values_044a2e_ADDRESS 0x044A2Eu
extern const void *start_values_044a2e_data;
#define start_values_044a2e (*(const uint16_t *)start_values_044a2e_data)
#define object_start_rest_y_ADDRESS 0x044A30u
extern const void *object_start_rest_y_data;
#define object_start_rest_y ((const uint16_t *)object_start_rest_y_data)
#define object_start_attack_ADDRESS 0x044A32u
extern const void *object_start_attack_data;
#define object_start_attack ((const uint8_t *)object_start_attack_data)
#define object_flags_and_contact_mask_ADDRESS 0x044AF6u
extern const void *object_flags_and_contact_mask_data;
#define object_flags_and_contact_mask (*(const uint16_t *)object_flags_and_contact_mask_data)
#define table_setup_object_rest_y_ADDRESS 0x044AF8u
extern const void *table_setup_object_rest_y_data;
#define table_setup_object_rest_y ((const uint16_t *)table_setup_object_rest_y_data)
#define table_setup_object_attack_ADDRESS 0x044AFAu
extern const void *table_setup_object_attack_data;
#define table_setup_object_attack ((const uint8_t *)table_setup_object_attack_data)
#define projectile_flags_and_contact_mask_ADDRESS 0x044D3Au
extern const void *projectile_flags_and_contact_mask_data;
#define projectile_flags_and_contact_mask (*(const uint16_t *)projectile_flags_and_contact_mask_data)
#define projectile_rest_y_ADDRESS 0x044D3Cu
extern const void *projectile_rest_y_data;
#define projectile_rest_y ((const uint16_t *)projectile_rest_y_data)
#define projectile_attack_ADDRESS 0x044D3Eu
extern const void *projectile_attack_data;
#define projectile_attack ((const uint8_t *)projectile_attack_data)
#define rider_physics_probe_x_ADDRESS 0x0459D6u
extern const void *rider_physics_probe_x_data;
#define rider_physics_probe_x (*(const uint16_t *)rider_physics_probe_x_data)
#define rider_physics_probe_offsets_ADDRESS 0x0459D8u
extern const void *rider_physics_probe_offsets_data;
#define rider_physics_probe_offsets ((const uint16_t *)rider_physics_probe_offsets_data)
#define code_table_0459de_ADDRESS 0x0459DEu
extern const void *code_table_0459de_data;
#define code_table_0459de ((const uint32_t *)code_table_0459de_data)
#define enemy_spawn_position_offset_ADDRESS 0x047E52u
extern const void *enemy_spawn_position_offset_data;
#define enemy_spawn_position_offset (*(const uint16_t *)enemy_spawn_position_offset_data)
#define enemy_spawn_y_offset_ADDRESS 0x047E54u
extern const void *enemy_spawn_y_offset_data;
#define enemy_spawn_y_offset ((const uint16_t *)enemy_spawn_y_offset_data)
#define rider_mount_point_offsets_ADDRESS 0x0483B4u
extern const void *rider_mount_point_offsets_data;
#define rider_mount_point_offsets ((const uint8_t *)rider_mount_point_offsets_data)
#define rider_mount_y_by_facing_ADDRESS 0x0483B5u
extern const void *rider_mount_y_by_facing_data;
#define rider_mount_y_by_facing ((const uint8_t *)rider_mount_y_by_facing_data)
#define rider_draw_order_by_facing_ADDRESS 0x0483D4u
extern const void *rider_draw_order_by_facing_data;
#define rider_draw_order_by_facing ((const uint8_t *)rider_draw_order_by_facing_data)
#define bit_masks_0489b2_ADDRESS 0x0489B2u
extern const void *bit_masks_0489b2_data;
#define bit_masks_0489b2 ((const uint16_t *)bit_masks_0489b2_data)
#define rider_collision_probe_x_ADDRESS 0x04912Eu
extern const void *rider_collision_probe_x_data;
#define rider_collision_probe_x (*(const uint16_t *)rider_collision_probe_x_data)
#define rider_collision_probe_offsets_ADDRESS 0x049130u
extern const void *rider_collision_probe_offsets_data;
#define rider_collision_probe_offsets ((const uint16_t *)rider_collision_probe_offsets_data)
#define code_table_049136_ADDRESS 0x049136u
extern const void *code_table_049136_data;
#define code_table_049136 ((const uint32_t *)code_table_049136_data)
#define rider_flicker_bit_pattern_ADDRESS 0x04AC88u
extern const void *rider_flicker_bit_pattern_data;
#define rider_flicker_bit_pattern ((const uint16_t *)rider_flicker_bit_pattern_data)
#define enemy_action_probe_x_ADDRESS 0x04AFBEu
extern const void *enemy_action_probe_x_data;
#define enemy_action_probe_x (*(const uint16_t *)enemy_action_probe_x_data)
#define enemy_action_probe_offsets_ADDRESS 0x04AFC0u
extern const void *enemy_action_probe_offsets_data;
#define enemy_action_probe_offsets ((const uint16_t *)enemy_action_probe_offsets_data)
#define code_table_04afc6_ADDRESS 0x04AFC6u
extern const void *code_table_04afc6_data;
#define code_table_04afc6 ((const uint32_t *)code_table_04afc6_data)
#define explosion_flicker_bit_pattern_ADDRESS 0x04B612u
extern const void *explosion_flicker_bit_pattern_data;
#define explosion_flicker_bit_pattern ((const uint16_t *)explosion_flicker_bit_pattern_data)
#define rider_state_probe_x_ADDRESS 0x04B8C0u
extern const void *rider_state_probe_x_data;
#define rider_state_probe_x (*(const uint16_t *)rider_state_probe_x_data)
#define rider_state_probe_offsets_ADDRESS 0x04B8C2u
extern const void *rider_state_probe_offsets_data;
#define rider_state_probe_offsets ((const uint16_t *)rider_state_probe_offsets_data)
#define code_table_04b8c8_ADDRESS 0x04B8C8u
extern const void *code_table_04b8c8_data;
#define code_table_04b8c8 ((const uint32_t *)code_table_04b8c8_data)
#define rider_random_aim_angles_ADDRESS 0x04D296u
extern const void *rider_random_aim_angles_data;
#define rider_random_aim_angles ((const uint8_t *)rider_random_aim_angles_data)
#define platform_contact_flicker_bit_pattern_ADDRESS 0x04D71Cu
extern const void *platform_contact_flicker_bit_pattern_data;
#define platform_contact_flicker_bit_pattern ((const uint16_t *)platform_contact_flicker_bit_pattern_data)
#define code_table_04e1fa_ADDRESS 0x04E1FAu
extern const void *code_table_04e1fa_data;
#define code_table_04e1fa ((const uint32_t *)code_table_04e1fa_data)
#define camera_rate_step_by_axis_ADDRESS 0x04E430u
extern const void *camera_rate_step_by_axis_data;
#define camera_rate_step_by_axis ((const uint16_t *)camera_rate_step_by_axis_data)
#define camera_rate_targets_ADDRESS 0x04E432u
extern const void *camera_rate_targets_data;
#define camera_rate_targets ((const uint16_t *)camera_rate_targets_data)
#define code_table_04e5ce_ADDRESS 0x04E5CEu
extern const void *code_table_04e5ce_data;
#define code_table_04e5ce ((const uint32_t *)code_table_04e5ce_data)
#define player_rider_slot_spawn_records_ADDRESS 0x04FF14u
extern const void *player_rider_slot_spawn_records_data;
#define player_rider_slot_spawn_records ((const uint32_t *)player_rider_slot_spawn_records_data)
#define code_table_04ff78_ADDRESS 0x04FF78u
extern const void *code_table_04ff78_data;
#define code_table_04ff78 ((const uint32_t *)code_table_04ff78_data)
#define code_table_0515e4_ADDRESS 0x0515E4u
extern const void *code_table_0515e4_data;
#define code_table_0515e4 ((const uint32_t *)code_table_0515e4_data)
#define horse_rider_substate_handlers_ADDRESS 0x053EC4u
extern const void *horse_rider_substate_handlers_data;
#define horse_rider_substate_handlers ((const uint32_t *)horse_rider_substate_handlers_data)
#define code_table_055418_ADDRESS 0x055418u
extern const void *code_table_055418_data;
#define code_table_055418 ((const uint32_t *)code_table_055418_data)
#define code_table_0558f2_ADDRESS 0x0558F2u
extern const void *code_table_0558f2_data;
#define code_table_0558f2 ((const uint32_t *)code_table_0558f2_data)
#define animation_pairs_055b30_ADDRESS 0x055B30u
extern const void *animation_pairs_055b30_data;
#define animation_pairs_055b30 ((const uint32_t *)animation_pairs_055b30_data)
#define player_rider_direction_sprites_ADDRESS 0x055B8Cu
extern const void *player_rider_direction_sprites_data;
#define player_rider_direction_sprites ((const uint32_t *)player_rider_direction_sprites_data)
#define code_table_056564_ADDRESS 0x056564u
extern const void *code_table_056564_data;
#define code_table_056564 ((const uint32_t *)code_table_056564_data)
#define code_table_0569fa_ADDRESS 0x0569FAu
extern const void *code_table_0569fa_data;
#define code_table_0569fa ((const uint32_t *)code_table_0569fa_data)
#define player_rider_goal_x_by_kind_ADDRESS 0x057D6Au
extern const void *player_rider_goal_x_by_kind_data;
#define player_rider_goal_x_by_kind ((const uint16_t *)player_rider_goal_x_by_kind_data)
#define player_rider_map_x_by_kind_ADDRESS 0x057E4Eu
extern const void *player_rider_map_x_by_kind_data;
#define player_rider_map_x_by_kind ((const uint16_t *)player_rider_map_x_by_kind_data)
#define code_table_05846a_ADDRESS 0x05846Au
extern const void *code_table_05846a_data;
#define code_table_05846a ((const uint32_t *)code_table_05846a_data)
#define horse_x_tables_ADDRESS 0x05866Cu
extern const void *horse_x_tables_data;
#define horse_x_tables ((const uint32_t *)horse_x_tables_data)
#define rider_spawn_x_by_kind_ADDRESS 0x0586B4u
extern const void *rider_spawn_x_by_kind_data;
#define rider_spawn_x_by_kind ((const uint16_t *)rider_spawn_x_by_kind_data)
#define palette_banks_05c358_ADDRESS 0x05C358u
extern const void *palette_banks_05c358_data;
#define palette_banks_05c358 ((const uint32_t *)palette_banks_05c358_data)
#define code_table_05d124_ADDRESS 0x05D124u
extern const void *code_table_05d124_data;
#define code_table_05d124 ((const uint32_t *)code_table_05d124_data)
#define character_select_confirm_sounds_ADDRESS 0x05D1ECu
extern const void *character_select_confirm_sounds_data;
#define character_select_confirm_sounds ((const uint16_t *)character_select_confirm_sounds_data)
#define full_screen_tile_map_destination_ADDRESS 0x05D4FEu
extern const void *full_screen_tile_map_destination_data;
#define full_screen_tile_map_destination (*(const uint32_t *)full_screen_tile_map_destination_data)
#define metatile_attributes_05e1da_ADDRESS 0x05E1DAu
extern const void *metatile_attributes_05e1da_data;
#define metatile_attributes_05e1da ((const uint8_t *)metatile_attributes_05e1da_data)
#define attribute_words_05e9da_ADDRESS 0x05E9DAu
extern const void *attribute_words_05e9da_data;
#define attribute_words_05e9da ((const uint16_t *)attribute_words_05e9da_data)
#define sprite_stream_table_0673a4_ADDRESS 0x0673A4u
extern const void *sprite_stream_table_0673a4_data;
#define sprite_stream_table_0673a4 ((const uint32_t *)sprite_stream_table_0673a4_data)
#define player_records_ADDRESS 0x06797Eu
extern const void *player_records_data;
#define player_records ((const uint32_t *)player_records_data)
#define mounted_player_x_by_kind_ADDRESS 0x067A06u
extern const void *mounted_player_x_by_kind_data;
#define mounted_player_x_by_kind ((const uint16_t *)mounted_player_x_by_kind_data)
#define mounted_player_y_by_kind_ADDRESS 0x067A08u
extern const void *mounted_player_y_by_kind_data;
#define mounted_player_y_by_kind ((const uint16_t *)mounted_player_y_by_kind_data)
#define horse_goal_tables_ADDRESS 0x067A16u
extern const void *horse_goal_tables_data;
#define horse_goal_tables ((const uint32_t *)horse_goal_tables_data)
#define horse_y_tables_ADDRESS 0x067A76u
extern const void *horse_y_tables_data;
#define horse_y_tables ((const uint32_t *)horse_y_tables_data)
#define mounted_player_rest_y_by_kind_ADDRESS 0x0682D6u
extern const void *mounted_player_rest_y_by_kind_data;
#define mounted_player_rest_y_by_kind ((const uint16_t *)mounted_player_rest_y_by_kind_data)
#define stage_direction_table_pointers_ADDRESS 0x06831Eu
extern const void *stage_direction_table_pointers_data;
#define stage_direction_table_pointers ((const uint32_t *)stage_direction_table_pointers_data)
#define palette_table_06d6c0_ADDRESS 0x06D6C0u
extern const void *palette_table_06d6c0_data;
#define palette_table_06d6c0 ((const uint32_t *)palette_table_06d6c0_data)

/* the board's registers (read and written through the bus) */
#define IO_1C0001 0x1C0001u
#define IO_1C0003 0x1C0003u
#define IO_1C0005 0x1C0005u
#define IO_1C0007 0x1C0007u
#define IO_1C0101 0x1C0101u
#define IO_1C0103 0x1C0103u
#define IO_1C0201 0x1C0201u
#define IO_1C0301 0x1C0301u
#define IO_1C0401 0x1C0401u
#define PROTECTION_1C0800 0x1C0800u
#define SPRITE_CONTROL_5A0000 0x5A0000u
#define SPRITE_CONTROL_5A0001 0x5A0001u
#define SPRITE_CONTROL_5A0004 0x5A0004u
#define SPRITE_CONTROL_5A0005 0x5A0005u
#define SPRITE_CONTROL_5A0008 0x5A0008u
#define SPRITE_CONTROL_5A0009 0x5A0009u
#define SPRITE_CONTROL_5A000C 0x5A000Cu
#define SPRITE_CONTROL_5A000D 0x5A000Du
#define SOUND_5C0601 0x5C0601u
#define SOUND_5C0603 0x5C0603u
#define SOUND_5C0605 0x5C0605u
#define PRIORITY_5C0705 0x5C0705u
#define PRIORITY_5C0707 0x5C0707u
#define PRIORITY_5C0709 0x5C0709u
#define PRIORITY_5C070B 0x5C070Bu
#define PRIORITY_5C070D 0x5C070Du
#define PRIORITY_5C0713 0x5C0713u
#define PRIORITY_5C0715 0x5C0715u
#define PRIORITY_5C0717 0x5C0717u
#define PRIORITY_5C0719 0x5C0719u
#define TILES_603018 0x603018u
#define TILES_603019 0x603019u
#define TILES_603400 0x603400u
#define TILES_603401 0x603401u
#define TILES_603402 0x603402u
#define TILES_603403 0x603403u
#define TILES_603900 0x603900u
#define TILES_603A00 0x603A00u
#define TILES_603B00 0x603B00u
#define TILES_603C00 0x603C00u
#define TILES_603D00 0x603D00u
#define TILES_603E00 0x603E00u

/* the board's plain memories, by name */
#define SPRITES_180008_ADDRESS 0x180008u
#define SPRITES_180008 BOARD16(SPRITES_180008_ADDRESS)
#define SPRITES_18000C_ADDRESS 0x18000Cu
#define SPRITES_18000C BOARD16(SPRITES_18000C_ADDRESS)
#define SPRITES_18000F_ADDRESS 0x18000Fu
#define SPRITES_18000F BOARD8(SPRITES_18000F_ADDRESS)
#define SPRITES_180010_ADDRESS 0x180010u
#define SPRITES_180010 BOARD16(SPRITES_180010_ADDRESS)
#define SPRITES_180014_ADDRESS 0x180014u
#define SPRITES_180014 BOARD16(SPRITES_180014_ADDRESS)
#define SPRITES_180017_ADDRESS 0x180017u
#define SPRITES_180017 BOARD8(SPRITES_180017_ADDRESS)
#define SPRITES_180027_ADDRESS 0x180027u
#define SPRITES_180027 BOARD8(SPRITES_180027_ADDRESS)
#define SPRITES_180031_ADDRESS 0x180031u
#define SPRITES_180031 BOARD8(SPRITES_180031_ADDRESS)
#define SPRITES_180070_ADDRESS 0x180070u
#define SPRITES_180070 BOARD16(SPRITES_180070_ADDRESS)
#define SPRITES_180072_ADDRESS 0x180072u
#define SPRITES_180072 BOARD16(SPRITES_180072_ADDRESS)
#define SPRITES_180078_ADDRESS 0x180078u
#define SPRITES_180078 BOARD16(SPRITES_180078_ADDRESS)
#define SPRITES_18007C_ADDRESS 0x18007Cu
#define SPRITES_18007C BOARD16(SPRITES_18007C_ADDRESS)
#define SPRITES_18007E_ADDRESS 0x18007Eu
#define SPRITES_18007E BOARD16(SPRITES_18007E_ADDRESS)
#define SPRITES_180084_ADDRESS 0x180084u
#define SPRITES_180084 BOARD16(SPRITES_180084_ADDRESS)
#define SPRITES_180088_ADDRESS 0x180088u
#define SPRITES_180088 BOARD16(SPRITES_180088_ADDRESS)
#define SPRITES_18008C_ADDRESS 0x18008Cu
#define SPRITES_18008C BOARD16(SPRITES_18008C_ADDRESS)
#define SPRITES_18008F_ADDRESS 0x18008Fu
#define SPRITES_18008F BOARD8(SPRITES_18008F_ADDRESS)
#define SPRITES_180090_ADDRESS 0x180090u
#define SPRITES_180090 BOARD16(SPRITES_180090_ADDRESS)
#define SPRITES_180094_ADDRESS 0x180094u
#define SPRITES_180094 BOARD16(SPRITES_180094_ADDRESS)
#define SPRITES_1800F8_ADDRESS 0x1800F8u
#define SPRITES_1800F8 BOARD16(SPRITES_1800F8_ADDRESS)
#define SPRITES_18010F_ADDRESS 0x18010Fu
#define SPRITES_18010F BOARD8(SPRITES_18010F_ADDRESS)
#define SPRITES_180127_ADDRESS 0x180127u
#define SPRITES_180127 BOARD8(SPRITES_180127_ADDRESS)
#define SPRITES_180131_ADDRESS 0x180131u
#define SPRITES_180131 BOARD8(SPRITES_180131_ADDRESS)
#define SPRITES_180178_ADDRESS 0x180178u
#define SPRITES_180178 BOARD16(SPRITES_180178_ADDRESS)
#define SPRITES_18018F_ADDRESS 0x18018Fu
#define SPRITES_18018F BOARD8(SPRITES_18018F_ADDRESS)
#define SPRITES_1801AA_ADDRESS 0x1801AAu
#define SPRITES_1801AA BOARD8(SPRITES_1801AA_ADDRESS)
#define SPRITES_1801B2_ADDRESS 0x1801B2u
#define SPRITES_1801B2 BOARD8(SPRITES_1801B2_ADDRESS)
#define SPRITES_1801C0_ADDRESS 0x1801C0u
#define SPRITES_1801C0 BOARD16(SPRITES_1801C0_ADDRESS)
#define SPRITES_1801D0_ADDRESS 0x1801D0u
#define SPRITES_1801D0 BOARD16(SPRITES_1801D0_ADDRESS)
#define SPRITES_1801D4_ADDRESS 0x1801D4u
#define SPRITES_1801D4 BOARD16(SPRITES_1801D4_ADDRESS)
#define SPRITES_1801F0_ADDRESS 0x1801F0u
#define SPRITES_1801F0 BOARD16(SPRITES_1801F0_ADDRESS)
#define SPRITES_1801F2_ADDRESS 0x1801F2u
#define SPRITES_1801F2 BOARD16(SPRITES_1801F2_ADDRESS)
#define SPRITES_1801F8_ADDRESS 0x1801F8u
#define SPRITES_1801F8 BOARD16(SPRITES_1801F8_ADDRESS)
#define SPRITES_1801FC_ADDRESS 0x1801FCu
#define SPRITES_1801FC BOARD16(SPRITES_1801FC_ADDRESS)
#define SPRITES_1801FE_ADDRESS 0x1801FEu
#define SPRITES_1801FE BOARD16(SPRITES_1801FE_ADDRESS)
#define SPRITES_18020F_ADDRESS 0x18020Fu
#define SPRITES_18020F BOARD8(SPRITES_18020F_ADDRESS)
#define SPRITES_180227_ADDRESS 0x180227u
#define SPRITES_180227 BOARD8(SPRITES_180227_ADDRESS)
#define SPRITES_18022A_ADDRESS 0x18022Au
#define SPRITES_18022A BOARD8(SPRITES_18022A_ADDRESS)
#define SPRITES_180231_ADDRESS 0x180231u
#define SPRITES_180231 BOARD8(SPRITES_180231_ADDRESS)
#define SPRITES_180232_ADDRESS 0x180232u
#define SPRITES_180232 BOARD8(SPRITES_180232_ADDRESS)
#define SPRITES_180250_ADDRESS 0x180250u
#define SPRITES_180250 BOARD16(SPRITES_180250_ADDRESS)
#define SPRITES_180254_ADDRESS 0x180254u
#define SPRITES_180254 BOARD16(SPRITES_180254_ADDRESS)
#define SPRITES_180278_ADDRESS 0x180278u
#define SPRITES_180278 BOARD16(SPRITES_180278_ADDRESS)
#define SPRITES_18027C_ADDRESS 0x18027Cu
#define SPRITES_18027C BOARD16(SPRITES_18027C_ADDRESS)
#define SPRITES_18027E_ADDRESS 0x18027Eu
#define SPRITES_18027E BOARD16(SPRITES_18027E_ADDRESS)
#define SPRITES_18028F_ADDRESS 0x18028Fu
#define SPRITES_18028F BOARD8(SPRITES_18028F_ADDRESS)
#define SPRITES_1802F8_ADDRESS 0x1802F8u
#define SPRITES_1802F8 BOARD16(SPRITES_1802F8_ADDRESS)
#define SPRITES_18030F_ADDRESS 0x18030Fu
#define SPRITES_18030F BOARD8(SPRITES_18030F_ADDRESS)
#define SPRITES_180327_ADDRESS 0x180327u
#define SPRITES_180327 BOARD8(SPRITES_180327_ADDRESS)
#define SPRITES_180331_ADDRESS 0x180331u
#define SPRITES_180331 BOARD8(SPRITES_180331_ADDRESS)
#define SPRITES_180370_ADDRESS 0x180370u
#define SPRITES_180370 BOARD16(SPRITES_180370_ADDRESS)
#define SPRITES_180372_ADDRESS 0x180372u
#define SPRITES_180372 BOARD16(SPRITES_180372_ADDRESS)
#define SPRITES_180378_ADDRESS 0x180378u
#define SPRITES_180378 BOARD16(SPRITES_180378_ADDRESS)
#define SPRITES_18038F_ADDRESS 0x18038Fu
#define SPRITES_18038F BOARD8(SPRITES_18038F_ADDRESS)
#define SPRITES_1803F8_ADDRESS 0x1803F8u
#define SPRITES_1803F8 BOARD16(SPRITES_1803F8_ADDRESS)
#define SPRITES_18040F_ADDRESS 0x18040Fu
#define SPRITES_18040F BOARD8(SPRITES_18040F_ADDRESS)
#define SPRITES_180427_ADDRESS 0x180427u
#define SPRITES_180427 BOARD8(SPRITES_180427_ADDRESS)
#define SPRITES_180431_ADDRESS 0x180431u
#define SPRITES_180431 BOARD8(SPRITES_180431_ADDRESS)
#define SPRITES_180478_ADDRESS 0x180478u
#define SPRITES_180478 BOARD16(SPRITES_180478_ADDRESS)
#define SPRITES_180480_ADDRESS 0x180480u
#define SPRITES_180480 BOARD8(SPRITES_180480_ADDRESS)
#define SPRITES_18048F_ADDRESS 0x18048Fu
#define SPRITES_18048F BOARD8(SPRITES_18048F_ADDRESS)
#define SPRITES_1804F0_ADDRESS 0x1804F0u
#define SPRITES_1804F0 BOARD16(SPRITES_1804F0_ADDRESS)
#define SPRITES_1804F2_ADDRESS 0x1804F2u
#define SPRITES_1804F2 BOARD16(SPRITES_1804F2_ADDRESS)
#define SPRITES_1804F8_ADDRESS 0x1804F8u
#define SPRITES_1804F8 BOARD16(SPRITES_1804F8_ADDRESS)
#define SPRITES_18050F_ADDRESS 0x18050Fu
#define SPRITES_18050F BOARD8(SPRITES_18050F_ADDRESS)
#define SPRITES_180527_ADDRESS 0x180527u
#define SPRITES_180527 BOARD8(SPRITES_180527_ADDRESS)
#define SPRITES_180531_ADDRESS 0x180531u
#define SPRITES_180531 BOARD8(SPRITES_180531_ADDRESS)
#define SPRITES_180578_ADDRESS 0x180578u
#define SPRITES_180578 BOARD16(SPRITES_180578_ADDRESS)
#define SPRITES_18058F_ADDRESS 0x18058Fu
#define SPRITES_18058F BOARD8(SPRITES_18058F_ADDRESS)
#define SPRITES_1805F8_ADDRESS 0x1805F8u
#define SPRITES_1805F8 BOARD16(SPRITES_1805F8_ADDRESS)
#define SPRITES_180627_ADDRESS 0x180627u
#define SPRITES_180627 BOARD8(SPRITES_180627_ADDRESS)
#define SPRITES_180631_ADDRESS 0x180631u
#define SPRITES_180631 BOARD8(SPRITES_180631_ADDRESS)
#define SPRITES_180727_ADDRESS 0x180727u
#define SPRITES_180727 BOARD8(SPRITES_180727_ADDRESS)
#define SPRITES_180731_ADDRESS 0x180731u
#define SPRITES_180731 BOARD8(SPRITES_180731_ADDRESS)
#define SPRITES_180802_ADDRESS 0x180802u
#define SPRITES_180802 BOARD16(SPRITES_180802_ADDRESS)
#define SPRITES_180820_ADDRESS 0x180820u
#define SPRITES_180820 BOARD8(SPRITES_180820_ADDRESS)
#define SPRITES_180821_ADDRESS 0x180821u
#define SPRITES_180821 BOARD8(SPRITES_180821_ADDRESS)
#define SPRITES_180822_ADDRESS 0x180822u
#define SPRITES_180822 BOARD16(SPRITES_180822_ADDRESS)
#define SPRITES_180876_ADDRESS 0x180876u
#define SPRITES_180876 BOARD8(SPRITES_180876_ADDRESS)
#define SPRITES_180877_ADDRESS 0x180877u
#define SPRITES_180877 BOARD8(SPRITES_180877_ADDRESS)
#define SPRITES_180882_ADDRESS 0x180882u
#define SPRITES_180882 BOARD16(SPRITES_180882_ADDRESS)
#define SPRITES_180902_ADDRESS 0x180902u
#define SPRITES_180902 BOARD16(SPRITES_180902_ADDRESS)
#define SPRITES_180920_ADDRESS 0x180920u
#define SPRITES_180920 BOARD8(SPRITES_180920_ADDRESS)
#define SPRITES_180921_ADDRESS 0x180921u
#define SPRITES_180921 BOARD8(SPRITES_180921_ADDRESS)
#define SPRITES_180922_ADDRESS 0x180922u
#define SPRITES_180922 BOARD16(SPRITES_180922_ADDRESS)
#define SPRITES_180976_ADDRESS 0x180976u
#define SPRITES_180976 BOARD8(SPRITES_180976_ADDRESS)
#define SPRITES_180977_ADDRESS 0x180977u
#define SPRITES_180977 BOARD8(SPRITES_180977_ADDRESS)
#define SPRITES_180982_ADDRESS 0x180982u
#define SPRITES_180982 BOARD16(SPRITES_180982_ADDRESS)
#define SPRITES_180A02_ADDRESS 0x180A02u
#define SPRITES_180A02 BOARD16(SPRITES_180A02_ADDRESS)
#define SPRITES_180A20_ADDRESS 0x180A20u
#define SPRITES_180A20 BOARD8(SPRITES_180A20_ADDRESS)
#define SPRITES_180A21_ADDRESS 0x180A21u
#define SPRITES_180A21 BOARD8(SPRITES_180A21_ADDRESS)
#define SPRITES_180A22_ADDRESS 0x180A22u
#define SPRITES_180A22 BOARD16(SPRITES_180A22_ADDRESS)
#define SPRITES_180A76_ADDRESS 0x180A76u
#define SPRITES_180A76 BOARD8(SPRITES_180A76_ADDRESS)
#define SPRITES_180A77_ADDRESS 0x180A77u
#define SPRITES_180A77 BOARD8(SPRITES_180A77_ADDRESS)
#define SPRITES_180A82_ADDRESS 0x180A82u
#define SPRITES_180A82 BOARD16(SPRITES_180A82_ADDRESS)
#define SPRITES_180B02_ADDRESS 0x180B02u
#define SPRITES_180B02 BOARD16(SPRITES_180B02_ADDRESS)
#define SPRITES_180B20_ADDRESS 0x180B20u
#define SPRITES_180B20 BOARD8(SPRITES_180B20_ADDRESS)
#define SPRITES_180B21_ADDRESS 0x180B21u
#define SPRITES_180B21 BOARD8(SPRITES_180B21_ADDRESS)
#define SPRITES_180B22_ADDRESS 0x180B22u
#define SPRITES_180B22 BOARD16(SPRITES_180B22_ADDRESS)
#define SPRITES_180B76_ADDRESS 0x180B76u
#define SPRITES_180B76 BOARD8(SPRITES_180B76_ADDRESS)
#define SPRITES_180B77_ADDRESS 0x180B77u
#define SPRITES_180B77 BOARD8(SPRITES_180B77_ADDRESS)
#define SPRITES_180B82_ADDRESS 0x180B82u
#define SPRITES_180B82 BOARD16(SPRITES_180B82_ADDRESS)
#define SPRITES_180C02_ADDRESS 0x180C02u
#define SPRITES_180C02 BOARD8(SPRITES_180C02_ADDRESS)
#define SPRITES_180C20_ADDRESS 0x180C20u
#define SPRITES_180C20 BOARD8(SPRITES_180C20_ADDRESS)
#define SPRITES_180C21_ADDRESS 0x180C21u
#define SPRITES_180C21 BOARD8(SPRITES_180C21_ADDRESS)
#define SPRITES_180C22_ADDRESS 0x180C22u
#define SPRITES_180C22 BOARD16(SPRITES_180C22_ADDRESS)
#define SPRITES_180C82_ADDRESS 0x180C82u
#define SPRITES_180C82 BOARD16(SPRITES_180C82_ADDRESS)
#define SPRITES_180CA0_ADDRESS 0x180CA0u
#define SPRITES_180CA0 BOARD8(SPRITES_180CA0_ADDRESS)
#define SPRITES_180CA1_ADDRESS 0x180CA1u
#define SPRITES_180CA1 BOARD8(SPRITES_180CA1_ADDRESS)
#define SPRITES_180CA2_ADDRESS 0x180CA2u
#define SPRITES_180CA2 BOARD16(SPRITES_180CA2_ADDRESS)
#define SPRITES_180E02_ADDRESS 0x180E02u
#define SPRITES_180E02 BOARD16(SPRITES_180E02_ADDRESS)
#define SPRITES_180E20_ADDRESS 0x180E20u
#define SPRITES_180E20 BOARD8(SPRITES_180E20_ADDRESS)
#define SPRITES_180E21_ADDRESS 0x180E21u
#define SPRITES_180E21 BOARD8(SPRITES_180E21_ADDRESS)
#define SPRITES_180E22_ADDRESS 0x180E22u
#define SPRITES_180E22 BOARD16(SPRITES_180E22_ADDRESS)
#define SPRITES_180E76_ADDRESS 0x180E76u
#define SPRITES_180E76 BOARD8(SPRITES_180E76_ADDRESS)
#define SPRITES_180E77_ADDRESS 0x180E77u
#define SPRITES_180E77 BOARD8(SPRITES_180E77_ADDRESS)
#define SPRITES_180E82_ADDRESS 0x180E82u
#define SPRITES_180E82 BOARD16(SPRITES_180E82_ADDRESS)
#define SPRITES_180F02_ADDRESS 0x180F02u
#define SPRITES_180F02 BOARD16(SPRITES_180F02_ADDRESS)
#define SPRITES_180F20_ADDRESS 0x180F20u
#define SPRITES_180F20 BOARD8(SPRITES_180F20_ADDRESS)
#define SPRITES_180F21_ADDRESS 0x180F21u
#define SPRITES_180F21 BOARD8(SPRITES_180F21_ADDRESS)
#define SPRITES_180F22_ADDRESS 0x180F22u
#define SPRITES_180F22 BOARD16(SPRITES_180F22_ADDRESS)
#define SPRITES_180F76_ADDRESS 0x180F76u
#define SPRITES_180F76 BOARD8(SPRITES_180F76_ADDRESS)
#define SPRITES_180F77_ADDRESS 0x180F77u
#define SPRITES_180F77 BOARD8(SPRITES_180F77_ADDRESS)
#define SPRITES_180F82_ADDRESS 0x180F82u
#define SPRITES_180F82 BOARD16(SPRITES_180F82_ADDRESS)
#define SPRITES_181002_ADDRESS 0x181002u
#define SPRITES_181002 BOARD16(SPRITES_181002_ADDRESS)
#define SPRITES_181020_ADDRESS 0x181020u
#define SPRITES_181020 BOARD8(SPRITES_181020_ADDRESS)
#define SPRITES_181021_ADDRESS 0x181021u
#define SPRITES_181021 BOARD8(SPRITES_181021_ADDRESS)
#define SPRITES_181022_ADDRESS 0x181022u
#define SPRITES_181022 BOARD16(SPRITES_181022_ADDRESS)
#define SPRITES_181076_ADDRESS 0x181076u
#define SPRITES_181076 BOARD8(SPRITES_181076_ADDRESS)
#define SPRITES_181077_ADDRESS 0x181077u
#define SPRITES_181077 BOARD8(SPRITES_181077_ADDRESS)
#define SPRITES_181082_ADDRESS 0x181082u
#define SPRITES_181082 BOARD16(SPRITES_181082_ADDRESS)
#define SPRITES_181102_ADDRESS 0x181102u
#define SPRITES_181102 BOARD16(SPRITES_181102_ADDRESS)
#define SPRITES_181120_ADDRESS 0x181120u
#define SPRITES_181120 BOARD8(SPRITES_181120_ADDRESS)
#define SPRITES_181121_ADDRESS 0x181121u
#define SPRITES_181121 BOARD8(SPRITES_181121_ADDRESS)
#define SPRITES_181122_ADDRESS 0x181122u
#define SPRITES_181122 BOARD16(SPRITES_181122_ADDRESS)
#define SPRITES_181176_ADDRESS 0x181176u
#define SPRITES_181176 BOARD8(SPRITES_181176_ADDRESS)
#define SPRITES_181177_ADDRESS 0x181177u
#define SPRITES_181177 BOARD8(SPRITES_181177_ADDRESS)
#define SPRITES_181182_ADDRESS 0x181182u
#define SPRITES_181182 BOARD16(SPRITES_181182_ADDRESS)
#define SPRITES_181202_ADDRESS 0x181202u
#define SPRITES_181202 BOARD16(SPRITES_181202_ADDRESS)
#define SPRITES_181220_ADDRESS 0x181220u
#define SPRITES_181220 BOARD8(SPRITES_181220_ADDRESS)
#define SPRITES_181221_ADDRESS 0x181221u
#define SPRITES_181221 BOARD8(SPRITES_181221_ADDRESS)
#define SPRITES_181231_ADDRESS 0x181231u
#define SPRITES_181231 BOARD8(SPRITES_181231_ADDRESS)
#define SPRITES_181282_ADDRESS 0x181282u
#define SPRITES_181282 BOARD16(SPRITES_181282_ADDRESS)
#define SPRITES_181C82_ADDRESS 0x181C82u
#define SPRITES_181C82 BOARD8(SPRITES_181C82_ADDRESS)
#define SPRITES_181CB5_ADDRESS 0x181CB5u
#define SPRITES_181CB5 BOARD8(SPRITES_181CB5_ADDRESS)
#define SPRITES_181CE0_ADDRESS 0x181CE0u
#define SPRITES_181CE0 BOARD8(SPRITES_181CE0_ADDRESS)
#define SPRITES_181F82_ADDRESS 0x181F82u
#define SPRITES_181F82 BOARD8(SPRITES_181F82_ADDRESS)
#define SPRITES_181FB5_ADDRESS 0x181FB5u
#define SPRITES_181FB5 BOARD8(SPRITES_181FB5_ADDRESS)
#define SPRITES_181FE0_ADDRESS 0x181FE0u
#define SPRITES_181FE0 BOARD8(SPRITES_181FE0_ADDRESS)
#define SPRITES_182282_ADDRESS 0x182282u
#define SPRITES_182282 BOARD8(SPRITES_182282_ADDRESS)
#define SPRITES_1822B5_ADDRESS 0x1822B5u
#define SPRITES_1822B5 BOARD8(SPRITES_1822B5_ADDRESS)
#define SPRITES_1822E0_ADDRESS 0x1822E0u
#define SPRITES_1822E0 BOARD8(SPRITES_1822E0_ADDRESS)
#define SPRITES_182582_ADDRESS 0x182582u
#define SPRITES_182582 BOARD8(SPRITES_182582_ADDRESS)
#define SPRITES_1825B5_ADDRESS 0x1825B5u
#define SPRITES_1825B5 BOARD8(SPRITES_1825B5_ADDRESS)
#define SPRITES_1825E0_ADDRESS 0x1825E0u
#define SPRITES_1825E0 BOARD8(SPRITES_1825E0_ADDRESS)

/* data in the program symbols.txt and the assets label */
#define vectors_ADDRESS 0x000000u
#define slow_speed_value_ADDRESS 0x000400u
#define unused_leftover_tables_after_main_loop_table_ADDRESS 0x001612u
#define checking_eeprom_text_ADDRESS 0x00175Cu
#define eeprom_initialized_text_ADDRESS 0x001770u
#define test_switch_on_text_ADDRESS 0x001790u
#define eeprom_bad_text_ADDRESS 0x0017D0u
#define checksum_areas_ADDRESS 0x001C8Cu
#define checksum_areas_0_checksum_address_ADDRESS 0x001CB4u
#define checksum_areas_1_checksum_address_ADDRESS 0x001CB6u
#define checksum_areas_2_checksum_address_ADDRESS 0x001CB8u
#define checksum_areas_3_checksum_address_ADDRESS 0x001CBAu
#define unused_test_data_001cbc_ADDRESS 0x001CBCu
#define ram_test_bits_ADDRESS 0x001CC4u
#define rom_ram_check_text_ADDRESS 0x001CD4u
#define rom_ram_check_ok_text_ADDRESS 0x001CE6u
#define rom_ram_check_bad_texts_ADDRESS 0x001DCCu
#define rom_ram_check_bad_texts_0_ADDRESS 0x001E08u
#define rom_ram_check_bad_texts_1_ADDRESS 0x001E10u
#define rom_ram_check_bad_texts_2_ADDRESS 0x001E18u
#define rom_ram_check_bad_texts_3_ADDRESS 0x001E20u
#define rom_ram_check_bad_texts_4_ADDRESS 0x001E28u
#define rom_ram_check_bad_texts_5_ADDRESS 0x001E30u
#define rom_ram_check_bad_texts_6_ADDRESS 0x001E38u
#define rom_ram_check_bad_texts_7_ADDRESS 0x001E40u
#define rom_ram_check_bad_texts_8_ADDRESS 0x001E48u
#define rom_ram_check_bad_texts_9_ADDRESS 0x001E50u
#define rom_ram_check_bad_texts_10_ADDRESS 0x001E58u
#define rom_ram_check_bad_texts_11_ADDRESS 0x001E60u
#define rom_ram_check_bad_texts_12_ADDRESS 0x001E68u
#define rom_ram_check_bad_texts_13_ADDRESS 0x001E70u
#define rom_ram_check_bad_texts_14_ADDRESS 0x001E78u
#define rom_check_result_row_positions_ADDRESS 0x001E80u
#define code_table_001fb4_ADDRESS 0x001FB4u
#define code_table_00226e_ADDRESS 0x00226Eu
#define unused_word_list_after_set_flag_one_ADDRESS 0x0022F0u
#define code_table_002408_ADDRESS 0x002408u
#define code_table_002450_ADDRESS 0x002450u
#define code_table_0025f4_ADDRESS 0x0025F4u
#define code_table_00299a_ADDRESS 0x00299Au
#define code_table_0029bc_ADDRESS 0x0029BCu
#define code_table_002abe_ADDRESS 0x002ABEu
#define sprite_list_002b66_ADDRESS 0x002B66u
#define sprite_list_002b84_ADDRESS 0x002B84u
#define sprite_list_002ba2_ADDRESS 0x002BA2u
#define sprite_list_002bc0_ADDRESS 0x002BC0u
#define sprite_list_002bde_ADDRESS 0x002BDEu
#define queued_words_002c88_ADDRESS 0x002C88u
#define queued_words_002c90_ADDRESS 0x002C90u
#define queued_words_002c94_ADDRESS 0x002C94u
#define code_table_002d94_ADDRESS 0x002D94u
#define code_table_002dae_ADDRESS 0x002DAEu
#define code_table_002e12_ADDRESS 0x002E12u
#define code_table_002f0c_ADDRESS 0x002F0Cu
#define sprite_list_002f2e_ADDRESS 0x002F2Eu
#define sprite_list_0030a8_ADDRESS 0x0030A8u
#define queued_words_0030d4_ADDRESS 0x0030D4u
#define code_table_0030fe_ADDRESS 0x0030FEu
#define demos_0_ADDRESS 0x003252u
#define demos_1_ADDRESS 0x00325Cu
#define code_table_0032fe_ADDRESS 0x0032FEu
#define code_table_003342_ADDRESS 0x003342u
#define code_table_003400_ADDRESS 0x003400u
#define demo_inputs_0_ADDRESS 0x0034D4u
#define unused_demo_inputs_00361a_ADDRESS 0x00361Au
#define demo_inputs_4_ADDRESS 0x0036D0u
#define unused_demo_inputs_0039ec_ADDRESS 0x0039ECu
#define demo_inputs_5_ADDRESS 0x003AC8u
#define join_now_text_string_ADDRESS 0x0049F8u
#define word_map_004a02_ADDRESS 0x004A02u
#define word_map_004a2a_ADDRESS 0x004A2Au
#define word_map_004a52_ADDRESS 0x004A52u
#define word_map_004a7a_ADDRESS 0x004A7Au
#define word_map_004aa2_ADDRESS 0x004AA2u
#define word_map_004aca_ADDRESS 0x004ACAu
#define code_table_004b0c_ADDRESS 0x004B0Cu
#define code_table_004be6_ADDRESS 0x004BE6u
#define code_table_004c22_ADDRESS 0x004C22u
#define sprite_list_004d08_ADDRESS 0x004D08u
#define sprite_list_004d18_ADDRESS 0x004D18u
#define sprite_list_004d36_ADDRESS 0x004D36u
#define code_table_004e62_ADDRESS 0x004E62u
#define queued_words_004ffe_ADDRESS 0x004FFEu
#define stage_music_number_pairs_ADDRESS 0x00502Eu
#define code_table_005170_ADDRESS 0x005170u
#define player_slot_bit_masks_ADDRESS 0x005302u
#define tally_player_texts_0_ADDRESS 0x005504u
#define tally_player_texts_1_ADDRESS 0x00550Eu
#define tally_player_texts_2_ADDRESS 0x005518u
#define tally_player_texts_3_ADDRESS 0x005522u
#define tally_name_texts_0_ADDRESS 0x00554Cu
#define tally_name_texts_1_ADDRESS 0x00555Cu
#define tally_name_texts_2_ADDRESS 0x00556Cu
#define tally_name_texts_3_ADDRESS 0x00557Cu
#define tally_reward_texts_0_ADDRESS 0x0055ACu
#define tally_reward_texts_1_ADDRESS 0x0055C2u
#define tally_reward_texts_2_ADDRESS 0x0055D8u
#define tally_reward_texts_3_ADDRESS 0x0055EEu
#define tally_reward_texts_4_ADDRESS 0x005604u
#define tally_reward_texts_5_ADDRESS 0x00561Au
#define tally_reward_texts_6_ADDRESS 0x005630u
#define tally_reward_texts_7_ADDRESS 0x005646u
#define unused_text_data_00565d_ADDRESS 0x00565Du
#define tally_ratio_text_ADDRESS 0x00565Eu
#define unused_text_data_005677_ADDRESS 0x005677u
#define tally_ratio_1up_text_ADDRESS 0x005678u
#define tally_ratio_2up_text_ADDRESS 0x005682u
#define tally_ratio_3up_text_ADDRESS 0x00568Cu
#define tally_ratio_4up_text_ADDRESS 0x005696u
#define code_table_005860_ADDRESS 0x005860u
#define code_table_0058dc_ADDRESS 0x0058DCu
#define code_table_005912_ADDRESS 0x005912u
#define code_table_00598c_ADDRESS 0x00598Cu
#define code_table_0059be_ADDRESS 0x0059BEu
#define code_table_005a5c_ADDRESS 0x005A5Cu
#define code_table_005b06_ADDRESS 0x005B06u
#define code_table_005b30_ADDRESS 0x005B30u
#define code_table_005b74_ADDRESS 0x005B74u
#define code_table_005c62_ADDRESS 0x005C62u
#define code_table_005cc4_ADDRESS 0x005CC4u
#define code_table_005daa_ADDRESS 0x005DAAu
#define code_table_0060a2_ADDRESS 0x0060A2u
#define code_table_0060c8_ADDRESS 0x0060C8u
#define code_table_0067e4_ADDRESS 0x0067E4u
#define code_table_00680a_ADDRESS 0x00680Au
#define code_table_00695c_ADDRESS 0x00695Cu
#define code_table_006aba_ADDRESS 0x006ABAu
#define code_table_006b52_ADDRESS 0x006B52u
#define bonus_total_text_ADDRESS 0x006BFCu
#define bonus_1up_text_ADDRESS 0x006C0Cu
#define bonus_2up_text_ADDRESS 0x006C16u
#define bonus_3up_text_ADDRESS 0x006C20u
#define bonus_4up_text_ADDRESS 0x006C2Au
#define bonus_perfect_1up_text_ADDRESS 0x006E14u
#define bonus_perfect_2up_text_ADDRESS 0x006E22u
#define bonus_perfect_3up_text_ADDRESS 0x006E30u
#define bonus_perfect_4up_text_ADDRESS 0x006E3Eu
#define bonus_reward_text_ADDRESS 0x006F9Eu
#define text_006fae_ADDRESS 0x006FAEu
#define text_006fb6_ADDRESS 0x006FB6u
#define text_006fbe_ADDRESS 0x006FBEu
#define text_006fc6_ADDRESS 0x006FC6u
#define bounty_spawn_script_pointers_ADDRESS 0x0071CAu
#define code_table_0073b8_ADDRESS 0x0073B8u
#define code_table_0075e4_ADDRESS 0x0075E4u
#define object_phase_sound_pairs_ADDRESS 0x0077DEu
#define animation_bases_0078b6_ADDRESS 0x0078B6u
#define object_colour_override_by_speed_ADDRESS 0x00790Cu
#define horse_rider_states_ADDRESS 0x007A74u
#define code_table_007c8c_ADDRESS 0x007C8Cu
#define animation_bases_007d22_ADDRESS 0x007D22u
#define code_table_007db4_ADDRESS 0x007DB4u
#define base_records_007dea_ADDRESS 0x007DEAu
#define base_records_007df2_ADDRESS 0x007DF2u
#define base_records_007dfc_ADDRESS 0x007DFCu
#define code_table_007e14_ADDRESS 0x007E14u
#define animation_table_007e54_ADDRESS 0x007E54u
#define animation_table_007e68_ADDRESS 0x007E68u
#define animation_table_007e7c_ADDRESS 0x007E7Cu
#define animation_table_007e90_ADDRESS 0x007E90u
#define animation_007ea4_ADDRESS 0x007EA4u
#define animation_stream_007eac_ADDRESS 0x007EACu
#define animation_stream_007ebe_ADDRESS 0x007EBEu
#define animation_007ed0_ADDRESS 0x007ED0u
#define animation_stream_007ed8_ADDRESS 0x007ED8u
#define animation_stream_007eea_ADDRESS 0x007EEAu
#define animation_007efc_ADDRESS 0x007EFCu
#define animation_stream_007f04_ADDRESS 0x007F04u
#define animation_stream_007f0e_ADDRESS 0x007F0Eu
#define animation_007f18_ADDRESS 0x007F18u
#define animation_stream_007f28_ADDRESS 0x007F28u
#define animation_007f32_ADDRESS 0x007F32u
#define animation_stream_007f3a_ADDRESS 0x007F3Au
#define animation_007f44_ADDRESS 0x007F44u
#define animation_stream_007f4c_ADDRESS 0x007F4Cu
#define pose_table_007f56_ADDRESS 0x007F56u
#define pose_007f82_ADDRESS 0x007F82u
#define pose_007f90_ADDRESS 0x007F90u
#define pose_007f9e_ADDRESS 0x007F9Eu
#define pose_007fac_ADDRESS 0x007FACu
#define pose_007fba_ADDRESS 0x007FBAu
#define pose_007fc8_ADDRESS 0x007FC8u
#define pose_007fd6_ADDRESS 0x007FD6u
#define pose_007fe4_ADDRESS 0x007FE4u
#define pose_007ff2_ADDRESS 0x007FF2u
#define half_fraction_value_ADDRESS 0x008000u
#define pose_00800e_ADDRESS 0x00800Eu
#define animation_table_00801c_ADDRESS 0x00801Cu
#define animation_00802c_ADDRESS 0x00802Cu
#define animation_stream_008034_ADDRESS 0x008034u
#define animation_stream_00803e_ADDRESS 0x00803Eu
#define animation_008048_ADDRESS 0x008048u
#define animation_stream_008050_ADDRESS 0x008050u
#define animation_stream_00805a_ADDRESS 0x00805Au
#define animation_008064_ADDRESS 0x008064u
#define animation_stream_00806c_ADDRESS 0x00806Cu
#define animation_stream_008076_ADDRESS 0x008076u
#define pose_table_008080_ADDRESS 0x008080u
#define pose_008094_ADDRESS 0x008094u
#define pose_array_0080b2_ADDRESS 0x0080B2u
#define pose_array_0080b3_ADDRESS 0x0080B3u
#define pose_array_0080b4_ADDRESS 0x0080B4u
#define pose_array_0080b6_ADDRESS 0x0080B6u
#define pose_array_0080b7_ADDRESS 0x0080B7u
#define pose_array_0080b8_ADDRESS 0x0080B8u
#define pose_array_0080ba_ADDRESS 0x0080BAu
#define pose_0080be_ADDRESS 0x0080BEu
#define pose_array_0080dc_ADDRESS 0x0080DCu
#define pose_array_0080dd_ADDRESS 0x0080DDu
#define pose_array_0080de_ADDRESS 0x0080DEu
#define pose_0080e0_ADDRESS 0x0080E0u
#define pose_array_0080fe_ADDRESS 0x0080FEu
#define pose_array_0080ff_ADDRESS 0x0080FFu
#define pose_array_008100_ADDRESS 0x008100u
#define pose_array_008102_ADDRESS 0x008102u
#define pose_008104_ADDRESS 0x008104u
#define pose_array_008122_ADDRESS 0x008122u
#define pose_008124_ADDRESS 0x008124u
#define pose_array_008142_ADDRESS 0x008142u
#define pose_array_008143_ADDRESS 0x008143u
#define kind_zero_animations_ADDRESS 0x008144u
#define kind_zero_animations_0_ADDRESS 0x008150u
#define kind_zero_animations_0_stream_0_ADDRESS 0x008158u
#define kind_zero_animations_0_stream_1_ADDRESS 0x008166u
#define kind_zero_animations_1_ADDRESS 0x008174u
#define kind_zero_animations_1_stream_0_ADDRESS 0x00817Cu
#define kind_zero_animations_1_stream_1_ADDRESS 0x008186u
#define kind_zero_animations_poses_ADDRESS 0x008190u
#define kind_zero_animations_poses_0_ADDRESS 0x0081A0u
#define kind_zero_animations_poses_0_array_0_ADDRESS 0x0081BEu
#define kind_zero_animations_poses_0_array_1_ADDRESS 0x0081BFu
#define kind_zero_animations_poses_0_array_2_ADDRESS 0x0081C0u
#define kind_zero_animations_poses_0_array_3_ADDRESS 0x0081C2u
#define kind_zero_animations_poses_0_array_5_ADDRESS 0x0081C3u
#define kind_zero_animations_poses_0_array_4_ADDRESS 0x0081C4u
#define kind_zero_animations_poses_0_array_6_ADDRESS 0x0081C6u
#define kind_zero_animations_poses_1_ADDRESS 0x0081CAu
#define kind_zero_animations_poses_1_array_0_ADDRESS 0x0081E8u
#define kind_zero_animations_poses_1_array_1_ADDRESS 0x0081E9u
#define kind_zero_animations_poses_1_array_2_ADDRESS 0x0081EAu
#define kind_zero_animations_poses_2_ADDRESS 0x0081ECu
#define kind_zero_animations_poses_2_array_2_ADDRESS 0x00820Au
#define kind_zero_animations_poses_3_ADDRESS 0x00820Cu
#define kind_zero_animations_poses_3_array_2_ADDRESS 0x00822Au
#define animation_table_00822c_ADDRESS 0x00822Cu
#define animation_008234_ADDRESS 0x008234u
#define animation_stream_00823c_ADDRESS 0x00823Cu
#define animation_stream_008240_ADDRESS 0x008240u
#define animation_table_008244_ADDRESS 0x008244u
#define animation_00824c_ADDRESS 0x00824Cu
#define animation_stream_008254_ADDRESS 0x008254u
#define animation_stream_008258_ADDRESS 0x008258u
#define animation_table_00825c_ADDRESS 0x00825Cu
#define animation_008264_ADDRESS 0x008264u
#define animation_stream_00826c_ADDRESS 0x00826Cu
#define animation_stream_008270_ADDRESS 0x008270u
#define animation_table_008274_ADDRESS 0x008274u
#define animation_00827c_ADDRESS 0x00827Cu
#define animation_stream_008284_ADDRESS 0x008284u
#define animation_stream_008288_ADDRESS 0x008288u
#define pose_table_00828c_ADDRESS 0x00828Cu
#define pose_0082b0_ADDRESS 0x0082B0u
#define pose_array_0082ce_ADDRESS 0x0082CEu
#define pose_array_0082cf_ADDRESS 0x0082CFu
#define pose_array_0082d0_ADDRESS 0x0082D0u
#define pose_array_0082d2_ADDRESS 0x0082D2u
#define pose_array_0082d3_ADDRESS 0x0082D3u
#define pose_array_0082d4_ADDRESS 0x0082D4u
#define pose_array_0082d6_ADDRESS 0x0082D6u
#define pose_0082da_ADDRESS 0x0082DAu
#define pose_array_0082f8_ADDRESS 0x0082F8u
#define pose_array_0082f9_ADDRESS 0x0082F9u
#define pose_array_0082fa_ADDRESS 0x0082FAu
#define pose_array_0082fc_ADDRESS 0x0082FCu
#define pose_0082fe_ADDRESS 0x0082FEu
#define pose_array_00831c_ADDRESS 0x00831Cu
#define pose_array_00831d_ADDRESS 0x00831Du
#define pose_array_00831e_ADDRESS 0x00831Eu
#define pose_array_008320_ADDRESS 0x008320u
#define pose_008322_ADDRESS 0x008322u
#define pose_array_008340_ADDRESS 0x008340u
#define pose_array_008341_ADDRESS 0x008341u
#define pose_008342_ADDRESS 0x008342u
#define pose_008360_ADDRESS 0x008360u
#define pose_array_00837e_ADDRESS 0x00837Eu
#define pose_array_00837f_ADDRESS 0x00837Fu
#define pose_008380_ADDRESS 0x008380u
#define pose_00839e_ADDRESS 0x00839Eu
#define pose_array_0083bc_ADDRESS 0x0083BCu
#define pose_array_0083bd_ADDRESS 0x0083BDu
#define pose_0083be_ADDRESS 0x0083BEu
#define animation_table_0083dc_ADDRESS 0x0083DCu
#define animation_0083e4_ADDRESS 0x0083E4u
#define animation_stream_0083e8_ADDRESS 0x0083E8u
#define animation_table_0083ec_ADDRESS 0x0083ECu
#define animation_0083f4_ADDRESS 0x0083F4u
#define animation_stream_0083f8_ADDRESS 0x0083F8u
#define pose_table_0083fc_ADDRESS 0x0083FCu
#define pose_008408_ADDRESS 0x008408u
#define pose_array_008426_ADDRESS 0x008426u
#define pose_array_008427_ADDRESS 0x008427u
#define pose_array_008428_ADDRESS 0x008428u
#define pose_array_00842a_ADDRESS 0x00842Au
#define pose_array_00842b_ADDRESS 0x00842Bu
#define pose_array_00842c_ADDRESS 0x00842Cu
#define pose_array_00842e_ADDRESS 0x00842Eu
#define pose_008432_ADDRESS 0x008432u
#define pose_array_008450_ADDRESS 0x008450u
#define pose_array_008451_ADDRESS 0x008451u
#define pose_array_008452_ADDRESS 0x008452u
#define pose_008454_ADDRESS 0x008454u
#define pose_array_008472_ADDRESS 0x008472u
#define pose_array_008473_ADDRESS 0x008473u
#define pose_array_008474_ADDRESS 0x008474u
#define player_score_display_addresses_ADDRESS 0x0087B6u
#define word_map_008a28_ADDRESS 0x008A28u
#define word_map_008a64_ADDRESS 0x008A64u
#define word_map_008aa0_ADDRESS 0x008AA0u
#define word_map_008adc_ADDRESS 0x008ADCu
#define word_map_008b18_ADDRESS 0x008B18u
#define bcd_powers_of_two_ADDRESS 0x008BBEu
#define font_0090ec_ADDRESS 0x0090ECu
#define font_0091b0_ADDRESS 0x0091B0u
#define text_area_tile_addresses_ADDRESS 0x009892u
#define continue_prompt_text_ADDRESS 0x009950u
#define game_texts_0_ADDRESS 0x0099F2u
#define game_texts_1_ADDRESS 0x009A02u
#define game_texts_2_ADDRESS 0x009A12u
#define game_texts_3_ADDRESS 0x009A3Au
#define game_texts_4_ADDRESS 0x009A4Au
#define game_texts_5_ADDRESS 0x009A5Eu
#define game_texts_6_ADDRESS 0x009A76u
#define game_texts_7_ADDRESS 0x009A8Eu
#define game_texts_8_ADDRESS 0x009AAEu
#define game_texts_9_ADDRESS 0x009ADEu
#define game_texts_10_ADDRESS 0x009AECu
#define game_texts_11_ADDRESS 0x009AFEu
#define game_texts_12_ADDRESS 0x009B08u
#define game_texts_13_ADDRESS 0x009B14u
#define game_texts_14_ADDRESS 0x009B22u
#define game_texts_15_ADDRESS 0x009B38u
#define game_texts_16_ADDRESS 0x009B3Eu
#define game_texts_18_ADDRESS 0x009B46u
#define game_texts_20_ADDRESS 0x009B56u
#define game_texts_21_ADDRESS 0x009B72u
#define rom_test_texts_3_ADDRESS 0x009C56u
#define rom_test_texts_4_ADDRESS 0x009C66u
#define rom_test_texts_1_ADDRESS 0x009C76u
#define rom_test_texts_2_ADDRESS 0x009C88u
#define rom_test_texts_5_ADDRESS 0x009CB2u
#define rom_test_texts_9_ADDRESS 0x009CDCu
#define rom_test_texts_10_ADDRESS 0x009CE4u
#define rom_test_texts_11_ADDRESS 0x009D42u
#define rom_test_texts_12_ADDRESS 0x009D4Cu
#define rom_test_texts_13_ADDRESS 0x009D56u
#define rom_test_texts_14_ADDRESS 0x009D60u
#define rom_test_texts_15_ADDRESS 0x009D6Au
#define stage_texts_0_ADDRESS 0x009E04u
#define stage_texts_1_ADDRESS 0x009E12u
#define stage_texts_3_ADDRESS 0x009E32u
#define stage_texts_4_ADDRESS 0x009E3Eu
#define stage_texts_5_ADDRESS 0x009E68u
#define stage_texts_6_ADDRESS 0x009E7Au
#define stage_texts_7_ADDRESS 0x009E90u
#define stage_texts_8_ADDRESS 0x009EA8u
#define stage_texts_9_ADDRESS 0x009EB8u
#define stage_texts_10_ADDRESS 0x009EC8u
#define stage_texts_11_ADDRESS 0x009ED8u
#define stage_texts_12_ADDRESS 0x009EF8u
#define stage_texts_13_ADDRESS 0x009F18u
#define stage_texts_16_ADDRESS 0x009F2Eu
#define stage_texts_17_ADDRESS 0x009F3Eu
#define stage_texts_18_ADDRESS 0x009F4Eu
#define stage_texts_19_ADDRESS 0x009F5Cu
#define stage_texts_20_ADDRESS 0x009F6Eu
#define stage_texts_32_ADDRESS 0x009F80u
#define data_009fb4_ADDRESS 0x009FB4u
#define dark_horse_animations_4_stream_0_call_frame_1_ADDRESS 0x009FD8u
#define dark_horse_animations_8_stream_7_hold_call_frame_1_ADDRESS 0x009FF2u
#define el_greco_animations_0_stream_8_call_frame_1_ADDRESS 0x00A00Au
#define el_greco_animations_5_stream_9_call_frame_1_ADDRESS 0x00A022u
#define paco_loco_animations_0_stream_3_call_frame_1_ADDRESS 0x00A032u
#define paco_loco_animations_5_stream_7_call_frame_1_ADDRESS 0x00A048u
#define big_digit_patterns_ADDRESS 0x00A058u
#define code_table_00a390_ADDRESS 0x00A390u
#define code_table_00a3ae_ADDRESS 0x00A3AEu
#define code_table_00a5b8_ADDRESS 0x00A5B8u
#define enter_initials_text_ADDRESS 0x00A726u
#define initials_1up_text_ADDRESS 0x00A740u
#define initials_2up_text_ADDRESS 0x00A74Au
#define initials_3up_text_ADDRESS 0x00A754u
#define initials_4up_text_ADDRESS 0x00A75Eu
#define ranking_texts_0_ADDRESS 0x00A7A0u
#define ranking_texts_1_ADDRESS 0x00A7A6u
#define ranking_texts_2_ADDRESS 0x00A7ACu
#define ranking_texts_3_ADDRESS 0x00A7B2u
#define ranking_texts_4_ADDRESS 0x00A7B8u
#define ranking_texts_5_ADDRESS 0x00A7BEu
#define ranking_texts_6_ADDRESS 0x00A7C4u
#define ranking_texts_7_ADDRESS 0x00A7CAu
#define ranking_texts_8_ADDRESS 0x00A7D0u
#define ranking_texts_9_ADDRESS 0x00A7D6u
#define text_00aa5a_ADDRESS 0x00AA5Au
#define default_scores_ADDRESS 0x00AC54u
#define default_scores_9_ADDRESS 0x00AC7Cu
#define default_scores_8_ADDRESS 0x00AC84u
#define default_scores_7_ADDRESS 0x00AC8Cu
#define default_scores_6_ADDRESS 0x00AC94u
#define default_scores_5_ADDRESS 0x00AC9Cu
#define default_scores_4_ADDRESS 0x00ACA4u
#define default_scores_3_ADDRESS 0x00ACACu
#define default_scores_2_ADDRESS 0x00ACB4u
#define default_scores_1_ADDRESS 0x00ACBCu
#define default_scores_0_ADDRESS 0x00ACC4u
#define code_table_00ace8_ADDRESS 0x00ACE8u
#define code_table_00ad06_ADDRESS 0x00AD06u
#define code_table_00addc_ADDRESS 0x00ADDCu
#define high_score_texts_0_ADDRESS 0x00AF5Eu
#define high_score_texts_1_ADDRESS 0x00AF78u
#define high_score_texts_2_ADDRESS 0x00AF92u
#define high_score_texts_3_ADDRESS 0x00AFACu
#define high_score_texts_4_ADDRESS 0x00AFC6u
#define high_score_texts_5_ADDRESS 0x00AFE0u
#define high_score_texts_6_ADDRESS 0x00AFFAu
#define high_score_texts_7_ADDRESS 0x00B014u
#define high_score_texts_8_ADDRESS 0x00B02Eu
#define high_score_texts_9_ADDRESS 0x00B048u
#define high_score_texts_10_ADDRESS 0x00B062u
#define high_score_texts_11_ADDRESS 0x00B07Cu
#define high_score_texts_12_ADDRESS 0x00B096u
#define high_score_texts_13_ADDRESS 0x00B0B0u
#define high_score_texts_14_ADDRESS 0x00B0CAu
#define high_score_texts_15_ADDRESS 0x00B0E4u
#define high_score_texts_16_ADDRESS 0x00B0FEu
#define high_score_texts_17_ADDRESS 0x00B118u
#define high_score_texts_18_ADDRESS 0x00B132u
#define high_score_texts_19_ADDRESS 0x00B14Cu
#define high_score_texts_20_ADDRESS 0x00B166u
#define code_table_00b218_ADDRESS 0x00B218u
#define colour_editor_area_key_handlers_ADDRESS 0x00B23Cu
#define colour_editor_palette_key_handlers_ADDRESS 0x00B2ECu
#define colour_editor_area_last_palette_ADDRESS 0x00B334u
#define colour_editor_entry_key_handlers_ADDRESS 0x00B396u
#define colour_editor_red_key_handlers_ADDRESS 0x00B41Au
#define colour_editor_green_key_handlers_ADDRESS 0x00B49Eu
#define colour_editor_blue_key_handlers_ADDRESS 0x00B522u
#define colour_editor_area_base_addresses_ADDRESS 0x00B710u
#define text_00b842_ADDRESS 0x00B842u
#define text_table_00b876_ADDRESS 0x00B876u
#define text_00b886_ADDRESS 0x00B886u
#define text_00b890_ADDRESS 0x00B890u
#define text_00b89a_ADDRESS 0x00B89Au
#define text_00b8a4_ADDRESS 0x00B8A4u
#define colour_editor_screen_places_ADDRESS 0x00B8AEu
#define code_table_00b900_ADDRESS 0x00B900u
#define sprite_editor_index_key_handlers_ADDRESS 0x00B94Au
#define sprite_editor_priority_key_handlers_ADDRESS 0x00B9E4u
#define sprite_editor_attributes_key_handlers_ADDRESS 0x00BA54u
#define sprite_editor_code_key_handlers_ADDRESS 0x00BACEu
#define sprite_editor_colour_key_handlers_ADDRESS 0x00BB4Au
#define sprite_editor_x_key_handlers_ADDRESS 0x00BBB2u
#define sprite_editor_y_key_handlers_ADDRESS 0x00BC1Au
#define sprite_editor_zoom_y_key_handlers_ADDRESS 0x00BC82u
#define sprite_editor_zoom_x_key_handlers_ADDRESS 0x00BCEAu
#define sprite_editor_effect_key_handlers_ADDRESS 0x00BD52u
#define sprite_editor_code_step_key_handlers_ADDRESS 0x00BDBAu
#define text_00c1c8_ADDRESS 0x00C1C8u
#define scroll_layer_entries_ADDRESS 0x00C3AAu
#define code_table_00c532_ADDRESS 0x00C532u
#define code_table_00c88a_ADDRESS 0x00C88Au
#define unused_graphics_check_sum_pointer_list_ADDRESS 0x00C9EEu
#define expected_graphics_sums_ADDRESS 0x00CC98u
#define palette_record_00d1aa_ADDRESS 0x00D1AAu
#define palette_record_00d1bc_ADDRESS 0x00D1BCu
#define palette_list_00d1c2_ADDRESS 0x00D1C2u
#define palettes_00d1e2_ADDRESS 0x00D1E2u
#define palettes_00d202_ADDRESS 0x00D202u
#define palettes_00d222_ADDRESS 0x00D222u
#define palettes_00d242_ADDRESS 0x00D242u
#define palettes_00d262_ADDRESS 0x00D262u
#define palettes_00d282_ADDRESS 0x00D282u
#define palettes_00d2a2_ADDRESS 0x00D2A2u
#define palettes_00d2c2_ADDRESS 0x00D2C2u
#define palette_list_00d2e2_ADDRESS 0x00D2E2u
#define palettes_00d362_ADDRESS 0x00D362u
#define palettes_00d382_ADDRESS 0x00D382u
#define palettes_00d3a2_ADDRESS 0x00D3A2u
#define unused_palette_data_00d3e2_ADDRESS 0x00D3E2u
#define palette_steps_00d452_ADDRESS 0x00D452u
#define palette_list_00d462_ADDRESS 0x00D462u
#define palette_list_00d482_ADDRESS 0x00D482u
#define palette_list_00d4a2_ADDRESS 0x00D4A2u
#define palette_list_00d4c2_ADDRESS 0x00D4C2u
#define palette_steps_00d542_ADDRESS 0x00D542u
#define palette_list_00d552_ADDRESS 0x00D552u
#define palette_steps_00d572_ADDRESS 0x00D572u
#define palette_list_00d582_ADDRESS 0x00D582u
#define palette_steps_00d5a2_ADDRESS 0x00D5A2u
#define palette_list_00d5b2_ADDRESS 0x00D5B2u
#define palette_steps_00d5d2_ADDRESS 0x00D5D2u
#define palette_list_00d5e2_ADDRESS 0x00D5E2u
#define palettes_00d602_ADDRESS 0x00D602u
#define unused_palette_data_00d622_ADDRESS 0x00D622u
#define palettes_00d642_ADDRESS 0x00D642u
#define palettes_00d662_ADDRESS 0x00D662u
#define unused_palette_data_00d682_ADDRESS 0x00D682u
#define palettes_00d6a2_ADDRESS 0x00D6A2u
#define palettes_00d6c2_ADDRESS 0x00D6C2u
#define palettes_00d6e2_ADDRESS 0x00D6E2u
#define palettes_00d702_ADDRESS 0x00D702u
#define palettes_00d722_ADDRESS 0x00D722u
#define palettes_00d742_ADDRESS 0x00D742u
#define palettes_00d762_ADDRESS 0x00D762u
#define palettes_00d782_ADDRESS 0x00D782u
#define palettes_00d7a2_ADDRESS 0x00D7A2u
#define palettes_00d7c2_ADDRESS 0x00D7C2u
#define palettes_00d7e2_ADDRESS 0x00D7E2u
#define palettes_00d802_ADDRESS 0x00D802u
#define palettes_00d822_ADDRESS 0x00D822u
#define palettes_00d842_ADDRESS 0x00D842u
#define palettes_00d862_ADDRESS 0x00D862u
#define palettes_00d882_ADDRESS 0x00D882u
#define palettes_00d8a2_ADDRESS 0x00D8A2u
#define palettes_00d8c2_ADDRESS 0x00D8C2u
#define fade_00d902_ADDRESS 0x00D902u
#define fade_00d904_ADDRESS 0x00D904u
#define fade_00d90e_ADDRESS 0x00D90Eu
#define fade_00d918_ADDRESS 0x00D918u
#define fade_00d922_ADDRESS 0x00D922u
#define palette_record_00d932_ADDRESS 0x00D932u
#define palette_list_00d940_ADDRESS 0x00D940u
#define palettes_00d960_ADDRESS 0x00D960u
#define palettes_00d980_ADDRESS 0x00D980u
#define palettes_00d9a0_ADDRESS 0x00D9A0u
#define palettes_00d9c0_ADDRESS 0x00D9C0u
#define palettes_00d9e0_ADDRESS 0x00D9E0u
#define palettes_00da00_ADDRESS 0x00DA00u
#define palettes_00da20_ADDRESS 0x00DA20u
#define palette_record_00da40_ADDRESS 0x00DA40u
#define palette_list_00da4e_ADDRESS 0x00DA4Eu
#define palettes_00da6e_ADDRESS 0x00DA6Eu
#define palettes_00da8e_ADDRESS 0x00DA8Eu
#define palettes_00daae_ADDRESS 0x00DAAEu
#define palettes_00dace_ADDRESS 0x00DACEu
#define palettes_00daee_ADDRESS 0x00DAEEu
#define palettes_00db0e_ADDRESS 0x00DB0Eu
#define palettes_00db2e_ADDRESS 0x00DB2Eu
#define palettes_00db4e_ADDRESS 0x00DB4Eu
#define palette_record_00db6e_ADDRESS 0x00DB6Eu
#define palette_list_00db7c_ADDRESS 0x00DB7Cu
#define palettes_00db9c_ADDRESS 0x00DB9Cu
#define palette_record_00dbbc_ADDRESS 0x00DBBCu
#define palette_list_00dbce_ADDRESS 0x00DBCEu
#define palettes_00dc4e_ADDRESS 0x00DC4Eu
#define palettes_00dc6e_ADDRESS 0x00DC6Eu
#define palettes_00dc8e_ADDRESS 0x00DC8Eu
#define palettes_00dcae_ADDRESS 0x00DCAEu
#define palette_record_00dcce_ADDRESS 0x00DCCEu
#define palette_list_00dce0_ADDRESS 0x00DCE0u
#define palettes_00dd60_ADDRESS 0x00DD60u
#define palettes_00dd80_ADDRESS 0x00DD80u
#define palettes_00dda0_ADDRESS 0x00DDA0u
#define palettes_00ddc0_ADDRESS 0x00DDC0u
#define palette_record_00dde0_ADDRESS 0x00DDE0u
#define palette_list_00ddf2_ADDRESS 0x00DDF2u
#define palettes_00de72_ADDRESS 0x00DE72u
#define palette_record_00de92_ADDRESS 0x00DE92u
#define palette_record_00dea4_ADDRESS 0x00DEA4u
#define palette_list_00deb6_ADDRESS 0x00DEB6u
#define palette_list_00ded6_ADDRESS 0x00DED6u
#define palette_list_00def6_ADDRESS 0x00DEF6u
#define palettes_00df76_ADDRESS 0x00DF76u
#define palettes_00df96_ADDRESS 0x00DF96u
#define palettes_00dfb6_ADDRESS 0x00DFB6u
#define palettes_00dfd6_ADDRESS 0x00DFD6u
#define unused_palette_data_00dff6_ADDRESS 0x00DFF6u
#define palettes_00e016_ADDRESS 0x00E016u
#define palettes_00e036_ADDRESS 0x00E036u
#define palette_record_00e056_ADDRESS 0x00E056u
#define palette_record_00e068_ADDRESS 0x00E068u
#define palette_record_00e07a_ADDRESS 0x00E07Au
#define palette_record_00e084_ADDRESS 0x00E084u
#define palette_list_00e08e_ADDRESS 0x00E08Eu
#define palettes_00e0ae_ADDRESS 0x00E0AEu
#define palette_record_00e0ce_ADDRESS 0x00E0CEu
#define palette_list_00e0d4_ADDRESS 0x00E0D4u
#define palettes_00e0f4_ADDRESS 0x00E0F4u
#define palettes_00e114_ADDRESS 0x00E114u
#define palettes_00e134_ADDRESS 0x00E134u
#define palettes_00e154_ADDRESS 0x00E154u
#define palette_record_00e174_ADDRESS 0x00E174u
#define palette_list_00e17a_ADDRESS 0x00E17Au
#define palette_record_00e19a_ADDRESS 0x00E19Au
#define palette_list_00e1a0_ADDRESS 0x00E1A0u
#define test_text_white_palette_ADDRESS 0x00E1C0u
#define test_text_red_palette_ADDRESS 0x00E1E0u
#define palettes_00e200_ADDRESS 0x00E200u
#define palettes_00e220_ADDRESS 0x00E220u
#define palettes_00e240_ADDRESS 0x00E240u
#define palette_record_00e260_ADDRESS 0x00E260u
#define palette_list_00e26e_ADDRESS 0x00E26Eu
#define palette_list_00e28e_ADDRESS 0x00E28Eu
#define palettes_00e2ae_ADDRESS 0x00E2AEu
#define palettes_00e2ce_ADDRESS 0x00E2CEu
#define palettes_00e2ee_ADDRESS 0x00E2EEu
#define palettes_00e30e_ADDRESS 0x00E30Eu
#define palettes_00e32e_ADDRESS 0x00E32Eu
#define palettes_00e34e_ADDRESS 0x00E34Eu
#define palettes_00e36e_ADDRESS 0x00E36Eu
#define palettes_00e38e_ADDRESS 0x00E38Eu
#define palettes_00e3ae_ADDRESS 0x00E3AEu
#define palettes_00e3ce_ADDRESS 0x00E3CEu
#define palettes_00e3ee_ADDRESS 0x00E3EEu
#define palettes_00e40e_ADDRESS 0x00E40Eu
#define palettes_00e42e_ADDRESS 0x00E42Eu
#define palettes_00e44e_ADDRESS 0x00E44Eu
#define palette_steps_00e46e_ADDRESS 0x00E46Eu
#define unused_palette_data_00e47a_ADDRESS 0x00E47Au
#define palette_list_00e482_ADDRESS 0x00E482u
#define palette_list_00e4a2_ADDRESS 0x00E4A2u
#define palette_list_00e4c2_ADDRESS 0x00E4C2u
#define fade_00e542_ADDRESS 0x00E542u
#define palettes_00e54c_ADDRESS 0x00E54Cu
#define palettes_00e56c_ADDRESS 0x00E56Cu
#define palettes_00e58c_ADDRESS 0x00E58Cu
#define palettes_00e5ac_ADDRESS 0x00E5ACu
#define palettes_00e5cc_ADDRESS 0x00E5CCu
#define palettes_00e5ec_ADDRESS 0x00E5ECu
#define palettes_00e60c_ADDRESS 0x00E60Cu
#define palettes_00e62c_ADDRESS 0x00E62Cu
#define palettes_00e64c_ADDRESS 0x00E64Cu
#define palettes_00e66c_ADDRESS 0x00E66Cu
#define palettes_00e68c_ADDRESS 0x00E68Cu
#define palettes_00e6ac_ADDRESS 0x00E6ACu
#define palettes_00e6cc_ADDRESS 0x00E6CCu
#define palettes_00e6ec_ADDRESS 0x00E6ECu
#define palettes_00e70c_ADDRESS 0x00E70Cu
#define palettes_00e72c_ADDRESS 0x00E72Cu
#define palettes_00e74c_ADDRESS 0x00E74Cu
#define palettes_00e76c_ADDRESS 0x00E76Cu
#define palettes_00e78c_ADDRESS 0x00E78Cu
#define palettes_00e7ac_ADDRESS 0x00E7ACu
#define palettes_00e7cc_ADDRESS 0x00E7CCu
#define palettes_00e7ec_ADDRESS 0x00E7ECu
#define palettes_00e80c_ADDRESS 0x00E80Cu
#define palettes_00e82c_ADDRESS 0x00E82Cu
#define palettes_00e84c_ADDRESS 0x00E84Cu
#define palettes_00e86c_ADDRESS 0x00E86Cu
#define palettes_00e88c_ADDRESS 0x00E88Cu
#define palettes_00e8ac_ADDRESS 0x00E8ACu
#define palettes_00e8cc_ADDRESS 0x00E8CCu
#define palettes_00e8ec_ADDRESS 0x00E8ECu
#define palettes_00e90c_ADDRESS 0x00E90Cu
#define palettes_00e92c_ADDRESS 0x00E92Cu
#define palettes_00e94c_ADDRESS 0x00E94Cu
#define palettes_00e96c_ADDRESS 0x00E96Cu
#define palettes_00e98c_ADDRESS 0x00E98Cu
#define palettes_00e9ac_ADDRESS 0x00E9ACu
#define palettes_00e9cc_ADDRESS 0x00E9CCu
#define palettes_00e9ec_ADDRESS 0x00E9ECu
#define palettes_00ea0c_ADDRESS 0x00EA0Cu
#define palettes_00ea2c_ADDRESS 0x00EA2Cu
#define palettes_00ea4c_ADDRESS 0x00EA4Cu
#define palettes_00ea6c_ADDRESS 0x00EA6Cu
#define palettes_00ea8c_ADDRESS 0x00EA8Cu
#define palettes_00eaac_ADDRESS 0x00EAACu
#define palettes_00eacc_ADDRESS 0x00EACCu
#define palettes_00eaec_ADDRESS 0x00EAECu
#define palettes_00eb0c_ADDRESS 0x00EB0Cu
#define palettes_00eb2c_ADDRESS 0x00EB2Cu
#define palette_steps_00eb4c_ADDRESS 0x00EB4Cu
#define unused_palette_data_00eb58_ADDRESS 0x00EB58u
#define palette_list_00eb60_ADDRESS 0x00EB60u
#define palette_list_00eb80_ADDRESS 0x00EB80u
#define palette_list_00eba0_ADDRESS 0x00EBA0u
#define palettes_00ec20_ADDRESS 0x00EC20u
#define palettes_00ec40_ADDRESS 0x00EC40u
#define palettes_00ec60_ADDRESS 0x00EC60u
#define palettes_00ec80_ADDRESS 0x00EC80u
#define palettes_00eca0_ADDRESS 0x00ECA0u
#define palettes_00ecc0_ADDRESS 0x00ECC0u
#define palettes_00ece0_ADDRESS 0x00ECE0u
#define palettes_00ed00_ADDRESS 0x00ED00u
#define palettes_00ed20_ADDRESS 0x00ED20u
#define palettes_00ed40_ADDRESS 0x00ED40u
#define palettes_00ed60_ADDRESS 0x00ED60u
#define palettes_00ed80_ADDRESS 0x00ED80u
#define palettes_00eda0_ADDRESS 0x00EDA0u
#define palettes_00edc0_ADDRESS 0x00EDC0u
#define palettes_00ede0_ADDRESS 0x00EDE0u
#define palettes_00ee00_ADDRESS 0x00EE00u
#define palettes_00ee20_ADDRESS 0x00EE20u
#define palettes_00ee40_ADDRESS 0x00EE40u
#define palettes_00ee60_ADDRESS 0x00EE60u
#define palettes_00ee80_ADDRESS 0x00EE80u
#define palettes_00eea0_ADDRESS 0x00EEA0u
#define palettes_00eec0_ADDRESS 0x00EEC0u
#define palettes_00eee0_ADDRESS 0x00EEE0u
#define palettes_00ef00_ADDRESS 0x00EF00u
#define palettes_00ef20_ADDRESS 0x00EF20u
#define palettes_00ef40_ADDRESS 0x00EF40u
#define palettes_00ef60_ADDRESS 0x00EF60u
#define palettes_00ef80_ADDRESS 0x00EF80u
#define palettes_00efa0_ADDRESS 0x00EFA0u
#define palettes_00efc0_ADDRESS 0x00EFC0u
#define palettes_00efe0_ADDRESS 0x00EFE0u
#define palette_steps_00f000_ADDRESS 0x00F000u
#define unused_palette_data_00f00c_ADDRESS 0x00F00Cu
#define palette_list_00f014_ADDRESS 0x00F014u
#define palette_list_00f034_ADDRESS 0x00F034u
#define palette_list_00f054_ADDRESS 0x00F054u
#define palettes_00f0d4_ADDRESS 0x00F0D4u
#define palettes_00f0f4_ADDRESS 0x00F0F4u
#define palettes_00f114_ADDRESS 0x00F114u
#define palettes_00f134_ADDRESS 0x00F134u
#define palettes_00f154_ADDRESS 0x00F154u
#define palettes_00f174_ADDRESS 0x00F174u
#define palettes_00f194_ADDRESS 0x00F194u
#define palettes_00f1b4_ADDRESS 0x00F1B4u
#define palettes_00f1d4_ADDRESS 0x00F1D4u
#define palettes_00f1f4_ADDRESS 0x00F1F4u
#define palettes_00f214_ADDRESS 0x00F214u
#define palettes_00f234_ADDRESS 0x00F234u
#define palettes_00f254_ADDRESS 0x00F254u
#define palettes_00f274_ADDRESS 0x00F274u
#define palettes_00f294_ADDRESS 0x00F294u
#define palettes_00f2b4_ADDRESS 0x00F2B4u
#define palettes_00f2d4_ADDRESS 0x00F2D4u
#define palettes_00f2f4_ADDRESS 0x00F2F4u
#define palettes_00f314_ADDRESS 0x00F314u
#define palettes_00f334_ADDRESS 0x00F334u
#define palettes_00f354_ADDRESS 0x00F354u
#define palettes_00f374_ADDRESS 0x00F374u
#define palettes_00f394_ADDRESS 0x00F394u
#define palette_steps_00f3b4_ADDRESS 0x00F3B4u
#define unused_palette_data_00f3c0_ADDRESS 0x00F3C0u
#define palette_list_00f3c8_ADDRESS 0x00F3C8u
#define palette_list_00f3e8_ADDRESS 0x00F3E8u
#define palette_list_00f408_ADDRESS 0x00F408u
#define palettes_00f488_ADDRESS 0x00F488u
#define palettes_00f4a8_ADDRESS 0x00F4A8u
#define palettes_00f4c8_ADDRESS 0x00F4C8u
#define palettes_00f4e8_ADDRESS 0x00F4E8u
#define palettes_00f508_ADDRESS 0x00F508u
#define palettes_00f528_ADDRESS 0x00F528u
#define palettes_00f548_ADDRESS 0x00F548u
#define palettes_00f568_ADDRESS 0x00F568u
#define palettes_00f588_ADDRESS 0x00F588u
#define palettes_00f5a8_ADDRESS 0x00F5A8u
#define palettes_00f5c8_ADDRESS 0x00F5C8u
#define palettes_00f5e8_ADDRESS 0x00F5E8u
#define palettes_00f608_ADDRESS 0x00F608u
#define palettes_00f628_ADDRESS 0x00F628u
#define palettes_00f648_ADDRESS 0x00F648u
#define palettes_00f668_ADDRESS 0x00F668u
#define palettes_00f688_ADDRESS 0x00F688u
#define palettes_00f6a8_ADDRESS 0x00F6A8u
#define palettes_00f6c8_ADDRESS 0x00F6C8u
#define palettes_00f6e8_ADDRESS 0x00F6E8u
#define palettes_00f708_ADDRESS 0x00F708u
#define palettes_00f728_ADDRESS 0x00F728u
#define palettes_00f748_ADDRESS 0x00F748u
#define palettes_00f768_ADDRESS 0x00F768u
#define palettes_00f788_ADDRESS 0x00F788u
#define palettes_00f7a8_ADDRESS 0x00F7A8u
#define palettes_00f7c8_ADDRESS 0x00F7C8u
#define palettes_00f7e8_ADDRESS 0x00F7E8u
#define palettes_00f808_ADDRESS 0x00F808u
#define palettes_00f828_ADDRESS 0x00F828u
#define palettes_00f848_ADDRESS 0x00F848u
#define palettes_00f868_ADDRESS 0x00F868u
#define palette_steps_00f888_ADDRESS 0x00F888u
#define unused_palette_data_00f894_ADDRESS 0x00F894u
#define palette_list_00f89c_ADDRESS 0x00F89Cu
#define palette_list_00f8bc_ADDRESS 0x00F8BCu
#define palette_list_00f8dc_ADDRESS 0x00F8DCu
#define palettes_00f95c_ADDRESS 0x00F95Cu
#define palettes_00f97c_ADDRESS 0x00F97Cu
#define palettes_00f99c_ADDRESS 0x00F99Cu
#define palettes_00f9bc_ADDRESS 0x00F9BCu
#define palettes_00f9dc_ADDRESS 0x00F9DCu
#define palettes_00f9fc_ADDRESS 0x00F9FCu
#define palettes_00fa1c_ADDRESS 0x00FA1Cu
#define palettes_00fa3c_ADDRESS 0x00FA3Cu
#define palettes_00fa5c_ADDRESS 0x00FA5Cu
#define palettes_00fa7c_ADDRESS 0x00FA7Cu
#define palettes_00fa9c_ADDRESS 0x00FA9Cu
#define palettes_00fabc_ADDRESS 0x00FABCu
#define palettes_00fadc_ADDRESS 0x00FADCu
#define palettes_00fafc_ADDRESS 0x00FAFCu
#define palettes_00fb1c_ADDRESS 0x00FB1Cu
#define palettes_00fb3c_ADDRESS 0x00FB3Cu
#define palettes_00fb5c_ADDRESS 0x00FB5Cu
#define palettes_00fb7c_ADDRESS 0x00FB7Cu
#define palettes_00fb9c_ADDRESS 0x00FB9Cu
#define palettes_00fbbc_ADDRESS 0x00FBBCu
#define palettes_00fbdc_ADDRESS 0x00FBDCu
#define palettes_00fbfc_ADDRESS 0x00FBFCu
#define palettes_00fc1c_ADDRESS 0x00FC1Cu
#define palettes_00fc3c_ADDRESS 0x00FC3Cu
#define palettes_00fc5c_ADDRESS 0x00FC5Cu
#define palettes_00fc7c_ADDRESS 0x00FC7Cu
#define palettes_00fc9c_ADDRESS 0x00FC9Cu
#define palettes_00fcbc_ADDRESS 0x00FCBCu
#define palettes_00fcdc_ADDRESS 0x00FCDCu
#define palette_steps_00fcfc_ADDRESS 0x00FCFCu
#define unused_palette_data_00fd08_ADDRESS 0x00FD08u
#define palette_list_00fd10_ADDRESS 0x00FD10u
#define palette_list_00fd30_ADDRESS 0x00FD30u
#define palette_list_00fd50_ADDRESS 0x00FD50u
#define palettes_00fdd0_ADDRESS 0x00FDD0u
#define palettes_00fdf0_ADDRESS 0x00FDF0u
#define palettes_00fe10_ADDRESS 0x00FE10u
#define palettes_00fe30_ADDRESS 0x00FE30u
#define palettes_00fe50_ADDRESS 0x00FE50u
#define palettes_00fe70_ADDRESS 0x00FE70u
#define palettes_00fe90_ADDRESS 0x00FE90u
#define palettes_00feb0_ADDRESS 0x00FEB0u
#define palettes_00fed0_ADDRESS 0x00FED0u
#define palettes_00fef0_ADDRESS 0x00FEF0u
#define palettes_00ff10_ADDRESS 0x00FF10u
#define palettes_00ff30_ADDRESS 0x00FF30u
#define palettes_00ff50_ADDRESS 0x00FF50u
#define palettes_00ff70_ADDRESS 0x00FF70u
#define palettes_00ff90_ADDRESS 0x00FF90u
#define palettes_00ffb0_ADDRESS 0x00FFB0u
#define palettes_00ffd0_ADDRESS 0x00FFD0u
#define palettes_00fff0_ADDRESS 0x00FFF0u
#define palettes_010010_ADDRESS 0x010010u
#define palettes_010030_ADDRESS 0x010030u
#define palettes_010050_ADDRESS 0x010050u
#define palettes_010070_ADDRESS 0x010070u
#define palettes_010090_ADDRESS 0x010090u
#define palettes_0100b0_ADDRESS 0x0100B0u
#define palettes_0100d0_ADDRESS 0x0100D0u
#define palettes_0100f0_ADDRESS 0x0100F0u
#define palettes_010110_ADDRESS 0x010110u
#define palettes_010130_ADDRESS 0x010130u
#define palettes_010150_ADDRESS 0x010150u
#define palettes_010170_ADDRESS 0x010170u
#define palettes_010190_ADDRESS 0x010190u
#define palettes_0101b0_ADDRESS 0x0101B0u
#define palettes_0101d0_ADDRESS 0x0101D0u
#define palettes_0101f0_ADDRESS 0x0101F0u
#define palettes_010210_ADDRESS 0x010210u
#define palettes_010230_ADDRESS 0x010230u
#define palettes_010250_ADDRESS 0x010250u
#define unused_palette_data_010270_ADDRESS 0x010270u
#define palettes_010290_ADDRESS 0x010290u
#define palettes_0102b0_ADDRESS 0x0102B0u
#define palette_steps_0102d0_ADDRESS 0x0102D0u
#define unused_palette_data_0102dc_ADDRESS 0x0102DCu
#define palette_list_0102e4_ADDRESS 0x0102E4u
#define palette_list_010304_ADDRESS 0x010304u
#define palette_list_010324_ADDRESS 0x010324u
#define palettes_0103a4_ADDRESS 0x0103A4u
#define palettes_0103c4_ADDRESS 0x0103C4u
#define palettes_0103e4_ADDRESS 0x0103E4u
#define palettes_010404_ADDRESS 0x010404u
#define palettes_010424_ADDRESS 0x010424u
#define palettes_010444_ADDRESS 0x010444u
#define palettes_010464_ADDRESS 0x010464u
#define palettes_010484_ADDRESS 0x010484u
#define palettes_0104a4_ADDRESS 0x0104A4u
#define palettes_0104c4_ADDRESS 0x0104C4u
#define palettes_0104e4_ADDRESS 0x0104E4u
#define palettes_010504_ADDRESS 0x010504u
#define palettes_010524_ADDRESS 0x010524u
#define palettes_010544_ADDRESS 0x010544u
#define palettes_010564_ADDRESS 0x010564u
#define palettes_010584_ADDRESS 0x010584u
#define palettes_0105a4_ADDRESS 0x0105A4u
#define palettes_0105c4_ADDRESS 0x0105C4u
#define palettes_0105e4_ADDRESS 0x0105E4u
#define palettes_010604_ADDRESS 0x010604u
#define palettes_010624_ADDRESS 0x010624u
#define palettes_010644_ADDRESS 0x010644u
#define palettes_010664_ADDRESS 0x010664u
#define palettes_010684_ADDRESS 0x010684u
#define palettes_0106a4_ADDRESS 0x0106A4u
#define palettes_0106c4_ADDRESS 0x0106C4u
#define palettes_0106e4_ADDRESS 0x0106E4u
#define palettes_010704_ADDRESS 0x010704u
#define palettes_010724_ADDRESS 0x010724u
#define palettes_010744_ADDRESS 0x010744u
#define palettes_010764_ADDRESS 0x010764u
#define palettes_010784_ADDRESS 0x010784u
#define palette_steps_0107a4_ADDRESS 0x0107A4u
#define unused_palette_data_0107b0_ADDRESS 0x0107B0u
#define palette_record_0107b8_ADDRESS 0x0107B8u
#define palette_list_0107be_ADDRESS 0x0107BEu
#define palette_list_0107de_ADDRESS 0x0107DEu
#define palette_list_0107fe_ADDRESS 0x0107FEu
#define palette_list_01081e_ADDRESS 0x01081Eu
#define palettes_01089e_ADDRESS 0x01089Eu
#define palettes_0108be_ADDRESS 0x0108BEu
#define palettes_0108de_ADDRESS 0x0108DEu
#define palettes_0108fe_ADDRESS 0x0108FEu
#define palettes_01091e_ADDRESS 0x01091Eu
#define palettes_01093e_ADDRESS 0x01093Eu
#define palettes_01095e_ADDRESS 0x01095Eu
#define palettes_01097e_ADDRESS 0x01097Eu
#define palettes_01099e_ADDRESS 0x01099Eu
#define palettes_0109be_ADDRESS 0x0109BEu
#define palettes_0109de_ADDRESS 0x0109DEu
#define palettes_0109fe_ADDRESS 0x0109FEu
#define palettes_010a1e_ADDRESS 0x010A1Eu
#define palettes_010a3e_ADDRESS 0x010A3Eu
#define palettes_010a5e_ADDRESS 0x010A5Eu
#define palettes_010a7e_ADDRESS 0x010A7Eu
#define palettes_010a9e_ADDRESS 0x010A9Eu
#define palettes_010abe_ADDRESS 0x010ABEu
#define palettes_010ade_ADDRESS 0x010ADEu
#define palettes_010afe_ADDRESS 0x010AFEu
#define palettes_010b1e_ADDRESS 0x010B1Eu
#define palettes_010b3e_ADDRESS 0x010B3Eu
#define palettes_010b5e_ADDRESS 0x010B5Eu
#define palettes_010b7e_ADDRESS 0x010B7Eu
#define palettes_010b9e_ADDRESS 0x010B9Eu
#define palettes_010bbe_ADDRESS 0x010BBEu
#define palettes_010bde_ADDRESS 0x010BDEu
#define palettes_010bfe_ADDRESS 0x010BFEu
#define palettes_010c1e_ADDRESS 0x010C1Eu
#define palettes_010c3e_ADDRESS 0x010C3Eu
#define palettes_010c5e_ADDRESS 0x010C5Eu
#define palettes_010c7e_ADDRESS 0x010C7Eu
#define palettes_010c9e_ADDRESS 0x010C9Eu
#define palettes_010cbe_ADDRESS 0x010CBEu
#define palettes_010cde_ADDRESS 0x010CDEu
#define palettes_010cfe_ADDRESS 0x010CFEu
#define palettes_010d1e_ADDRESS 0x010D1Eu
#define palettes_010d3e_ADDRESS 0x010D3Eu
#define palettes_010d5e_ADDRESS 0x010D5Eu
#define palettes_010d7e_ADDRESS 0x010D7Eu
#define palette_record_010d9e_ADDRESS 0x010D9Eu
#define colour_cycles_010da4_ADDRESS 0x010DA4u
#define colour_cycle_010dee_ADDRESS 0x010DEEu
#define colour_cycle_010df0_ADDRESS 0x010DF0u
#define colour_cycle_010df6_ADDRESS 0x010DF6u
#define colour_cycle_010df8_ADDRESS 0x010DF8u
#define colour_cycle_010dfe_ADDRESS 0x010DFEu
#define colour_cycle_010e00_ADDRESS 0x010E00u
#define colour_cycle_010e06_ADDRESS 0x010E06u
#define colour_cycle_010e08_ADDRESS 0x010E08u
#define colour_cycle_010e0e_ADDRESS 0x010E0Eu
#define colour_cycle_010e10_ADDRESS 0x010E10u
#define colour_cycle_010e16_ADDRESS 0x010E16u
#define colour_cycle_010e18_ADDRESS 0x010E18u
#define colour_cycle_010e1e_ADDRESS 0x010E1Eu
#define colour_cycle_010e20_ADDRESS 0x010E20u
#define colour_cycle_010e26_ADDRESS 0x010E26u
#define colour_cycle_010e28_ADDRESS 0x010E28u
#define colour_cycle_010e2e_ADDRESS 0x010E2Eu
#define colour_cycle_010e30_ADDRESS 0x010E30u
#define colour_cycle_010e36_ADDRESS 0x010E36u
#define colour_cycle_010e38_ADDRESS 0x010E38u
#define colour_cycle_010e3e_ADDRESS 0x010E3Eu
#define colour_cycle_010e40_ADDRESS 0x010E40u
#define colour_cycle_010e46_ADDRESS 0x010E46u
#define colour_cycle_010e48_ADDRESS 0x010E48u
#define colour_cycle_010e4e_ADDRESS 0x010E4Eu
#define colour_cycle_010e50_ADDRESS 0x010E50u
#define colour_cycle_010e56_ADDRESS 0x010E56u
#define colour_cycle_010e58_ADDRESS 0x010E58u
#define colour_cycle_010e5e_ADDRESS 0x010E5Eu
#define colour_cycle_010e60_ADDRESS 0x010E60u
#define colour_cycle_010e66_ADDRESS 0x010E66u
#define colour_cycle_010e78_ADDRESS 0x010E78u
#define colour_cycle_010e7a_ADDRESS 0x010E7Au
#define colour_cycle_010ef8_ADDRESS 0x010EF8u
#define colour_cycle_010efa_ADDRESS 0x010EFAu
#define colour_cycle_010f58_ADDRESS 0x010F58u
#define colour_cycle_010f5a_ADDRESS 0x010F5Au
#define colour_cycles_010f70_ADDRESS 0x010F70u
#define colour_cycles_010f7a_ADDRESS 0x010F7Au
#define colour_cycle_010f9c_ADDRESS 0x010F9Cu
#define colour_cycle_010f9e_ADDRESS 0x010F9Eu
#define colour_cycle_010fbc_ADDRESS 0x010FBCu
#define colour_cycle_010fbe_ADDRESS 0x010FBEu
#define colour_cycle_010fc4_ADDRESS 0x010FC4u
#define colour_cycle_010fc6_ADDRESS 0x010FC6u
#define colour_cycle_010fcc_ADDRESS 0x010FCCu
#define colour_cycle_010fce_ADDRESS 0x010FCEu
#define colour_cycle_010fec_ADDRESS 0x010FECu
#define colour_cycle_010fee_ADDRESS 0x010FEEu
#define colour_cycle_01100c_ADDRESS 0x01100Cu
#define colour_cycle_01100e_ADDRESS 0x01100Eu
#define colour_cycle_011014_ADDRESS 0x011014u
#define colour_cycle_011016_ADDRESS 0x011016u
#define colour_cycle_01101c_ADDRESS 0x01101Cu
#define colour_cycle_01101e_ADDRESS 0x01101Eu
#define colour_cycle_011024_ADDRESS 0x011024u
#define colour_cycle_011026_ADDRESS 0x011026u
#define colour_cycle_011034_ADDRESS 0x011034u
#define colour_cycle_011036_ADDRESS 0x011036u
#define unused_palette_data_011044_ADDRESS 0x011044u
#define wave_display_colour_cycles_cycle_0_ADDRESS 0x011054u
#define colour_cycle_011056_ADDRESS 0x011056u
#define wave_display_colour_cycles_cycle_1_ADDRESS 0x01105Cu
#define colour_cycle_01105e_ADDRESS 0x01105Eu
#define wave_display_colour_cycles_cycle_2_ADDRESS 0x011064u
#define colour_cycle_011066_ADDRESS 0x011066u
#define wave_display_colour_cycles_cycle_3_ADDRESS 0x01106Cu
#define colour_cycle_01106e_ADDRESS 0x01106Eu
#define wave_fade_colour_cycles_ADDRESS 0x011074u
#define wave_display_colour_cycles_ADDRESS 0x011086u
#define wave_screen_colour_cycles_ADDRESS 0x011098u
#define wave_screen_colour_cycles_cycle_1_ADDRESS 0x0110C2u
#define colour_cycle_0110c4_ADDRESS 0x0110C4u
#define wave_screen_colour_cycles_cycle_2_ADDRESS 0x0110E2u
#define colour_cycle_0110e4_ADDRESS 0x0110E4u
#define wave_screen_colour_cycles_cycle_3_ADDRESS 0x0110EAu
#define colour_cycle_0110ec_ADDRESS 0x0110ECu
#define wave_screen_colour_cycles_cycle_4_ADDRESS 0x0110F2u
#define colour_cycle_0110f4_ADDRESS 0x0110F4u
#define wave_screen_colour_cycles_cycle_6_ADDRESS 0x011112u
#define colour_cycle_011114_ADDRESS 0x011114u
#define wave_screen_colour_cycles_cycle_7_ADDRESS 0x011132u
#define colour_cycle_011134_ADDRESS 0x011134u
#define wave_screen_colour_cycles_cycle_8_ADDRESS 0x01113Au
#define colour_cycle_01113c_ADDRESS 0x01113Cu
#define wave_screen_colour_cycles_cycle_9_ADDRESS 0x011142u
#define colour_cycle_011144_ADDRESS 0x011144u
#define wave_screen_colour_cycles_cycle_0_ADDRESS 0x01114Au
#define colour_cycle_01114c_ADDRESS 0x01114Cu
#define wave_screen_colour_cycles_cycle_5_ADDRESS 0x011162u
#define colour_cycle_011164_ADDRESS 0x011164u
#define colour_cycles_01116a_ADDRESS 0x01116Au
#define colour_cycle_01119c_ADDRESS 0x01119Cu
#define colour_cycle_01119e_ADDRESS 0x01119Eu
#define colour_cycle_0111dc_ADDRESS 0x0111DCu
#define colour_cycle_0111de_ADDRESS 0x0111DEu
#define colour_cycle_01121c_ADDRESS 0x01121Cu
#define colour_cycle_01121e_ADDRESS 0x01121Eu
#define colour_cycle_01125c_ADDRESS 0x01125Cu
#define colour_cycle_01125e_ADDRESS 0x01125Eu
#define colour_cycle_01129c_ADDRESS 0x01129Cu
#define colour_cycle_01129e_ADDRESS 0x01129Eu
#define colour_cycle_0112dc_ADDRESS 0x0112DCu
#define colour_cycle_0112de_ADDRESS 0x0112DEu
#define colour_cycle_01131c_ADDRESS 0x01131Cu
#define colour_cycle_01131e_ADDRESS 0x01131Eu
#define colour_cycle_01135c_ADDRESS 0x01135Cu
#define colour_cycle_01135e_ADDRESS 0x01135Eu
#define colour_cycle_01139c_ADDRESS 0x01139Cu
#define colour_cycle_01139e_ADDRESS 0x01139Eu
#define colour_cycle_0113dc_ADDRESS 0x0113DCu
#define colour_cycle_0113de_ADDRESS 0x0113DEu
#define colour_cycle_01141c_ADDRESS 0x01141Cu
#define colour_cycle_01141e_ADDRESS 0x01141Eu
#define colour_cycle_01145c_ADDRESS 0x01145Cu
#define colour_cycle_01145e_ADDRESS 0x01145Eu
#define colour_cycles_01149c_ADDRESS 0x01149Cu
#define colour_cycle_0114fa_ADDRESS 0x0114FAu
#define colour_cycle_0114fc_ADDRESS 0x0114FCu
#define colour_cycle_011512_ADDRESS 0x011512u
#define colour_cycle_011514_ADDRESS 0x011514u
#define colour_cycle_01152a_ADDRESS 0x01152Au
#define colour_cycle_01152c_ADDRESS 0x01152Cu
#define colour_cycle_011542_ADDRESS 0x011542u
#define colour_cycle_011544_ADDRESS 0x011544u
#define colour_cycle_01155a_ADDRESS 0x01155Au
#define colour_cycle_01155c_ADDRESS 0x01155Cu
#define colour_cycle_011572_ADDRESS 0x011572u
#define colour_cycle_011574_ADDRESS 0x011574u
#define colour_cycle_011596_ADDRESS 0x011596u
#define colour_cycle_011598_ADDRESS 0x011598u
#define colour_cycle_0115ba_ADDRESS 0x0115BAu
#define colour_cycle_0115bc_ADDRESS 0x0115BCu
#define colour_cycle_0115de_ADDRESS 0x0115DEu
#define colour_cycle_0115e0_ADDRESS 0x0115E0u
#define colour_cycle_011602_ADDRESS 0x011602u
#define colour_cycle_011604_ADDRESS 0x011604u
#define colour_cycle_011626_ADDRESS 0x011626u
#define colour_cycle_011628_ADDRESS 0x011628u
#define colour_cycle_01164a_ADDRESS 0x01164Au
#define colour_cycle_01164c_ADDRESS 0x01164Cu
#define colour_cycle_01166e_ADDRESS 0x01166Eu
#define colour_cycle_011670_ADDRESS 0x011670u
#define colour_cycle_011692_ADDRESS 0x011692u
#define colour_cycle_011694_ADDRESS 0x011694u
#define colour_cycle_0116b6_ADDRESS 0x0116B6u
#define colour_cycle_0116b8_ADDRESS 0x0116B8u
#define colour_cycle_0116da_ADDRESS 0x0116DAu
#define colour_cycle_0116dc_ADDRESS 0x0116DCu
#define colour_cycle_0116fe_ADDRESS 0x0116FEu
#define colour_cycle_011700_ADDRESS 0x011700u
#define colour_cycle_011722_ADDRESS 0x011722u
#define colour_cycle_011724_ADDRESS 0x011724u
#define colour_cycle_011746_ADDRESS 0x011746u
#define colour_cycle_011748_ADDRESS 0x011748u
#define colour_cycle_01176a_ADDRESS 0x01176Au
#define colour_cycle_01176c_ADDRESS 0x01176Cu
#define colour_cycle_011782_ADDRESS 0x011782u
#define colour_cycle_011784_ADDRESS 0x011784u
#define colour_cycle_01179a_ADDRESS 0x01179Au
#define colour_cycle_01179c_ADDRESS 0x01179Cu
#define colour_cycle_0117b2_ADDRESS 0x0117B2u
#define colour_cycle_0117b4_ADDRESS 0x0117B4u
#define unused_palette_data_0117ca_ADDRESS 0x0117CAu
#define colour_cycles_0117cc_ADDRESS 0x0117CCu
#define colour_cycles_011806_ADDRESS 0x011806u
#define colour_cycles_011840_ADDRESS 0x011840u
#define colour_cycles_01187a_ADDRESS 0x01187Au
#define wave_fade_colour_cycles_cycle_0_ADDRESS 0x0118C4u
#define colour_cycle_0118c6_ADDRESS 0x0118C6u
#define wave_fade_colour_cycles_cycle_1_ADDRESS 0x0118D4u
#define colour_cycle_0118d6_ADDRESS 0x0118D6u
#define wave_fade_colour_cycles_cycle_2_ADDRESS 0x0118E4u
#define colour_cycle_0118e6_ADDRESS 0x0118E6u
#define wave_fade_colour_cycles_cycle_3_ADDRESS 0x0118F4u
#define colour_cycle_0118f6_ADDRESS 0x0118F6u
#define colour_cycles_011904_ADDRESS 0x011904u
#define colour_cycle_011986_ADDRESS 0x011986u
#define colour_cycle_011988_ADDRESS 0x011988u
#define colour_cycle_0119a6_ADDRESS 0x0119A6u
#define colour_cycle_0119a8_ADDRESS 0x0119A8u
#define colour_cycle_0119ae_ADDRESS 0x0119AEu
#define colour_cycle_0119b0_ADDRESS 0x0119B0u
#define colour_cycle_0119b6_ADDRESS 0x0119B6u
#define colour_cycle_0119b8_ADDRESS 0x0119B8u
#define colour_cycle_0119be_ADDRESS 0x0119BEu
#define colour_cycle_0119c0_ADDRESS 0x0119C0u
#define colour_cycle_0119c6_ADDRESS 0x0119C6u
#define colour_cycle_0119c8_ADDRESS 0x0119C8u
#define colour_cycle_0119ce_ADDRESS 0x0119CEu
#define colour_cycle_0119d0_ADDRESS 0x0119D0u
#define colour_cycle_0119ee_ADDRESS 0x0119EEu
#define colour_cycle_0119f0_ADDRESS 0x0119F0u
#define colour_cycle_0119f6_ADDRESS 0x0119F6u
#define colour_cycle_0119f8_ADDRESS 0x0119F8u
#define colour_cycle_011a16_ADDRESS 0x011A16u
#define colour_cycle_011a18_ADDRESS 0x011A18u
#define colour_cycle_011a36_ADDRESS 0x011A36u
#define colour_cycle_011a38_ADDRESS 0x011A38u
#define colour_cycle_011a3e_ADDRESS 0x011A3Eu
#define colour_cycle_011a40_ADDRESS 0x011A40u
#define colour_cycle_011a46_ADDRESS 0x011A46u
#define colour_cycle_011a48_ADDRESS 0x011A48u
#define colour_cycle_011a4e_ADDRESS 0x011A4Eu
#define colour_cycle_011a50_ADDRESS 0x011A50u
#define colour_cycle_011a56_ADDRESS 0x011A56u
#define colour_cycle_011a58_ADDRESS 0x011A58u
#define colour_cycle_011a5e_ADDRESS 0x011A5Eu
#define colour_cycle_011a60_ADDRESS 0x011A60u
#define colour_cycle_011a76_ADDRESS 0x011A76u
#define colour_cycle_011a78_ADDRESS 0x011A78u
#define colour_cycle_011a7e_ADDRESS 0x011A7Eu
#define colour_cycle_011a80_ADDRESS 0x011A80u
#define colour_cycles_011a86_ADDRESS 0x011A86u
#define colour_cycle_011ae0_ADDRESS 0x011AE0u
#define colour_cycle_011ae2_ADDRESS 0x011AE2u
#define colour_cycle_011af0_ADDRESS 0x011AF0u
#define colour_cycle_011af2_ADDRESS 0x011AF2u
#define colour_cycle_011af8_ADDRESS 0x011AF8u
#define colour_cycle_011afa_ADDRESS 0x011AFAu
#define colour_cycle_011b08_ADDRESS 0x011B08u
#define colour_cycle_011b0a_ADDRESS 0x011B0Au
#define colour_cycle_011b10_ADDRESS 0x011B10u
#define colour_cycle_011b12_ADDRESS 0x011B12u
#define colour_cycle_011b18_ADDRESS 0x011B18u
#define colour_cycle_011b1a_ADDRESS 0x011B1Au
#define colour_cycle_011b20_ADDRESS 0x011B20u
#define colour_cycle_011b22_ADDRESS 0x011B22u
#define colour_cycle_011b28_ADDRESS 0x011B28u
#define colour_cycle_011b2a_ADDRESS 0x011B2Au
#define colour_cycles_011b30_ADDRESS 0x011B30u
#define colour_cycle_011ba6_ADDRESS 0x011BA6u
#define colour_cycle_011ba8_ADDRESS 0x011BA8u
#define colour_cycle_011bae_ADDRESS 0x011BAEu
#define colour_cycle_011bb0_ADDRESS 0x011BB0u
#define colour_cycle_011bb6_ADDRESS 0x011BB6u
#define colour_cycle_011bb8_ADDRESS 0x011BB8u
#define colour_cycle_011bc6_ADDRESS 0x011BC6u
#define colour_cycle_011bc8_ADDRESS 0x011BC8u
#define colour_cycle_011bd6_ADDRESS 0x011BD6u
#define colour_cycle_011bd8_ADDRESS 0x011BD8u
#define colour_cycle_011be6_ADDRESS 0x011BE6u
#define colour_cycle_011be8_ADDRESS 0x011BE8u
#define colour_cycle_011bf6_ADDRESS 0x011BF6u
#define colour_cycle_011bf8_ADDRESS 0x011BF8u
#define colour_cycle_011c06_ADDRESS 0x011C06u
#define colour_cycle_011c08_ADDRESS 0x011C08u
#define colour_cycle_011c0e_ADDRESS 0x011C0Eu
#define colour_cycle_011c10_ADDRESS 0x011C10u
#define colour_cycle_011c16_ADDRESS 0x011C16u
#define colour_cycle_011c18_ADDRESS 0x011C18u
#define colour_cycle_011c1e_ADDRESS 0x011C1Eu
#define colour_cycle_011c20_ADDRESS 0x011C20u
#define colour_cycle_011c26_ADDRESS 0x011C26u
#define colour_cycle_011c28_ADDRESS 0x011C28u
#define colour_cycle_011c3e_ADDRESS 0x011C3Eu
#define colour_cycle_011c40_ADDRESS 0x011C40u
#define colour_cycle_011c46_ADDRESS 0x011C46u
#define colour_cycle_011c48_ADDRESS 0x011C48u
#define colour_cycle_011c4e_ADDRESS 0x011C4Eu
#define colour_cycle_011c50_ADDRESS 0x011C50u
#define colour_cycles_011c56_ADDRESS 0x011C56u
#define rank_steps_0_ADDRESS 0x011DB8u
#define rank_steps_1_ADDRESS 0x011DC8u
#define rank_steps_2_ADDRESS 0x011DD8u
#define rank_steps_3_ADDRESS 0x011DE8u
#define rank_steps_4_ADDRESS 0x011DF8u
#define rank_steps_5_ADDRESS 0x011E08u
#define rank_steps_6_ADDRESS 0x011E18u
#define rank_steps_7_ADDRESS 0x011E28u
#define rank_steps_8_ADDRESS 0x011E38u
#define code_table_012af0_ADDRESS 0x012AF0u
#define protection_chip_key_value_ADDRESS 0x012FDEu
#define direction_steps_ADDRESS 0x013460u
#define part_wobble_offset_pairs_ADDRESS 0x013792u
#define code_table_01389e_ADDRESS 0x01389Eu
#define code_table_0139cc_ADDRESS 0x0139CCu
#define health_blink_frame_masks_ADDRESS 0x014214u
#define entity_group_bounds_box_ADDRESS 0x014486u
#define enemy_group_bounds_box_ADDRESS 0x01448Eu
#define moving_scenery_bounds_box_ADDRESS 0x014496u
#define spawn_group_bounds_box_ADDRESS 0x01449Eu
#define type_22_23_bounds_box_ADDRESS 0x0144A6u
#define type_24_bounds_box_ADDRESS 0x0144AEu
#define simple_part_group_bounds_box_ADDRESS 0x0144B6u
#define type_41_bounds_box_ADDRESS 0x0144BEu
#define script_group_bounds_box_ADDRESS 0x0144C6u
#define seven_segment_group_bounds_box_ADDRESS 0x0144CEu
#define direction_vectors_ADDRESS 0x014942u
#define object_handlers_below_ADDRESS 0x014DD0u
#define wave_entity_state_dispatch_table_ADDRESS 0x014F98u
#define object_handlers_ADDRESS 0x014F9Cu
#define object_type_slot_counts_ADDRESS 0x0150A8u
#define object_type_bytes_0151a8_ADDRESS 0x0151A8u
#define outlaw_motion_records_ADDRESS 0x0152A8u
#define group_walk_part_record_ADDRESS 0x0152ACu
#define rider_group_spawn_part_record_ADDRESS 0x0152C8u
#define rider_slide_start_part_record_ADDRESS 0x0152E4u
#define charge_start_part_record_ADDRESS 0x015300u
#define boss_face_player_part_record_ADDRESS 0x01531Cu
#define type_minus_27_part_record_ADDRESS 0x015338u
#define type_minus_8_first_stage_part_record_ADDRESS 0x015354u
#define fill_01536c_ADDRESS 0x01536Cu
#define unused_flat_rank_pairs_block_ADDRESS 0x01538Cu
#define outlaw_motion_records_1_ADDRESS 0x0153ACu
#define outlaw_motion_records_8_ADDRESS 0x0153CCu
#define outlaw_motion_records_15_ADDRESS 0x0153ECu
#define outlaw_motion_records_22_ADDRESS 0x01540Cu
#define outlaw_motion_records_43_ADDRESS 0x01542Cu
#define outlaw_motion_records_16_ADDRESS 0x01544Cu
#define outlaw_motion_records_9_ADDRESS 0x01545Cu
#define outlaw_motion_records_2_ADDRESS 0x01546Cu
#define outlaw_motion_records_23_ADDRESS 0x01547Cu
#define outlaw_motion_records_3_ADDRESS 0x01548Cu
#define outlaw_motion_records_17_ADDRESS 0x0154ACu
#define outlaw_motion_records_10_ADDRESS 0x0154CCu
#define outlaw_motion_records_24_ADDRESS 0x0154ECu
#define outlaw_motion_records_11_ADDRESS 0x01550Cu
#define outlaw_motion_records_4_ADDRESS 0x01552Cu
#define outlaw_motion_records_5_ADDRESS 0x01554Cu
#define outlaw_motion_records_12_ADDRESS 0x01556Cu
#define outlaw_motion_records_19_ADDRESS 0x01558Cu
#define outlaw_motion_records_26_ADDRESS 0x0155ACu
#define outlaw_motion_records_33_ADDRESS 0x0155CCu
#define outlaw_motion_records_6_ADDRESS 0x0155ECu
#define unused_rank_data_0155f3_ADDRESS 0x0155F3u
#define outlaw_motion_records_41_ADDRESS 0x0155F4u
#define unused_rank_data_0155fb_ADDRESS 0x0155FBu
#define outlaw_motion_records_20_ADDRESS 0x0155FCu
#define fill_015603_ADDRESS 0x015603u
#define object_handlers_015608_below_ADDRESS 0x015604u
#define object_kind_state_dispatchers_ADDRESS 0x015608u
#define rider_motion_records_ADDRESS 0x015620u
#define mounted_shoot_kind_6_part_record_ADDRESS 0x015624u
#define mounted_shoot_sprite_flag_part_record_ADDRESS 0x015640u
#define mounted_shoot_later_part_record_ADDRESS 0x01565Cu
#define mounted_shoot_first_stage_early_part_record_ADDRESS 0x015678u
#define mounted_shoot_start_kind_6_part_record_ADDRESS 0x015694u
#define mounted_shoot_start_sprite_flag_part_record_ADDRESS 0x0156B0u
#define mounted_shoot_start_other_kind_part_record_ADDRESS 0x0156CCu
#define mounted_shoot_start_first_stage_early_part_record_ADDRESS 0x0156E8u
#define mounted_sound_advance_first_stage_early_part_record_ADDRESS 0x015704u
#define group_window_enter_part_record_ADDRESS 0x015720u
#define enemy_spawn_animation_kind_6_part_record_ADDRESS 0x01573Cu
#define enemy_spawn_animation_other_kind_part_record_ADDRESS 0x015758u
#define object_death_part_record_ADDRESS 0x015774u
#define cart_position_limit_part_record_ADDRESS 0x015790u
#define cart_position_limit_alt_part_record_ADDRESS 0x0157ACu
#define shoot_window_exit_part_record_ADDRESS 0x0157C8u
#define object_timer_start_part_record_ADDRESS 0x0157E4u
#define explosion_object_part_record_ADDRESS 0x015800u
#define boss_wanted_object_part_record_ADDRESS 0x01581Cu
#define window_group_init_part_record_ADDRESS 0x015838u
#define explosion_object_kind_49_part_record_ADDRESS 0x015854u
#define boss_wanted_object_kind_49_part_record_ADDRESS 0x015870u
#define window_group_init_kind_49_part_record_ADDRESS 0x01588Cu
#define object_fade_out_part_record_ADDRESS 0x0158A8u
#define frame_countdown_end_part_record_ADDRESS 0x0158C4u
#define fill_0158dc_ADDRESS 0x0158DCu
#define unused_group_script_flat_rank_waits_ADDRESS 0x0158FCu
#define rider_motion_records_1_ADDRESS 0x01591Cu
#define rider_motion_records_71_ADDRESS 0x01593Cu
#define rank_pairs_01595c_ADDRESS 0x01595Cu
#define group_window_action_time_by_rank_ADDRESS 0x01597Cu
#define cart_position_limit_action_time_by_rank_ADDRESS 0x01599Cu
#define cart_position_limit_alt_action_time_by_rank_ADDRESS 0x0159BCu
#define rider_motion_records_99_ADDRESS 0x0159DCu
#define object_timer_wait_by_rank_ADDRESS 0x0159FCu
#define window_group_init_action_time_by_rank_ADDRESS 0x015A1Cu
#define rider_motion_records_162_ADDRESS 0x015A3Cu
#define rider_motion_records_169_ADDRESS 0x015A5Cu
#define rider_motion_records_22_ADDRESS 0x015A7Cu
#define enemy_terrain_flags_by_rank_ADDRESS 0x015A9Cu
#define explosion_action_time_by_rank_ADDRESS 0x015ABCu
#define rider_motion_records_57_ADDRESS 0x015ADCu
#define rider_motion_records_134_ADDRESS 0x015AFCu
#define unused_rank_data_015b1c_ADDRESS 0x015B1Cu
#define rider_motion_records_2_ADDRESS 0x015B2Cu
#define rider_motion_records_9_ADDRESS 0x015B3Cu
#define rider_motion_records_114_ADDRESS 0x015B4Cu
#define rider_motion_records_163_ADDRESS 0x015B5Cu
#define rider_motion_records_170_ADDRESS 0x015B6Cu
#define rider_motion_records_3_ADDRESS 0x015B7Cu
#define rider_motion_records_122_ADDRESS 0x015B9Cu
#define rider_motion_records_136_ADDRESS 0x015BBCu
#define rider_motion_records_164_ADDRESS 0x015BDCu
#define rider_motion_records_88_ADDRESS 0x015BFCu
#define rider_motion_records_4_ADDRESS 0x015C1Cu
#define rider_motion_records_5_ADDRESS 0x015C3Cu
#define rider_motion_records_33_ADDRESS 0x015C5Cu
#define rider_motion_records_89_ADDRESS 0x015C7Cu
#define rider_motion_records_68_ADDRESS 0x015C9Cu
#define rider_motion_records_96_ADDRESS 0x015CBCu
#define rider_motion_records_75_ADDRESS 0x015CDCu
#define rider_motion_records_117_ADDRESS 0x015CFCu
#define rider_motion_records_124_ADDRESS 0x015D1Cu
#define rider_motion_records_131_ADDRESS 0x015D3Cu
#define rider_motion_records_138_ADDRESS 0x015D5Cu
#define rider_motion_records_166_ADDRESS 0x015D7Cu
#define rider_motion_records_173_ADDRESS 0x015D9Cu
#define rider_motion_records_6_ADDRESS 0x015DBCu
#define unused_rank_data_015dc3_ADDRESS 0x015DC3u
#define rider_motion_records_13_ADDRESS 0x015DC4u
#define unused_rank_data_015dcb_ADDRESS 0x015DCBu
#define rider_motion_records_125_ADDRESS 0x015DCCu
#define unused_rank_data_015dd3_ADDRESS 0x015DD3u
#define rider_motion_records_146_ADDRESS 0x015DD4u
#define unused_rank_data_015ddb_ADDRESS 0x015DDBu
#define rider_motion_records_160_ADDRESS 0x015DDCu
#define unused_rank_data_015de3_ADDRESS 0x015DE3u
#define rider_motion_records_90_ADDRESS 0x015DE4u
#define fill_015deb_ADDRESS 0x015DEBu
#define spawn_scripts_ADDRESS 0x015DECu
#define timed_spawn_0161ec_ADDRESS 0x0161ECu
#define timed_spawn_0161f6_ADDRESS 0x0161F6u
#define stall_spawn_at_45_seconds_ADDRESS 0x016200u
#define timed_spawn_01620a_ADDRESS 0x01620Au
#define stall_spawn_at_4_minutes_camera_stopped_ADDRESS 0x016214u
#define spawn_scripts_128_ADDRESS 0x01621Eu
#define spawn_scripts_129_ADDRESS 0x016228u
#define spawn_scripts_130_ADDRESS 0x016232u
#define spawn_scripts_131_ADDRESS 0x0162C4u
#define spawn_scripts_132_ADDRESS 0x016386u
#define spawn_scripts_133_ADDRESS 0x016390u
#define spawn_scripts_134_ADDRESS 0x01639Au
#define spawn_scripts_135_ADDRESS 0x0163A4u
#define spawn_scripts_136_ADDRESS 0x0163B4u
#define spawn_scripts_137_ADDRESS 0x0163BEu
#define spawn_scripts_138_ADDRESS 0x0163C8u
#define spawn_scripts_139_ADDRESS 0x0163D2u
#define spawn_scripts_140_ADDRESS 0x0163DCu
#define spawn_scripts_141_ADDRESS 0x0163E6u
#define spawn_scripts_142_ADDRESS 0x0163F0u
#define spawn_scripts_143_ADDRESS 0x0163FAu
#define spawn_scripts_144_ADDRESS 0x016404u
#define spawn_scripts_145_ADDRESS 0x01640Eu
#define spawn_scripts_146_ADDRESS 0x016418u
#define spawn_scripts_147_ADDRESS 0x016422u
#define spawn_scripts_149_ADDRESS 0x01642Cu
#define spawn_scripts_150_ADDRESS 0x016436u
#define spawn_scripts_151_ADDRESS 0x016440u
#define spawn_scripts_152_ADDRESS 0x01644Au
#define spawn_scripts_153_ADDRESS 0x016466u
#define spawn_scripts_154_ADDRESS 0x016482u
#define spawn_scripts_155_ADDRESS 0x016492u
#define spawn_scripts_156_ADDRESS 0x0164A2u
#define spawn_scripts_157_ADDRESS 0x0164B2u
#define spawn_scripts_158_ADDRESS 0x0164C2u
#define spawn_scripts_159_ADDRESS 0x0164CCu
#define spawn_scripts_160_ADDRESS 0x0164D6u
#define spawn_scripts_161_ADDRESS 0x0164E0u
#define spawn_scripts_163_ADDRESS 0x0164EAu
#define spawn_scripts_164_ADDRESS 0x016506u
#define spawn_scripts_165_ADDRESS 0x016522u
#define spawn_scripts_166_ADDRESS 0x01652Cu
#define spawn_scripts_167_ADDRESS 0x016536u
#define spawn_scripts_168_ADDRESS 0x016540u
#define spawn_scripts_169_ADDRESS 0x01654Au
#define spawn_scripts_170_ADDRESS 0x016554u
#define spawn_scripts_171_ADDRESS 0x01655Eu
#define spawn_scripts_172_ADDRESS 0x016568u
#define spawn_scripts_173_ADDRESS 0x016572u
#define spawn_scripts_174_ADDRESS 0x01657Cu
#define spawn_scripts_175_ADDRESS 0x01658Cu
#define spawn_scripts_177_ADDRESS 0x016594u
#define spawn_scripts_178_ADDRESS 0x01659Cu
#define spawn_scripts_179_ADDRESS 0x0165A6u
#define spawn_scripts_180_ADDRESS 0x0165B0u
#define spawn_scripts_181_ADDRESS 0x0165BAu
#define spawn_scripts_182_ADDRESS 0x0165C4u
#define spawn_scripts_183_ADDRESS 0x0165CEu
#define spawn_scripts_184_ADDRESS 0x0165D8u
#define spawn_scripts_185_ADDRESS 0x0165E2u
#define spawn_scripts_186_ADDRESS 0x0165ECu
#define spawn_scripts_187_ADDRESS 0x0165F6u
#define spawn_scripts_188_ADDRESS 0x016600u
#define spawn_scripts_189_ADDRESS 0x01660Au
#define spawn_scripts_190_ADDRESS 0x016614u
#define spawn_scripts_191_ADDRESS 0x01661Eu
#define spawn_scripts_192_ADDRESS 0x016628u
#define spawn_scripts_193_ADDRESS 0x016632u
#define spawn_scripts_194_ADDRESS 0x01663Cu
#define spawn_scripts_195_ADDRESS 0x016646u
#define spawn_scripts_196_ADDRESS 0x016650u
#define spawn_scripts_197_ADDRESS 0x01665Au
#define spawn_scripts_198_ADDRESS 0x016664u
#define spawn_scripts_199_ADDRESS 0x01666Eu
#define spawn_scripts_200_ADDRESS 0x016678u
#define spawn_scripts_201_ADDRESS 0x016682u
#define spawn_scripts_202_ADDRESS 0x01668Cu
#define spawn_scripts_203_ADDRESS 0x016696u
#define spawn_scripts_204_ADDRESS 0x0166A0u
#define spawn_scripts_205_ADDRESS 0x0166AAu
#define spawn_scripts_206_ADDRESS 0x0166B4u
#define spawn_scripts_207_ADDRESS 0x0166BEu
#define spawn_scripts_208_ADDRESS 0x0166C8u
#define spawn_scripts_209_ADDRESS 0x0166D2u
#define spawn_scripts_210_ADDRESS 0x0166DCu
#define spawn_scripts_211_ADDRESS 0x0166E6u
#define spawn_scripts_212_ADDRESS 0x0166F0u
#define spawn_scripts_213_ADDRESS 0x0166FAu
#define spawn_scripts_214_ADDRESS 0x016704u
#define spawn_scripts_215_ADDRESS 0x01670Eu
#define spawn_scripts_216_ADDRESS 0x016718u
#define spawn_scripts_217_ADDRESS 0x016722u
#define spawn_scripts_218_ADDRESS 0x01672Cu
#define spawn_scripts_219_ADDRESS 0x016736u
#define spawn_scripts_220_ADDRESS 0x01674Cu
#define spawn_scripts_221_ADDRESS 0x01677Au
#define spawn_scripts_222_ADDRESS 0x016784u
#define spawn_scripts_223_ADDRESS 0x01678Eu
#define spawn_scripts_224_ADDRESS 0x016798u
#define spawn_scripts_225_ADDRESS 0x0167A2u
#define spawn_scripts_226_ADDRESS 0x0167ACu
#define spawn_scripts_227_ADDRESS 0x0167B6u
#define spawn_scripts_228_ADDRESS 0x0167C0u
#define spawn_scripts_229_ADDRESS 0x0167CAu
#define spawn_scripts_230_ADDRESS 0x016822u
#define spawn_scripts_231_ADDRESS 0x016838u
#define spawn_scripts_232_ADDRESS 0x016854u
#define spawn_scripts_233_ADDRESS 0x016888u
#define spawn_scripts_234_ADDRESS 0x0168BCu
#define spawn_scripts_235_ADDRESS 0x0168F0u
#define spawn_scripts_236_ADDRESS 0x016924u
#define spawn_scripts_127_ADDRESS 0x016926u
#define spawn_scripts_126_ADDRESS 0x016930u
#define spawn_scripts_125_ADDRESS 0x01693Au
#define spawn_scripts_124_ADDRESS 0x016944u
#define spawn_scripts_123_ADDRESS 0x01694Eu
#define spawn_scripts_122_ADDRESS 0x016958u
#define spawn_scripts_121_ADDRESS 0x016962u
#define spawn_scripts_120_ADDRESS 0x01696Cu
#define spawn_scripts_119_ADDRESS 0x016976u
#define spawn_scripts_118_ADDRESS 0x016980u
#define spawn_scripts_117_ADDRESS 0x01698Au
#define spawn_scripts_116_ADDRESS 0x016994u
#define spawn_scripts_115_ADDRESS 0x01699Eu
#define spawn_scripts_114_ADDRESS 0x0169A8u
#define spawn_scripts_113_ADDRESS 0x0169B2u
#define spawn_scripts_112_ADDRESS 0x0169BCu
#define spawn_scripts_111_ADDRESS 0x0169C6u
#define spawn_scripts_110_ADDRESS 0x0169D0u
#define spawn_scripts_109_ADDRESS 0x0169DAu
#define spawn_scripts_108_ADDRESS 0x0169E4u
#define spawn_scripts_107_ADDRESS 0x0169EEu
#define spawn_scripts_106_ADDRESS 0x0169F8u
#define spawn_scripts_105_ADDRESS 0x016A02u
#define spawn_scripts_104_ADDRESS 0x016A0Cu
#define spawn_scripts_103_ADDRESS 0x016A16u
#define spawn_scripts_102_ADDRESS 0x016A20u
#define spawn_scripts_101_ADDRESS 0x016A2Au
#define spawn_scripts_100_ADDRESS 0x016A34u
#define spawn_scripts_99_ADDRESS 0x016A3Eu
#define spawn_scripts_98_ADDRESS 0x016A48u
#define spawn_scripts_97_ADDRESS 0x016A52u
#define spawn_scripts_96_ADDRESS 0x016A68u
#define spawn_scripts_95_ADDRESS 0x016A72u
#define spawn_scripts_94_ADDRESS 0x016A7Cu
#define spawn_scripts_93_ADDRESS 0x016A86u
#define spawn_scripts_92_ADDRESS 0x016A90u
#define spawn_scripts_91_ADDRESS 0x016A9Au
#define spawn_scripts_90_ADDRESS 0x016AA4u
#define spawn_scripts_89_ADDRESS 0x016AAEu
#define spawn_scripts_88_ADDRESS 0x016AB8u
#define spawn_scripts_87_ADDRESS 0x016AC2u
#define spawn_scripts_86_ADDRESS 0x016ACCu
#define spawn_scripts_85_ADDRESS 0x016AD6u
#define spawn_scripts_84_ADDRESS 0x016AE0u
#define spawn_scripts_83_ADDRESS 0x016AF6u
#define spawn_scripts_82_ADDRESS 0x016B0Cu
#define spawn_scripts_81_ADDRESS 0x016B16u
#define spawn_scripts_80_ADDRESS 0x016B20u
#define spawn_scripts_79_ADDRESS 0x016B2Au
#define spawn_scripts_78_ADDRESS 0x016B34u
#define spawn_scripts_77_ADDRESS 0x016B3Eu
#define spawn_scripts_76_ADDRESS 0x016B48u
#define spawn_scripts_75_ADDRESS 0x016B52u
#define spawn_scripts_74_ADDRESS 0x016B5Cu
#define spawn_scripts_73_ADDRESS 0x016B66u
#define spawn_scripts_72_ADDRESS 0x016B70u
#define spawn_scripts_71_ADDRESS 0x016B7Au
#define spawn_scripts_70_ADDRESS 0x016B84u
#define spawn_scripts_69_ADDRESS 0x016B8Eu
#define spawn_scripts_68_ADDRESS 0x016B98u
#define spawn_scripts_67_ADDRESS 0x016BA2u
#define spawn_scripts_66_ADDRESS 0x016BACu
#define spawn_scripts_65_ADDRESS 0x016BB6u
#define spawn_scripts_64_ADDRESS 0x016BCCu
#define spawn_scripts_63_ADDRESS 0x016BD6u
#define spawn_scripts_62_ADDRESS 0x016BECu
#define spawn_scripts_61_ADDRESS 0x016BF6u
#define spawn_scripts_60_ADDRESS 0x016C00u
#define spawn_scripts_59_ADDRESS 0x016C0Au
#define spawn_scripts_58_ADDRESS 0x016C14u
#define spawn_scripts_57_ADDRESS 0x016C1Eu
#define spawn_scripts_56_ADDRESS 0x016C28u
#define spawn_scripts_55_ADDRESS 0x016C38u
#define spawn_scripts_54_ADDRESS 0x016C42u
#define spawn_scripts_53_ADDRESS 0x016C4Cu
#define spawn_scripts_52_ADDRESS 0x016C56u
#define spawn_scripts_51_ADDRESS 0x016C78u
#define spawn_scripts_50_ADDRESS 0x016C82u
#define spawn_scripts_49_ADDRESS 0x016C8Cu
#define spawn_scripts_48_ADDRESS 0x016C96u
#define spawn_scripts_47_ADDRESS 0x016CA0u
#define spawn_scripts_46_ADDRESS 0x016CAAu
#define spawn_scripts_45_ADDRESS 0x016CB4u
#define spawn_scripts_44_ADDRESS 0x016CBEu
#define spawn_scripts_43_ADDRESS 0x016CC8u
#define spawn_scripts_42_ADDRESS 0x016CD2u
#define spawn_scripts_41_ADDRESS 0x016CDCu
#define spawn_scripts_40_ADDRESS 0x016CE6u
#define spawn_scripts_39_ADDRESS 0x016CF0u
#define spawn_scripts_38_ADDRESS 0x016CFAu
#define spawn_scripts_37_ADDRESS 0x016D04u
#define spawn_scripts_36_ADDRESS 0x016D2Cu
#define spawn_scripts_35_ADDRESS 0x016D54u
#define spawn_scripts_34_ADDRESS 0x016D5Eu
#define spawn_scripts_33_ADDRESS 0x016D68u
#define spawn_scripts_32_ADDRESS 0x016D72u
#define spawn_scripts_31_ADDRESS 0x016D7Cu
#define spawn_scripts_30_ADDRESS 0x016D86u
#define spawn_scripts_29_ADDRESS 0x016D90u
#define spawn_scripts_0_ADDRESS 0x016D9Au
#define spawn_lists_ADDRESS 0x016D9Cu
#define spawn_list_shifts_ADDRESS 0x016DDCu
#define spawn_lists_1_ADDRESS 0x016DECu
#define spawn_lists_0_ADDRESS 0x016DF0u
#define spawn_lists_2_ADDRESS 0x016F48u
#define spawn_lists_3_ADDRESS 0x0170E4u
#define spawn_lists_4_ADDRESS 0x017160u
#define spawn_lists_6_ADDRESS 0x01736Cu
#define spawn_lists_8_ADDRESS 0x0173A4u
#define spawn_lists_9_ADDRESS 0x0174E8u
#define spawn_lists_10_ADDRESS 0x0174F0u
#define spawn_lists_12_ADDRESS 0x017678u
#define spawn_lists_14_ADDRESS 0x01777Cu
#define cabinet_type_text_pointers_ADDRESS 0x017EF0u
#define coin_options_line_addresses_ADDRESS 0x01905Cu
#define test_settings_line_addresses_ADDRESS 0x019070u
#define test_settings_screen_lines_ADDRESS 0x019094u
#define credit_lives_text_ADDRESS 0x019120u
#define credit_life_text_ADDRESS 0x019132u
#define no_extra_life_text_ADDRESS 0x019144u
#define second_extend_line_blank_marker_ADDRESS 0x01915Au
#define first_extend_line_label_ADDRESS 0x01916Cu
#define second_extend_line_label_and_difficulty_names_ADDRESS 0x01917Eu
#define normal_display_text_ADDRESS 0x019246u
#define upside_down_display_text_ADDRESS 0x019252u
#define stereo_sound_label_ADDRESS 0x01925Eu
#define monaural_sound_text_ADDRESS 0x019268u
#define on_setting_text_ADDRESS 0x019272u
#define off_setting_text_ADDRESS 0x019276u
#define yes_no_font_tiles_ADDRESS 0x01927Au
#define yes_setting_text_ADDRESS 0x019280u
#define common_coin_slot_text_ADDRESS 0x019284u
#define independent_coin_slot_text_ADDRESS 0x019290u
#define coin_credit_font_tiles_ADDRESS 0x01929Cu
#define coin_options_freeplay_labels_ADDRESS 0x0192ACu
#define blank_setting_line_text_ADDRESS 0x019316u
#define coin_slot1_label_ADDRESS 0x01932Eu
#define coin_slot2_label_ADDRESS 0x01933Cu
#define starting_label_ADDRESS 0x01934Au
#define continuation_setting_text_ADDRESS 0x019358u
#define premium_start_text_ADDRESS 0x019376u
#define game_options_job_table_ADDRESS 0x0193C4u
#define coin_options_job_table_ADDRESS 0x0193F4u
#define test_menu_cursor_commands_ADDRESS 0x019414u
#define default_eeprom_image_ADDRESS 0x019A52u
#define step_lists_35_ADDRESS 0x01AE5Au
#define step_lists_34_ADDRESS 0x01AE6Eu
#define step_lists_33_ADDRESS 0x01AE78u
#define step_lists_32_ADDRESS 0x01AE90u
#define step_lists_31_ADDRESS 0x01AEA2u
#define step_lists_30_ADDRESS 0x01AEC2u
#define step_lists_29_ADDRESS 0x01AECCu
#define step_lists_28_ADDRESS 0x01AEDCu
#define step_lists_27_ADDRESS 0x01AF1Au
#define step_lists_26_ADDRESS 0x01AF56u
#define step_lists_25_ADDRESS 0x01AF94u
#define step_lists_24_ADDRESS 0x01AFD2u
#define step_lists_23_ADDRESS 0x01AFFEu
#define step_lists_22_ADDRESS 0x01B012u
#define step_lists_21_ADDRESS 0x01B026u
#define step_lists_20_ADDRESS 0x01B048u
#define step_lists_19_ADDRESS 0x01B058u
#define step_lists_18_ADDRESS 0x01B094u
#define step_lists_17_ADDRESS 0x01B09Eu
#define step_lists_16_ADDRESS 0x01B0A8u
#define step_lists_15_ADDRESS 0x01B0B2u
#define step_lists_14_ADDRESS 0x01B0BCu
#define step_lists_13_ADDRESS 0x01B0D6u
#define step_lists_12_ADDRESS 0x01B116u
#define step_lists_11_ADDRESS 0x01B120u
#define step_lists_10_ADDRESS 0x01B12Au
#define step_lists_9_ADDRESS 0x01B13Eu
#define step_lists_8_ADDRESS 0x01B17Cu
#define step_lists_7_ADDRESS 0x01B18Eu
#define step_lists_6_ADDRESS 0x01B198u
#define step_lists_5_ADDRESS 0x01B1A2u
#define step_lists_4_ADDRESS 0x01B1ACu
#define step_lists_3_ADDRESS 0x01B1B6u
#define step_lists_2_ADDRESS 0x01B1C0u
#define step_lists_1_ADDRESS 0x01B1E6u
#define step_lists_0_ADDRESS 0x01B1FAu
#define unused_negative_type_base_step_ADDRESS 0x01B224u
#define start_steps_types_minus_1_and_minus_2_ADDRESS 0x01B22Cu
#define step_lists_34_step_0_ADDRESS 0x01B234u
#define start_steps_types_minus_3_to_minus_6_ADDRESS 0x01B23Eu
#define step_lists_32_step_0_ADDRESS 0x01B246u
#define step_lists_31_step_0_ADDRESS 0x01B24Eu
#define step_lists_30_step_0_ADDRESS 0x01B256u
#define type_minus_6_group_speed_argument_ADDRESS 0x01B25Eu
#define start_steps_types_minus_7_to_minus_18_ADDRESS 0x01B260u
#define step_lists_28_step_0_ADDRESS 0x01B268u
#define step_lists_27_step_0_ADDRESS 0x01B270u
#define step_lists_26_step_0_ADDRESS 0x01B278u
#define step_lists_25_step_0_ADDRESS 0x01B280u
#define step_lists_24_step_0_ADDRESS 0x01B288u
#define step_lists_23_step_0_ADDRESS 0x01B290u
#define step_lists_22_step_0_ADDRESS 0x01B298u
#define step_lists_19_step_0_ADDRESS 0x01B2A0u
#define step_lists_18_step_0_ADDRESS 0x01B2A8u
#define type_minus_18_enemy_speed_argument_ADDRESS 0x01B2B0u
#define start_steps_types_minus_19_to_minus_22_ADDRESS 0x01B2B2u
#define step_lists_16_step_0_ADDRESS 0x01B2BCu
#define step_lists_15_step_0_ADDRESS 0x01B2C6u
#define step_lists_14_step_0_ADDRESS 0x01B2D0u
#define start_steps_types_minus_23_and_minus_24_ADDRESS 0x01B2D8u
#define step_lists_12_step_0_ADDRESS 0x01B2E0u
#define start_steps_types_minus_25_and_minus_26_ADDRESS 0x01B2EAu
#define step_lists_10_step_0_ADDRESS 0x01B2F4u
#define start_steps_types_minus_27_and_minus_29_ADDRESS 0x01B2FCu
#define step_lists_7_step_0_ADDRESS 0x01B304u
#define type_minus_29_group_speed_argument_ADDRESS 0x01B30Cu
#define start_steps_types_minus_30_to_minus_34_ADDRESS 0x01B30Eu
#define step_lists_5_step_0_ADDRESS 0x01B318u
#define step_lists_4_step_0_ADDRESS 0x01B322u
#define step_lists_3_step_0_ADDRESS 0x01B32Cu
#define step_lists_2_step_0_ADDRESS 0x01B336u
#define start_step_type_minus_35_and_clear_group_flags_step_ADDRESS 0x01B33Eu
#define step_lists_35_step_2_ADDRESS 0x01B346u
#define wait_group_flag_steps_and_death_timer_step_ADDRESS 0x01B34Au
#define step_lists_25_step_19_ADDRESS 0x01B350u
#define step_lists_31_step_6_ADDRESS 0x01B356u
#define wait_collision_flag_steps_and_spawn_check_step_ADDRESS 0x01B35Au
#define step_lists_25_step_5_ADDRESS 0x01B360u
#define step_lists_35_step_1_ADDRESS 0x01B366u
#define enemy_spawn_and_horse_steps_with_x_bounds_check_ADDRESS 0x01B36Au
#define step_lists_29_step_1_ADDRESS 0x01B36Eu
#define step_lists_22_step_6_ADDRESS 0x01B372u
#define step_lists_23_step_6_ADDRESS 0x01B376u
#define step_lists_29_step_4_ADDRESS 0x01B37Au
#define step_lists_35_step_6_ADDRESS 0x01B37Eu
#define step_lists_14_step_9_ADDRESS 0x01B382u
#define step_lists_35_step_4_ADDRESS 0x01B386u
#define step_lists_33_step_3_ADDRESS 0x01B38Au
#define group_x_range_advance_step_and_scroll_range_step_ADDRESS 0x01B396u
#define step_lists_13_step_2_ADDRESS 0x01B3A2u
#define random_projectile_step_and_set_state_four_step_ADDRESS 0x01B3A6u
#define step_lists_33_step_2_ADDRESS 0x01B3AAu
#define unused_negative_type_flat_rank_wait_step_ADDRESS 0x01B3AEu
#define rank_wait_step_and_facing_tick_step_ADDRESS 0x01B3B6u
#define step_lists_27_step_2_ADDRESS 0x01B3BEu
#define facing_tick_wait_table_argument_ADDRESS 0x01B3C6u
#define facing_tick_steps_and_rank_wait_step_ADDRESS 0x01B3CAu
#define step_lists_25_step_6_ADDRESS 0x01B3D6u
#define step_lists_27_step_10_ADDRESS 0x01B3E2u
#define rank_wait_stagger_and_animation_steps_ADDRESS 0x01B3EAu
#define step_lists_32_step_2_ADDRESS 0x01B3F2u
#define step_lists_28_step_23_ADDRESS 0x01B3FAu
#define step_lists_28_step_20_ADDRESS 0x01B402u
#define set_animation_steps_and_group_aim_steps_ADDRESS 0x01B408u
#define step_lists_28_step_14_ADDRESS 0x01B40Eu
#define step_lists_27_step_20_ADDRESS 0x01B414u
#define step_lists_27_step_26_ADDRESS 0x01B41Au
#define step_lists_27_step_14_ADDRESS 0x01B420u
#define step_lists_27_step_9_ADDRESS 0x01B426u
#define step_lists_26_step_24_ADDRESS 0x01B42Cu
#define step_lists_26_step_27_ADDRESS 0x01B432u
#define step_lists_26_step_18_ADDRESS 0x01B438u
#define step_lists_26_step_13_ADDRESS 0x01B43Eu
#define step_lists_25_step_24_ADDRESS 0x01B444u
#define step_lists_25_step_27_ADDRESS 0x01B44Au
#define step_lists_25_step_18_ADDRESS 0x01B450u
#define step_lists_25_step_13_ADDRESS 0x01B456u
#define step_lists_14_step_4_ADDRESS 0x01B45Cu
#define step_lists_2_step_10_ADDRESS 0x01B462u
#define step_lists_2_step_13_ADDRESS 0x01B468u
#define step_lists_2_step_15_ADDRESS 0x01B46Eu
#define step_lists_28_step_5_ADDRESS 0x01B474u
#define step_lists_27_step_3_ADDRESS 0x01B47Au
#define step_lists_28_step_6_ADDRESS 0x01B480u
#define step_lists_27_step_4_ADDRESS 0x01B486u
#define step_lists_28_step_8_ADDRESS 0x01B48Cu
#define aim_group_part_count_argument_ADDRESS 0x01B492u
#define aim_group_and_set_offsets_steps_ADDRESS 0x01B494u
#define step_lists_28_step_22_ADDRESS 0x01B49Cu
#define step_lists_27_step_22_ADDRESS 0x01B4A4u
#define step_lists_28_step_11_ADDRESS 0x01B4ACu
#define script_flag_and_frame_wait_steps_ADDRESS 0x01B4B2u
#define step_lists_28_step_12_ADDRESS 0x01B4B8u
#define step_lists_27_step_12_ADDRESS 0x01B4BEu
#define step_lists_28_step_16_ADDRESS 0x01B4C4u
#define step_lists_27_step_16_ADDRESS 0x01B4CAu
#define step_lists_28_step_18_ADDRESS 0x01B4D0u
#define camera_stopped_wait_step_and_map_block_timer_step_ADDRESS 0x01B4D4u
#define step_lists_33_step_6_ADDRESS 0x01B4D8u
#define map_block_table_argument_ADDRESS 0x01B4DCu
#define map_block_command_steps_ADDRESS 0x01B4E0u
#define step_lists_32_step_5_ADDRESS 0x01B4E8u
#define main_handler_steps_types_minus_2_to_minus_33_ADDRESS 0x01B4ECu
#define step_lists_31_step_4_ADDRESS 0x01B4F0u
#define step_lists_31_step_5_ADDRESS 0x01B4F4u
#define step_lists_31_step_7_ADDRESS 0x01B4F8u
#define step_lists_15_step_1_ADDRESS 0x01B4FCu
#define step_lists_7_step_1_ADDRESS 0x01B500u
#define step_lists_3_step_1_ADDRESS 0x01B504u
#define step_lists_30_step_1_ADDRESS 0x01B508u
#define step_lists_31_step_8_ADDRESS 0x01B50Cu
#define step_lists_34_step_1_ADDRESS 0x01B510u
#define step_lists_4_step_1_ADDRESS 0x01B514u
#define step_lists_18_step_1_ADDRESS 0x01B518u
#define step_lists_31_step_3_ADDRESS 0x01B51Cu
#define unused_negative_type_move_speed_896_step_ADDRESS 0x01B522u
#define stream_position_step_and_spawn_wave_step_ADDRESS 0x01B528u
#define unused_step_01b52c_ADDRESS 0x01B52Cu
#define step_lists_33_step_1_ADDRESS 0x01B532u
#define spawn_wave_step_types_minus_4_and_minus_28_ADDRESS 0x01B53Au
#define unused_spawn_wave_steps_small_table_tail_and_big_table_head_ADDRESS 0x01B53Eu
#define unused_step_01b542_ADDRESS 0x01B542u
#define unused_step_01b54a_ADDRESS 0x01B54Au
#define unused_step_01b552_ADDRESS 0x01B552u
#define spawn_wave_steps_types_minus_12_and_minus_36_ADDRESS 0x01B55Au
#define step_lists_24_step_14_ADDRESS 0x01B562u
#define step_lists_24_step_11_ADDRESS 0x01B56Au
#define step_lists_24_step_8_ADDRESS 0x01B572u
#define step_lists_24_step_5_ADDRESS 0x01B57Au
#define step_lists_24_step_2_ADDRESS 0x01B582u
#define step_lists_24_step_4_ADDRESS 0x01B58Au
#define step_lists_24_step_7_ADDRESS 0x01B592u
#define step_lists_24_step_10_ADDRESS 0x01B59Au
#define step_lists_24_step_13_ADDRESS 0x01B5A2u
#define step_lists_24_step_16_ADDRESS 0x01B5AAu
#define unused_spawn_wave_step_after_type_minus_12_series_ADDRESS 0x01B5B2u
#define spawn_wave_steps_type_minus_15_ADDRESS 0x01B5BAu
#define step_lists_21_step_4_ADDRESS 0x01B5C2u
#define step_lists_21_step_7_ADDRESS 0x01B5CAu
#define step_lists_21_step_10_ADDRESS 0x01B5D2u
#define step_lists_21_step_5_ADDRESS 0x01B5DAu
#define step_lists_21_step_8_ADDRESS 0x01B5E2u
#define step_lists_21_step_11_ADDRESS 0x01B5EAu
#define step_lists_21_step_13_ADDRESS 0x01B5F2u
#define unused_spawn_wave_step_after_type_minus_15_series_ADDRESS 0x01B5FAu
#define last_spawn_wave_step_and_advance_timer_step_ADDRESS 0x01B602u
#define step_lists_24_step_1_ADDRESS 0x01B60Au
#define repeat_timer_countdown_step_ADDRESS 0x01B60Eu
#define unused_negative_type_special_step_and_jump_back_1_to_3_steps_ADDRESS 0x01B612u
#define negative_type_jump_back_4_step_ADDRESS 0x01B628u
#define unused_negative_type_jump_back_5_to_13_steps_ADDRESS 0x01B62Eu
#define unused_step_01b634_ADDRESS 0x01B634u
#define unused_step_01b63a_ADDRESS 0x01B63Au
#define unused_step_01b640_ADDRESS 0x01B640u
#define unused_step_01b646_ADDRESS 0x01B646u
#define unused_step_01b64c_ADDRESS 0x01B64Cu
#define unused_step_01b652_ADDRESS 0x01B652u
#define unused_step_01b658_ADDRESS 0x01B658u
#define unused_step_01b65e_ADDRESS 0x01B65Eu
#define negative_type_jump_back_14_and_16_steps_ADDRESS 0x01B664u
#define unused_step_01b66a_ADDRESS 0x01B66Au
#define step_lists_27_step_19_ADDRESS 0x01B670u
#define unused_step_01b676_ADDRESS 0x01B676u
#define unused_negative_type_jump_back_18_to_23_steps_ADDRESS 0x01B67Cu
#define unused_step_01b682_ADDRESS 0x01B682u
#define unused_step_01b688_ADDRESS 0x01B688u
#define unused_step_01b68e_ADDRESS 0x01B68Eu
#define unused_step_01b694_ADDRESS 0x01B694u
#define unused_step_01b69a_ADDRESS 0x01B69Au
#define negative_type_jump_back_24_and_26_steps_ADDRESS 0x01B6A0u
#define unused_step_01b6a6_ADDRESS 0x01B6A6u
#define step_lists_27_step_27_ADDRESS 0x01B6ACu
#define negative_type_jump_back_27_step_ADDRESS 0x01B6B2u
#define unused_negative_type_jump_back_28_to_32_and_forward_1_to_2_steps_ADDRESS 0x01B6B8u
#define unused_step_01b6be_ADDRESS 0x01B6BEu
#define unused_step_01b6c4_ADDRESS 0x01B6C4u
#define unused_step_01b6ca_ADDRESS 0x01B6CAu
#define unused_step_01b6d0_ADDRESS 0x01B6D0u
#define unused_step_01b6d6_ADDRESS 0x01B6D6u
#define unused_step_01b6dc_ADDRESS 0x01B6DCu
#define negative_type_jump_forward_3_and_4_steps_ADDRESS 0x01B6E2u
#define step_lists_2_step_9_ADDRESS 0x01B6E8u
#define unused_negative_type_jump_forward_5_to_6_steps_ADDRESS 0x01B6EEu
#define unused_step_01b6f4_ADDRESS 0x01B6F4u
#define negative_type_jump_forward_7_step_ADDRESS 0x01B6FAu
#define unused_negative_type_jump_forward_8_to_9_steps_ADDRESS 0x01B6FEu
#define unused_step_01b700_ADDRESS 0x01B700u
#define unused_step_01b706_ADDRESS 0x01B706u
#define negative_type_jump_forward_10_and_12_steps_ADDRESS 0x01B70Cu
#define unused_step_01b712_ADDRESS 0x01B712u
#define step_lists_27_step_8_ADDRESS 0x01B718u
#define negative_type_jump_forward_13_and_15_steps_ADDRESS 0x01B71Eu
#define unused_step_01b724_ADDRESS 0x01B724u
#define step_lists_27_step_5_ADDRESS 0x01B72Au
#define unused_step_01b730_ADDRESS 0x01B730u
#define unused_negative_type_jump_forward_17_to_32_steps_ADDRESS 0x01B736u
#define unused_step_01b73c_ADDRESS 0x01B73Cu
#define unused_step_01b742_ADDRESS 0x01B742u
#define unused_step_01b748_ADDRESS 0x01B748u
#define unused_step_01b74e_ADDRESS 0x01B74Eu
#define unused_step_01b754_ADDRESS 0x01B754u
#define unused_step_01b75a_ADDRESS 0x01B75Au
#define unused_step_01b760_ADDRESS 0x01B760u
#define unused_step_01b766_ADDRESS 0x01B766u
#define unused_step_01b76c_ADDRESS 0x01B76Cu
#define unused_step_01b772_ADDRESS 0x01B772u
#define unused_step_01b778_ADDRESS 0x01B778u
#define unused_step_01b77e_ADDRESS 0x01B77Eu
#define unused_step_01b784_ADDRESS 0x01B784u
#define unused_step_01b78a_ADDRESS 0x01B78Au
#define unused_step_01b790_ADDRESS 0x01B790u
#define step_lists_ADDRESS 0x01B796u
#define step_lists_37_ADDRESS 0x01B8B2u
#define step_lists_38_ADDRESS 0x01B8BCu
#define step_lists_39_ADDRESS 0x01B8C6u
#define step_lists_41_ADDRESS 0x01B8D0u
#define step_lists_42_ADDRESS 0x01B8DAu
#define step_lists_43_ADDRESS 0x01B8E4u
#define step_lists_44_ADDRESS 0x01B8EEu
#define step_lists_45_ADDRESS 0x01B8F8u
#define step_lists_46_ADDRESS 0x01B902u
#define step_lists_47_ADDRESS 0x01B90Cu
#define step_lists_48_ADDRESS 0x01B916u
#define step_lists_49_ADDRESS 0x01B920u
#define step_lists_50_ADDRESS 0x01B92Au
#define step_lists_51_ADDRESS 0x01B934u
#define step_lists_52_ADDRESS 0x01B93Eu
#define step_lists_53_ADDRESS 0x01B948u
#define step_lists_54_ADDRESS 0x01B952u
#define step_lists_55_ADDRESS 0x01B95Cu
#define step_lists_57_ADDRESS 0x01B966u
#define step_lists_58_ADDRESS 0x01B970u
#define step_lists_59_ADDRESS 0x01B97Au
#define step_lists_60_ADDRESS 0x01B984u
#define step_lists_61_ADDRESS 0x01B98Eu
#define step_lists_62_ADDRESS 0x01B998u
#define step_lists_63_ADDRESS 0x01B9A2u
#define step_lists_64_ADDRESS 0x01B9ACu
#define step_lists_65_ADDRESS 0x01B9B6u
#define step_lists_66_ADDRESS 0x01B9C0u
#define step_lists_67_ADDRESS 0x01B9CAu
#define step_lists_68_ADDRESS 0x01B9D4u
#define step_lists_69_ADDRESS 0x01B9DEu
#define step_lists_70_ADDRESS 0x01B9E8u
#define unused_group_script_step_list_mirrored_ADDRESS 0x01B9F2u
#define unused_group_script_step_list_plain_ADDRESS 0x01BA20u
#define unused_positive_type_base_step_ADDRESS 0x01BA4Eu
#define unused_group_script_pose_steps_ADDRESS 0x01BA52u
#define unused_group_script_step_list_plain_step_0_ADDRESS 0x01BA5Au
#define start_step_type_3_ADDRESS 0x01BA62u
#define unused_group_pose_step_facing_right_ADDRESS 0x01BA6Au
#define unused_step_01ba72_ADDRESS 0x01BA72u
#define start_steps_type_8_then_types_5_and_9_ADDRESS 0x01BA7Au
#define step_lists_41_step_0_ADDRESS 0x01BA82u
#define start_steps_group_setup_types_1_to_26_ADDRESS 0x01BA8Cu
#define step_lists_37_step_0_ADDRESS 0x01BA96u
#define step_lists_38_step_0_ADDRESS 0x01BAA0u
#define step_lists_43_step_0_ADDRESS 0x01BAAAu
#define step_lists_47_step_0_ADDRESS 0x01BAB4u
#define step_lists_48_step_0_ADDRESS 0x01BABEu
#define step_lists_49_step_0_ADDRESS 0x01BAC8u
#define step_lists_55_step_0_ADDRESS 0x01BAD2u
#define step_lists_57_step_0_ADDRESS 0x01BADCu
#define step_lists_58_step_0_ADDRESS 0x01BAE6u
#define step_lists_50_step_0_ADDRESS 0x01BAF0u
#define step_lists_59_step_0_ADDRESS 0x01BAFAu
#define step_lists_60_step_0_ADDRESS 0x01BB04u
#define step_lists_61_step_0_ADDRESS 0x01BB0Eu
#define step_lists_62_step_0_ADDRESS 0x01BB18u
#define step_lists_52_step_0_ADDRESS 0x01BB22u
#define group_formation_spread_arguments_ADDRESS 0x01BB2Cu
#define start_steps_types_18_and_27_ADDRESS 0x01BB30u
#define step_lists_63_step_0_ADDRESS 0x01BB3Eu
#define start_steps_types_28_to_34_then_15_and_17_ADDRESS 0x01BB48u
#define step_lists_65_step_0_ADDRESS 0x01BB52u
#define step_lists_66_step_0_ADDRESS 0x01BB5Cu
#define step_lists_67_step_0_ADDRESS 0x01BB66u
#define step_lists_68_step_0_ADDRESS 0x01BB70u
#define step_lists_69_step_0_ADDRESS 0x01BB7Au
#define step_lists_70_step_0_ADDRESS 0x01BB84u
#define step_lists_51_step_0_ADDRESS 0x01BB8Eu
#define unused_group_script_field_wait_and_clear_flags_steps_ADDRESS 0x01BB98u
#define unused_group_script_step_list_mirrored_step_9_ADDRESS 0x01BBA4u
#define unused_group_script_step_list_mirrored_step_2_ADDRESS 0x01BBB0u
#define unused_group_script_flag_wait_and_set_animation_steps_ADDRESS 0x01BBB4u
#define unused_step_01bbba_ADDRESS 0x01BBBAu
#define unused_group_script_step_list_mirrored_step_18_ADDRESS 0x01BBC0u
#define unused_group_script_animation_two_and_stagger_steps_ADDRESS 0x01BBC6u
#define unused_group_script_step_list_mirrored_step_19_ADDRESS 0x01BBCCu
#define unused_group_script_stagger_limit_argument_ADDRESS 0x01BBD2u
#define unused_group_script_rank_wait_and_speed_steps_ADDRESS 0x01BBD4u
#define unused_group_script_rank_wait_and_speed_steps_01bbdc_ADDRESS 0x01BBDCu
#define unused_group_script_step_list_mirrored_step_5_ADDRESS 0x01BBE2u
#define unused_group_script_member_flag_and_aim_steps_ADDRESS 0x01BBE8u
#define unused_group_script_step_list_mirrored_step_8_ADDRESS 0x01BBEEu
#define unused_group_script_aim_part_count_argument_ADDRESS 0x01BBF4u
#define unused_group_script_flag_set_and_clear_steps_ADDRESS 0x01BBF6u
#define unused_group_script_step_list_mirrored_step_12_ADDRESS 0x01BBFCu
#define unused_group_script_step_list_mirrored_step_15_ADDRESS 0x01BC02u
#define move_speed_steps_types_3_and_8_ADDRESS 0x01BC08u
#define unused_step_01bc0e_ADDRESS 0x01BC0Eu
#define step_lists_44_step_1_ADDRESS 0x01BC14u
#define main_handler_steps_types_1_to_34_ADDRESS 0x01BC1Au
#define step_lists_45_step_1_ADDRESS 0x01BC1Eu
#define step_lists_52_step_1_ADDRESS 0x01BC22u
#define step_lists_63_step_1_ADDRESS 0x01BC26u
#define step_lists_43_step_1_ADDRESS 0x01BC2Au
#define step_lists_55_step_1_ADDRESS 0x01BC2Eu
#define step_lists_59_step_1_ADDRESS 0x01BC32u
#define step_lists_60_step_1_ADDRESS 0x01BC36u
#define step_lists_70_step_1_ADDRESS 0x01BC3Au
#define unused_positive_type_jump_back_1_to_3_steps_ADDRESS 0x01BC3Eu
#define unused_step_01bc44_ADDRESS 0x01BC44u
#define unused_step_01bc4a_ADDRESS 0x01BC4Au
#define unused_positive_type_jump_back_4_step_ADDRESS 0x01BC50u
#define unused_positive_type_jump_back_5_to_18_steps_ADDRESS 0x01BC54u
#define unused_step_01bc56_ADDRESS 0x01BC56u
#define unused_step_01bc5c_ADDRESS 0x01BC5Cu
#define unused_step_01bc62_ADDRESS 0x01BC62u
#define unused_step_01bc68_ADDRESS 0x01BC68u
#define unused_step_01bc6e_ADDRESS 0x01BC6Eu
#define unused_step_01bc74_ADDRESS 0x01BC74u
#define unused_step_01bc7a_ADDRESS 0x01BC7Au
#define unused_step_01bc80_ADDRESS 0x01BC80u
#define unused_step_01bc86_ADDRESS 0x01BC86u
#define unused_step_01bc8c_ADDRESS 0x01BC8Cu
#define unused_step_01bc92_ADDRESS 0x01BC92u
#define unused_step_01bc98_ADDRESS 0x01BC98u
#define unused_step_01bc9e_ADDRESS 0x01BC9Eu
#define unused_step_01bca4_ADDRESS 0x01BCA4u
#define unused_positive_type_jump_back_19_step_ADDRESS 0x01BCAAu
#define unused_positive_type_jump_back_20_to_32_and_forward_1_to_4_steps_ADDRESS 0x01BCAEu
#define unused_step_01bcb0_ADDRESS 0x01BCB0u
#define unused_step_01bcb6_ADDRESS 0x01BCB6u
#define unused_step_01bcbc_ADDRESS 0x01BCBCu
#define unused_step_01bcc2_ADDRESS 0x01BCC2u
#define unused_step_01bcc8_ADDRESS 0x01BCC8u
#define unused_step_01bcce_ADDRESS 0x01BCCEu
#define unused_step_01bcd4_ADDRESS 0x01BCD4u
#define unused_step_01bcda_ADDRESS 0x01BCDAu
#define unused_step_01bce0_ADDRESS 0x01BCE0u
#define unused_step_01bce6_ADDRESS 0x01BCE6u
#define unused_step_01bcec_ADDRESS 0x01BCECu
#define unused_step_01bcf2_ADDRESS 0x01BCF2u
#define unused_step_01bcf8_ADDRESS 0x01BCF8u
#define unused_step_01bcfe_ADDRESS 0x01BCFEu
#define unused_step_01bd04_ADDRESS 0x01BD04u
#define unused_step_01bd0a_ADDRESS 0x01BD0Au
#define unused_step_01bd10_ADDRESS 0x01BD10u
#define unused_positive_type_jump_forward_5_step_ADDRESS 0x01BD16u
#define unused_positive_type_jump_forward_6_and_7_steps_ADDRESS 0x01BD1Au
#define unused_step_01bd1c_ADDRESS 0x01BD1Cu
#define unused_step_01bd22_ADDRESS 0x01BD22u
#define unused_positive_type_jump_forward_8_step_ADDRESS 0x01BD28u
#define unused_positive_type_jump_forward_9_and_10_steps_ADDRESS 0x01BD2Cu
#define unused_step_01bd2e_ADDRESS 0x01BD2Eu
#define unused_step_01bd34_ADDRESS 0x01BD34u
#define unused_positive_type_jump_forward_11_step_ADDRESS 0x01BD3Au
#define unused_positive_type_jump_forward_12_to_32_steps_ADDRESS 0x01BD3Eu
#define unused_step_01bd40_ADDRESS 0x01BD40u
#define unused_step_01bd46_ADDRESS 0x01BD46u
#define unused_step_01bd4c_ADDRESS 0x01BD4Cu
#define unused_step_01bd52_ADDRESS 0x01BD52u
#define unused_step_01bd58_ADDRESS 0x01BD58u
#define unused_step_01bd5e_ADDRESS 0x01BD5Eu
#define unused_step_01bd64_ADDRESS 0x01BD64u
#define unused_step_01bd6a_ADDRESS 0x01BD6Au
#define unused_step_01bd70_ADDRESS 0x01BD70u
#define unused_step_01bd76_ADDRESS 0x01BD76u
#define unused_step_01bd7c_ADDRESS 0x01BD7Cu
#define unused_step_01bd82_ADDRESS 0x01BD82u
#define unused_step_01bd88_ADDRESS 0x01BD88u
#define unused_step_01bd8e_ADDRESS 0x01BD8Eu
#define unused_step_01bd94_ADDRESS 0x01BD94u
#define unused_step_01bd9a_ADDRESS 0x01BD9Au
#define unused_step_01bda0_ADDRESS 0x01BDA0u
#define unused_step_01bda6_ADDRESS 0x01BDA6u
#define unused_step_01bdac_ADDRESS 0x01BDACu
#define unused_step_01bdb2_ADDRESS 0x01BDB2u
#define unused_step_01bdb8_ADDRESS 0x01BDB8u
#define rider_direction_probe_offsets_ADDRESS 0x01BDD0u
#define code_table_01bdd8_ADDRESS 0x01BDD8u
#define code_table_01be5c_ADDRESS 0x01BE5Cu
#define code_table_01bf86_ADDRESS 0x01BF86u
#define code_table_01c030_ADDRESS 0x01C030u
#define code_table_01c0ec_ADDRESS 0x01C0ECu
#define code_table_01c15a_ADDRESS 0x01C15Au
#define code_table_01c1c4_ADDRESS 0x01C1C4u
#define code_table_01c22a_ADDRESS 0x01C22Au
#define code_table_01c272_ADDRESS 0x01C272u
#define code_table_01c2a8_ADDRESS 0x01C2A8u
#define code_table_01c318_ADDRESS 0x01C318u
#define code_table_01c376_ADDRESS 0x01C376u
#define rider_collision_probe_box_ADDRESS 0x01C4D0u
#define code_table_01c4d8_ADDRESS 0x01C4D8u
#define code_table_01c514_ADDRESS 0x01C514u
#define code_table_01c588_ADDRESS 0x01C588u
#define code_table_01c72a_ADDRESS 0x01C72Au
#define code_table_01c8dc_ADDRESS 0x01C8DCu
#define code_table_01c908_ADDRESS 0x01C908u
#define code_table_01c97e_ADDRESS 0x01C97Eu
#define code_table_01ca50_ADDRESS 0x01CA50u
#define rider_state_probe_box_a_ADDRESS 0x01CB34u
#define code_table_01cb3c_ADDRESS 0x01CB3Cu
#define code_table_01cc6c_ADDRESS 0x01CC6Cu
#define code_table_01ce78_ADDRESS 0x01CE78u
#define code_table_01d0e4_ADDRESS 0x01D0E4u
#define code_table_01d30a_ADDRESS 0x01D30Au
#define code_table_01d454_ADDRESS 0x01D454u
#define code_table_01d4ce_ADDRESS 0x01D4CEu
#define code_table_01d5e0_ADDRESS 0x01D5E0u
#define code_table_01d65a_ADDRESS 0x01D65Au
#define code_table_01d708_ADDRESS 0x01D708u
#define code_table_01d836_ADDRESS 0x01D836u
#define code_table_01d8ae_ADDRESS 0x01D8AEu
#define code_table_01da9e_ADDRESS 0x01DA9Eu
#define code_table_01daf8_ADDRESS 0x01DAF8u
#define code_table_01dbb0_ADDRESS 0x01DBB0u
#define code_table_01dcea_ADDRESS 0x01DCEAu
#define code_table_01dd60_ADDRESS 0x01DD60u
#define code_table_01ddc0_ADDRESS 0x01DDC0u
#define code_table_01de22_ADDRESS 0x01DE22u
#define code_table_01df3a_ADDRESS 0x01DF3Au
#define code_table_01dfb2_ADDRESS 0x01DFB2u
#define code_table_01dfe2_ADDRESS 0x01DFE2u
#define code_table_01e06e_ADDRESS 0x01E06Eu
#define code_table_01e18c_ADDRESS 0x01E18Cu
#define code_table_01e1e2_ADDRESS 0x01E1E2u
#define code_table_01e596_ADDRESS 0x01E596u
#define code_table_01e67c_ADDRESS 0x01E67Cu
#define code_table_01e6cc_ADDRESS 0x01E6CCu
#define child_script_01e99e_ADDRESS 0x01E99Eu
#define wave_batch_child_type_minus_41_default_ADDRESS 0x01E9A6u
#define wave_batch_child_type_minus_55_link_state_2_ADDRESS 0x01E9AEu
#define wave_batch_child_type_minus_94_link_state_3_ADDRESS 0x01E9B6u
#define wave_batch_child_type_minus_41_stage_2_ADDRESS 0x01E9BEu
#define rider_state_probe_box_b_ADDRESS 0x01E9F2u
#define code_table_01e9fa_ADDRESS 0x01E9FAu
#define code_table_01eb2e_ADDRESS 0x01EB2Eu
#define code_table_01ede4_ADDRESS 0x01EDE4u
#define code_table_01ef96_ADDRESS 0x01EF96u
#define code_table_01f154_ADDRESS 0x01F154u
#define code_table_01f296_ADDRESS 0x01F296u
#define code_table_01f312_ADDRESS 0x01F312u
#define code_table_01f460_ADDRESS 0x01F460u
#define code_table_01f4de_ADDRESS 0x01F4DEu
#define code_table_01f57e_ADDRESS 0x01F57Eu
#define code_table_01f68e_ADDRESS 0x01F68Eu
#define code_table_01f6f8_ADDRESS 0x01F6F8u
#define code_table_01f8f0_ADDRESS 0x01F8F0u
#define code_table_01f94a_ADDRESS 0x01F94Au
#define code_table_01fa02_ADDRESS 0x01FA02u
#define code_table_01fbe0_ADDRESS 0x01FBE0u
#define code_table_01fc52_ADDRESS 0x01FC52u
#define code_table_01fcb2_ADDRESS 0x01FCB2u
#define code_table_01fd10_ADDRESS 0x01FD10u
#define code_table_01fdfe_ADDRESS 0x01FDFEu
#define code_table_01fe58_ADDRESS 0x01FE58u
#define code_table_01fef8_ADDRESS 0x01FEF8u
#define code_table_01ff28_ADDRESS 0x01FF28u
#define code_table_01ff94_ADDRESS 0x01FF94u
#define code_table_01ffee_ADDRESS 0x01FFEEu
#define code_table_02004e_ADDRESS 0x02004Eu
#define code_table_0203be_ADDRESS 0x0203BEu
#define code_table_0204a8_ADDRESS 0x0204A8u
#define code_table_0204f8_ADDRESS 0x0204F8u
#define child_script_0205b6_ADDRESS 0x0205B6u
#define wave_enemies_child_type_minus_64_mirrored_ADDRESS 0x0205BEu
#define group_part_type_b_probe_offsets_ADDRESS 0x0205D8u
#define code_table_0205e0_ADDRESS 0x0205E0u
#define code_table_02061a_ADDRESS 0x02061Au
#define code_table_0206f2_ADDRESS 0x0206F2u
#define code_table_02078c_ADDRESS 0x02078Cu
#define code_table_020834_ADDRESS 0x020834u
#define code_table_0208a2_ADDRESS 0x0208A2u
#define code_table_0208e4_ADDRESS 0x0208E4u
#define type_6_states_ADDRESS 0x02093Cu
#define type_6_parts_ADDRESS 0x020964u
#define type_6_colour_9_states_ADDRESS 0x02098Au
#define type_6_colour_10_states_ADDRESS 0x0209BAu
#define type_6_colour_6_states_ADDRESS 0x0209ECu
#define type_10_states_ADDRESS 0x020A1Eu
#define type_10_parts_ADDRESS 0x020A80u
#define child_script_020a98_ADDRESS 0x020A98u
#define code_table_020aca_ADDRESS 0x020ACAu
#define part_records_020b20_ADDRESS 0x020B20u
#define code_table_020da4_ADDRESS 0x020DA4u
#define part_records_020dea_ADDRESS 0x020DEAu
#define simon_greedwell_states_ADDRESS 0x020E82u
#define simon_greedwell_parts_ADDRESS 0x020EBAu
#define simon_greedwell_parts_difficulty_ADDRESS 0x020ED2u
#define code_table_020f76_ADDRESS 0x020F76u
#define code_table_0210ba_ADDRESS 0x0210BAu
#define code_table_021270_ADDRESS 0x021270u
#define child_script_0212c6_ADDRESS 0x0212C6u
#define child_script_0212d8_ADDRESS 0x0212D8u
#define code_table_021380_ADDRESS 0x021380u
#define child_script_0213e4_ADDRESS 0x0213E4u
#define type_8_states_ADDRESS 0x02154Au
#define type_8_parts_ADDRESS 0x021584u
#define type_8_parts_difficulty_ADDRESS 0x02158Cu
#define code_table_021656_ADDRESS 0x021656u
#define type_13_parts_ADDRESS 0x02168Eu
#define code_table_021710_ADDRESS 0x021710u
#define types_12_67_parts_ADDRESS 0x021738u
#define code_table_02174e_ADDRESS 0x02174Eu
#define code_table_02178e_ADDRESS 0x02178Eu
#define part_records_0217cc_ADDRESS 0x0217CCu
#define code_table_021812_ADDRESS 0x021812u
#define type_16_states_ADDRESS 0x02183Eu
#define type_16_parts_ADDRESS 0x021868u
#define type_16_colour_41_states_ADDRESS 0x0218B2u
#define type_16_colour_42_states_ADDRESS 0x0218FCu
#define code_table_02193a_ADDRESS 0x02193Au
#define dark_horse_states_ADDRESS 0x021956u
#define dark_horse_parts_ADDRESS 0x02198Eu
#define dark_horse_parts_difficulty_ADDRESS 0x0219E6u
#define code_table_021ab2_ADDRESS 0x021AB2u
#define child_script_021b48_ADDRESS 0x021B48u
#define code_table_021bca_ADDRESS 0x021BCAu
#define code_table_021c10_ADDRESS 0x021C10u
#define code_table_021dcc_ADDRESS 0x021DCCu
#define code_table_021f90_ADDRESS 0x021F90u
#define code_table_0220b6_ADDRESS 0x0220B6u
#define code_table_022168_ADDRESS 0x022168u
#define type_62_parts_ADDRESS 0x022196u
#define el_greco_states_ADDRESS 0x0221CEu
#define el_greco_parts_ADDRESS 0x022206u
#define el_greco_parts_difficulty_ADDRESS 0x02225Eu
#define code_table_0222f6_ADDRESS 0x0222F6u
#define child_script_02237e_ADDRESS 0x02237Eu
#define code_table_0223d4_ADDRESS 0x0223D4u
#define code_table_0225e4_ADDRESS 0x0225E4u
#define code_table_0226c2_ADDRESS 0x0226C2u
#define code_table_022702_ADDRESS 0x022702u
#define code_table_02274c_ADDRESS 0x02274Cu
#define code_table_0227a2_ADDRESS 0x0227A2u
#define code_table_0229ca_ADDRESS 0x0229CAu
#define code_table_022a3e_ADDRESS 0x022A3Eu
#define child_script_022acc_ADDRESS 0x022ACCu
#define child_script_022c4c_ADDRESS 0x022C4Cu
#define code_table_022d4a_ADDRESS 0x022D4Au
#define type_45_parts_ADDRESS 0x022D8Eu
#define code_table_022dec_ADDRESS 0x022DECu
#define type_46_parts_ADDRESS 0x022E24u
#define code_table_022e94_ADDRESS 0x022E94u
#define type_47_parts_ADDRESS 0x022ECEu
#define type_48_states_ADDRESS 0x022F2Eu
#define part_records_022f56_ADDRESS 0x022F56u
#define type_49_states_ADDRESS 0x022F84u
#define paco_loco_states_ADDRESS 0x022FB4u
#define paco_loco_parts_ADDRESS 0x022FECu
#define paco_loco_parts_difficulty_ADDRESS 0x02302Cu
#define code_table_0230a0_ADDRESS 0x0230A0u
#define code_table_02319c_ADDRESS 0x02319Cu
#define group_part_four_states_ADDRESS 0x02358Cu
#define group_part_five_states_ADDRESS 0x0235B8u
#define group_part_c_states_ADDRESS 0x02362Cu
#define group_part_d_states_ADDRESS 0x023658u
#define group_part_e_states_ADDRESS 0x023684u
#define group_part_f_states_ADDRESS 0x0236B0u
#define group_part_e_directional_states_ADDRESS 0x0236DCu
#define group_part_f_directional_states_ADDRESS 0x023708u
#define group_part_b_states_ADDRESS 0x023734u
#define common_parts_type_minus_1_ADDRESS 0x023834u
#define part_records_02383c_ADDRESS 0x02383Cu
#define unused_scale_steps_0238e2_ADDRESS 0x0238E2u
#define enemy_horse_e_states_ADDRESS 0x023B8Eu
#define enemy_horse_f_states_ADDRESS 0x023BD0u
#define part_records_023c52_ADDRESS 0x023C52u
#define two_part_base_x_offsets_ADDRESS 0x023D54u
#define y_draw_order_limit_pairs_ADDRESS 0x023D94u
#define group_part_facing_states_ADDRESS 0x023DEAu
#define group_part_walk_states_ADDRESS 0x023E06u
#define group_part_large_step_states_ADDRESS 0x023E22u
#define group_part_init_states_ADDRESS 0x023E52u
#define group_part_medium_step_states_ADDRESS 0x023E6Eu
#define part_records_023f3c_ADDRESS 0x023F3Cu
#define part_records_023f54_ADDRESS 0x023F54u
#define group_part_record_5_states_ADDRESS 0x023FF8u
#define group_part_record_0_states_ADDRESS 0x024014u
#define type_minus_21_parts_ADDRESS 0x024076u
#define type_minus_53_parts_ADDRESS 0x024086u
#define code_table_0240b8_ADDRESS 0x0240B8u
#define code_table_0240cc_ADDRESS 0x0240CCu
#define code_table_0240e0_ADDRESS 0x0240E0u
#define part_records_02411e_ADDRESS 0x02411Eu
#define code_table_024134_ADDRESS 0x024134u
#define code_table_024148_ADDRESS 0x024148u
#define code_table_02415c_ADDRESS 0x02415Cu
#define code_table_024170_ADDRESS 0x024170u
#define type_minus_33_parts_ADDRESS 0x0241B0u
#define map_block_command_lists_ADDRESS 0x0241EEu
#define type_minus_3_and_4_wave_records_ADDRESS 0x02433Cu
#define type_minus_7_fall_states_ADDRESS 0x0243F2u
#define type_minus_27_hit_states_ADDRESS 0x024412u
#define part_records_02444e_ADDRESS 0x02444Eu
#define type_minus_27_parts_ADDRESS 0x0244A0u
#define type_minus_8_stumble_states_ADDRESS 0x024502u
#define type_minus_8_parts_ADDRESS 0x024554u
#define type_minus_70_die_states_ADDRESS 0x0245A8u
#define type_minus_70_parts_ADDRESS 0x0245D8u
#define rank_pairs_024766_ADDRESS 0x024766u
#define rank_pairs_024786_ADDRESS 0x024786u
#define rank_pairs_0247a6_ADDRESS 0x0247A6u
#define type_minus_71_child_script_ADDRESS 0x024810u
#define type_minus_71_action_states_ADDRESS 0x024824u
#define type_minus_71_parts_ADDRESS 0x024868u
#define explosion_states_with_leading_stub_ADDRESS 0x02498Au
#define explosion_states_ADDRESS 0x02498Eu
#define type_minus_3_parts_ADDRESS 0x0249B4u
#define blood_effect_states_ADDRESS 0x0249FAu
#define dust_effect_states_ADDRESS 0x024A1Au
#define debris_effect_states_ADDRESS 0x024A3Au
#define part_records_024a9c_ADDRESS 0x024A9Cu
#define part_records_024aa4_ADDRESS 0x024AA4u
#define type_minus_62_states_ADDRESS 0x024B90u
#define type_minus_62_parts_ADDRESS 0x024BC2u
#define code_table_024bd8_ADDRESS 0x024BD8u
#define type_minus_46_parts_ADDRESS 0x024C22u
#define type_minus_67_states_ADDRESS 0x024C50u
#define type_minus_67_parts_ADDRESS 0x024C86u
#define type_minus_73_states_ADDRESS 0x024CACu
#define type_minus_73_parts_ADDRESS 0x024CD8u
#define type_minus_78_states_ADDRESS 0x024CF6u
#define type_minus_79_states_ADDRESS 0x024D22u
#define type_minus_80_states_ADDRESS 0x024D4Eu
#define type_minus_80_parts_ADDRESS 0x024DC0u
#define stage_background_map_header_ADDRESS 0x024ECAu
#define stage_background_map_header_2_ADDRESS 0x024ED4u
#define type_minus_81_states_ADDRESS 0x024F8Cu
#define type_minus_81_parts_ADDRESS 0x024FCEu
#define child_script_02503e_ADDRESS 0x02503Eu
#define wave_batch_three_child_type_minus_96_x_32_y_minus_64_ADDRESS 0x025046u
#define wave_batch_three_child_type_minus_96_x_64_y_minus_96_ADDRESS 0x02504Eu
#define wave_scroll_map_header_ADDRESS 0x0250C2u
#define wave_map_block_header_ADDRESS 0x0250D0u
#define type_minus_82_states_ADDRESS 0x0250E2u
#define type_minus_82_parts_ADDRESS 0x025144u
#define child_script_0251a4_ADDRESS 0x0251A4u
#define wave_batch_two_child_type_minus_96_x_minus_32_y_minus_64_ADDRESS 0x0251ACu
#define countdown_scroll_map_header_ADDRESS 0x02520Au
#define type_minus_82_cleared_map_block_ADDRESS 0x025216u
#define type_minus_84_states_ADDRESS 0x025254u
#define type_minus_85_states_ADDRESS 0x02526Cu
#define part_records_0252aa_ADDRESS 0x0252AAu
#define child_script_0253da_ADDRESS 0x0253DAu
#define map_wave_child_type_minus_97_x_0_y_0_ADDRESS 0x0253E2u
#define map_wave_child_type_minus_97_x_48_y_0_ADDRESS 0x0253EAu
#define map_wave_child_type_minus_86_ADDRESS 0x0253F2u
#define map_wave_child_type_minus_87_ADDRESS 0x0253FAu
#define map_wave_child_type_minus_88_ADDRESS 0x025402u
#define map_wave_child_type_minus_89_ADDRESS 0x02540Au
#define map_wave_child_type_minus_90_ADDRESS 0x025412u
#define map_wave_child_type_minus_91_ADDRESS 0x02541Au
#define map_wave_child_type_minus_92_ADDRESS 0x025422u
#define spawn_wave_scroll_map_header_ADDRESS 0x02542Au
#define spawn_wave_map_block_header_ADDRESS 0x02543Eu
#define type_minus_85_flagged_map_block_ADDRESS 0x025444u
#define code_table_025464_ADDRESS 0x025464u
#define type_minus_86_parts_ADDRESS 0x0254B0u
#define code_table_0254dc_ADDRESS 0x0254DCu
#define type_minus_87_parts_ADDRESS 0x025528u
#define code_table_02553c_ADDRESS 0x02553Cu
#define type_minus_88_parts_ADDRESS 0x025588u
#define code_table_02559c_ADDRESS 0x02559Cu
#define type_minus_89_parts_ADDRESS 0x0255E8u
#define code_table_0255fc_ADDRESS 0x0255FCu
#define type_minus_90_parts_ADDRESS 0x025648u
#define code_table_02565c_ADDRESS 0x02565Cu
#define code_table_025674_ADDRESS 0x025674u
#define part_records_0256be_ADDRESS 0x0256BEu
#define type_minus_91_left_block_ADDRESS 0x025746u
#define layer_background_map_block_ADDRESS 0x02574Eu
#define type_minus_91_right_block_ADDRESS 0x025762u
#define type_minus_91_vertical_strip_block_ADDRESS 0x025768u
#define type_minus_92_left_block_ADDRESS 0x025804u
#define stage_map_block_data_ADDRESS 0x02580Cu
#define type_minus_92_middle_block_ADDRESS 0x025814u
#define type_minus_92_right_block_ADDRESS 0x025822u
#define type_minus_92_vertical_strip_block_ADDRESS 0x025826u
#define code_table_025856_ADDRESS 0x025856u
#define code_table_025876_ADDRESS 0x025876u
#define part_records_0258d2_ADDRESS 0x0258D2u
#define type_minus_97_parts_ADDRESS 0x0258E2u
#define type_minus_25_states_ADDRESS 0x02591Cu
#define scenery_part_bounds_box_ADDRESS 0x025944u
#define type_minus_54_states_ADDRESS 0x02594Cu
#define type_minus_95_states_ADDRESS 0x025968u
#define type_minus_26_states_ADDRESS 0x025984u
#define type_minus_26_parts_ADDRESS 0x025A0Eu
#define type_minus_26_parts_2_ADDRESS 0x025A26u
#define code_table_025a6c_ADDRESS 0x025A6Cu
#define code_table_025a88_ADDRESS 0x025A88u
#define code_table_025aa4_ADDRESS 0x025AA4u
#define part_records_025b28_ADDRESS 0x025B28u
#define type_minus_94_parts_ADDRESS 0x025B38u
#define scenery_animation_1_states_ADDRESS 0x025BC8u
#define scenery_animation_2_states_ADDRESS 0x025BE0u
#define scenery_animation_3_states_ADDRESS 0x025BF8u
#define scenery_animation_4_states_ADDRESS 0x025C10u
#define scenery_animation_5_states_ADDRESS 0x025C28u
#define scenery_animation_6_states_ADDRESS 0x025C40u
#define scenery_animation_7_states_ADDRESS 0x025C58u
#define part_records_025cfe_ADDRESS 0x025CFEu
#define types_minus_12_15_36_wave_records_ADDRESS 0x025D18u
#define scenery_state_bounds_box_ADDRESS 0x025E2Cu
#define type_minus_55_states_ADDRESS 0x025E34u
#define type_minus_49_states_ADDRESS 0x025E54u
#define type_minus_49_parts_ADDRESS 0x025E92u
#define part_records_025eda_ADDRESS 0x025EDAu
#define type_minus_93_states_ADDRESS 0x02607Au
#define type_minus_93_parts_ADDRESS 0x0260D4u
#define code_table_0260fc_ADDRESS 0x0260FCu
#define part_records_02616c_ADDRESS 0x02616Cu
#define unused_object_bounds_box_ADDRESS 0x026258u
#define type_minus_14_child_script_ADDRESS 0x026260u
#define code_table_026280_ADDRESS 0x026280u
#define child_script_02631a_ADDRESS 0x02631Au
#define code_table_02633a_ADDRESS 0x02633Au
#define type_minus_30_parts_ADDRESS 0x026378u
#define code_table_0263ac_ADDRESS 0x0263ACu
#define code_table_0263c0_ADDRESS 0x0263C0u
#define code_table_026402_ADDRESS 0x026402u
#define code_table_02643c_ADDRESS 0x02643Cu
#define part_records_0264ca_ADDRESS 0x0264CAu
#define code_table_0265ba_ADDRESS 0x0265BAu
#define platform_wait_colour_pairs_ADDRESS 0x026664u
#define type_minus_48_states_ADDRESS 0x0267AEu
#define type_minus_48_parts_ADDRESS 0x026820u
#define rose_secret_text_ADDRESS 0x02691Eu
#define code_table_0269ca_ADDRESS 0x0269CAu
#define type_minus_66_parts_ADDRESS 0x026A3Au
#define boss_dialogue_lines_ADDRESS 0x026B16u
#define code_table_026b52_ADDRESS 0x026B52u
#define type_minus_72_parts_ADDRESS 0x026B9Cu
#define boss_wave_map_block_header_ADDRESS 0x026C48u
#define boss_wave_map_block_header_2_ADDRESS 0x026C56u
#define boss_wave_map_block_header_3_ADDRESS 0x026C5Cu
#define code_table_026c6e_ADDRESS 0x026C6Eu
#define type_minus_74_parts_ADDRESS 0x026CB6u
#define child_script_026d16_ADDRESS 0x026D16u
#define boss_wave_second_type_19_child_ADDRESS 0x026D1Eu
#define code_table_026d4a_ADDRESS 0x026D4Au
#define type_minus_76_parts_ADDRESS 0x026D90u
#define code_table_026e06_ADDRESS 0x026E06u
#define type_minus_83_parts_ADDRESS 0x026E46u
#define code_table_026e8e_ADDRESS 0x026E8Eu
#define type_minus_98_parts_ADDRESS 0x026FDAu
#define child_script_026fe2_ADDRESS 0x026FE2u
#define train_stage_child_type_minus_99_x_minus_32_y_32_ADDRESS 0x026FEAu
#define train_stage_child_type_minus_99_x_0_y_0_ADDRESS 0x026FF2u
#define train_stage_child_type_minus_99_x_16_y_minus_48_ADDRESS 0x026FFAu
#define train_stage_child_type_minus_99_x_minus_24_y_48_ADDRESS 0x027002u
#define train_stage_child_type_minus_99_x_minus_40_y_0_ADDRESS 0x02700Au
#define train_stage_child_type_minus_99_x_16_y_48_ADDRESS 0x027012u
#define train_stage_child_type_minus_99_x_32_y_minus_16_ADDRESS 0x02701Au
#define train_stage_child_type_minus_99_x_48_y_16_ADDRESS 0x027022u
#define train_stage_child_type_minus_99_x_minus_24_y_minus_16_ADDRESS 0x02702Au
#define train_stage_child_type_minus_99_x_minus_32_y_minus_40_ADDRESS 0x027032u
#define train_stage_child_type_minus_99_x_40_y_minus_32_ADDRESS 0x02703Au
#define train_stage_child_type_minus_99_x_24_y_24_ADDRESS 0x027042u
#define train_stage_child_type_minus_99_x_minus_16_y_16_ADDRESS 0x02704Au
#define train_stage_child_type_minus_99_x_24_y_0_ADDRESS 0x027052u
#define child_script_02724c_ADDRESS 0x02724Cu
#define train_flash_child_type_minus_108_x_minus_32_y_32_ADDRESS 0x027254u
#define train_flash_child_type_minus_108_x_minus_16_y_8_ADDRESS 0x02725Cu
#define train_flash_child_type_minus_108_x_minus_32_y_minus_8_ADDRESS 0x027264u
#define train_flash_child_type_minus_108_x_minus_48_y_24_ADDRESS 0x02726Cu
#define train_flash_child_type_minus_108_x_minus_8_y_minus_16_ADDRESS 0x027274u
#define train_flash_child_type_minus_108_x_0_y_0_ADDRESS 0x02727Cu
#define train_flash_child_type_minus_108_x_minus_24_y_minus_24_ADDRESS 0x027284u
#define train_flash_child_type_minus_108_x_0_y_minus_32_ADDRESS 0x02728Cu
#define train_flash_child_type_minus_108_x_minus_40_y_8_ADDRESS 0x027294u
#define train_flash_child_type_minus_108_x_minus_40_y_minus_40_ADDRESS 0x02729Cu
#define train_flash_child_type_minus_100_ADDRESS 0x0272A4u
#define train_flash_child_type_minus_101_ADDRESS 0x0272ACu
#define train_wave_type_minus_102_step_ADDRESS 0x0272B4u
#define train_wave_type_minus_103_step_ADDRESS 0x0272BCu
#define train_wave_type_minus_104_step_ADDRESS 0x0272C4u
#define train_wave_type_minus_105_step_ADDRESS 0x0272CCu
#define train_wave_type_minus_106_step_ADDRESS 0x0272D4u
#define train_wave_type_minus_107_step_ADDRESS 0x0272DCu
#define code_table_027316_ADDRESS 0x027316u
#define common_parts_type_minus_98_ADDRESS 0x027360u
#define code_table_0273a8_ADDRESS 0x0273A8u
#define code_table_0273c0_ADDRESS 0x0273C0u
#define code_table_0273d4_ADDRESS 0x0273D4u
#define code_table_0273e8_ADDRESS 0x0273E8u
#define code_table_0273fc_ADDRESS 0x0273FCu
#define code_table_027410_ADDRESS 0x027410u
#define code_table_027424_ADDRESS 0x027424u
#define code_table_027438_ADDRESS 0x027438u
#define code_table_02744c_ADDRESS 0x02744Cu
#define code_table_027578_ADDRESS 0x027578u
#define code_table_027590_ADDRESS 0x027590u
#define part_records_0275f8_ADDRESS 0x0275F8u
#define code_table_0277ee_ADDRESS 0x0277EEu
#define hawkeye_hank_states_ADDRESS 0x02785Eu
#define hawkeye_hank_hatfield_parts_ADDRESS 0x0278A0u
#define hawkeye_hank_hatfield_parts_difficulty_ADDRESS 0x0278C0u
#define code_table_02797c_ADDRESS 0x02797Cu
#define code_table_027a50_ADDRESS 0x027A50u
#define code_table_027d3c_ADDRESS 0x027D3Cu
#define code_table_027ece_ADDRESS 0x027ECEu
#define code_table_027fa8_ADDRESS 0x027FA8u
#define code_table_0280f2_ADDRESS 0x0280F2u
#define code_table_0282b4_ADDRESS 0x0282B4u
#define type_minus_22_states_ADDRESS 0x028630u
#define type_minus_22_parts_ADDRESS 0x028666u
#define smith_brother_left_states_ADDRESS 0x028682u
#define smith_brother_right_states_ADDRESS 0x02869Eu
#define smith_bros_parts_ADDRESS 0x02872Eu
#define smith_bros_parts_difficulty_ADDRESS 0x02874Eu
#define code_table_0287c0_ADDRESS 0x0287C0u
#define code_table_02885c_ADDRESS 0x02885Cu
#define code_table_0288f0_ADDRESS 0x0288F0u
#define code_table_028a20_ADDRESS 0x028A20u
#define child_script_028b66_ADDRESS 0x028B66u
#define child_script_028bc0_ADDRESS 0x028BC0u
#define brother_wave_type_minus_45_step_ADDRESS 0x028BC8u
#define code_table_028c18_ADDRESS 0x028C18u
#define smith_brothers_group_states_ADDRESS 0x028C4Cu
#define part_records_028cac_ADDRESS 0x028CACu
#define type_minus_45_states_ADDRESS 0x028D92u
#define type_minus_45_parts_ADDRESS 0x028DD4u
#define type_minus_18_states_ADDRESS 0x028EF0u
#define type_minus_18_parts_ADDRESS 0x028F2Cu
#define type_minus_58_colour_10_states_ADDRESS 0x028F98u
#define part_records_028fde_ADDRESS 0x028FDEu
#define type_minus_59_colour_11_states_ADDRESS 0x029004u
#define player_slide_left_states_ADDRESS 0x029034u
#define player_slide_right_states_ADDRESS 0x02904Cu
#define part_records_02909c_ADDRESS 0x02909Cu
#define code_table_0290c4_ADDRESS 0x0290C4u
#define chief_scalpem_states_ADDRESS 0x0291C4u
#define chief_scalpem_parts_ADDRESS 0x029214u
#define chief_scalpem_parts_difficulty_ADDRESS 0x029244u
#define code_table_0292e2_ADDRESS 0x0292E2u
#define code_table_0293ba_ADDRESS 0x0293BAu
#define code_table_029482_ADDRESS 0x029482u
#define code_table_0294f2_ADDRESS 0x0294F2u
#define code_table_0296ae_ADDRESS 0x0296AEu
#define code_table_029772_ADDRESS 0x029772u
#define last_blocks_kind_minus_1_states_ADDRESS 0x029954u
#define richard_rose_states_ADDRESS 0x0299CEu
#define sir_richard_rose_parts_ADDRESS 0x029A18u
#define sir_richard_rose_parts_difficulty_ADDRESS 0x029A58u
#define code_table_029b6c_ADDRESS 0x029B6Cu
#define child_script_029c7c_ADDRESS 0x029C7Cu
#define boss_landing_map_block_header_ADDRESS 0x029DF2u
#define code_table_029e30_ADDRESS 0x029E30u
#define code_table_029e38_ADDRESS 0x029E38u
#define code_table_02a180_ADDRESS 0x02A180u
#define code_table_02a39e_ADDRESS 0x02A39Eu
#define code_table_02a5dc_ADDRESS 0x02A5DCu
#define code_table_02a6a4_ADDRESS 0x02A6A4u
#define code_table_02a72e_ADDRESS 0x02A72Eu
#define code_table_02a7c2_ADDRESS 0x02A7C2u
#define code_table_02a826_ADDRESS 0x02A826u
#define code_table_02a874_ADDRESS 0x02A874u
#define code_table_02a966_ADDRESS 0x02A966u
#define code_table_02aa50_ADDRESS 0x02AA50u
#define code_table_02aa8a_ADDRESS 0x02AA8Au
#define code_table_02abb8_ADDRESS 0x02ABB8u
#define child_script_02ae20_ADDRESS 0x02AE20u
#define code_table_02af8c_ADDRESS 0x02AF8Cu
#define code_table_02b188_ADDRESS 0x02B188u
#define type_minus_77_parts_ADDRESS 0x02B1D0u
#define child_script_02b32a_ADDRESS 0x02B32Au
#define code_table_02b33e_ADDRESS 0x02B33Eu
#define type_minus_109_parts_ADDRESS 0x02B376u
#define type_6_animations_ADDRESS 0x02B3C4u
#define type_6_first_animation_ADDRESS 0x02B3C8u
#define type_6_animations_0_ADDRESS 0x02B478u
#define type_6_animations_0_stream_0_ADDRESS 0x02B484u
#define type_6_animations_0_stream_1_ADDRESS 0x02B488u
#define type_6_animations_0_stream_2_ADDRESS 0x02B48Cu
#define type_6_animations_1_ADDRESS 0x02B496u
#define type_6_animations_1_stream_0_ADDRESS 0x02B4A2u
#define type_6_animations_1_stream_1_ADDRESS 0x02B4B4u
#define type_6_animations_2_ADDRESS 0x02B4C6u
#define type_6_animations_2_stream_2_ADDRESS 0x02B4D2u
#define type_6_animations_2_stream_2_call_goto_1_ADDRESS 0x02B4DEu
#define type_6_animations_5_ADDRESS 0x02B4F4u
#define type_6_animations_5_stream_0_ADDRESS 0x02B500u
#define type_6_animations_5_stream_1_ADDRESS 0x02B508u
#define type_6_animations_6_ADDRESS 0x02B510u
#define type_6_animations_6_stream_0_ADDRESS 0x02B51Cu
#define type_6_animations_6_stream_1_ADDRESS 0x02B524u
#define type_6_animations_7_ADDRESS 0x02B52Cu
#define type_6_animations_7_stream_0_ADDRESS 0x02B538u
#define type_6_animations_7_stream_1_ADDRESS 0x02B53Cu
#define type_6_animations_8_ADDRESS 0x02B540u
#define type_6_animations_8_stream_0_ADDRESS 0x02B54Cu
#define type_6_animations_8_stream_1_ADDRESS 0x02B59Cu
#define type_6_animations_9_ADDRESS 0x02B5BEu
#define type_6_animations_9_stream_0_ADDRESS 0x02B5CAu
#define type_6_animations_9_stream_1_ADDRESS 0x02B5D6u
#define type_6_animations_10_ADDRESS 0x02B5E2u
#define type_6_animations_10_stream_0_ADDRESS 0x02B5EEu
#define type_6_animations_10_stream_1_ADDRESS 0x02B5F2u
#define type_6_animations_14_ADDRESS 0x02B5F6u
#define type_6_animations_14_stream_0_ADDRESS 0x02B602u
#define type_6_animations_15_ADDRESS 0x02B608u
#define type_6_animations_15_stream_2_ADDRESS 0x02B614u
#define type_6_animations_16_ADDRESS 0x02B638u
#define type_6_animations_16_stream_0_ADDRESS 0x02B644u
#define type_6_animations_16_stream_1_ADDRESS 0x02B666u
#define type_6_animations_17_ADDRESS 0x02B67Eu
#define type_6_animations_17_stream_0_ADDRESS 0x02B68Au
#define type_6_animations_17_stream_1_ADDRESS 0x02B69Cu
#define type_6_animations_17_stream_2_ADDRESS 0x02B6AEu
#define type_6_animations_18_ADDRESS 0x02B6C0u
#define type_6_animations_18_stream_0_ADDRESS 0x02B6CCu
#define type_6_animations_19_stream_0_ADDRESS 0x02B6D0u
#define type_6_animations_18_stream_1_ADDRESS 0x02B6D8u
#define type_6_animations_19_stream_1_ADDRESS 0x02B6DCu
#define type_6_animations_18_stream_2_ADDRESS 0x02B6E4u
#define type_6_animations_19_stream_2_ADDRESS 0x02B6E8u
#define type_6_animations_19_ADDRESS 0x02B6F0u
#define type_6_animations_19_stream_3_ADDRESS 0x02B708u
#define type_6_animations_19_stream_4_ADDRESS 0x02B718u
#define type_6_animations_19_stream_5_ADDRESS 0x02B728u
#define type_6_animations_22_ADDRESS 0x02B738u
#define type_6_animations_22_stream_2_ADDRESS 0x02B744u
#define type_6_animations_22_stream_2_call_goto_1_ADDRESS 0x02B750u
#define type_6_animations_23_ADDRESS 0x02B792u
#define type_6_animations_23_stream_2_ADDRESS 0x02B79Eu
#define type_6_animations_24_ADDRESS 0x02B7EAu
#define type_6_animations_24_stream_0_ADDRESS 0x02B7F6u
#define type_6_animations_25_stream_0_ADDRESS 0x02B80Cu
#define type_6_animations_24_stream_1_ADDRESS 0x02B816u
#define type_6_animations_25_stream_1_ADDRESS 0x02B82Cu
#define type_6_animations_24_stream_2_ADDRESS 0x02B836u
#define type_6_animations_25_stream_2_ADDRESS 0x02B852u
#define type_6_animations_25_ADDRESS 0x02B85Cu
#define type_6_animations_25_stream_3_ADDRESS 0x02B880u
#define type_6_animations_28_stream_3_ADDRESS 0x02B896u
#define type_6_animations_28_stream_0_ADDRESS 0x02B8A4u
#define type_6_animations_25_stream_4_ADDRESS 0x02B8B4u
#define type_6_animations_28_stream_4_ADDRESS 0x02B8C0u
#define type_6_animations_28_stream_1_ADDRESS 0x02B8CEu
#define type_6_animations_25_stream_5_ADDRESS 0x02B8D8u
#define type_6_animations_28_stream_5_ADDRESS 0x02B8E4u
#define type_6_animations_28_stream_2_ADDRESS 0x02B8F2u
#define type_6_animations_28_ADDRESS 0x02B8F6u
#define type_6_animations_28_stream_6_ADDRESS 0x02B91Au
#define type_6_animations_28_stream_7_ADDRESS 0x02B928u
#define type_6_animations_28_stream_8_ADDRESS 0x02B936u
#define type_6_animations_31_ADDRESS 0x02B944u
#define type_6_animations_31_stream_0_ADDRESS 0x02B950u
#define type_6_animations_31_stream_1_ADDRESS 0x02B958u
#define type_6_animations_31_stream_2_ADDRESS 0x02B960u
#define type_6_animations_32_ADDRESS 0x02B968u
#define type_6_animations_32_stream_0_ADDRESS 0x02B974u
#define type_6_animations_32_stream_1_ADDRESS 0x02B986u
#define type_6_animations_33_ADDRESS 0x02B998u
#define type_6_animations_33_stream_0_ADDRESS 0x02B9A4u
#define type_6_animations_33_stream_1_ADDRESS 0x02B9ACu
#define type_6_animations_33_stream_2_ADDRESS 0x02B9B4u
#define type_6_animations_34_ADDRESS 0x02B9DAu
#define type_6_animations_34_stream_0_ADDRESS 0x02B9E6u
#define type_6_animations_34_stream_0_call_goto_1_ADDRESS 0x02B9F2u
#define type_6_animations_34_stream_1_ADDRESS 0x02BA22u
#define type_6_animations_34_stream_2_ADDRESS 0x02BA4Eu
#define type_6_animations_35_ADDRESS 0x02BA72u
#define type_6_animations_35_stream_0_ADDRESS 0x02BA7Eu
#define type_6_animations_35_stream_1_ADDRESS 0x02BA84u
#define type_6_animations_35_stream_2_ADDRESS 0x02BAA8u
#define type_6_animations_36_ADDRESS 0x02BACCu
#define type_6_animations_36_stream_0_ADDRESS 0x02BAD8u
#define type_6_animations_36_stream_1_ADDRESS 0x02BAEEu
#define type_6_animations_37_ADDRESS 0x02BB04u
#define type_6_animations_37_stream_0_ADDRESS 0x02BB10u
#define type_6_animations_37_stream_1_ADDRESS 0x02BB18u
#define type_6_animations_40_ADDRESS 0x02BB20u
#define type_6_animations_40_stream_0_ADDRESS 0x02BB2Cu
#define type_6_animations_40_stream_1_ADDRESS 0x02BB3Eu
#define type_6_animations_41_ADDRESS 0x02BB50u
#define type_6_animations_41_stream_0_ADDRESS 0x02BB5Cu
#define type_6_animations_41_stream_1_ADDRESS 0x02BB84u
#define type_6_animations_poses_ADDRESS 0x02BBA2u
#define type_6_animations_poses_0_ADDRESS 0x02BEAAu
#define type_6_animations_poses_0_array_0_ADDRESS 0x02BEC8u
#define type_6_animations_poses_0_array_1_ADDRESS 0x02BEC9u
#define type_6_animations_poses_0_array_2_ADDRESS 0x02BECAu
#define type_6_animations_poses_0_array_3_ADDRESS 0x02BECCu
#define type_6_animations_poses_0_array_5_ADDRESS 0x02BECDu
#define type_6_animations_poses_0_array_4_ADDRESS 0x02BECEu
#define type_6_animations_poses_0_array_6_ADDRESS 0x02BED0u
#define type_6_animations_poses_1_ADDRESS 0x02BED4u
#define type_6_animations_poses_1_array_0_ADDRESS 0x02BEF2u
#define type_6_animations_poses_1_array_1_ADDRESS 0x02BEF4u
#define type_6_animations_poses_1_array_2_ADDRESS 0x02BEF6u
#define type_6_animations_poses_1_array_3_ADDRESS 0x02BEFAu
#define type_6_animations_poses_1_array_4_ADDRESS 0x02BEFCu
#define type_6_animations_poses_1_array_5_ADDRESS 0x02BF00u
#define type_6_animations_poses_1_array_6_ADDRESS 0x02BF02u
#define type_6_animations_poses_4_ADDRESS 0x02BF0Au
#define type_6_animations_poses_4_array_2_ADDRESS 0x02BF28u
#define type_6_animations_poses_4_array_4_ADDRESS 0x02BF2Cu
#define type_6_animations_poses_5_ADDRESS 0x02BF30u
#define type_6_animations_poses_5_array_0_ADDRESS 0x02BF4Eu
#define type_6_animations_poses_5_array_2_ADDRESS 0x02BF50u
#define type_6_animations_poses_5_array_4_ADDRESS 0x02BF54u
#define type_6_animations_poses_6_ADDRESS 0x02BF58u
#define type_6_animations_poses_6_array_2_ADDRESS 0x02BF76u
#define type_6_animations_poses_7_ADDRESS 0x02BF7Au
#define type_6_animations_poses_7_array_2_ADDRESS 0x02BF98u
#define type_6_animations_poses_7_array_4_ADDRESS 0x02BF9Cu
#define type_6_animations_poses_8_ADDRESS 0x02BFA0u
#define type_6_animations_poses_8_array_2_ADDRESS 0x02BFBEu
#define type_6_animations_poses_9_ADDRESS 0x02BFC2u
#define type_6_animations_poses_9_array_2_ADDRESS 0x02BFE0u
#define type_6_animations_poses_10_ADDRESS 0x02BFE4u
#define type_6_animations_poses_10_array_0_ADDRESS 0x02C002u
#define type_6_animations_poses_10_array_2_ADDRESS 0x02C004u
#define type_6_animations_poses_10_array_4_ADDRESS 0x02C008u
#define type_6_animations_poses_11_ADDRESS 0x02C00Cu
#define type_6_animations_poses_11_array_0_ADDRESS 0x02C02Au
#define type_6_animations_poses_11_array_2_ADDRESS 0x02C02Cu
#define type_6_animations_poses_11_array_4_ADDRESS 0x02C030u
#define type_6_animations_poses_12_ADDRESS 0x02C034u
#define type_6_animations_poses_12_array_0_ADDRESS 0x02C052u
#define type_6_animations_poses_12_array_2_ADDRESS 0x02C054u
#define type_6_animations_poses_12_array_4_ADDRESS 0x02C058u
#define type_6_animations_poses_13_ADDRESS 0x02C05Cu
#define type_6_animations_poses_13_array_2_ADDRESS 0x02C07Au
#define type_6_animations_poses_13_array_4_ADDRESS 0x02C07Eu
#define type_6_animations_poses_14_ADDRESS 0x02C082u
#define type_6_animations_poses_14_array_0_ADDRESS 0x02C0A0u
#define type_6_animations_poses_14_array_1_ADDRESS 0x02C0A2u
#define type_6_animations_poses_14_array_2_ADDRESS 0x02C0A4u
#define type_6_animations_poses_14_array_3_ADDRESS 0x02C0A8u
#define type_6_animations_poses_14_array_4_ADDRESS 0x02C0AAu
#define type_6_animations_poses_14_array_5_ADDRESS 0x02C0AEu
#define type_6_animations_poses_10_array_6_ADDRESS 0x02C0B0u
#define type_6_animations_poses_15_ADDRESS 0x02C0B8u
#define type_6_animations_poses_15_array_2_ADDRESS 0x02C0D6u
#define type_6_animations_poses_16_ADDRESS 0x02C0DAu
#define type_6_animations_poses_16_array_2_ADDRESS 0x02C0F8u
#define type_6_animations_poses_17_ADDRESS 0x02C0FCu
#define type_6_animations_poses_17_array_2_ADDRESS 0x02C11Au
#define type_6_animations_poses_18_ADDRESS 0x02C11Eu
#define type_6_animations_poses_18_array_2_ADDRESS 0x02C13Cu
#define type_6_animations_poses_19_ADDRESS 0x02C140u
#define type_6_animations_poses_19_array_2_ADDRESS 0x02C15Eu
#define type_6_animations_poses_20_ADDRESS 0x02C162u
#define type_6_animations_poses_20_array_2_ADDRESS 0x02C180u
#define type_6_animations_poses_21_ADDRESS 0x02C184u
#define type_6_animations_poses_21_array_0_ADDRESS 0x02C1A2u
#define type_6_animations_poses_21_array_2_ADDRESS 0x02C1A4u
#define type_6_animations_poses_21_array_4_ADDRESS 0x02C1A8u
#define type_6_animations_poses_22_ADDRESS 0x02C1ACu
#define type_6_animations_poses_22_array_2_ADDRESS 0x02C1CAu
#define type_6_animations_poses_23_ADDRESS 0x02C1CEu
#define type_6_animations_poses_23_array_2_ADDRESS 0x02C1ECu
#define type_6_animations_poses_24_ADDRESS 0x02C1F0u
#define type_6_animations_poses_24_array_2_ADDRESS 0x02C20Eu
#define type_6_animations_poses_25_ADDRESS 0x02C212u
#define type_6_animations_poses_25_array_0_ADDRESS 0x02C230u
#define type_6_animations_poses_25_array_2_ADDRESS 0x02C232u
#define type_6_animations_poses_25_array_4_ADDRESS 0x02C236u
#define type_6_animations_poses_26_ADDRESS 0x02C23Au
#define type_6_animations_poses_26_array_0_ADDRESS 0x02C258u
#define type_6_animations_poses_26_array_2_ADDRESS 0x02C25Au
#define type_6_animations_poses_26_array_4_ADDRESS 0x02C25Eu
#define type_6_animations_poses_27_ADDRESS 0x02C262u
#define type_6_animations_poses_27_array_2_ADDRESS 0x02C280u
#define type_6_animations_poses_27_array_4_ADDRESS 0x02C284u
#define type_6_animations_poses_28_ADDRESS 0x02C288u
#define type_6_animations_poses_28_array_0_ADDRESS 0x02C2A6u
#define type_6_animations_poses_28_array_2_ADDRESS 0x02C2A8u
#define type_6_animations_poses_28_array_4_ADDRESS 0x02C2ACu
#define type_6_animations_poses_30_ADDRESS 0x02C2B0u
#define type_6_animations_poses_30_array_0_ADDRESS 0x02C2CEu
#define type_6_animations_poses_30_array_2_ADDRESS 0x02C2D0u
#define type_6_animations_poses_30_array_4_ADDRESS 0x02C2D4u
#define type_6_animations_poses_31_ADDRESS 0x02C2D8u
#define type_6_animations_poses_31_array_2_ADDRESS 0x02C2F6u
#define type_6_animations_poses_32_ADDRESS 0x02C2FAu
#define type_6_animations_poses_32_array_0_ADDRESS 0x02C318u
#define type_6_animations_poses_32_array_2_ADDRESS 0x02C31Au
#define type_6_animations_poses_32_array_4_ADDRESS 0x02C31Eu
#define type_6_animations_poses_33_ADDRESS 0x02C322u
#define type_6_animations_poses_33_array_2_ADDRESS 0x02C340u
#define type_6_animations_poses_33_array_4_ADDRESS 0x02C344u
#define type_6_animations_poses_34_ADDRESS 0x02C348u
#define type_6_animations_poses_34_array_2_ADDRESS 0x02C366u
#define type_6_animations_poses_34_array_4_ADDRESS 0x02C36Au
#define type_6_animations_poses_35_ADDRESS 0x02C36Eu
#define type_6_animations_poses_35_array_2_ADDRESS 0x02C38Cu
#define type_6_animations_poses_36_ADDRESS 0x02C390u
#define type_6_animations_poses_36_array_2_ADDRESS 0x02C3AEu
#define type_6_animations_poses_37_ADDRESS 0x02C3B2u
#define type_6_animations_poses_37_array_2_ADDRESS 0x02C3D0u
#define type_6_animations_poses_37_array_4_ADDRESS 0x02C3D4u
#define type_6_animations_poses_38_ADDRESS 0x02C3D8u
#define type_6_animations_poses_38_array_2_ADDRESS 0x02C3F6u
#define type_6_animations_poses_39_ADDRESS 0x02C3FAu
#define type_6_animations_poses_39_array_0_ADDRESS 0x02C418u
#define type_6_animations_poses_39_array_2_ADDRESS 0x02C41Au
#define type_6_animations_poses_39_array_4_ADDRESS 0x02C41Eu
#define type_6_animations_poses_39_array_6_ADDRESS 0x02C422u
#define type_6_animations_poses_40_ADDRESS 0x02C42Au
#define type_6_animations_poses_40_array_2_ADDRESS 0x02C448u
#define type_6_animations_poses_41_ADDRESS 0x02C44Cu
#define type_6_animations_poses_41_array_0_ADDRESS 0x02C46Au
#define type_6_animations_poses_41_array_2_ADDRESS 0x02C46Cu
#define type_6_animations_poses_41_array_4_ADDRESS 0x02C470u
#define type_6_animations_poses_42_ADDRESS 0x02C474u
#define type_6_animations_poses_42_array_0_ADDRESS 0x02C492u
#define type_6_animations_poses_42_array_1_ADDRESS 0x02C494u
#define type_6_animations_poses_42_array_2_ADDRESS 0x02C496u
#define type_6_animations_poses_42_array_3_ADDRESS 0x02C49Au
#define type_6_animations_poses_42_array_4_ADDRESS 0x02C49Cu
#define type_6_animations_poses_42_array_6_ADDRESS 0x02C4A0u
#define type_6_animations_poses_43_ADDRESS 0x02C4A8u
#define type_6_animations_poses_43_array_0_ADDRESS 0x02C4C6u
#define type_6_animations_poses_43_array_2_ADDRESS 0x02C4C8u
#define type_6_animations_poses_44_ADDRESS 0x02C4CCu
#define type_6_animations_poses_44_array_0_ADDRESS 0x02C4EAu
#define type_6_animations_poses_44_array_2_ADDRESS 0x02C4ECu
#define type_6_animations_poses_44_array_4_ADDRESS 0x02C4F0u
#define type_6_animations_poses_45_ADDRESS 0x02C4F4u
#define type_6_animations_poses_45_array_2_ADDRESS 0x02C512u
#define type_6_animations_poses_46_ADDRESS 0x02C516u
#define type_6_animations_poses_46_array_2_ADDRESS 0x02C534u
#define type_6_animations_poses_47_ADDRESS 0x02C538u
#define type_6_animations_poses_47_array_2_ADDRESS 0x02C556u
#define type_6_animations_poses_48_ADDRESS 0x02C55Au
#define type_6_animations_poses_48_array_2_ADDRESS 0x02C578u
#define type_6_animations_poses_49_ADDRESS 0x02C57Cu
#define type_6_animations_poses_49_array_0_ADDRESS 0x02C59Au
#define type_6_animations_poses_49_array_2_ADDRESS 0x02C59Cu
#define type_6_animations_poses_49_array_4_ADDRESS 0x02C5A0u
#define type_6_animations_poses_50_ADDRESS 0x02C5A4u
#define type_6_animations_poses_50_array_0_ADDRESS 0x02C5C2u
#define type_6_animations_poses_50_array_2_ADDRESS 0x02C5C4u
#define type_6_animations_poses_50_array_4_ADDRESS 0x02C5C8u
#define type_6_animations_poses_51_ADDRESS 0x02C5CCu
#define type_6_animations_poses_51_array_3_ADDRESS 0x02C5EAu
#define type_6_animations_poses_51_array_4_ADDRESS 0x02C5ECu
#define type_6_animations_poses_52_ADDRESS 0x02C5F0u
#define type_6_animations_poses_53_ADDRESS 0x02C60Eu
#define type_6_animations_poses_53_array_4_ADDRESS 0x02C62Cu
#define type_6_animations_poses_54_ADDRESS 0x02C630u
#define type_6_animations_poses_55_ADDRESS 0x02C64Eu
#define type_6_animations_poses_56_ADDRESS 0x02C66Cu
#define type_6_animations_poses_57_ADDRESS 0x02C68Au
#define type_6_animations_poses_58_ADDRESS 0x02C6A8u
#define type_6_animations_poses_58_array_4_ADDRESS 0x02C6C6u
#define type_6_animations_poses_59_ADDRESS 0x02C6CAu
#define type_6_animations_poses_59_array_4_ADDRESS 0x02C6E8u
#define type_6_animations_poses_60_ADDRESS 0x02C6ECu
#define type_6_animations_poses_60_array_4_ADDRESS 0x02C70Au
#define pose_array_02c70c_ADDRESS 0x02C70Cu
#define type_6_animations_poses_64_ADDRESS 0x02C70Eu
#define type_6_animations_poses_64_array_2_ADDRESS 0x02C72Cu
#define type_6_animations_poses_65_ADDRESS 0x02C730u
#define type_6_animations_poses_65_array_2_ADDRESS 0x02C74Eu
#define type_6_animations_poses_66_ADDRESS 0x02C752u
#define type_6_animations_poses_66_array_2_ADDRESS 0x02C770u
#define type_6_animations_poses_67_ADDRESS 0x02C774u
#define type_6_animations_poses_67_array_0_ADDRESS 0x02C792u
#define type_6_animations_poses_67_array_1_ADDRESS 0x02C7A2u
#define type_6_animations_poses_67_array_2_ADDRESS 0x02C7B2u
#define type_6_animations_poses_67_array_4_ADDRESS 0x02C7D2u
#define type_6_animations_poses_67_array_3_ADDRESS 0x02C7F2u
#define type_6_animations_poses_67_array_5_ADDRESS 0x02C802u
#define type_6_animations_poses_67_array_6_ADDRESS 0x02C812u
#define type_6_animations_poses_68_ADDRESS 0x02C852u
#define type_6_animations_poses_68_array_0_ADDRESS 0x02C870u
#define type_6_animations_poses_68_array_2_ADDRESS 0x02C880u
#define type_6_animations_poses_68_array_4_ADDRESS 0x02C8A0u
#define type_6_animations_poses_68_array_6_ADDRESS 0x02C8C0u
#define type_6_animations_poses_69_ADDRESS 0x02C900u
#define type_6_animations_poses_69_array_2_ADDRESS 0x02C91Eu
#define type_6_animations_poses_70_ADDRESS 0x02C93Eu
#define type_6_animations_poses_70_array_2_ADDRESS 0x02C95Cu
#define type_6_animations_poses_71_ADDRESS 0x02C97Cu
#define type_6_animations_poses_71_array_0_ADDRESS 0x02C99Au
#define type_6_animations_poses_71_array_2_ADDRESS 0x02C9AAu
#define type_6_animations_poses_71_array_4_ADDRESS 0x02C9CAu
#define type_6_animations_poses_72_ADDRESS 0x02C9EAu
#define type_6_animations_poses_72_array_2_ADDRESS 0x02CA08u
#define type_6_animations_poses_73_ADDRESS 0x02CA28u
#define type_6_animations_poses_73_array_2_ADDRESS 0x02CA46u
#define type_6_animations_poses_74_ADDRESS 0x02CA66u
#define type_6_animations_poses_74_array_2_ADDRESS 0x02CA84u
#define type_6_animations_poses_77_ADDRESS 0x02CA88u
#define type_6_animations_poses_77_array_2_ADDRESS 0x02CAA6u
#define type_6_animations_poses_77_array_4_ADDRESS 0x02CAAAu
#define type_6_animations_poses_78_ADDRESS 0x02CAAEu
#define type_6_animations_poses_78_array_0_ADDRESS 0x02CACCu
#define type_6_animations_poses_78_array_2_ADDRESS 0x02CACEu
#define type_6_animations_poses_78_array_4_ADDRESS 0x02CAD2u
#define type_6_animations_poses_79_ADDRESS 0x02CAD6u
#define type_6_animations_poses_79_array_2_ADDRESS 0x02CAF4u
#define type_6_animations_poses_79_array_4_ADDRESS 0x02CAF8u
#define type_6_animations_poses_80_ADDRESS 0x02CAFCu
#define type_6_animations_poses_80_array_2_ADDRESS 0x02CB1Au
#define type_6_animations_poses_80_array_4_ADDRESS 0x02CB1Eu
#define type_6_animations_poses_81_ADDRESS 0x02CB22u
#define type_6_animations_poses_81_array_0_ADDRESS 0x02CB40u
#define type_6_animations_poses_81_array_2_ADDRESS 0x02CB42u
#define type_6_animations_poses_81_array_4_ADDRESS 0x02CB46u
#define type_6_animations_poses_82_ADDRESS 0x02CB4Au
#define type_6_animations_poses_82_array_0_ADDRESS 0x02CB68u
#define type_6_animations_poses_82_array_2_ADDRESS 0x02CB6Au
#define type_6_animations_poses_82_array_4_ADDRESS 0x02CB6Eu
#define type_6_animations_poses_83_ADDRESS 0x02CB72u
#define type_6_animations_poses_83_array_2_ADDRESS 0x02CB90u
#define type_6_animations_poses_83_array_4_ADDRESS 0x02CB94u
#define type_6_animations_poses_84_ADDRESS 0x02CB98u
#define type_6_animations_poses_84_array_2_ADDRESS 0x02CBB6u
#define type_6_animations_poses_84_array_4_ADDRESS 0x02CBBAu
#define type_6_animations_poses_85_ADDRESS 0x02CBBEu
#define type_6_animations_poses_85_array_0_ADDRESS 0x02CBDCu
#define type_6_animations_poses_85_array_1_ADDRESS 0x02CBDEu
#define type_6_animations_poses_85_array_2_ADDRESS 0x02CBE0u
#define type_6_animations_poses_85_array_3_ADDRESS 0x02CBE4u
#define type_6_animations_poses_85_array_4_ADDRESS 0x02CBE6u
#define type_6_animations_poses_85_array_6_ADDRESS 0x02CBEAu
#define type_6_animations_poses_86_ADDRESS 0x02CBF2u
#define type_6_animations_poses_86_array_0_ADDRESS 0x02CC10u
#define type_6_animations_poses_86_array_2_ADDRESS 0x02CC12u
#define type_6_animations_poses_87_ADDRESS 0x02CC16u
#define type_6_animations_poses_87_array_0_ADDRESS 0x02CC34u
#define type_6_animations_poses_87_array_2_ADDRESS 0x02CC36u
#define type_6_animations_poses_87_array_4_ADDRESS 0x02CC3Au
#define type_6_animations_poses_88_ADDRESS 0x02CC3Eu
#define type_6_animations_poses_88_array_2_ADDRESS 0x02CC5Cu
#define type_6_animations_poses_89_ADDRESS 0x02CC60u
#define type_6_animations_poses_89_array_2_ADDRESS 0x02CC7Eu
#define type_6_animations_poses_90_ADDRESS 0x02CC82u
#define type_6_animations_poses_90_array_2_ADDRESS 0x02CCA0u
#define type_6_animations_poses_91_ADDRESS 0x02CCA4u
#define type_6_animations_poses_91_array_2_ADDRESS 0x02CCC2u
#define type_6_animations_poses_92_ADDRESS 0x02CCC6u
#define type_6_animations_poses_92_array_0_ADDRESS 0x02CCE4u
#define type_6_animations_poses_92_array_2_ADDRESS 0x02CCE6u
#define type_6_animations_poses_92_array_4_ADDRESS 0x02CCEAu
#define type_6_animations_poses_93_ADDRESS 0x02CCEEu
#define type_6_animations_poses_93_array_0_ADDRESS 0x02CD0Cu
#define type_6_animations_poses_93_array_2_ADDRESS 0x02CD0Eu
#define type_6_animations_poses_93_array_4_ADDRESS 0x02CD12u
#define type_6_animations_poses_94_ADDRESS 0x02CD16u
#define type_6_animations_poses_94_array_0_ADDRESS 0x02CD34u
#define type_6_animations_poses_94_array_1_ADDRESS 0x02CD35u
#define type_6_animations_poses_94_array_5_ADDRESS 0x02CD36u
#define pose_array_02cd37_ADDRESS 0x02CD37u
#define type_6_animations_poses_94_array_2_ADDRESS 0x02CD38u
#define type_6_animations_poses_94_array_4_ADDRESS 0x02CD3Au
#define type_6_animations_poses_94_array_6_ADDRESS 0x02CD3Cu
#define type_6_animations_poses_98_ADDRESS 0x02CD40u
#define type_6_animations_poses_98_array_2_ADDRESS 0x02CD5Eu
#define type_6_animations_poses_99_ADDRESS 0x02CD60u
#define type_6_animations_poses_99_array_2_ADDRESS 0x02CD7Eu
#define type_6_animations_poses_100_ADDRESS 0x02CD80u
#define type_6_animations_poses_100_array_0_ADDRESS 0x02CD9Eu
#define pose_array_02cd9f_ADDRESS 0x02CD9Fu
#define type_6_animations_poses_100_array_2_ADDRESS 0x02CDA0u
#define type_6_animations_poses_100_array_4_ADDRESS 0x02CDA2u
#define type_6_animations_poses_101_ADDRESS 0x02CDA4u
#define type_6_animations_poses_101_array_0_ADDRESS 0x02CDC2u
#define type_6_animations_poses_101_array_1_ADDRESS 0x02CDD2u
#define type_6_animations_poses_101_array_2_ADDRESS 0x02CDE2u
#define type_6_animations_poses_101_array_4_ADDRESS 0x02CE02u
#define type_6_animations_poses_101_array_3_ADDRESS 0x02CE22u
#define type_6_animations_poses_101_array_5_ADDRESS 0x02CE32u
#define type_6_animations_poses_101_array_6_ADDRESS 0x02CE42u
#define type_6_animations_poses_102_ADDRESS 0x02CE82u
#define type_6_animations_poses_102_array_0_ADDRESS 0x02CEA0u
#define type_6_animations_poses_102_array_2_ADDRESS 0x02CEB0u
#define type_6_animations_poses_102_array_4_ADDRESS 0x02CED0u
#define type_6_animations_poses_103_ADDRESS 0x02CEF0u
#define type_6_animations_poses_103_array_0_ADDRESS 0x02CF0Eu
#define type_6_animations_poses_103_array_1_ADDRESS 0x02CF1Eu
#define type_6_animations_poses_103_array_2_ADDRESS 0x02CF2Eu
#define type_6_animations_poses_103_array_4_ADDRESS 0x02CF4Eu
#define type_6_animations_poses_104_ADDRESS 0x02CF6Eu
#define type_6_animations_poses_104_array_2_ADDRESS 0x02CF8Cu
#define type_6_animations_poses_105_ADDRESS 0x02CFACu
#define type_6_animations_poses_105_array_2_ADDRESS 0x02CFCAu
#define type_6_animations_poses_106_ADDRESS 0x02CFEAu
#define type_6_animations_poses_106_array_0_ADDRESS 0x02D008u
#define type_6_animations_poses_106_array_1_ADDRESS 0x02D00Au
#define type_6_animations_poses_106_array_2_ADDRESS 0x02D00Cu
#define type_6_animations_poses_106_array_4_ADDRESS 0x02D010u
#define type_6_animations_poses_113_ADDRESS 0x02D014u
#define type_6_animations_poses_113_array_2_ADDRESS 0x02D032u
#define type_6_animations_poses_113_array_4_ADDRESS 0x02D036u
#define type_6_animations_poses_114_ADDRESS 0x02D03Au
#define type_6_animations_poses_114_array_2_ADDRESS 0x02D058u
#define type_6_animations_poses_115_ADDRESS 0x02D05Cu
#define type_6_animations_poses_115_array_2_ADDRESS 0x02D07Au
#define type_6_animations_poses_116_ADDRESS 0x02D07Eu
#define type_6_animations_poses_116_array_2_ADDRESS 0x02D09Cu
#define type_6_animations_poses_117_ADDRESS 0x02D0A0u
#define type_6_animations_poses_117_array_2_ADDRESS 0x02D0BEu
#define type_6_animations_poses_118_ADDRESS 0x02D0C2u
#define type_6_animations_poses_118_array_2_ADDRESS 0x02D0E0u
#define type_6_animations_poses_119_ADDRESS 0x02D0E4u
#define type_6_animations_poses_119_array_2_ADDRESS 0x02D102u
#define type_6_animations_poses_120_ADDRESS 0x02D106u
#define type_6_animations_poses_120_array_0_ADDRESS 0x02D124u
#define type_6_animations_poses_120_array_2_ADDRESS 0x02D126u
#define type_6_animations_poses_120_array_4_ADDRESS 0x02D12Au
#define type_6_animations_poses_121_ADDRESS 0x02D12Eu
#define type_6_animations_poses_121_array_0_ADDRESS 0x02D14Cu
#define type_6_animations_poses_121_array_2_ADDRESS 0x02D14Eu
#define type_6_animations_poses_121_array_4_ADDRESS 0x02D152u
#define type_6_animations_poses_122_ADDRESS 0x02D156u
#define type_6_animations_poses_123_ADDRESS 0x02D174u
#define type_6_animations_poses_123_array_2_ADDRESS 0x02D192u
#define type_6_animations_poses_124_ADDRESS 0x02D196u
#define type_6_animations_poses_124_array_1_ADDRESS 0x02D1B4u
#define type_6_animations_poses_124_array_2_ADDRESS 0x02D1B6u
#define type_6_animations_poses_124_array_3_ADDRESS 0x02D1BAu
#define type_6_animations_poses_124_array_4_ADDRESS 0x02D1BCu
#define type_6_animations_poses_125_ADDRESS 0x02D1C0u
#define type_6_animations_poses_125_array_2_ADDRESS 0x02D1DEu
#define type_6_animations_poses_126_ADDRESS 0x02D1E2u
#define type_6_animations_poses_126_array_2_ADDRESS 0x02D200u
#define type_6_animations_poses_127_ADDRESS 0x02D204u
#define type_6_animations_poses_127_array_2_ADDRESS 0x02D222u
#define type_6_animations_poses_128_ADDRESS 0x02D226u
#define type_6_animations_poses_128_array_3_ADDRESS 0x02D244u
#define type_6_animations_poses_128_array_4_ADDRESS 0x02D246u
#define type_6_animations_poses_129_ADDRESS 0x02D24Au
#define type_6_animations_poses_129_array_3_ADDRESS 0x02D268u
#define type_6_animations_poses_129_array_4_ADDRESS 0x02D26Au
#define type_6_animations_poses_130_ADDRESS 0x02D26Eu
#define type_6_animations_poses_130_array_3_ADDRESS 0x02D28Cu
#define type_6_animations_poses_130_array_4_ADDRESS 0x02D28Eu
#define type_6_animations_poses_131_ADDRESS 0x02D292u
#define type_6_animations_poses_131_array_0_ADDRESS 0x02D2B0u
#define type_6_animations_poses_131_array_1_ADDRESS 0x02D2B2u
#define type_6_animations_poses_131_array_2_ADDRESS 0x02D2B4u
#define type_6_animations_poses_131_array_4_ADDRESS 0x02D2B8u
#define type_6_animations_poses_133_ADDRESS 0x02D2BCu
#define type_6_animations_poses_133_array_0_ADDRESS 0x02D2DAu
#define type_6_animations_poses_133_array_1_ADDRESS 0x02D2DCu
#define type_6_animations_poses_133_array_2_ADDRESS 0x02D2DEu
#define type_6_animations_poses_133_array_4_ADDRESS 0x02D2E2u
#define type_6_animations_poses_137_ADDRESS 0x02D2E6u
#define type_6_animations_poses_137_array_2_ADDRESS 0x02D304u
#define type_6_animations_poses_138_ADDRESS 0x02D308u
#define type_6_animations_poses_138_array_2_ADDRESS 0x02D326u
#define type_6_animations_poses_139_ADDRESS 0x02D32Au
#define type_6_animations_poses_139_array_2_ADDRESS 0x02D348u
#define type_6_animations_poses_140_ADDRESS 0x02D34Cu
#define type_6_animations_poses_140_array_2_ADDRESS 0x02D36Au
#define type_6_animations_poses_140_array_4_ADDRESS 0x02D36Eu
#define type_6_animations_poses_141_ADDRESS 0x02D372u
#define type_6_animations_poses_141_array_4_ADDRESS 0x02D390u
#define type_6_animations_poses_142_ADDRESS 0x02D394u
#define type_6_animations_poses_142_array_4_ADDRESS 0x02D3B2u
#define type_6_animations_poses_143_ADDRESS 0x02D3B6u
#define type_6_animations_poses_143_array_4_ADDRESS 0x02D3D4u
#define type_6_animations_poses_144_ADDRESS 0x02D3D8u
#define type_6_animations_poses_144_array_0_ADDRESS 0x02D3F6u
#define type_6_animations_poses_144_array_1_ADDRESS 0x02D3F8u
#define type_6_animations_poses_144_array_2_ADDRESS 0x02D3FAu
#define type_6_animations_poses_144_array_4_ADDRESS 0x02D3FEu
#define type_6_animations_poses_145_ADDRESS 0x02D402u
#define type_6_animations_poses_145_array_2_ADDRESS 0x02D420u
#define type_6_animations_poses_146_ADDRESS 0x02D424u
#define type_6_animations_poses_146_array_0_ADDRESS 0x02D442u
#define type_6_animations_poses_147_ADDRESS 0x02D444u
#define type_6_animations_poses_148_ADDRESS 0x02D462u
#define type_6_animations_poses_148_array_0_ADDRESS 0x02D480u
#define type_6_animations_poses_148_array_2_ADDRESS 0x02D482u
#define type_6_animations_poses_148_array_4_ADDRESS 0x02D486u
#define type_6_animations_poses_149_ADDRESS 0x02D48Au
#define type_6_animations_poses_149_array_2_ADDRESS 0x02D4A8u
#define type_6_animations_poses_149_array_4_ADDRESS 0x02D4ACu
#define type_6_animations_poses_150_ADDRESS 0x02D4B0u
#define type_6_animations_poses_150_array_0_ADDRESS 0x02D4CEu
#define type_6_animations_poses_150_array_4_ADDRESS 0x02D4D0u
#define type_6_animations_poses_151_ADDRESS 0x02D4D4u
#define type_6_animations_poses_151_array_4_ADDRESS 0x02D4F2u
#define type_6_animations_poses_152_ADDRESS 0x02D4F6u
#define type_6_animations_poses_152_array_0_ADDRESS 0x02D514u
#define type_6_animations_poses_152_array_2_ADDRESS 0x02D516u
#define type_6_animations_poses_152_array_4_ADDRESS 0x02D51Au
#define type_6_animations_poses_152_array_6_ADDRESS 0x02D51Eu
#define type_6_animations_poses_153_ADDRESS 0x02D526u
#define type_6_animations_poses_153_array_0_ADDRESS 0x02D544u
#define type_6_animations_poses_153_array_2_ADDRESS 0x02D546u
#define type_6_animations_poses_153_array_4_ADDRESS 0x02D54Au
#define type_6_animations_poses_154_ADDRESS 0x02D54Eu
#define type_6_animations_poses_154_array_2_ADDRESS 0x02D56Cu
#define type_6_animations_poses_154_array_4_ADDRESS 0x02D570u
#define type_6_animations_poses_155_ADDRESS 0x02D574u
#define type_6_animations_poses_155_array_2_ADDRESS 0x02D592u
#define type_6_animations_poses_156_ADDRESS 0x02D596u
#define type_6_animations_poses_156_array_2_ADDRESS 0x02D5B4u
#define type_6_animations_poses_157_ADDRESS 0x02D5B8u
#define type_6_animations_poses_157_array_2_ADDRESS 0x02D5D6u
#define type_6_animations_poses_158_ADDRESS 0x02D5DAu
#define type_6_animations_poses_158_array_0_ADDRESS 0x02D5F8u
#define type_6_animations_poses_158_array_1_ADDRESS 0x02D5F9u
#define pose_array_02d5fa_ADDRESS 0x02D5FAu
#define type_6_animations_poses_158_array_6_ADDRESS 0x02D5FEu
#define type_6_animations_poses_161_ADDRESS 0x02D602u
#define type_6_animations_poses_161_array_0_ADDRESS 0x02D620u
#define pose_array_02d621_ADDRESS 0x02D621u
#define type_6_animations_poses_161_array_2_ADDRESS 0x02D622u
#define type_6_animations_poses_161_array_4_ADDRESS 0x02D624u
#define type_6_animations_poses_162_ADDRESS 0x02D626u
#define type_6_animations_poses_162_array_2_ADDRESS 0x02D644u
#define type_6_animations_poses_162_array_4_ADDRESS 0x02D646u
#define type_6_animations_poses_163_ADDRESS 0x02D648u
#define type_6_animations_poses_163_array_2_ADDRESS 0x02D666u
#define type_6_animations_poses_164_ADDRESS 0x02D668u
#define type_6_animations_poses_164_array_0_ADDRESS 0x02D686u
#define pose_array_02d687_ADDRESS 0x02D687u
#define type_6_animations_poses_164_array_2_ADDRESS 0x02D688u
#define type_6_animations_poses_164_array_4_ADDRESS 0x02D68Au
#define type_6_animations_poses_165_ADDRESS 0x02D68Cu
#define type_6_animations_poses_165_array_2_ADDRESS 0x02D6AAu
#define type_6_animations_poses_166_ADDRESS 0x02D6ACu
#define type_6_animations_poses_166_array_2_ADDRESS 0x02D6CAu
#define type_6_animations_poses_166_array_4_ADDRESS 0x02D6CCu
#define type_6_animations_poses_167_ADDRESS 0x02D6CEu
#define type_6_animations_poses_167_array_2_ADDRESS 0x02D6ECu
#define type_6_animations_poses_168_ADDRESS 0x02D6EEu
#define type_6_animations_poses_168_array_2_ADDRESS 0x02D70Cu
#define type_6_animations_poses_169_ADDRESS 0x02D70Eu
#define type_6_animations_poses_169_array_2_ADDRESS 0x02D72Cu
#define type_6_animations_poses_169_array_4_ADDRESS 0x02D72Eu
#define type_6_animations_poses_170_ADDRESS 0x02D730u
#define type_6_animations_poses_170_array_2_ADDRESS 0x02D74Eu
#define type_6_animations_poses_171_ADDRESS 0x02D750u
#define type_6_animations_poses_171_array_2_ADDRESS 0x02D76Eu
#define type_6_animations_poses_171_array_4_ADDRESS 0x02D770u
#define type_6_animations_poses_172_ADDRESS 0x02D772u
#define type_6_animations_poses_172_array_0_ADDRESS 0x02D790u
#define pose_array_02d791_ADDRESS 0x02D791u
#define type_6_animations_poses_172_array_2_ADDRESS 0x02D792u
#define type_6_animations_poses_172_array_4_ADDRESS 0x02D794u
#define type_6_animations_poses_173_ADDRESS 0x02D796u
#define type_6_animations_poses_173_array_2_ADDRESS 0x02D7B4u
#define type_6_animations_poses_174_ADDRESS 0x02D7B6u
#define type_6_animations_poses_174_array_2_ADDRESS 0x02D7D4u
#define type_6_animations_poses_176_ADDRESS 0x02D7D6u
#define type_6_animations_poses_176_array_2_ADDRESS 0x02D7F4u
#define type_6_animations_poses_176_array_4_ADDRESS 0x02D7F8u
#define type_6_animations_poses_176_array_6_ADDRESS 0x02D7FCu
#define type_6_animations_poses_177_ADDRESS 0x02D804u
#define type_6_animations_poses_177_array_2_ADDRESS 0x02D822u
#define type_6_animations_poses_177_array_4_ADDRESS 0x02D826u
#define pose_array_02d82a_ADDRESS 0x02D82Au
#define type_6_animations_poses_175_ADDRESS 0x02D832u
#define type_6_animations_poses_175_array_4_ADDRESS 0x02D850u
#define type_6_animations_poses_178_ADDRESS 0x02D854u
#define type_6_animations_poses_178_array_2_ADDRESS 0x02D872u
#define type_6_animations_poses_179_ADDRESS 0x02D876u
#define type_6_animations_poses_179_array_0_ADDRESS 0x02D894u
#define type_6_animations_poses_179_array_2_ADDRESS 0x02D896u
#define type_6_animations_poses_179_array_4_ADDRESS 0x02D89Au
#define type_6_animations_poses_180_ADDRESS 0x02D89Eu
#define type_6_animations_poses_180_array_0_ADDRESS 0x02D8BCu
#define type_6_animations_poses_180_array_2_ADDRESS 0x02D8BEu
#define type_6_animations_poses_180_array_4_ADDRESS 0x02D8C2u
#define type_6_animations_poses_181_ADDRESS 0x02D8C6u
#define type_6_animations_poses_181_array_2_ADDRESS 0x02D8E4u
#define type_6_animations_poses_182_ADDRESS 0x02D8E8u
#define type_6_animations_poses_182_array_2_ADDRESS 0x02D906u
#define type_6_animations_poses_183_ADDRESS 0x02D90Au
#define type_6_animations_poses_183_array_2_ADDRESS 0x02D928u
#define type_6_animations_poses_184_ADDRESS 0x02D92Cu
#define type_6_animations_poses_184_array_2_ADDRESS 0x02D94Au
#define type_6_animations_poses_185_ADDRESS 0x02D94Eu
#define type_6_animations_poses_185_array_0_ADDRESS 0x02D96Cu
#define type_6_animations_poses_185_array_2_ADDRESS 0x02D96Eu
#define type_6_animations_poses_185_array_4_ADDRESS 0x02D972u
#define type_6_animations_poses_186_ADDRESS 0x02D976u
#define type_6_animations_poses_186_array_2_ADDRESS 0x02D994u
#define type_6_animations_poses_186_array_4_ADDRESS 0x02D998u
#define type_6_animations_poses_187_ADDRESS 0x02D99Cu
#define type_6_animations_poses_187_array_2_ADDRESS 0x02D9BAu
#define type_6_animations_poses_188_ADDRESS 0x02D9BEu
#define type_6_animations_poses_188_array_2_ADDRESS 0x02D9DCu
#define type_6_animations_poses_189_ADDRESS 0x02D9E0u
#define type_6_animations_poses_189_array_2_ADDRESS 0x02D9FEu
#define type_6_animations_poses_189_array_4_ADDRESS 0x02DA1Eu
#define type_6_animations_poses_189_array_6_ADDRESS 0x02DA3Eu
#define type_6_animations_poses_190_ADDRESS 0x02DA7Eu
#define type_6_animations_poses_190_array_0_ADDRESS 0x02DA9Cu
#define type_6_animations_poses_190_array_2_ADDRESS 0x02DAACu
#define type_6_animations_poses_190_array_4_ADDRESS 0x02DACCu
#define type_6_animations_poses_191_ADDRESS 0x02DAECu
#define type_6_animations_poses_191_array_0_ADDRESS 0x02DB0Au
#define type_6_animations_poses_191_array_2_ADDRESS 0x02DB1Au
#define type_6_animations_poses_191_array_4_ADDRESS 0x02DB3Au
#define type_6_animations_poses_192_ADDRESS 0x02DB5Au
#define type_6_animations_poses_192_array_2_ADDRESS 0x02DB78u
#define type_6_animations_poses_193_ADDRESS 0x02DB98u
#define type_6_animations_poses_193_array_2_ADDRESS 0x02DBB6u
#define type_6_animations_poses_29_ADDRESS 0x02DBD6u
#define type_6_animations_poses_29_array_0_ADDRESS 0x02DBF4u
#define type_6_animations_poses_29_array_2_ADDRESS 0x02DC04u
#define type_6_animations_poses_29_array_4_ADDRESS 0x02DC24u
#define type_6_animations_poses_2_ADDRESS 0x02DC44u
#define type_6_animations_poses_2_array_4_ADDRESS 0x02DC62u
#define type_6_animations_poses_3_ADDRESS 0x02DC82u
#define type_6_animations_poses_3_array_0_ADDRESS 0x02DCA0u
#define type_6_animations_poses_3_array_2_ADDRESS 0x02DCB0u
#define type_6_animations_poses_3_array_4_ADDRESS 0x02DCD0u
#define type_6_animations_poses_61_ADDRESS 0x02DCF0u
#define type_6_animations_poses_61_array_4_ADDRESS 0x02DD0Eu
#define type_6_animations_poses_62_ADDRESS 0x02DD2Eu
#define type_6_animations_poses_62_array_0_ADDRESS 0x02DD4Cu
#define type_6_animations_poses_62_array_2_ADDRESS 0x02DD5Cu
#define type_6_animations_poses_62_array_4_ADDRESS 0x02DD7Cu
#define type_6_animations_poses_63_ADDRESS 0x02DD9Cu
#define type_6_animations_poses_63_array_4_ADDRESS 0x02DDBAu
#define type_10_animations_ADDRESS 0x02DDDAu
#define type_10_first_animation_ADDRESS 0x02DDDEu
#define type_10_animations_0_ADDRESS 0x02DE7Au
#define type_10_animations_0_stream_0_ADDRESS 0x02DE86u
#define type_10_animations_0_stream_1_ADDRESS 0x02DE8Au
#define type_10_animations_0_stream_2_ADDRESS 0x02DE8Eu
#define type_10_animations_1_ADDRESS 0x02DE98u
#define type_10_animations_1_stream_0_ADDRESS 0x02DEA4u
#define type_10_animations_1_stream_1_ADDRESS 0x02DEB6u
#define type_10_animations_1_stream_2_ADDRESS 0x02DEC8u
#define type_10_animations_2_ADDRESS 0x02DECCu
#define type_10_animations_2_stream_2_ADDRESS 0x02DED8u
#define type_10_animations_5_ADDRESS 0x02DEEEu
#define type_10_animations_5_stream_0_ADDRESS 0x02DEFAu
#define type_10_animations_5_stream_1_ADDRESS 0x02DF02u
#define type_10_animations_6_ADDRESS 0x02DF0Au
#define type_10_animations_6_stream_0_ADDRESS 0x02DF16u
#define type_10_animations_6_stream_1_ADDRESS 0x02DF1Eu
#define type_10_animations_7_ADDRESS 0x02DF26u
#define type_10_animations_7_stream_0_ADDRESS 0x02DF32u
#define type_10_animations_7_stream_1_ADDRESS 0x02DF36u
#define type_10_animations_8_ADDRESS 0x02DF3Au
#define type_10_animations_8_stream_0_ADDRESS 0x02DF46u
#define type_10_animations_8_stream_1_ADDRESS 0x02DF56u
#define type_10_animations_9_ADDRESS 0x02DF66u
#define type_10_animations_9_stream_0_ADDRESS 0x02DF72u
#define type_10_animations_9_stream_1_ADDRESS 0x02DF7Au
#define type_10_animations_10_ADDRESS 0x02DF82u
#define type_10_animations_10_stream_0_ADDRESS 0x02DF8Eu
#define type_10_animations_10_stream_1_ADDRESS 0x02DF9Eu
#define type_10_animations_14_ADDRESS 0x02DFAEu
#define type_10_animations_14_stream_0_ADDRESS 0x02DFBAu
#define type_10_animations_14_stream_1_ADDRESS 0x02DFC8u
#define type_10_animations_15_ADDRESS 0x02DFD6u
#define type_10_animations_15_stream_2_ADDRESS 0x02DFE2u
#define type_10_animations_16_ADDRESS 0x02DFFEu
#define type_10_animations_16_stream_0_ADDRESS 0x02E00Au
#define type_10_animations_16_stream_1_ADDRESS 0x02E02Cu
#define type_10_animations_20_ADDRESS 0x02E044u
#define type_10_animations_20_stream_0_ADDRESS 0x02E050u
#define type_10_animations_20_stream_1_ADDRESS 0x02E058u
#define type_10_animations_21_ADDRESS 0x02E06Eu
#define type_10_animations_21_stream_0_ADDRESS 0x02E07Au
#define type_10_animations_21_stream_1_ADDRESS 0x02E088u
#define type_10_animations_22_ADDRESS 0x02E09Cu
#define type_10_animations_22_stream_2_ADDRESS 0x02E0A8u
#define type_10_animations_23_ADDRESS 0x02E0EAu
#define type_10_animations_23_stream_3_ADDRESS 0x02E102u
#define type_10_animations_23_stream_4_ADDRESS 0x02E11Au
#define type_10_animations_23_stream_5_ADDRESS 0x02E132u
#define type_10_animations_32_ADDRESS 0x02E14Au
#define type_10_animations_32_stream_0_ADDRESS 0x02E156u
#define type_10_animations_32_stream_1_ADDRESS 0x02E16Cu
#define type_10_animations_33_ADDRESS 0x02E182u
#define type_10_animations_33_stream_0_ADDRESS 0x02E18Eu
#define type_10_animations_33_stream_1_ADDRESS 0x02E19Au
#define type_10_animations_33_stream_2_ADDRESS 0x02E1A6u
#define type_10_animations_34_ADDRESS 0x02E1C4u
#define type_10_animations_34_stream_0_ADDRESS 0x02E1D0u
#define type_10_animations_34_stream_1_ADDRESS 0x02E200u
#define type_10_animations_34_stream_2_ADDRESS 0x02E224u
#define type_10_animations_35_ADDRESS 0x02E240u
#define type_10_animations_35_stream_0_ADDRESS 0x02E24Cu
#define type_10_animations_35_stream_1_ADDRESS 0x02E252u
#define type_10_animations_35_stream_2_ADDRESS 0x02E276u
#define type_10_animations_36_ADDRESS 0x02E29Au
#define type_10_animations_36_stream_0_ADDRESS 0x02E2A6u
#define type_10_animations_36_stream_1_ADDRESS 0x02E2BCu
#define type_10_animations_37_ADDRESS 0x02E2D2u
#define type_10_animations_37_stream_0_ADDRESS 0x02E2DEu
#define type_10_animations_37_stream_1_ADDRESS 0x02E2EAu
#define type_10_animations_poses_ADDRESS 0x02E2F6u
#define type_10_animations_poses_0_ADDRESS 0x02E556u
#define type_10_animations_poses_0_array_0_ADDRESS 0x02E574u
#define type_10_animations_poses_0_array_1_ADDRESS 0x02E575u
#define type_10_animations_poses_0_array_2_ADDRESS 0x02E576u
#define type_10_animations_poses_0_array_3_ADDRESS 0x02E578u
#define type_10_animations_poses_0_array_5_ADDRESS 0x02E579u
#define type_10_animations_poses_0_array_4_ADDRESS 0x02E57Au
#define type_10_animations_poses_0_array_6_ADDRESS 0x02E57Cu
#define type_10_animations_poses_1_ADDRESS 0x02E580u
#define type_10_animations_poses_1_array_0_ADDRESS 0x02E59Eu
#define type_10_animations_poses_1_array_1_ADDRESS 0x02E5A0u
#define type_10_animations_poses_1_array_2_ADDRESS 0x02E5A2u
#define type_10_animations_poses_1_array_3_ADDRESS 0x02E5A6u
#define type_10_animations_poses_1_array_4_ADDRESS 0x02E5A8u
#define type_10_animations_poses_1_array_5_ADDRESS 0x02E5ACu
#define type_10_animations_poses_1_array_6_ADDRESS 0x02E5AEu
#define type_10_animations_poses_2_ADDRESS 0x02E5B6u
#define type_10_animations_poses_2_array_0_ADDRESS 0x02E5D4u
#define type_10_animations_poses_2_array_1_ADDRESS 0x02E5D6u
#define type_10_animations_poses_2_array_5_ADDRESS 0x02E5D8u
#define type_10_animations_poses_2_array_2_ADDRESS 0x02E5DAu
#define type_10_animations_poses_2_array_4_ADDRESS 0x02E5DEu
#define type_10_animations_poses_2_array_6_ADDRESS 0x02E5E2u
#define type_10_animations_poses_3_ADDRESS 0x02E5EAu
#define type_10_animations_poses_3_array_2_ADDRESS 0x02E608u
#define type_10_animations_poses_4_ADDRESS 0x02E60Cu
#define type_10_animations_poses_4_array_2_ADDRESS 0x02E62Au
#define type_10_animations_poses_5_ADDRESS 0x02E62Eu
#define type_10_animations_poses_5_array_2_ADDRESS 0x02E64Cu
#define type_10_animations_poses_5_array_4_ADDRESS 0x02E650u
#define type_10_animations_poses_6_ADDRESS 0x02E654u
#define type_10_animations_poses_6_array_2_ADDRESS 0x02E672u
#define type_10_animations_poses_7_ADDRESS 0x02E676u
#define type_10_animations_poses_7_array_2_ADDRESS 0x02E694u
#define type_10_animations_poses_8_ADDRESS 0x02E698u
#define type_10_animations_poses_8_array_2_ADDRESS 0x02E6B6u
#define type_10_animations_poses_9_ADDRESS 0x02E6BAu
#define type_10_animations_poses_9_array_2_ADDRESS 0x02E6D8u
#define type_10_animations_poses_10_ADDRESS 0x02E6DCu
#define type_10_animations_poses_10_array_0_ADDRESS 0x02E6FAu
#define type_10_animations_poses_10_array_2_ADDRESS 0x02E6FCu
#define type_10_animations_poses_10_array_4_ADDRESS 0x02E700u
#define type_10_animations_poses_11_ADDRESS 0x02E704u
#define type_10_animations_poses_11_array_2_ADDRESS 0x02E722u
#define type_10_animations_poses_12_ADDRESS 0x02E726u
#define type_10_animations_poses_12_array_2_ADDRESS 0x02E744u
#define type_10_animations_poses_13_ADDRESS 0x02E748u
#define type_10_animations_poses_13_array_2_ADDRESS 0x02E766u
#define type_10_animations_poses_14_ADDRESS 0x02E76Au
#define type_10_animations_poses_14_array_0_ADDRESS 0x02E788u
#define type_10_animations_poses_14_array_1_ADDRESS 0x02E78Au
#define type_10_animations_poses_14_array_2_ADDRESS 0x02E78Cu
#define type_10_animations_poses_14_array_3_ADDRESS 0x02E790u
#define type_10_animations_poses_14_array_4_ADDRESS 0x02E792u
#define type_10_animations_poses_14_array_5_ADDRESS 0x02E796u
#define type_10_animations_poses_14_array_6_ADDRESS 0x02E798u
#define type_10_animations_poses_15_ADDRESS 0x02E7A0u
#define type_10_animations_poses_15_array_2_ADDRESS 0x02E7BEu
#define type_10_animations_poses_16_ADDRESS 0x02E7C2u
#define type_10_animations_poses_16_array_2_ADDRESS 0x02E7E0u
#define type_10_animations_poses_17_ADDRESS 0x02E7E4u
#define type_10_animations_poses_17_array_2_ADDRESS 0x02E802u
#define type_10_animations_poses_18_ADDRESS 0x02E806u
#define type_10_animations_poses_18_array_2_ADDRESS 0x02E824u
#define type_10_animations_poses_19_ADDRESS 0x02E828u
#define type_10_animations_poses_19_array_2_ADDRESS 0x02E846u
#define type_10_animations_poses_20_ADDRESS 0x02E84Au
#define type_10_animations_poses_20_array_2_ADDRESS 0x02E868u
#define type_10_animations_poses_21_ADDRESS 0x02E86Cu
#define type_10_animations_poses_21_array_2_ADDRESS 0x02E88Au
#define type_10_animations_poses_22_ADDRESS 0x02E88Eu
#define type_10_animations_poses_22_array_2_ADDRESS 0x02E8ACu
#define type_10_animations_poses_22_array_0_ADDRESS 0x02E8B0u
#define type_10_animations_poses_22_array_4_ADDRESS 0x02E8B2u
#define type_10_animations_poses_23_ADDRESS 0x02E8B6u
#define type_10_animations_poses_23_array_2_ADDRESS 0x02E8D4u
#define type_10_animations_poses_23_array_0_ADDRESS 0x02E8D8u
#define type_10_animations_poses_24_ADDRESS 0x02E8DAu
#define type_10_animations_poses_24_array_2_ADDRESS 0x02E8F8u
#define type_10_animations_poses_25_ADDRESS 0x02E8FCu
#define type_10_animations_poses_25_array_0_ADDRESS 0x02E91Au
#define type_10_animations_poses_25_array_2_ADDRESS 0x02E91Cu
#define type_10_animations_poses_25_array_4_ADDRESS 0x02E920u
#define type_10_animations_poses_26_ADDRESS 0x02E924u
#define type_10_animations_poses_26_array_0_ADDRESS 0x02E942u
#define type_10_animations_poses_26_array_2_ADDRESS 0x02E944u
#define type_10_animations_poses_26_array_4_ADDRESS 0x02E948u
#define type_10_animations_poses_27_ADDRESS 0x02E94Cu
#define type_10_animations_poses_27_array_0_ADDRESS 0x02E96Au
#define type_10_animations_poses_27_array_2_ADDRESS 0x02E96Cu
#define type_10_animations_poses_27_array_4_ADDRESS 0x02E970u
#define type_10_animations_poses_27_array_6_ADDRESS 0x02E974u
#define type_10_animations_poses_28_ADDRESS 0x02E97Cu
#define type_10_animations_poses_28_array_2_ADDRESS 0x02E99Au
#define type_10_animations_poses_29_ADDRESS 0x02E99Eu
#define type_10_animations_poses_29_array_0_ADDRESS 0x02E9BCu
#define type_10_animations_poses_29_array_2_ADDRESS 0x02E9BEu
#define type_10_animations_poses_29_array_4_ADDRESS 0x02E9C2u
#define type_10_animations_poses_30_ADDRESS 0x02E9C6u
#define type_10_animations_poses_30_array_2_ADDRESS 0x02E9E4u
#define type_10_animations_poses_30_array_4_ADDRESS 0x02E9E8u
#define type_10_animations_poses_31_ADDRESS 0x02E9ECu
#define type_10_animations_poses_31_array_2_ADDRESS 0x02EA0Au
#define type_10_animations_poses_31_array_4_ADDRESS 0x02EA0Eu
#define type_10_animations_poses_32_ADDRESS 0x02EA12u
#define type_10_animations_poses_32_array_2_ADDRESS 0x02EA30u
#define type_10_animations_poses_32_array_4_ADDRESS 0x02EA34u
#define type_10_animations_poses_33_ADDRESS 0x02EA38u
#define type_10_animations_poses_33_array_2_ADDRESS 0x02EA56u
#define type_10_animations_poses_33_array_4_ADDRESS 0x02EA5Au
#define type_10_animations_poses_34_ADDRESS 0x02EA5Eu
#define type_10_animations_poses_34_array_0_ADDRESS 0x02EA7Cu
#define type_10_animations_poses_34_array_2_ADDRESS 0x02EA7Eu
#define type_10_animations_poses_34_array_4_ADDRESS 0x02EA82u
#define type_10_animations_poses_35_ADDRESS 0x02EA86u
#define type_10_animations_poses_35_array_0_ADDRESS 0x02EAA4u
#define type_10_animations_poses_35_array_2_ADDRESS 0x02EAA6u
#define type_10_animations_poses_35_array_4_ADDRESS 0x02EAAAu
#define type_10_animations_poses_35_array_6_ADDRESS 0x02EAAEu
#define type_10_animations_poses_36_ADDRESS 0x02EAB6u
#define type_10_animations_poses_36_array_2_ADDRESS 0x02EAD4u
#define type_10_animations_poses_36_array_4_ADDRESS 0x02EAD8u
#define type_10_animations_poses_37_ADDRESS 0x02EADCu
#define type_10_animations_poses_37_array_0_ADDRESS 0x02EAFAu
#define type_10_animations_poses_37_array_2_ADDRESS 0x02EAFCu
#define type_10_animations_poses_37_array_4_ADDRESS 0x02EB00u
#define type_10_animations_poses_38_ADDRESS 0x02EB04u
#define type_10_animations_poses_38_array_2_ADDRESS 0x02EB22u
#define type_10_animations_poses_38_array_4_ADDRESS 0x02EB26u
#define type_10_animations_poses_39_ADDRESS 0x02EB2Au
#define type_10_animations_poses_39_array_0_ADDRESS 0x02EB48u
#define type_10_animations_poses_39_array_2_ADDRESS 0x02EB4Au
#define type_10_animations_poses_39_array_4_ADDRESS 0x02EB4Eu
#define type_10_animations_poses_39_array_6_ADDRESS 0x02EB52u
#define type_10_animations_poses_40_ADDRESS 0x02EB5Au
#define type_10_animations_poses_40_array_2_ADDRESS 0x02EB78u
#define type_10_animations_poses_41_ADDRESS 0x02EB7Cu
#define type_10_animations_poses_41_array_2_ADDRESS 0x02EB9Au
#define type_10_animations_poses_42_ADDRESS 0x02EB9Eu
#define type_10_animations_poses_42_array_2_ADDRESS 0x02EBBCu
#define type_10_animations_poses_43_ADDRESS 0x02EBC0u
#define type_10_animations_poses_43_array_0_ADDRESS 0x02EBDEu
#define type_10_animations_poses_43_array_2_ADDRESS 0x02EBE0u
#define type_10_animations_poses_43_array_4_ADDRESS 0x02EBE4u
#define type_10_animations_poses_44_ADDRESS 0x02EBE8u
#define unused_pose_data_02ec06_ADDRESS 0x02EC06u
#define type_10_animations_poses_45_ADDRESS 0x02EC0Au
#define type_10_animations_poses_45_array_0_ADDRESS 0x02EC28u
#define type_10_animations_poses_45_array_2_ADDRESS 0x02EC2Au
#define type_10_animations_poses_47_ADDRESS 0x02EC2Eu
#define type_10_animations_poses_47_array_0_ADDRESS 0x02EC4Cu
#define type_10_animations_poses_47_array_1_ADDRESS 0x02EC4Eu
#define type_10_animations_poses_47_array_2_ADDRESS 0x02EC50u
#define type_10_animations_poses_47_array_3_ADDRESS 0x02EC54u
#define type_10_animations_poses_47_array_4_ADDRESS 0x02EC56u
#define type_10_animations_poses_47_array_6_ADDRESS 0x02EC5Au
#define type_10_animations_poses_48_ADDRESS 0x02EC62u
#define type_10_animations_poses_48_array_0_ADDRESS 0x02EC80u
#define type_10_animations_poses_48_array_2_ADDRESS 0x02EC82u
#define type_10_animations_poses_49_ADDRESS 0x02EC86u
#define type_10_animations_poses_49_array_0_ADDRESS 0x02ECA4u
#define type_10_animations_poses_49_array_2_ADDRESS 0x02ECA6u
#define type_10_animations_poses_49_array_4_ADDRESS 0x02ECAAu
#define type_10_animations_poses_50_ADDRESS 0x02ECAEu
#define type_10_animations_poses_50_array_2_ADDRESS 0x02ECCCu
#define type_10_animations_poses_51_ADDRESS 0x02ECD0u
#define type_10_animations_poses_51_array_2_ADDRESS 0x02ECEEu
#define type_10_animations_poses_52_ADDRESS 0x02ECF2u
#define type_10_animations_poses_52_array_2_ADDRESS 0x02ED10u
#define type_10_animations_poses_53_ADDRESS 0x02ED14u
#define type_10_animations_poses_53_array_2_ADDRESS 0x02ED32u
#define type_10_animations_poses_54_ADDRESS 0x02ED36u
#define type_10_animations_poses_54_array_0_ADDRESS 0x02ED54u
#define type_10_animations_poses_54_array_2_ADDRESS 0x02ED56u
#define type_10_animations_poses_54_array_4_ADDRESS 0x02ED5Au
#define type_10_animations_poses_55_ADDRESS 0x02ED5Eu
#define type_10_animations_poses_55_array_0_ADDRESS 0x02ED7Cu
#define type_10_animations_poses_55_array_2_ADDRESS 0x02ED7Eu
#define type_10_animations_poses_55_array_4_ADDRESS 0x02ED82u
#define type_10_animations_poses_56_ADDRESS 0x02ED86u
#define type_10_animations_poses_56_array_2_ADDRESS 0x02EDA4u
#define type_10_animations_poses_57_ADDRESS 0x02EDA8u
#define type_10_animations_poses_57_array_2_ADDRESS 0x02EDC6u
#define type_10_animations_poses_57_array_4_ADDRESS 0x02EDCAu
#define type_10_animations_poses_58_ADDRESS 0x02EDCEu
#define type_10_animations_poses_58_array_2_ADDRESS 0x02EDECu
#define type_10_animations_poses_59_ADDRESS 0x02EDF0u
#define type_10_animations_poses_59_array_2_ADDRESS 0x02EE0Eu
#define type_10_animations_poses_60_ADDRESS 0x02EE12u
#define type_10_animations_poses_60_array_2_ADDRESS 0x02EE30u
#define type_10_animations_poses_61_ADDRESS 0x02EE34u
#define type_10_animations_poses_61_array_0_ADDRESS 0x02EE52u
#define type_10_animations_poses_61_array_2_ADDRESS 0x02EE54u
#define type_10_animations_poses_61_array_4_ADDRESS 0x02EE58u
#define type_10_animations_poses_61_array_6_ADDRESS 0x02EE5Cu
#define type_10_animations_poses_62_ADDRESS 0x02EE64u
#define type_10_animations_poses_62_array_2_ADDRESS 0x02EE82u
#define type_10_animations_poses_63_ADDRESS 0x02EE86u
#define type_10_animations_poses_63_array_2_ADDRESS 0x02EEA4u
#define type_10_animations_poses_63_array_4_ADDRESS 0x02EEA8u
#define type_10_animations_poses_64_ADDRESS 0x02EEACu
#define type_10_animations_poses_64_array_2_ADDRESS 0x02EECAu
#define type_10_animations_poses_65_ADDRESS 0x02EECEu
#define type_10_animations_poses_65_array_2_ADDRESS 0x02EEECu
#define type_10_animations_poses_66_ADDRESS 0x02EEF0u
#define type_10_animations_poses_66_array_0_ADDRESS 0x02EF0Eu
#define type_10_animations_poses_66_array_2_ADDRESS 0x02EF10u
#define type_10_animations_poses_66_array_3_ADDRESS 0x02EF14u
#define type_10_animations_poses_66_array_4_ADDRESS 0x02EF16u
#define type_10_animations_poses_67_ADDRESS 0x02EF1Au
#define type_10_animations_poses_67_array_3_ADDRESS 0x02EF38u
#define type_10_animations_poses_67_array_4_ADDRESS 0x02EF3Au
#define type_10_animations_poses_68_ADDRESS 0x02EF3Eu
#define type_10_animations_poses_68_array_3_ADDRESS 0x02EF5Cu
#define type_10_animations_poses_68_array_4_ADDRESS 0x02EF5Eu
#define type_10_animations_poses_69_ADDRESS 0x02EF62u
#define type_10_animations_poses_69_array_3_ADDRESS 0x02EF80u
#define type_10_animations_poses_69_array_4_ADDRESS 0x02EF82u
#define type_10_animations_poses_70_ADDRESS 0x02EF86u
#define type_10_animations_poses_71_ADDRESS 0x02EFA4u
#define type_10_animations_poses_71_array_4_ADDRESS 0x02EFC2u
#define type_10_animations_poses_72_ADDRESS 0x02EFC6u
#define type_10_animations_poses_73_ADDRESS 0x02EFE4u
#define type_10_animations_poses_74_ADDRESS 0x02F002u
#define type_10_animations_poses_75_ADDRESS 0x02F020u
#define type_10_animations_poses_76_ADDRESS 0x02F03Eu
#define type_10_animations_poses_76_array_4_ADDRESS 0x02F05Cu
#define type_10_animations_poses_77_ADDRESS 0x02F060u
#define type_10_animations_poses_77_array_4_ADDRESS 0x02F07Eu
#define type_10_animations_poses_78_ADDRESS 0x02F082u
#define type_10_animations_poses_78_array_4_ADDRESS 0x02F0A0u
#define pose_array_02f0a2_ADDRESS 0x02F0A2u
#define type_10_animations_poses_79_ADDRESS 0x02F0A4u
#define type_10_animations_poses_79_array_0_ADDRESS 0x02F0C2u
#define type_10_animations_poses_79_array_2_ADDRESS 0x02F0C4u
#define type_10_animations_poses_79_array_4_ADDRESS 0x02F0C8u
#define type_10_animations_poses_79_array_6_ADDRESS 0x02F0CCu
#define type_10_animations_poses_81_ADDRESS 0x02F0D4u
#define type_10_animations_poses_81_array_2_ADDRESS 0x02F0F2u
#define type_10_animations_poses_82_ADDRESS 0x02F0F6u
#define type_10_animations_poses_82_array_2_ADDRESS 0x02F114u
#define type_10_animations_poses_83_ADDRESS 0x02F118u
#define type_10_animations_poses_83_array_2_ADDRESS 0x02F136u
#define type_10_animations_poses_84_ADDRESS 0x02F13Au
#define type_10_animations_poses_84_array_2_ADDRESS 0x02F158u
#define type_10_animations_poses_85_ADDRESS 0x02F15Cu
#define type_10_animations_poses_85_array_0_ADDRESS 0x02F17Au
#define type_10_animations_poses_85_array_2_ADDRESS 0x02F17Cu
#define type_10_animations_poses_85_array_4_ADDRESS 0x02F180u
#define type_10_animations_poses_86_ADDRESS 0x02F184u
#define type_10_animations_poses_86_array_0_ADDRESS 0x02F1A2u
#define type_10_animations_poses_86_array_2_ADDRESS 0x02F1A4u
#define type_10_animations_poses_86_array_4_ADDRESS 0x02F1A8u
#define type_10_animations_poses_87_ADDRESS 0x02F1ACu
#define type_10_animations_poses_87_array_0_ADDRESS 0x02F1CAu
#define type_10_animations_poses_87_array_2_ADDRESS 0x02F1CCu
#define type_10_animations_poses_87_array_4_ADDRESS 0x02F1D0u
#define type_10_animations_poses_88_ADDRESS 0x02F1D4u
#define type_10_animations_poses_88_array_2_ADDRESS 0x02F1F2u
#define type_10_animations_poses_88_array_4_ADDRESS 0x02F1F6u
#define type_10_animations_poses_89_ADDRESS 0x02F1FAu
#define type_10_animations_poses_89_array_0_ADDRESS 0x02F218u
#define type_10_animations_poses_89_array_2_ADDRESS 0x02F21Au
#define type_10_animations_poses_89_array_4_ADDRESS 0x02F21Eu
#define type_10_animations_poses_90_ADDRESS 0x02F222u
#define type_10_animations_poses_90_array_2_ADDRESS 0x02F240u
#define type_10_animations_poses_91_ADDRESS 0x02F244u
#define type_10_animations_poses_91_array_0_ADDRESS 0x02F262u
#define type_10_animations_poses_91_array_1_ADDRESS 0x02F264u
#define type_10_animations_poses_91_array_2_ADDRESS 0x02F266u
#define type_10_animations_poses_91_array_4_ADDRESS 0x02F26Au
#define type_10_animations_poses_92_ADDRESS 0x02F26Eu
#define type_10_animations_poses_92_array_0_ADDRESS 0x02F28Cu
#define type_10_animations_poses_92_array_2_ADDRESS 0x02F28Eu
#define type_10_animations_poses_92_array_4_ADDRESS 0x02F292u
#define type_10_animations_poses_96_ADDRESS 0x02F296u
#define type_10_animations_poses_96_array_0_ADDRESS 0x02F2B4u
#define type_10_animations_poses_96_array_2_ADDRESS 0x02F2B6u
#define type_10_animations_poses_96_array_4_ADDRESS 0x02F2BAu
#define type_10_animations_poses_97_ADDRESS 0x02F2BEu
#define type_10_animations_poses_97_array_2_ADDRESS 0x02F2DCu
#define type_10_animations_poses_97_array_4_ADDRESS 0x02F2E0u
#define type_10_animations_poses_98_ADDRESS 0x02F2E4u
#define type_10_animations_poses_98_array_0_ADDRESS 0x02F302u
#define type_10_animations_poses_98_array_2_ADDRESS 0x02F304u
#define type_10_animations_poses_98_array_4_ADDRESS 0x02F308u
#define type_10_animations_poses_99_ADDRESS 0x02F30Cu
#define type_10_animations_poses_99_array_2_ADDRESS 0x02F32Au
#define type_10_animations_poses_99_array_4_ADDRESS 0x02F32Eu
#define type_10_animations_poses_100_ADDRESS 0x02F332u
#define type_10_animations_poses_100_array_2_ADDRESS 0x02F350u
#define type_10_animations_poses_101_ADDRESS 0x02F354u
#define type_10_animations_poses_101_array_2_ADDRESS 0x02F372u
#define type_10_animations_poses_102_ADDRESS 0x02F376u
#define type_10_animations_poses_102_array_2_ADDRESS 0x02F394u
#define type_10_animations_poses_103_ADDRESS 0x02F398u
#define type_10_animations_poses_103_array_0_ADDRESS 0x02F3B6u
#define type_10_animations_poses_103_array_2_ADDRESS 0x02F3B8u
#define type_10_animations_poses_103_array_4_ADDRESS 0x02F3BCu
#define type_10_animations_poses_104_ADDRESS 0x02F3C0u
#define type_10_animations_poses_104_array_0_ADDRESS 0x02F3DEu
#define type_10_animations_poses_104_array_2_ADDRESS 0x02F3E0u
#define type_10_animations_poses_104_array_4_ADDRESS 0x02F3E4u
#define type_10_animations_poses_105_ADDRESS 0x02F3E8u
#define type_10_animations_poses_105_array_2_ADDRESS 0x02F406u
#define type_10_animations_poses_105_array_4_ADDRESS 0x02F40Au
#define type_10_animations_poses_132_ADDRESS 0x02F40Eu
#define type_10_animations_poses_132_array_0_ADDRESS 0x02F42Cu
#define type_10_animations_poses_132_array_1_ADDRESS 0x02F42Eu
#define type_10_animations_poses_132_array_2_ADDRESS 0x02F430u
#define type_10_animations_poses_132_array_4_ADDRESS 0x02F434u
#define type_10_animations_poses_144_ADDRESS 0x02F438u
#define type_10_animations_poses_144_array_0_ADDRESS 0x02F456u
#define type_10_animations_poses_144_array_2_ADDRESS 0x02F458u
#define type_10_animations_poses_144_array_4_ADDRESS 0x02F45Cu
#define type_10_animations_poses_145_ADDRESS 0x02F460u
#define type_10_animations_poses_145_array_0_ADDRESS 0x02F47Eu
#define type_10_animations_poses_145_array_2_ADDRESS 0x02F480u
#define type_10_animations_poses_145_array_4_ADDRESS 0x02F484u
#define type_10_animations_poses_146_ADDRESS 0x02F488u
#define type_10_animations_poses_146_array_4_ADDRESS 0x02F4A6u
#define type_10_animations_poses_147_ADDRESS 0x02F4AAu
#define type_10_animations_poses_147_array_4_ADDRESS 0x02F4C8u
#define type_10_animations_poses_148_ADDRESS 0x02F4CCu
#define type_10_animations_poses_148_array_0_ADDRESS 0x02F4EAu
#define type_10_animations_poses_148_array_2_ADDRESS 0x02F4ECu
#define type_10_animations_poses_148_array_4_ADDRESS 0x02F4F0u
#define type_10_animations_poses_149_ADDRESS 0x02F4F4u
#define type_10_animations_poses_149_array_0_ADDRESS 0x02F512u
#define type_10_animations_poses_149_array_2_ADDRESS 0x02F514u
#define type_10_animations_poses_149_array_4_ADDRESS 0x02F518u
#define type_10_animations_poses_150_ADDRESS 0x02F51Cu
#define type_10_animations_poses_150_array_0_ADDRESS 0x02F53Au
#define type_10_animations_poses_150_array_4_ADDRESS 0x02F53Cu
#define type_10_animations_poses_151_ADDRESS 0x02F540u
#define type_10_animations_poses_151_array_0_ADDRESS 0x02F55Eu
#define type_10_animations_poses_151_array_4_ADDRESS 0x02F560u
#define type_11_animations_ADDRESS 0x02F564u
#define type_11_first_animation_ADDRESS 0x02F568u
#define type_11_animations_0_ADDRESS 0x02F578u
#define type_11_animations_0_stream_0_ADDRESS 0x02F580u
#define type_11_animations_0_stream_1_ADDRESS 0x02F596u
#define type_11_animations_1_ADDRESS 0x02F59Au
#define type_11_animations_1_stream_0_ADDRESS 0x02F5A2u
#define type_11_animations_1_stream_1_ADDRESS 0x02F5ACu
#define type_11_animations_2_ADDRESS 0x02F5B6u
#define type_11_animations_2_stream_0_ADDRESS 0x02F5BEu
#define type_11_animations_2_stream_1_ADDRESS 0x02F5C4u
#define type_11_animations_3_ADDRESS 0x02F5D8u
#define type_11_animations_3_stream_1_ADDRESS 0x02F5E0u
#define type_11_animations_poses_ADDRESS 0x02F5EAu
#define type_11_animations_poses_0_ADDRESS 0x02F642u
#define type_11_animations_poses_0_array_0_ADDRESS 0x02F660u
#define type_11_animations_poses_0_array_1_ADDRESS 0x02F661u
#define type_11_animations_poses_0_array_2_ADDRESS 0x02F662u
#define type_11_animations_poses_0_array_3_ADDRESS 0x02F664u
#define type_11_animations_poses_0_array_5_ADDRESS 0x02F665u
#define type_11_animations_poses_0_array_4_ADDRESS 0x02F666u
#define type_11_animations_poses_0_array_6_ADDRESS 0x02F668u
#define type_11_animations_poses_1_ADDRESS 0x02F66Cu
#define type_11_animations_poses_1_array_0_ADDRESS 0x02F68Au
#define type_11_animations_poses_1_array_1_ADDRESS 0x02F68Cu
#define type_11_animations_poses_1_array_2_ADDRESS 0x02F68Eu
#define type_11_animations_poses_1_array_3_ADDRESS 0x02F692u
#define type_11_animations_poses_1_array_4_ADDRESS 0x02F694u
#define type_11_animations_poses_1_array_5_ADDRESS 0x02F698u
#define type_11_animations_poses_1_array_6_ADDRESS 0x02F69Au
#define type_11_animations_poses_2_ADDRESS 0x02F6A2u
#define type_11_animations_poses_2_array_2_ADDRESS 0x02F6C0u
#define type_11_animations_poses_3_ADDRESS 0x02F6C4u
#define type_11_animations_poses_3_array_2_ADDRESS 0x02F6E2u
#define type_11_animations_poses_4_ADDRESS 0x02F6E6u
#define type_11_animations_poses_4_array_2_ADDRESS 0x02F704u
#define type_11_animations_poses_5_ADDRESS 0x02F708u
#define type_11_animations_poses_5_array_0_ADDRESS 0x02F726u
#define type_11_animations_poses_5_array_2_ADDRESS 0x02F728u
#define type_11_animations_poses_6_ADDRESS 0x02F72Cu
#define type_11_animations_poses_6_array_2_ADDRESS 0x02F74Au
#define type_11_animations_poses_7_ADDRESS 0x02F74Eu
#define type_11_animations_poses_7_array_2_ADDRESS 0x02F76Cu
#define type_11_animations_poses_8_ADDRESS 0x02F770u
#define type_11_animations_poses_8_array_2_ADDRESS 0x02F78Eu
#define type_11_animations_poses_9_ADDRESS 0x02F792u
#define type_11_animations_poses_9_array_2_ADDRESS 0x02F7B0u
#define type_11_animations_poses_9_array_6_ADDRESS 0x02F7B4u
#define type_11_animations_poses_10_ADDRESS 0x02F7BCu
#define type_11_animations_poses_10_array_2_ADDRESS 0x02F7DAu
#define type_11_animations_poses_11_ADDRESS 0x02F7DEu
#define type_11_animations_poses_11_array_0_ADDRESS 0x02F7FCu
#define type_11_animations_poses_11_array_1_ADDRESS 0x02F7FEu
#define type_11_animations_poses_11_array_2_ADDRESS 0x02F800u
#define type_11_animations_poses_11_array_4_ADDRESS 0x02F804u
#define type_11_animations_poses_12_ADDRESS 0x02F808u
#define type_11_animations_poses_12_array_0_ADDRESS 0x02F826u
#define type_11_animations_poses_12_array_1_ADDRESS 0x02F828u
#define type_11_animations_poses_12_array_2_ADDRESS 0x02F82Au
#define type_11_animations_poses_12_array_3_ADDRESS 0x02F82Eu
#define type_11_animations_poses_12_array_4_ADDRESS 0x02F830u
#define type_11_animations_poses_12_array_6_ADDRESS 0x02F834u
#define type_11_animations_poses_13_ADDRESS 0x02F83Cu
#define type_11_animations_poses_13_array_0_ADDRESS 0x02F85Au
#define type_11_animations_poses_13_array_2_ADDRESS 0x02F85Cu
#define type_11_animations_poses_14_ADDRESS 0x02F860u
#define type_11_animations_poses_14_array_0_ADDRESS 0x02F87Eu
#define type_11_animations_poses_14_array_2_ADDRESS 0x02F880u
#define type_11_animations_poses_14_array_4_ADDRESS 0x02F884u
#define type_11_animations_poses_15_ADDRESS 0x02F888u
#define type_11_animations_poses_15_array_2_ADDRESS 0x02F8A6u
#define type_11_animations_poses_16_ADDRESS 0x02F8AAu
#define type_11_animations_poses_16_array_2_ADDRESS 0x02F8C8u
#define type_11_animations_poses_17_ADDRESS 0x02F8CCu
#define type_11_animations_poses_17_array_2_ADDRESS 0x02F8EAu
#define type_11_animations_poses_18_ADDRESS 0x02F8EEu
#define type_11_animations_poses_18_array_2_ADDRESS 0x02F90Cu
#define type_11_animations_poses_19_ADDRESS 0x02F910u
#define type_11_animations_poses_19_array_0_ADDRESS 0x02F92Eu
#define type_11_animations_poses_19_array_2_ADDRESS 0x02F930u
#define type_11_animations_poses_19_array_4_ADDRESS 0x02F934u
#define type_11_animations_poses_20_ADDRESS 0x02F938u
#define type_11_animations_poses_20_array_0_ADDRESS 0x02F956u
#define type_11_animations_poses_20_array_2_ADDRESS 0x02F958u
#define type_11_animations_poses_20_array_4_ADDRESS 0x02F95Cu
#define type_11_animations_poses_21_ADDRESS 0x02F960u
#define type_11_animations_poses_21_array_0_ADDRESS 0x02F97Eu
#define type_11_animations_poses_21_array_2_ADDRESS 0x02F980u
#define type_11_animations_poses_21_array_1_ADDRESS 0x02F984u
#define type_11_animations_poses_21_array_4_ADDRESS 0x02F986u
#define simon_greedwell_animations_ADDRESS 0x02F98Au
#define simon_greedwell_first_animation_ADDRESS 0x02F98Eu
#define simon_greedwell_animations_0_ADDRESS 0x02F9AAu
#define simon_greedwell_animations_0_stream_0_ADDRESS 0x02F9B6u
#define simon_greedwell_animations_0_stream_1_ADDRESS 0x02F9C0u
#define simon_greedwell_animations_0_stream_2_ADDRESS 0x02F9CAu
#define simon_greedwell_animations_1_ADDRESS 0x02F9CEu
#define simon_greedwell_animations_1_stream_0_ADDRESS 0x02F9DAu
#define simon_greedwell_animations_1_stream_1_ADDRESS 0x02F9DEu
#define simon_greedwell_animations_1_stream_2_ADDRESS 0x02F9E2u
#define simon_greedwell_animations_2_ADDRESS 0x02F9ECu
#define simon_greedwell_animations_2_stream_0_ADDRESS 0x02F9F8u
#define simon_greedwell_animations_2_stream_1_ADDRESS 0x02F9FCu
#define simon_greedwell_animations_2_stream_2_ADDRESS 0x02FA00u
#define simon_greedwell_animations_3_ADDRESS 0x02FA04u
#define simon_greedwell_animations_3_stream_0_ADDRESS 0x02FA10u
#define simon_greedwell_animations_3_stream_1_ADDRESS 0x02FA1Au
#define simon_greedwell_animations_3_stream_2_ADDRESS 0x02FA28u
#define simon_greedwell_animations_4_ADDRESS 0x02FA36u
#define simon_greedwell_animations_4_stream_0_ADDRESS 0x02FA42u
#define simon_greedwell_animations_4_stream_1_ADDRESS 0x02FA52u
#define simon_greedwell_animations_4_stream_2_ADDRESS 0x02FA62u
#define simon_greedwell_animations_5_ADDRESS 0x02FA72u
#define simon_greedwell_animations_5_stream_0_ADDRESS 0x02FA7Eu
#define simon_greedwell_animations_5_stream_1_ADDRESS 0x02FAA8u
#define simon_greedwell_animations_5_stream_2_ADDRESS 0x02FACCu
#define simon_greedwell_animations_6_ADDRESS 0x02FAEEu
#define simon_greedwell_animations_6_stream_0_ADDRESS 0x02FAFAu
#define simon_greedwell_animations_6_stream_1_ADDRESS 0x02FB00u
#define simon_greedwell_animations_6_stream_2_ADDRESS 0x02FB06u
#define simon_greedwell_animations_poses_ADDRESS 0x02FB0Cu
#define simon_greedwell_animations_poses_0_ADDRESS 0x02FBD8u
#define simon_greedwell_animations_poses_0_array_0_ADDRESS 0x02FBF6u
#define simon_greedwell_animations_poses_0_array_1_ADDRESS 0x02FBF7u
#define simon_greedwell_animations_poses_0_array_2_ADDRESS 0x02FBF8u
#define simon_greedwell_animations_poses_0_array_3_ADDRESS 0x02FBFAu
#define simon_greedwell_animations_poses_0_array_5_ADDRESS 0x02FBFBu
#define simon_greedwell_animations_poses_0_array_4_ADDRESS 0x02FBFCu
#define simon_greedwell_animations_poses_0_array_6_ADDRESS 0x02FBFEu
#define simon_greedwell_animations_poses_1_ADDRESS 0x02FC02u
#define simon_greedwell_animations_poses_1_array_0_ADDRESS 0x02FC20u
#define simon_greedwell_animations_poses_1_array_1_ADDRESS 0x02FC21u
#define simon_greedwell_animations_poses_1_array_2_ADDRESS 0x02FC22u
#define simon_greedwell_animations_poses_1_array_3_ADDRESS 0x02FC24u
#define simon_greedwell_animations_poses_1_array_5_ADDRESS 0x02FC25u
#define simon_greedwell_animations_poses_1_array_4_ADDRESS 0x02FC26u
#define simon_greedwell_animations_poses_1_array_6_ADDRESS 0x02FC28u
#define simon_greedwell_animations_poses_2_ADDRESS 0x02FC2Cu
#define simon_greedwell_animations_poses_2_array_4_ADDRESS 0x02FC4Au
#define simon_greedwell_animations_poses_3_ADDRESS 0x02FC4Cu
#define simon_greedwell_animations_poses_3_array_0_ADDRESS 0x02FC6Au
#define pose_array_02fc6b_ADDRESS 0x02FC6Bu
#define simon_greedwell_animations_poses_3_array_2_ADDRESS 0x02FC6Cu
#define simon_greedwell_animations_poses_3_array_4_ADDRESS 0x02FC6Eu
#define simon_greedwell_animations_poses_4_ADDRESS 0x02FC70u
#define simon_greedwell_animations_poses_4_array_4_ADDRESS 0x02FC8Eu
#define simon_greedwell_animations_poses_5_ADDRESS 0x02FC90u
#define simon_greedwell_animations_poses_5_array_2_ADDRESS 0x02FCAEu
#define simon_greedwell_animations_poses_5_array_4_ADDRESS 0x02FCB0u
#define simon_greedwell_animations_poses_6_ADDRESS 0x02FCB2u
#define simon_greedwell_animations_poses_6_array_2_ADDRESS 0x02FCD0u
#define simon_greedwell_animations_poses_7_ADDRESS 0x02FCD2u
#define simon_greedwell_animations_poses_7_array_2_ADDRESS 0x02FCF0u
#define simon_greedwell_animations_poses_8_ADDRESS 0x02FCF2u
#define simon_greedwell_animations_poses_8_array_2_ADDRESS 0x02FD10u
#define simon_greedwell_animations_poses_9_ADDRESS 0x02FD12u
#define simon_greedwell_animations_poses_9_array_0_ADDRESS 0x02FD30u
#define pose_array_02fd31_ADDRESS 0x02FD31u
#define simon_greedwell_animations_poses_9_array_2_ADDRESS 0x02FD32u
#define simon_greedwell_animations_poses_9_array_4_ADDRESS 0x02FD34u
#define simon_greedwell_animations_poses_50_ADDRESS 0x02FD36u
#define simon_greedwell_animations_poses_50_array_4_ADDRESS 0x02FD54u
#define simon_greedwell_animations_poses_10_ADDRESS 0x02FD56u
#define simon_greedwell_animations_poses_10_array_2_ADDRESS 0x02FD74u
#define simon_greedwell_animations_poses_10_array_4_ADDRESS 0x02FD76u
#define simon_greedwell_animations_poses_11_ADDRESS 0x02FD78u
#define simon_greedwell_animations_poses_11_array_2_ADDRESS 0x02FD96u
#define simon_greedwell_animations_poses_12_ADDRESS 0x02FD98u
#define simon_greedwell_animations_poses_12_array_2_ADDRESS 0x02FDB6u
#define simon_greedwell_animations_poses_12_array_4_ADDRESS 0x02FDB8u
#define simon_greedwell_animations_poses_13_ADDRESS 0x02FDBAu
#define simon_greedwell_animations_poses_13_array_2_ADDRESS 0x02FDD8u
#define simon_greedwell_animations_poses_14_ADDRESS 0x02FDDAu
#define simon_greedwell_animations_poses_14_array_2_ADDRESS 0x02FDF8u
#define simon_greedwell_animations_poses_14_array_4_ADDRESS 0x02FDFAu
#define simon_greedwell_animations_poses_15_ADDRESS 0x02FDFCu
#define simon_greedwell_animations_poses_15_array_0_ADDRESS 0x02FE1Au
#define simon_greedwell_animations_poses_15_array_1_ADDRESS 0x02FE21u
#define simon_greedwell_animations_poses_15_array_2_ADDRESS 0x02FE28u
#define simon_greedwell_animations_poses_15_array_4_ADDRESS 0x02FE36u
#define simon_greedwell_animations_poses_15_array_3_ADDRESS 0x02FE44u
#define simon_greedwell_animations_poses_15_array_5_ADDRESS 0x02FE4Bu
#define simon_greedwell_animations_poses_15_array_6_ADDRESS 0x02FE52u
#define simon_greedwell_animations_poses_16_ADDRESS 0x02FE6Eu
#define simon_greedwell_animations_poses_16_array_0_ADDRESS 0x02FE8Cu
#define simon_greedwell_animations_poses_16_array_2_ADDRESS 0x02FE94u
#define simon_greedwell_animations_poses_16_array_4_ADDRESS 0x02FEA2u
#define simon_greedwell_animations_poses_17_ADDRESS 0x02FEB0u
#define simon_greedwell_animations_poses_17_array_0_ADDRESS 0x02FECEu
#define simon_greedwell_animations_poses_17_array_2_ADDRESS 0x02FED6u
#define simon_greedwell_animations_poses_17_array_4_ADDRESS 0x02FEE4u
#define simon_greedwell_animations_poses_18_ADDRESS 0x02FEF2u
#define simon_greedwell_animations_poses_18_array_0_ADDRESS 0x02FF10u
#define simon_greedwell_animations_poses_18_array_2_ADDRESS 0x02FF18u
#define simon_greedwell_animations_poses_18_array_4_ADDRESS 0x02FF26u
#define simon_greedwell_animations_poses_19_ADDRESS 0x02FF34u
#define simon_greedwell_animations_poses_19_array_0_ADDRESS 0x02FF52u
#define simon_greedwell_animations_poses_19_array_2_ADDRESS 0x02FF5Au
#define simon_greedwell_animations_poses_19_array_4_ADDRESS 0x02FF68u
#define simon_greedwell_animations_poses_20_ADDRESS 0x02FF76u
#define simon_greedwell_animations_poses_20_array_0_ADDRESS 0x02FF94u
#define simon_greedwell_animations_poses_20_array_2_ADDRESS 0x02FF9Cu
#define simon_greedwell_animations_poses_20_array_4_ADDRESS 0x02FFAAu
#define simon_greedwell_animations_poses_21_ADDRESS 0x02FFB8u
#define simon_greedwell_animations_poses_21_array_0_ADDRESS 0x02FFD6u
#define simon_greedwell_animations_poses_21_array_2_ADDRESS 0x02FFDEu
#define simon_greedwell_animations_poses_21_array_4_ADDRESS 0x02FFECu
#define simon_greedwell_animations_poses_22_ADDRESS 0x02FFFAu
#define simon_greedwell_animations_poses_22_array_2_ADDRESS 0x030018u
#define simon_greedwell_animations_poses_23_ADDRESS 0x03001Au
#define simon_greedwell_animations_poses_23_array_2_ADDRESS 0x030038u
#define simon_greedwell_animations_poses_23_array_4_ADDRESS 0x03003Au
#define simon_greedwell_animations_poses_24_ADDRESS 0x03003Cu
#define simon_greedwell_animations_poses_24_array_2_ADDRESS 0x03005Au
#define simon_greedwell_animations_poses_25_ADDRESS 0x03005Cu
#define simon_greedwell_animations_poses_25_array_0_ADDRESS 0x03007Au
#define pose_array_03007b_ADDRESS 0x03007Bu
#define simon_greedwell_animations_poses_25_array_2_ADDRESS 0x03007Cu
#define simon_greedwell_animations_poses_25_array_4_ADDRESS 0x03007Eu
#define simon_greedwell_animations_poses_26_ADDRESS 0x030080u
#define simon_greedwell_animations_poses_26_array_2_ADDRESS 0x03009Eu
#define simon_greedwell_animations_poses_27_ADDRESS 0x0300A0u
#define simon_greedwell_animations_poses_27_array_2_ADDRESS 0x0300BEu
#define simon_greedwell_animations_poses_28_ADDRESS 0x0300C0u
#define simon_greedwell_animations_poses_28_array_2_ADDRESS 0x0300DEu
#define simon_greedwell_animations_poses_28_array_4_ADDRESS 0x0300E0u
#define simon_greedwell_animations_poses_29_ADDRESS 0x0300E2u
#define simon_greedwell_animations_poses_29_array_2_ADDRESS 0x030100u
#define simon_greedwell_animations_poses_29_array_4_ADDRESS 0x030102u
#define simon_greedwell_animations_poses_30_ADDRESS 0x030104u
#define simon_greedwell_animations_poses_30_array_2_ADDRESS 0x030122u
#define simon_greedwell_animations_poses_30_array_4_ADDRESS 0x030124u
#define simon_greedwell_animations_poses_34_ADDRESS 0x030126u
#define simon_greedwell_animations_poses_34_array_0_ADDRESS 0x030144u
#define pose_array_030145_ADDRESS 0x030145u
#define simon_greedwell_animations_poses_34_array_2_ADDRESS 0x030146u
#define simon_greedwell_animations_poses_34_array_4_ADDRESS 0x030148u
#define simon_greedwell_animations_poses_35_ADDRESS 0x03014Au
#define simon_greedwell_animations_poses_35_array_0_ADDRESS 0x030168u
#define pose_array_030169_ADDRESS 0x030169u
#define simon_greedwell_animations_poses_35_array_2_ADDRESS 0x03016Au
#define simon_greedwell_animations_poses_35_array_4_ADDRESS 0x03016Cu
#define simon_greedwell_animations_poses_36_ADDRESS 0x03016Eu
#define simon_greedwell_animations_poses_36_array_2_ADDRESS 0x03018Cu
#define simon_greedwell_animations_poses_36_array_4_ADDRESS 0x03018Eu
#define simon_greedwell_animations_poses_37_ADDRESS 0x030190u
#define simon_greedwell_animations_poses_37_array_2_ADDRESS 0x0301AEu
#define simon_greedwell_animations_poses_38_ADDRESS 0x0301B0u
#define simon_greedwell_animations_poses_38_array_2_ADDRESS 0x0301CEu
#define simon_greedwell_animations_poses_38_array_4_ADDRESS 0x0301D0u
#define simon_greedwell_animations_poses_39_ADDRESS 0x0301D2u
#define simon_greedwell_animations_poses_39_array_2_ADDRESS 0x0301F0u
#define simon_greedwell_animations_poses_39_array_4_ADDRESS 0x0301F2u
#define simon_greedwell_animations_poses_40_ADDRESS 0x0301F4u
#define simon_greedwell_animations_poses_40_array_2_ADDRESS 0x030212u
#define simon_greedwell_animations_poses_44_ADDRESS 0x030214u
#define simon_greedwell_animations_poses_44_array_2_ADDRESS 0x030232u
#define simon_greedwell_animations_poses_45_ADDRESS 0x030234u
#define simon_greedwell_animations_poses_45_array_0_ADDRESS 0x030252u
#define pose_array_030253_ADDRESS 0x030253u
#define simon_greedwell_animations_poses_45_array_2_ADDRESS 0x030254u
#define simon_greedwell_animations_poses_45_array_4_ADDRESS 0x030256u
#define simon_greedwell_animations_poses_46_ADDRESS 0x030258u
#define simon_greedwell_animations_poses_46_array_2_ADDRESS 0x030276u
#define simon_greedwell_animations_poses_46_array_4_ADDRESS 0x030278u
#define simon_greedwell_animations_poses_47_ADDRESS 0x03027Au
#define simon_greedwell_animations_poses_47_array_2_ADDRESS 0x030298u
#define simon_greedwell_animations_poses_48_ADDRESS 0x03029Au
#define simon_greedwell_animations_poses_48_array_2_ADDRESS 0x0302B8u
#define simon_greedwell_animations_poses_49_ADDRESS 0x0302BAu
#define simon_greedwell_animations_poses_49_array_2_ADDRESS 0x0302D8u
#define type_8_animations_ADDRESS 0x0302DAu
#define type_8_first_animation_ADDRESS 0x0302DEu
#define type_8_animations_0_ADDRESS 0x0302E2u
#define type_8_animations_0_stream_ADDRESS 0x0302E6u
#define type_8_animations_poses_ADDRESS 0x0302FCu
#define type_8_animations_poses_1_ADDRESS 0x030310u
#define type_8_animations_poses_1_array_0_ADDRESS 0x03032Eu
#define type_8_animations_poses_1_array_1_ADDRESS 0x030330u
#define type_8_animations_poses_1_array_2_ADDRESS 0x030332u
#define type_8_animations_poses_1_array_3_ADDRESS 0x030336u
#define type_8_animations_poses_1_array_5_ADDRESS 0x030338u
#define type_8_animations_poses_1_array_4_ADDRESS 0x03033Au
#define type_8_animations_poses_1_array_6_ADDRESS 0x03033Eu
#define type_8_animations_poses_2_ADDRESS 0x030346u
#define type_8_animations_poses_2_array_0_ADDRESS 0x030364u
#define type_8_animations_poses_2_array_2_ADDRESS 0x030366u
#define type_8_animations_poses_2_array_6_ADDRESS 0x03036Au
#define type_8_animations_poses_3_ADDRESS 0x030372u
#define type_8_animations_poses_3_array_2_ADDRESS 0x030390u
#define type_8_animations_poses_4_ADDRESS 0x030394u
#define type_13_animations_ADDRESS 0x0303B2u
#define type_13_first_animation_ADDRESS 0x0303B6u
#define type_13_animations_0_ADDRESS 0x0303BAu
#define type_13_animations_0_stream_ADDRESS 0x0303BEu
#define type_13_animations_poses_ADDRESS 0x0303D2u
#define type_13_animations_poses_1_ADDRESS 0x0303F2u
#define type_13_animations_poses_1_array_0_ADDRESS 0x030410u
#define type_13_animations_poses_1_array_1_ADDRESS 0x030411u
#define type_13_animations_poses_1_array_2_ADDRESS 0x030412u
#define type_13_animations_poses_1_array_3_ADDRESS 0x030414u
#define type_13_animations_poses_1_array_5_ADDRESS 0x030415u
#define type_13_animations_poses_1_array_4_ADDRESS 0x030416u
#define type_13_animations_poses_1_array_6_ADDRESS 0x030418u
#define pose_array_03041c_ADDRESS 0x03041Cu
#define type_13_animations_poses_2_ADDRESS 0x030420u
#define type_13_animations_poses_2_array_2_ADDRESS 0x03043Eu
#define type_13_animations_poses_3_ADDRESS 0x030440u
#define type_13_animations_poses_3_array_2_ADDRESS 0x03045Eu
#define type_13_animations_poses_4_ADDRESS 0x030460u
#define type_13_animations_poses_4_array_2_ADDRESS 0x03047Eu
#define type_13_animations_poses_5_ADDRESS 0x030480u
#define type_13_animations_poses_5_array_2_ADDRESS 0x03049Eu
#define type_13_animations_poses_6_ADDRESS 0x0304A0u
#define type_13_animations_poses_6_array_0_ADDRESS 0x0304BEu
#define pose_array_0304bf_ADDRESS 0x0304BFu
#define type_13_animations_poses_6_array_2_ADDRESS 0x0304C0u
#define type_13_animations_poses_7_ADDRESS 0x0304C2u
#define type_13_animations_poses_7_array_2_ADDRESS 0x0304E0u
#define type_12_animations_ADDRESS 0x0304E2u
#define type_12_first_animation_ADDRESS 0x0304E6u
#define type_12_animations_0_ADDRESS 0x0304EAu
#define type_12_animations_0_stream_ADDRESS 0x0304EEu
#define type_12_animations_poses_ADDRESS 0x030514u
#define type_12_animations_poses_1_ADDRESS 0x030520u
#define type_12_animations_poses_1_array_0_ADDRESS 0x03053Eu
#define type_12_animations_poses_1_array_1_ADDRESS 0x03053Fu
#define type_12_animations_poses_1_array_2_ADDRESS 0x030540u
#define type_12_animations_poses_1_array_3_ADDRESS 0x030542u
#define type_12_animations_poses_1_array_5_ADDRESS 0x030543u
#define type_12_animations_poses_1_array_4_ADDRESS 0x030544u
#define type_12_animations_poses_1_array_6_ADDRESS 0x030546u
#define type_12_animations_poses_2_ADDRESS 0x03054Au
#define type_12_animations_poses_2_array_0_ADDRESS 0x030568u
#define pose_array_030569_ADDRESS 0x030569u
#define type_12_animations_poses_2_array_2_ADDRESS 0x03056Au
#define type_67_animations_ADDRESS 0x03056Cu
#define type_67_first_animation_ADDRESS 0x030570u
#define type_67_animations_0_ADDRESS 0x030574u
#define type_67_animations_0_stream_ADDRESS 0x030578u
#define type_67_animations_poses_ADDRESS 0x03059Eu
#define type_67_animations_poses_1_ADDRESS 0x0305AAu
#define type_67_animations_poses_1_array_0_ADDRESS 0x0305C8u
#define type_67_animations_poses_1_array_1_ADDRESS 0x0305C9u
#define type_67_animations_poses_1_array_2_ADDRESS 0x0305CAu
#define type_67_animations_poses_1_array_3_ADDRESS 0x0305CCu
#define type_67_animations_poses_1_array_5_ADDRESS 0x0305CDu
#define type_67_animations_poses_1_array_4_ADDRESS 0x0305CEu
#define type_67_animations_poses_1_array_6_ADDRESS 0x0305D0u
#define type_67_animations_poses_2_ADDRESS 0x0305D4u
#define type_67_animations_poses_2_array_0_ADDRESS 0x0305F2u
#define pose_array_0305f3_ADDRESS 0x0305F3u
#define type_67_animations_poses_2_array_2_ADDRESS 0x0305F4u
#define type_minus_71_animations_ADDRESS 0x0305F6u
#define type_minus_71_first_animation_ADDRESS 0x0305FAu
#define type_minus_71_animations_0_ADDRESS 0x0305FEu
#define type_minus_71_animations_0_stream_0_ADDRESS 0x030606u
#define type_minus_71_animations_0_stream_1_ADDRESS 0x03062Eu
#define type_minus_71_animations_poses_ADDRESS 0x03064Au
#define object_link_0306a6_ADDRESS 0x0306A6u
#define type_12_animations_poses_0_ADDRESS 0x0306AAu
#define type_12_animations_poses_0_array_0_ADDRESS 0x0306C8u
#define type_12_animations_poses_0_array_1_ADDRESS 0x0306C9u
#define type_12_animations_poses_0_array_2_ADDRESS 0x0306CAu
#define type_12_animations_poses_0_array_3_ADDRESS 0x0306CCu
#define type_12_animations_poses_0_array_5_ADDRESS 0x0306CDu
#define type_12_animations_poses_0_array_4_ADDRESS 0x0306CEu
#define type_12_animations_poses_0_array_6_ADDRESS 0x0306D0u
#define type_minus_71_animations_poses_1_ADDRESS 0x0306D4u
#define type_minus_71_animations_poses_1_array_0_ADDRESS 0x0306F2u
#define type_minus_71_animations_poses_1_array_1_ADDRESS 0x0306F3u
#define type_minus_71_animations_poses_1_array_2_ADDRESS 0x0306F4u
#define type_minus_71_animations_poses_1_array_3_ADDRESS 0x0306F6u
#define type_minus_71_animations_poses_1_array_5_ADDRESS 0x0306F7u
#define type_minus_71_animations_poses_1_array_4_ADDRESS 0x0306F8u
#define type_minus_71_animations_poses_1_array_6_ADDRESS 0x0306FAu
#define type_minus_71_animations_poses_2_ADDRESS 0x0306FEu
#define type_minus_71_animations_poses_2_array_0_ADDRESS 0x03071Cu
#define pose_array_03071d_ADDRESS 0x03071Du
#define type_minus_71_animations_poses_2_array_2_ADDRESS 0x03071Eu
#define type_minus_71_animations_poses_2_array_4_ADDRESS 0x030720u
#define type_minus_71_animations_poses_3_ADDRESS 0x030722u
#define type_minus_71_animations_poses_3_array_0_ADDRESS 0x030740u
#define pose_array_030741_ADDRESS 0x030741u
#define type_minus_71_animations_poses_3_array_2_ADDRESS 0x030742u
#define type_minus_71_animations_poses_3_array_4_ADDRESS 0x030744u
#define type_minus_71_animations_poses_4_ADDRESS 0x030746u
#define type_minus_71_animations_poses_4_array_2_ADDRESS 0x030764u
#define type_minus_71_animations_poses_5_ADDRESS 0x030766u
#define type_minus_71_animations_poses_5_array_2_ADDRESS 0x030784u
#define type_minus_71_animations_poses_6_ADDRESS 0x030786u
#define type_minus_71_animations_poses_6_array_2_ADDRESS 0x0307A4u
#define type_minus_71_animations_poses_7_ADDRESS 0x0307A6u
#define type_minus_71_animations_poses_7_array_2_ADDRESS 0x0307C4u
#define type_minus_71_animations_poses_8_ADDRESS 0x0307C6u
#define type_minus_71_animations_poses_8_array_2_ADDRESS 0x0307E4u
#define type_minus_71_animations_poses_8_array_4_ADDRESS 0x0307E6u
#define type_minus_71_animations_poses_9_ADDRESS 0x0307E8u
#define type_minus_71_animations_poses_9_array_2_ADDRESS 0x030806u
#define type_minus_71_animations_poses_9_array_4_ADDRESS 0x030808u
#define type_minus_71_animations_poses_10_ADDRESS 0x03080Au
#define type_minus_71_animations_poses_10_array_0_ADDRESS 0x030828u
#define pose_array_030829_ADDRESS 0x030829u
#define type_minus_71_animations_poses_10_array_2_ADDRESS 0x03082Au
#define type_minus_71_animations_poses_11_ADDRESS 0x03082Cu
#define type_minus_71_animations_poses_11_array_0_ADDRESS 0x03084Au
#define pose_array_03084b_ADDRESS 0x03084Bu
#define type_minus_71_animations_poses_11_array_2_ADDRESS 0x03084Cu
#define type_minus_71_animations_poses_11_array_4_ADDRESS 0x03084Eu
#define type_minus_71_animations_poses_12_ADDRESS 0x030850u
#define type_minus_71_animations_poses_12_array_2_ADDRESS 0x03086Eu
#define type_minus_71_animations_poses_13_ADDRESS 0x030870u
#define type_minus_71_animations_poses_13_array_0_ADDRESS 0x03088Eu
#define pose_array_03088f_ADDRESS 0x03088Fu
#define type_minus_71_animations_poses_13_array_2_ADDRESS 0x030890u
#define type_minus_71_animations_poses_13_array_4_ADDRESS 0x030892u
#define type_minus_71_animations_poses_14_ADDRESS 0x030894u
#define type_minus_71_animations_poses_14_array_0_ADDRESS 0x0308B2u
#define pose_array_0308b3_ADDRESS 0x0308B3u
#define type_minus_71_animations_poses_14_array_2_ADDRESS 0x0308B4u
#define type_minus_71_animations_poses_14_array_4_ADDRESS 0x0308B6u
#define type_minus_71_animations_poses_15_ADDRESS 0x0308B8u
#define type_minus_71_animations_poses_15_array_0_ADDRESS 0x0308D6u
#define pose_array_0308d7_ADDRESS 0x0308D7u
#define type_minus_71_animations_poses_15_array_2_ADDRESS 0x0308D8u
#define type_minus_71_animations_poses_15_array_4_ADDRESS 0x0308DAu
#define type_minus_71_animations_poses_16_ADDRESS 0x0308DCu
#define type_minus_71_animations_poses_16_array_2_ADDRESS 0x0308FAu
#define type_minus_71_animations_poses_17_ADDRESS 0x0308FCu
#define type_minus_71_animations_poses_17_array_2_ADDRESS 0x03091Au
#define type_minus_71_animations_poses_18_ADDRESS 0x03091Cu
#define type_minus_71_animations_poses_18_array_2_ADDRESS 0x03093Au
#define type_minus_71_animations_poses_19_ADDRESS 0x03093Cu
#define type_minus_71_animations_poses_19_array_2_ADDRESS 0x03095Au
#define type_minus_71_animations_poses_20_ADDRESS 0x03095Cu
#define type_minus_71_animations_poses_20_array_0_ADDRESS 0x03097Au
#define pose_array_03097b_ADDRESS 0x03097Bu
#define type_minus_71_animations_poses_20_array_2_ADDRESS 0x03097Cu
#define type_minus_71_animations_poses_20_array_4_ADDRESS 0x03097Eu
#define type_minus_71_animations_poses_21_ADDRESS 0x030980u
#define type_minus_71_animations_poses_21_array_0_ADDRESS 0x03099Eu
#define pose_array_03099f_ADDRESS 0x03099Fu
#define type_minus_71_animations_poses_21_array_2_ADDRESS 0x0309A0u
#define type_minus_71_animations_poses_21_array_4_ADDRESS 0x0309A2u
#define type_minus_71_animations_poses_22_ADDRESS 0x0309A4u
#define type_minus_71_animations_poses_22_array_0_ADDRESS 0x0309C2u
#define pose_array_0309c3_ADDRESS 0x0309C3u
#define type_minus_71_animations_poses_22_array_2_ADDRESS 0x0309C4u
#define type_minus_71_animations_poses_22_array_4_ADDRESS 0x0309C6u
#define types_11_40_minus_97_animations_ADDRESS 0x0309C8u
#define types_11_40_minus_97_first_animation_ADDRESS 0x0309CCu
#define types_11_40_minus_97_animations_poses_ADDRESS 0x0309D0u
#define object_link_030a2c_ADDRESS 0x030A2Cu
#define types_11_40_minus_97_animations_poses_1_ADDRESS 0x030A30u
#define types_11_40_minus_97_animations_poses_1_array_3_ADDRESS 0x030A4Eu
#define pose_array_030a4f_ADDRESS 0x030A4Fu
#define types_11_40_minus_97_animations_poses_1_array_6_ADDRESS 0x030A50u
#define types_11_40_minus_97_animations_poses_2_ADDRESS 0x030A54u
#define types_11_40_minus_97_animations_poses_3_ADDRESS 0x030A72u
#define types_11_40_minus_97_animations_poses_4_ADDRESS 0x030A90u
#define types_11_40_minus_97_animations_poses_5_ADDRESS 0x030AAEu
#define types_11_40_minus_97_animations_poses_6_ADDRESS 0x030ACCu
#define types_11_40_minus_97_animations_poses_7_ADDRESS 0x030AEAu
#define types_11_40_minus_97_animations_poses_8_ADDRESS 0x030B08u
#define types_11_40_minus_97_animations_poses_9_ADDRESS 0x030B26u
#define types_11_40_minus_97_animations_poses_10_ADDRESS 0x030B44u
#define types_11_40_minus_97_animations_poses_11_ADDRESS 0x030B62u
#define types_11_40_minus_97_animations_poses_12_ADDRESS 0x030B80u
#define types_11_40_minus_97_animations_poses_13_ADDRESS 0x030B9Eu
#define types_11_40_minus_97_animations_poses_14_ADDRESS 0x030BBCu
#define types_11_40_minus_97_animations_poses_15_ADDRESS 0x030BDAu
#define types_11_40_minus_97_animations_poses_16_ADDRESS 0x030BF8u
#define types_11_40_minus_97_animations_poses_17_ADDRESS 0x030C16u
#define types_11_40_minus_97_animations_poses_18_ADDRESS 0x030C34u
#define types_11_40_minus_97_animations_poses_19_ADDRESS 0x030C52u
#define types_11_40_minus_97_animations_poses_20_ADDRESS 0x030C70u
#define types_11_40_minus_97_animations_poses_21_ADDRESS 0x030C8Eu
#define types_11_40_minus_97_animations_poses_22_ADDRESS 0x030CACu
#define types_19_minus_74_animations_ADDRESS 0x030CCAu
#define types_19_minus_74_first_animation_ADDRESS 0x030CCEu
#define types_19_minus_74_animations_poses_ADDRESS 0x030CD2u
#define object_link_030d2e_ADDRESS 0x030D2Eu
#define types_19_minus_74_animations_poses_1_ADDRESS 0x030D32u
#define types_19_minus_74_animations_poses_1_array_3_ADDRESS 0x030D50u
#define pose_array_030d51_ADDRESS 0x030D51u
#define types_19_minus_74_animations_poses_1_array_6_ADDRESS 0x030D52u
#define types_19_minus_74_animations_poses_2_ADDRESS 0x030D56u
#define types_19_minus_74_animations_poses_3_ADDRESS 0x030D74u
#define types_19_minus_74_animations_poses_4_ADDRESS 0x030D92u
#define types_19_minus_74_animations_poses_5_ADDRESS 0x030DB0u
#define types_19_minus_74_animations_poses_6_ADDRESS 0x030DCEu
#define types_19_minus_74_animations_poses_7_ADDRESS 0x030DECu
#define types_19_minus_74_animations_poses_8_ADDRESS 0x030E0Au
#define types_19_minus_74_animations_poses_9_ADDRESS 0x030E28u
#define types_19_minus_74_animations_poses_10_ADDRESS 0x030E46u
#define types_19_minus_74_animations_poses_11_ADDRESS 0x030E64u
#define types_19_minus_74_animations_poses_12_ADDRESS 0x030E82u
#define types_19_minus_74_animations_poses_13_ADDRESS 0x030EA0u
#define types_19_minus_74_animations_poses_14_ADDRESS 0x030EBEu
#define types_19_minus_74_animations_poses_15_ADDRESS 0x030EDCu
#define types_19_minus_74_animations_poses_16_ADDRESS 0x030EFAu
#define types_19_minus_74_animations_poses_17_ADDRESS 0x030F18u
#define types_19_minus_74_animations_poses_18_ADDRESS 0x030F36u
#define types_19_minus_74_animations_poses_19_ADDRESS 0x030F54u
#define types_19_minus_74_animations_poses_20_ADDRESS 0x030F72u
#define types_19_minus_74_animations_poses_21_ADDRESS 0x030F90u
#define types_19_minus_74_animations_poses_22_ADDRESS 0x030FAEu
#define type_20_animations_ADDRESS 0x030FCCu
#define type_20_first_animation_ADDRESS 0x030FD0u
#define type_20_animations_poses_ADDRESS 0x030FD4u
#define object_link_031030_ADDRESS 0x031030u
#define type_20_animations_poses_1_ADDRESS 0x031034u
#define type_20_animations_poses_1_array_3_ADDRESS 0x031052u
#define pose_array_031053_ADDRESS 0x031053u
#define type_20_animations_poses_1_array_6_ADDRESS 0x031054u
#define type_20_animations_poses_2_ADDRESS 0x031058u
#define type_20_animations_poses_3_ADDRESS 0x031076u
#define type_20_animations_poses_4_ADDRESS 0x031094u
#define type_20_animations_poses_5_ADDRESS 0x0310B2u
#define type_20_animations_poses_6_ADDRESS 0x0310D0u
#define type_20_animations_poses_7_ADDRESS 0x0310EEu
#define type_20_animations_poses_8_ADDRESS 0x03110Cu
#define type_20_animations_poses_9_ADDRESS 0x03112Au
#define type_20_animations_poses_10_ADDRESS 0x031148u
#define type_20_animations_poses_11_ADDRESS 0x031166u
#define type_20_animations_poses_12_ADDRESS 0x031184u
#define type_20_animations_poses_13_ADDRESS 0x0311A2u
#define type_20_animations_poses_14_ADDRESS 0x0311C0u
#define type_20_animations_poses_15_ADDRESS 0x0311DEu
#define type_20_animations_poses_16_ADDRESS 0x0311FCu
#define type_20_animations_poses_17_ADDRESS 0x03121Au
#define type_20_animations_poses_18_ADDRESS 0x031238u
#define type_20_animations_poses_19_ADDRESS 0x031256u
#define type_20_animations_poses_20_ADDRESS 0x031274u
#define type_20_animations_poses_21_ADDRESS 0x031292u
#define type_20_animations_poses_22_ADDRESS 0x0312B0u
#define type_16_animations_ADDRESS 0x0312CEu
#define type_16_first_animation_ADDRESS 0x0312D2u
#define type_16_animations_0_ADDRESS 0x03136Eu
#define type_16_animations_0_stream_0_ADDRESS 0x03139Au
#define type_16_animations_0_stream_2_ADDRESS 0x0313B0u
#define type_16_animations_0_stream_1_ADDRESS 0x0313C6u
#define type_16_animations_0_stream_5_ADDRESS 0x03141Cu
#define type_16_animations_3_ADDRESS 0x031442u
#define type_16_animations_3_stream_0_ADDRESS 0x031456u
#define type_16_animations_3_stream_2_ADDRESS 0x03146Cu
#define type_16_animations_3_stream_1_ADDRESS 0x031482u
#define type_16_animations_11_ADDRESS 0x0314D8u
#define type_16_animations_11_stream_0_ADDRESS 0x0314ECu
#define type_16_animations_11_stream_1_ADDRESS 0x0314FCu
#define type_16_animations_11_stream_2_ADDRESS 0x03150Cu
#define type_16_animations_11_stream_3_ADDRESS 0x03151Cu
#define type_16_animations_13_ADDRESS 0x03152Cu
#define type_16_animations_13_stream_1_ADDRESS 0x031540u
#define type_16_animations_12_ADDRESS 0x03154Au
#define type_16_animations_0_stream_3_ADDRESS 0x03155Au
#define type_16_animations_0_stream_4_ADDRESS 0x03155Eu
#define type_16_animations_32_ADDRESS 0x03156Cu
#define type_16_animations_32_stream_0_ADDRESS 0x031578u
#define type_16_animations_32_stream_1_ADDRESS 0x03157Eu
#define type_16_animations_34_ADDRESS 0x03158Cu
#define type_16_animations_34_stream_0_ADDRESS 0x031598u
#define type_16_animations_34_stream_1_ADDRESS 0x0315ACu
#define type_16_animations_34_stream_2_ADDRESS 0x0315C0u
#define type_16_animations_38_ADDRESS 0x0315F6u
#define type_16_animations_38_stream_0_ADDRESS 0x031602u
#define type_16_animations_38_stream_1_ADDRESS 0x031608u
#define type_16_animations_38_stream_2_ADDRESS 0x03160Eu
#define type_16_animations_poses_ADDRESS 0x031614u
#define type_16_animations_poses_0_ADDRESS 0x0317D4u
#define type_16_animations_poses_0_array_0_ADDRESS 0x0317F2u
#define type_16_animations_poses_0_array_1_ADDRESS 0x0317F3u
#define type_16_animations_poses_0_array_2_ADDRESS 0x0317F4u
#define type_16_animations_poses_0_array_3_ADDRESS 0x0317F6u
#define type_16_animations_poses_0_array_5_ADDRESS 0x0317F7u
#define type_16_animations_poses_0_array_4_ADDRESS 0x0317F8u
#define type_16_animations_poses_0_array_6_ADDRESS 0x0317FAu
#define type_16_animations_poses_1_ADDRESS 0x0317FEu
#define type_16_animations_poses_1_array_0_ADDRESS 0x03181Cu
#define type_16_animations_poses_1_array_1_ADDRESS 0x03181Du
#define type_16_animations_poses_1_array_2_ADDRESS 0x03181Eu
#define type_16_animations_poses_1_array_3_ADDRESS 0x031820u
#define type_16_animations_poses_1_array_5_ADDRESS 0x031821u
#define type_16_animations_poses_1_array_4_ADDRESS 0x031822u
#define type_16_animations_poses_9_ADDRESS 0x031824u
#define type_16_animations_poses_9_array_2_ADDRESS 0x031842u
#define type_16_animations_poses_10_ADDRESS 0x031844u
#define type_16_animations_poses_10_array_2_ADDRESS 0x031862u
#define type_16_animations_poses_11_ADDRESS 0x031864u
#define type_16_animations_poses_11_array_2_ADDRESS 0x031882u
#define type_16_animations_poses_12_ADDRESS 0x031884u
#define type_16_animations_poses_12_array_2_ADDRESS 0x0318A2u
#define type_16_animations_poses_13_ADDRESS 0x0318A4u
#define type_16_animations_poses_13_array_2_ADDRESS 0x0318C2u
#define type_16_animations_poses_14_ADDRESS 0x0318C4u
#define type_16_animations_poses_14_array_2_ADDRESS 0x0318E2u
#define type_16_animations_poses_15_ADDRESS 0x0318E4u
#define type_16_animations_poses_15_array_2_ADDRESS 0x031902u
#define type_16_animations_poses_16_ADDRESS 0x031904u
#define type_16_animations_poses_16_array_2_ADDRESS 0x031922u
#define type_16_animations_poses_16_array_4_ADDRESS 0x031924u
#define type_16_animations_poses_17_ADDRESS 0x031926u
#define type_16_animations_poses_17_array_0_ADDRESS 0x031944u
#define pose_array_031945_ADDRESS 0x031945u
#define type_16_animations_poses_17_array_2_ADDRESS 0x031946u
#define type_16_animations_poses_17_array_4_ADDRESS 0x031948u
#define type_16_animations_poses_18_ADDRESS 0x03194Au
#define type_16_animations_poses_18_array_0_ADDRESS 0x031968u
#define pose_array_031969_ADDRESS 0x031969u
#define type_16_animations_poses_18_array_2_ADDRESS 0x03196Au
#define type_16_animations_poses_18_array_4_ADDRESS 0x03196Cu
#define type_16_animations_poses_19_ADDRESS 0x03196Eu
#define type_16_animations_poses_19_array_0_ADDRESS 0x03198Cu
#define pose_array_03198d_ADDRESS 0x03198Du
#define type_16_animations_poses_19_array_2_ADDRESS 0x03198Eu
#define type_16_animations_poses_19_array_4_ADDRESS 0x031990u
#define type_16_animations_poses_20_ADDRESS 0x031992u
#define type_16_animations_poses_20_array_2_ADDRESS 0x0319B0u
#define type_16_animations_poses_21_ADDRESS 0x0319B2u
#define type_16_animations_poses_21_array_2_ADDRESS 0x0319D0u
#define type_16_animations_poses_22_ADDRESS 0x0319D2u
#define type_16_animations_poses_22_array_0_ADDRESS 0x0319F0u
#define type_16_animations_poses_22_array_1_ADDRESS 0x0319F1u
#define type_16_animations_poses_22_array_2_ADDRESS 0x0319F2u
#define type_16_animations_poses_22_array_4_ADDRESS 0x0319F4u
#define type_16_animations_poses_33_ADDRESS 0x0319F6u
#define type_16_animations_poses_33_array_2_ADDRESS 0x031A14u
#define type_16_animations_poses_34_ADDRESS 0x031A16u
#define type_16_animations_poses_34_array_0_ADDRESS 0x031A34u
#define type_16_animations_poses_34_array_1_ADDRESS 0x031A35u
#define type_16_animations_poses_34_array_2_ADDRESS 0x031A36u
#define type_16_animations_poses_34_array_4_ADDRESS 0x031A38u
#define type_16_animations_poses_34_array_6_ADDRESS 0x031A3Au
#define type_16_animations_poses_35_ADDRESS 0x031A3Eu
#define type_16_animations_poses_35_array_0_ADDRESS 0x031A5Cu
#define type_16_animations_poses_35_array_1_ADDRESS 0x031A6Cu
#define type_16_animations_poses_35_array_2_ADDRESS 0x031A7Cu
#define type_16_animations_poses_35_array_4_ADDRESS 0x031A9Cu
#define type_16_animations_poses_35_array_3_ADDRESS 0x031ABCu
#define type_16_animations_poses_35_array_5_ADDRESS 0x031ACCu
#define type_16_animations_poses_35_array_6_ADDRESS 0x031ADCu
#define type_16_animations_poses_37_ADDRESS 0x031B1Cu
#define type_16_animations_poses_37_array_0_ADDRESS 0x031B3Au
#define type_16_animations_poses_37_array_2_ADDRESS 0x031B4Au
#define type_16_animations_poses_37_array_4_ADDRESS 0x031B6Au
#define type_16_animations_poses_38_ADDRESS 0x031B8Au
#define type_16_animations_poses_38_array_2_ADDRESS 0x031BA8u
#define type_16_animations_poses_39_ADDRESS 0x031BC8u
#define type_16_animations_poses_39_array_2_ADDRESS 0x031BE6u
#define type_16_animations_poses_40_ADDRESS 0x031C06u
#define type_16_animations_poses_40_array_0_ADDRESS 0x031C24u
#define pose_array_031c25_ADDRESS 0x031C25u
#define type_16_animations_poses_40_array_2_ADDRESS 0x031C26u
#define type_16_animations_poses_40_array_4_ADDRESS 0x031C28u
#define type_16_animations_poses_49_ADDRESS 0x031C2Au
#define type_16_animations_poses_49_array_2_ADDRESS 0x031C48u
#define type_16_animations_poses_49_array_4_ADDRESS 0x031C4Au
#define type_16_animations_poses_50_ADDRESS 0x031C4Cu
#define type_16_animations_poses_50_array_2_ADDRESS 0x031C6Au
#define type_16_animations_poses_50_array_4_ADDRESS 0x031C6Cu
#define type_16_animations_poses_51_ADDRESS 0x031C6Eu
#define type_16_animations_poses_51_array_2_ADDRESS 0x031C8Cu
#define type_16_animations_poses_51_array_4_ADDRESS 0x031C8Eu
#define type_16_animations_poses_52_ADDRESS 0x031C90u
#define type_16_animations_poses_52_array_0_ADDRESS 0x031CAEu
#define pose_array_031caf_ADDRESS 0x031CAFu
#define type_16_animations_poses_52_array_4_ADDRESS 0x031CB0u
#define type_16_animations_poses_53_ADDRESS 0x031CB2u
#define type_16_animations_poses_53_array_4_ADDRESS 0x031CD0u
#define type_16_animations_poses_54_ADDRESS 0x031CD2u
#define type_16_animations_poses_54_array_0_ADDRESS 0x031CF0u
#define pose_array_031cf1_ADDRESS 0x031CF1u
#define type_16_animations_poses_54_array_2_ADDRESS 0x031CF2u
#define type_16_animations_poses_54_array_4_ADDRESS 0x031CF4u
#define type_16_animations_poses_55_ADDRESS 0x031CF6u
#define type_16_animations_poses_55_array_2_ADDRESS 0x031D14u
#define type_16_animations_poses_55_array_4_ADDRESS 0x031D16u
#define type_16_animations_poses_56_ADDRESS 0x031D18u
#define type_16_animations_poses_56_array_2_ADDRESS 0x031D36u
#define type_16_animations_poses_56_array_4_ADDRESS 0x031D38u
#define type_16_animations_poses_57_ADDRESS 0x031D3Au
#define type_16_animations_poses_57_array_2_ADDRESS 0x031D58u
#define type_16_animations_poses_57_array_4_ADDRESS 0x031D5Au
#define type_16_animations_poses_58_ADDRESS 0x031D5Cu
#define type_16_animations_poses_58_array_2_ADDRESS 0x031D7Au
#define type_16_animations_poses_58_array_4_ADDRESS 0x031D7Cu
#define type_16_animations_poses_59_ADDRESS 0x031D7Eu
#define type_16_animations_poses_59_array_2_ADDRESS 0x031D9Cu
#define type_16_animations_poses_59_array_4_ADDRESS 0x031D9Eu
#define type_16_animations_poses_60_ADDRESS 0x031DA0u
#define type_16_animations_poses_60_array_4_ADDRESS 0x031DBEu
#define type_16_animations_poses_61_ADDRESS 0x031DC0u
#define type_16_animations_poses_61_array_4_ADDRESS 0x031DDEu
#define type_16_animations_poses_62_ADDRESS 0x031DE0u
#define type_16_animations_poses_62_array_0_ADDRESS 0x031DFEu
#define type_16_animations_poses_62_array_1_ADDRESS 0x031DFFu
#define type_16_animations_poses_62_array_2_ADDRESS 0x031E00u
#define type_16_animations_poses_62_array_3_ADDRESS 0x031E02u
#define type_16_animations_poses_62_array_5_ADDRESS 0x031E03u
#define type_16_animations_poses_62_array_4_ADDRESS 0x031E04u
#define type_16_animations_poses_65_ADDRESS 0x031E06u
#define type_16_animations_poses_65_array_2_ADDRESS 0x031E24u
#define type_16_animations_poses_66_ADDRESS 0x031E26u
#define type_16_animations_poses_66_array_2_ADDRESS 0x031E44u
#define type_16_animations_poses_67_ADDRESS 0x031E46u
#define type_16_animations_poses_67_array_2_ADDRESS 0x031E64u
#define type_16_animations_poses_68_ADDRESS 0x031E66u
#define type_16_animations_poses_68_array_2_ADDRESS 0x031E84u
#define type_16_animations_poses_69_ADDRESS 0x031E86u
#define type_16_animations_poses_69_array_2_ADDRESS 0x031EA4u
#define type_16_animations_poses_70_ADDRESS 0x031EA6u
#define type_16_animations_poses_70_array_2_ADDRESS 0x031EC4u
#define type_16_animations_poses_71_ADDRESS 0x031EC6u
#define type_16_animations_poses_71_array_2_ADDRESS 0x031EE4u
#define type_16_animations_poses_72_ADDRESS 0x031EE6u
#define type_16_animations_poses_73_ADDRESS 0x031F04u
#define type_16_animations_poses_73_array_4_ADDRESS 0x031F22u
#define type_16_animations_poses_81_ADDRESS 0x031F24u
#define type_16_animations_poses_82_ADDRESS 0x031F42u
#define type_16_animations_poses_83_ADDRESS 0x031F60u
#define type_16_animations_poses_84_ADDRESS 0x031F7Eu
#define type_16_animations_poses_85_ADDRESS 0x031F9Cu
#define type_16_animations_poses_86_ADDRESS 0x031FBAu
#define type_16_animations_poses_87_ADDRESS 0x031FD8u
#define type_16_animations_poses_88_ADDRESS 0x031FF6u
#define type_16_animations_poses_89_ADDRESS 0x032014u
#define type_16_animations_poses_89_array_0_ADDRESS 0x032032u
#define pose_array_032033_ADDRESS 0x032033u
#define type_16_animations_poses_89_array_2_ADDRESS 0x032034u
#define type_16_animations_poses_89_array_4_ADDRESS 0x032036u
#define type_16_animations_poses_97_ADDRESS 0x032038u
#define type_16_animations_poses_97_array_2_ADDRESS 0x032056u
#define type_16_animations_poses_97_array_4_ADDRESS 0x032058u
#define type_16_animations_poses_98_ADDRESS 0x03205Au
#define type_16_animations_poses_98_array_0_ADDRESS 0x032078u
#define pose_array_032079_ADDRESS 0x032079u
#define type_16_animations_poses_98_array_2_ADDRESS 0x03207Au
#define type_16_animations_poses_98_array_4_ADDRESS 0x03207Cu
#define type_16_animations_poses_99_ADDRESS 0x03207Eu
#define type_16_animations_poses_99_array_2_ADDRESS 0x03209Cu
#define type_16_animations_poses_99_array_4_ADDRESS 0x03209Eu
#define type_16_animations_poses_100_ADDRESS 0x0320A0u
#define type_16_animations_poses_100_array_0_ADDRESS 0x0320BEu
#define pose_array_0320bf_ADDRESS 0x0320BFu
#define type_16_animations_poses_100_array_2_ADDRESS 0x0320C0u
#define type_16_animations_poses_100_array_4_ADDRESS 0x0320C2u
#define type_16_animations_poses_101_ADDRESS 0x0320C4u
#define type_16_animations_poses_101_array_2_ADDRESS 0x0320E2u
#define type_16_animations_poses_101_array_4_ADDRESS 0x0320E4u
#define type_16_animations_poses_102_ADDRESS 0x0320E6u
#define type_16_animations_poses_102_array_6_ADDRESS 0x032104u
#define type_16_animations_poses_105_ADDRESS 0x032108u
#define type_16_animations_poses_105_array_0_ADDRESS 0x032126u
#define pose_array_032127_ADDRESS 0x032127u
#define type_16_animations_poses_105_array_2_ADDRESS 0x032128u
#define type_16_animations_poses_105_array_4_ADDRESS 0x03212Au
#define type_16_animations_poses_106_ADDRESS 0x03212Cu
#define type_16_animations_poses_106_array_2_ADDRESS 0x03214Au
#define type_16_animations_poses_106_array_4_ADDRESS 0x03214Cu
#define type_16_animations_poses_107_ADDRESS 0x03214Eu
#define type_16_animations_poses_107_array_2_ADDRESS 0x03216Cu
#define type_16_animations_poses_108_ADDRESS 0x03216Eu
#define type_16_animations_poses_108_array_2_ADDRESS 0x03218Cu
#define type_16_animations_poses_109_ADDRESS 0x03218Eu
#define type_16_animations_poses_109_array_0_ADDRESS 0x0321ACu
#define pose_array_0321ad_ADDRESS 0x0321ADu
#define type_16_animations_poses_109_array_2_ADDRESS 0x0321AEu
#define type_16_animations_poses_109_array_4_ADDRESS 0x0321B0u
#define type_16_animations_poses_110_ADDRESS 0x0321B2u
#define type_16_animations_poses_110_array_0_ADDRESS 0x0321D0u
#define pose_array_0321d1_ADDRESS 0x0321D1u
#define type_16_animations_poses_110_array_2_ADDRESS 0x0321D2u
#define type_16_animations_poses_110_array_4_ADDRESS 0x0321D4u
#define type_16_animations_poses_111_ADDRESS 0x0321D6u
#define type_16_animations_poses_111_array_2_ADDRESS 0x0321F4u
#define dark_horse_animations_ADDRESS 0x0321F6u
#define dark_horse_first_animation_ADDRESS 0x0321FAu
#define dark_horse_animations_1_ADDRESS 0x03222Eu
#define dark_horse_animations_1_stream_0_ADDRESS 0x03225Au
#define dark_horse_animations_1_stream_6_ADDRESS 0x03225Eu
#define dark_horse_animations_1_stream_7_ADDRESS 0x032274u
#define dark_horse_animations_1_stream_8_ADDRESS 0x032278u
#define dark_horse_animations_1_stream_9_ADDRESS 0x03227Cu
#define dark_horse_animations_1_stream_1_ADDRESS 0x032280u
#define dark_horse_animations_1_stream_1_call_goto_1_ADDRESS 0x03228Cu
#define dark_horse_animations_1_stream_2_ADDRESS 0x0322E2u
#define dark_horse_animations_1_stream_3_ADDRESS 0x0322E6u
#define dark_horse_animations_1_stream_4_ADDRESS 0x0322FCu
#define dark_horse_animations_1_stream_5_ADDRESS 0x032312u
#define dark_horse_animations_1_stream_10_ADDRESS 0x032328u
#define dark_horse_animations_2_ADDRESS 0x03234Eu
#define dark_horse_animations_2_stream_8_ADDRESS 0x0323A0u
#define dark_horse_animations_2_stream_14_ADDRESS 0x0323A4u
#define dark_horse_animations_2_stream_15_ADDRESS 0x0323A8u
#define dark_horse_animations_2_stream_16_ADDRESS 0x0323ACu
#define dark_horse_animations_2_stream_17_ADDRESS 0x0323B0u
#define dark_horse_animations_2_stream_9_ADDRESS 0x0323B4u
#define dark_horse_animations_2_stream_10_ADDRESS 0x0323BCu
#define dark_horse_animations_2_stream_11_ADDRESS 0x0323C6u
#define dark_horse_animations_2_stream_12_ADDRESS 0x0323D0u
#define dark_horse_animations_2_stream_13_ADDRESS 0x0323D4u
#define dark_horse_animations_2_stream_18_ADDRESS 0x0323D8u
#define dark_horse_animations_4_ADDRESS 0x0323DCu
#define dark_horse_animations_4_stream_0_ADDRESS 0x032408u
#define dark_horse_animations_4_stream_6_ADDRESS 0x03242Cu
#define dark_horse_animations_4_stream_7_ADDRESS 0x032430u
#define dark_horse_animations_4_stream_8_ADDRESS 0x032448u
#define dark_horse_animations_4_stream_9_ADDRESS 0x032460u
#define dark_horse_animations_5_ADDRESS 0x032478u
#define dark_horse_animations_5_stream_0_ADDRESS 0x0324A4u
#define dark_horse_animations_5_stream_6_ADDRESS 0x0324AAu
#define dark_horse_animations_5_stream_7_ADDRESS 0x0324B0u
#define dark_horse_animations_5_stream_8_ADDRESS 0x0324B6u
#define dark_horse_animations_5_stream_9_ADDRESS 0x0324BCu
#define dark_horse_animations_5_stream_1_ADDRESS 0x0324C0u
#define dark_horse_animations_5_stream_2_ADDRESS 0x0324CCu
#define dark_horse_animations_5_stream_3_ADDRESS 0x0324DAu
#define dark_horse_animations_5_stream_4_ADDRESS 0x0324E0u
#define dark_horse_animations_5_stream_5_ADDRESS 0x0324E6u
#define dark_horse_animations_6_ADDRESS 0x0324ECu
#define dark_horse_animations_6_stream_0_ADDRESS 0x032512u
#define dark_horse_animations_6_stream_6_ADDRESS 0x03251Au
#define dark_horse_animations_6_stream_1_ADDRESS 0x032522u
#define dark_horse_animations_6_stream_2_ADDRESS 0x03252Eu
#define dark_horse_animations_6_stream_3_ADDRESS 0x032536u
#define dark_horse_animations_6_stream_4_ADDRESS 0x03253Eu
#define dark_horse_animations_6_stream_5_ADDRESS 0x032546u
#define dark_horse_animations_7_ADDRESS 0x03254Eu
#define dark_horse_animations_7_stream_0_ADDRESS 0x03256Cu
#define dark_horse_animations_7_stream_1_ADDRESS 0x03257Cu
#define dark_horse_animations_7_stream_2_ADDRESS 0x03258Cu
#define dark_horse_animations_7_stream_3_ADDRESS 0x03259Cu
#define dark_horse_animations_8_ADDRESS 0x0325ACu
#define dark_horse_animations_8_stream_0_ADDRESS 0x0325D8u
#define dark_horse_animations_8_stream_6_ADDRESS 0x0325E2u
#define dark_horse_animations_8_stream_7_ADDRESS 0x0325E6u
#define dark_horse_animations_8_stream_8_ADDRESS 0x0325FAu
#define dark_horse_animations_8_stream_9_ADDRESS 0x032604u
#define dark_horse_animations_9_ADDRESS 0x032616u
#define dark_horse_animations_9_stream_0_ADDRESS 0x032636u
#define dark_horse_animations_9_stream_1_ADDRESS 0x032644u
#define dark_horse_animations_9_stream_2_ADDRESS 0x032652u
#define dark_horse_animations_9_stream_3_ADDRESS 0x032660u
#define dark_horse_animations_9_stream_4_ADDRESS 0x03266Eu
#define dark_horse_animations_10_ADDRESS 0x032672u
#define dark_horse_animations_10_stream_6_ADDRESS 0x0326C0u
#define dark_horse_animations_10_stream_12_ADDRESS 0x0326C6u
#define dark_horse_animations_10_stream_13_ADDRESS 0x0326CCu
#define dark_horse_animations_10_stream_14_ADDRESS 0x0326D2u
#define dark_horse_animations_10_stream_15_ADDRESS 0x0326D6u
#define dark_horse_animations_10_stream_7_ADDRESS 0x0326DAu
#define dark_horse_animations_10_stream_8_ADDRESS 0x0326E0u
#define dark_horse_animations_10_stream_9_ADDRESS 0x0326E6u
#define dark_horse_animations_10_stream_10_ADDRESS 0x0326ECu
#define dark_horse_animations_10_stream_11_ADDRESS 0x0326F2u
#define dark_horse_animations_12_ADDRESS 0x0326F8u
#define dark_horse_animations_12_stream_0_ADDRESS 0x032718u
#define dark_horse_animations_12_stream_1_ADDRESS 0x03271Cu
#define dark_horse_animations_12_stream_2_ADDRESS 0x032720u
#define dark_horse_animations_12_stream_3_ADDRESS 0x032724u
#define dark_horse_animations_12_stream_4_ADDRESS 0x032728u
#define dark_horse_animations_poses_ADDRESS 0x03272Cu
#define dark_horse_animations_poses_0_ADDRESS 0x032990u
#define dark_horse_animations_poses_0_array_0_ADDRESS 0x0329AEu
#define dark_horse_animations_poses_0_array_1_ADDRESS 0x0329AFu
#define dark_horse_animations_poses_0_array_2_ADDRESS 0x0329B0u
#define dark_horse_animations_poses_0_array_3_ADDRESS 0x0329B2u
#define dark_horse_animations_poses_0_array_5_ADDRESS 0x0329B3u
#define dark_horse_animations_poses_0_array_4_ADDRESS 0x0329B4u
#define dark_horse_animations_poses_0_array_6_ADDRESS 0x0329B6u
#define dark_horse_animations_poses_1_ADDRESS 0x0329BAu
#define dark_horse_animations_poses_1_array_0_ADDRESS 0x0329D8u
#define dark_horse_animations_poses_1_array_1_ADDRESS 0x0329D9u
#define dark_horse_animations_poses_1_array_2_ADDRESS 0x0329DAu
#define dark_horse_animations_poses_1_array_3_ADDRESS 0x0329DCu
#define dark_horse_animations_poses_1_array_5_ADDRESS 0x0329DDu
#define dark_horse_animations_poses_1_array_4_ADDRESS 0x0329DEu
#define dark_horse_animations_poses_1_array_6_ADDRESS 0x0329E0u
#define dark_horse_animations_poses_2_ADDRESS 0x0329E4u
#define dark_horse_animations_poses_2_array_0_ADDRESS 0x032A02u
#define pose_array_032a03_ADDRESS 0x032A03u
#define dark_horse_animations_poses_2_array_2_ADDRESS 0x032A04u
#define dark_horse_animations_poses_2_array_4_ADDRESS 0x032A06u
#define dark_horse_animations_poses_3_ADDRESS 0x032A08u
#define dark_horse_animations_poses_3_array_2_ADDRESS 0x032A26u
#define dark_horse_animations_poses_4_ADDRESS 0x032A28u
#define dark_horse_animations_poses_4_array_2_ADDRESS 0x032A46u
#define dark_horse_animations_poses_4_array_4_ADDRESS 0x032A48u
#define dark_horse_animations_poses_5_ADDRESS 0x032A4Au
#define dark_horse_animations_poses_5_array_0_ADDRESS 0x032A68u
#define pose_array_032a69_ADDRESS 0x032A69u
#define dark_horse_animations_poses_5_array_2_ADDRESS 0x032A6Au
#define dark_horse_animations_poses_5_array_4_ADDRESS 0x032A6Cu
#define dark_horse_animations_poses_6_ADDRESS 0x032A6Eu
#define dark_horse_animations_poses_6_array_2_ADDRESS 0x032A8Cu
#define dark_horse_animations_poses_6_array_4_ADDRESS 0x032A8Eu
#define dark_horse_animations_poses_7_ADDRESS 0x032A90u
#define dark_horse_animations_poses_7_array_2_ADDRESS 0x032AAEu
#define dark_horse_animations_poses_7_array_4_ADDRESS 0x032AB0u
#define dark_horse_animations_poses_8_ADDRESS 0x032AB2u
#define dark_horse_animations_poses_8_array_0_ADDRESS 0x032AD0u
#define pose_array_032ad1_ADDRESS 0x032AD1u
#define dark_horse_animations_poses_8_array_2_ADDRESS 0x032AD2u
#define dark_horse_animations_poses_8_array_4_ADDRESS 0x032AD4u
#define dark_horse_animations_poses_9_ADDRESS 0x032AD6u
#define dark_horse_animations_poses_9_array_2_ADDRESS 0x032AF4u
#define dark_horse_animations_poses_10_ADDRESS 0x032AF6u
#define dark_horse_animations_poses_10_array_2_ADDRESS 0x032B14u
#define dark_horse_animations_poses_11_ADDRESS 0x032B16u
#define dark_horse_animations_poses_11_array_2_ADDRESS 0x032B34u
#define dark_horse_animations_poses_12_ADDRESS 0x032B36u
#define dark_horse_animations_poses_12_array_2_ADDRESS 0x032B54u
#define dark_horse_animations_poses_13_ADDRESS 0x032B56u
#define dark_horse_animations_poses_13_array_2_ADDRESS 0x032B74u
#define dark_horse_animations_poses_14_ADDRESS 0x032B76u
#define dark_horse_animations_poses_14_array_2_ADDRESS 0x032B94u
#define dark_horse_animations_poses_15_ADDRESS 0x032B96u
#define dark_horse_animations_poses_15_array_2_ADDRESS 0x032BB4u
#define dark_horse_animations_poses_16_ADDRESS 0x032BB6u
#define dark_horse_animations_poses_16_array_2_ADDRESS 0x032BD4u
#define dark_horse_animations_poses_16_array_4_ADDRESS 0x032BD6u
#define dark_horse_animations_poses_17_ADDRESS 0x032BD8u
#define dark_horse_animations_poses_17_array_0_ADDRESS 0x032BF6u
#define pose_array_032bf7_ADDRESS 0x032BF7u
#define dark_horse_animations_poses_17_array_2_ADDRESS 0x032BF8u
#define dark_horse_animations_poses_17_array_4_ADDRESS 0x032BFAu
#define dark_horse_animations_poses_17_array_6_ADDRESS 0x032BFCu
#define dark_horse_animations_poses_18_ADDRESS 0x032C00u
#define dark_horse_animations_poses_18_array_0_ADDRESS 0x032C1Eu
#define pose_array_032c1f_ADDRESS 0x032C1Fu
#define dark_horse_animations_poses_18_array_2_ADDRESS 0x032C20u
#define dark_horse_animations_poses_18_array_4_ADDRESS 0x032C22u
#define dark_horse_animations_poses_19_ADDRESS 0x032C24u
#define dark_horse_animations_poses_19_array_0_ADDRESS 0x032C42u
#define pose_array_032c43_ADDRESS 0x032C43u
#define dark_horse_animations_poses_19_array_2_ADDRESS 0x032C44u
#define dark_horse_animations_poses_19_array_4_ADDRESS 0x032C46u
#define dark_horse_animations_poses_20_ADDRESS 0x032C48u
#define dark_horse_animations_poses_20_array_2_ADDRESS 0x032C66u
#define dark_horse_animations_poses_21_ADDRESS 0x032C68u
#define dark_horse_animations_poses_21_array_2_ADDRESS 0x032C86u
#define dark_horse_animations_poses_22_ADDRESS 0x032C88u
#define dark_horse_animations_poses_24_ADDRESS 0x032CA6u
#define dark_horse_animations_poses_24_array_0_ADDRESS 0x032CC4u
#define dark_horse_animations_poses_22_array_1_ADDRESS 0x032CC5u
#define dark_horse_animations_poses_24_array_2_ADDRESS 0x032CC6u
#define dark_horse_animations_poses_22_array_3_ADDRESS 0x032CC8u
#define dark_horse_animations_poses_22_array_5_ADDRESS 0x032CC9u
#define dark_horse_animations_poses_22_array_4_ADDRESS 0x032CCAu
#define dark_horse_animations_poses_25_ADDRESS 0x032CCCu
#define dark_horse_animations_poses_25_array_2_ADDRESS 0x032CEAu
#define dark_horse_animations_poses_26_ADDRESS 0x032CECu
#define dark_horse_animations_poses_26_array_2_ADDRESS 0x032D0Au
#define dark_horse_animations_poses_27_ADDRESS 0x032D0Cu
#define dark_horse_animations_poses_27_array_2_ADDRESS 0x032D2Au
#define dark_horse_animations_poses_28_ADDRESS 0x032D2Cu
#define dark_horse_animations_poses_28_array_2_ADDRESS 0x032D4Au
#define dark_horse_animations_poses_29_ADDRESS 0x032D4Cu
#define dark_horse_animations_poses_29_array_2_ADDRESS 0x032D6Au
#define dark_horse_animations_poses_30_ADDRESS 0x032D6Cu
#define dark_horse_animations_poses_30_array_2_ADDRESS 0x032D8Au
#define dark_horse_animations_poses_31_ADDRESS 0x032D8Cu
#define dark_horse_animations_poses_31_array_2_ADDRESS 0x032DAAu
#define dark_horse_animations_poses_32_ADDRESS 0x032DACu
#define dark_horse_animations_poses_32_array_0_ADDRESS 0x032DCAu
#define dark_horse_animations_poses_32_array_1_ADDRESS 0x032DCBu
#define dark_horse_animations_poses_32_array_2_ADDRESS 0x032DCCu
#define dark_horse_animations_poses_32_array_4_ADDRESS 0x032DCEu
#define dark_horse_animations_poses_49_ADDRESS 0x032DD0u
#define dark_horse_animations_poses_49_array_2_ADDRESS 0x032DEEu
#define dark_horse_animations_poses_50_ADDRESS 0x032DF0u
#define dark_horse_animations_poses_50_array_0_ADDRESS 0x032E0Eu
#define pose_array_032e0f_ADDRESS 0x032E0Fu
#define dark_horse_animations_poses_50_array_2_ADDRESS 0x032E10u
#define dark_horse_animations_poses_50_array_4_ADDRESS 0x032E12u
#define dark_horse_animations_poses_50_array_6_ADDRESS 0x032E14u
#define dark_horse_animations_poses_51_ADDRESS 0x032E18u
#define dark_horse_animations_poses_51_array_4_ADDRESS 0x032E36u
#define dark_horse_animations_poses_52_ADDRESS 0x032E38u
#define dark_horse_animations_poses_52_array_4_ADDRESS 0x032E56u
#define dark_horse_animations_poses_53_ADDRESS 0x032E58u
#define dark_horse_animations_poses_53_array_2_ADDRESS 0x032E76u
#define dark_horse_animations_poses_53_array_4_ADDRESS 0x032E78u
#define dark_horse_animations_poses_54_ADDRESS 0x032E7Au
#define dark_horse_animations_poses_54_array_2_ADDRESS 0x032E98u
#define dark_horse_animations_poses_54_array_4_ADDRESS 0x032E9Au
#define dark_horse_animations_poses_55_ADDRESS 0x032E9Cu
#define dark_horse_animations_poses_55_array_2_ADDRESS 0x032EBAu
#define dark_horse_animations_poses_55_array_4_ADDRESS 0x032EBCu
#define dark_horse_animations_poses_56_ADDRESS 0x032EBEu
#define dark_horse_animations_poses_56_array_2_ADDRESS 0x032EDCu
#define dark_horse_animations_poses_56_array_4_ADDRESS 0x032EDEu
#define dark_horse_animations_poses_57_ADDRESS 0x032EE0u
#define dark_horse_animations_poses_57_array_2_ADDRESS 0x032EFEu
#define dark_horse_animations_poses_58_ADDRESS 0x032F00u
#define dark_horse_animations_poses_58_array_2_ADDRESS 0x032F1Eu
#define dark_horse_animations_poses_58_array_4_ADDRESS 0x032F20u
#define dark_horse_animations_poses_59_ADDRESS 0x032F22u
#define dark_horse_animations_poses_59_array_0_ADDRESS 0x032F40u
#define pose_array_032f41_ADDRESS 0x032F41u
#define dark_horse_animations_poses_59_array_2_ADDRESS 0x032F42u
#define dark_horse_animations_poses_59_array_4_ADDRESS 0x032F44u
#define dark_horse_animations_poses_60_ADDRESS 0x032F46u
#define dark_horse_animations_poses_60_array_2_ADDRESS 0x032F64u
#define dark_horse_animations_poses_60_array_4_ADDRESS 0x032F66u
#define dark_horse_animations_poses_61_ADDRESS 0x032F68u
#define dark_horse_animations_poses_61_array_2_ADDRESS 0x032F86u
#define dark_horse_animations_poses_62_ADDRESS 0x032F88u
#define dark_horse_animations_poses_62_array_2_ADDRESS 0x032FA6u
#define dark_horse_animations_poses_62_array_4_ADDRESS 0x032FA8u
#define dark_horse_animations_poses_63_ADDRESS 0x032FAAu
#define dark_horse_animations_poses_63_array_2_ADDRESS 0x032FC8u
#define dark_horse_animations_poses_63_array_4_ADDRESS 0x032FCAu
#define dark_horse_animations_poses_64_ADDRESS 0x032FCCu
#define dark_horse_animations_poses_64_array_2_ADDRESS 0x032FEAu
#define dark_horse_animations_poses_64_array_4_ADDRESS 0x032FECu
#define dark_horse_animations_poses_65_ADDRESS 0x032FEEu
#define dark_horse_animations_poses_65_array_2_ADDRESS 0x03300Cu
#define dark_horse_animations_poses_66_ADDRESS 0x03300Eu
#define dark_horse_animations_poses_66_array_0_ADDRESS 0x03302Cu
#define pose_array_03302d_ADDRESS 0x03302Du
#define dark_horse_animations_poses_66_array_2_ADDRESS 0x03302Eu
#define dark_horse_animations_poses_66_array_4_ADDRESS 0x033030u
#define dark_horse_animations_poses_67_ADDRESS 0x033032u
#define dark_horse_animations_poses_67_array_2_ADDRESS 0x033050u
#define dark_horse_animations_poses_68_ADDRESS 0x033052u
#define dark_horse_animations_poses_68_array_2_ADDRESS 0x033070u
#define dark_horse_animations_poses_69_ADDRESS 0x033072u
#define dark_horse_animations_poses_69_array_2_ADDRESS 0x033090u
#define dark_horse_animations_poses_69_array_4_ADDRESS 0x033092u
#define dark_horse_animations_poses_70_ADDRESS 0x033094u
#define dark_horse_animations_poses_70_array_2_ADDRESS 0x0330B2u
#define dark_horse_animations_poses_71_ADDRESS 0x0330B4u
#define dark_horse_animations_poses_71_array_2_ADDRESS 0x0330D2u
#define dark_horse_animations_poses_71_array_4_ADDRESS 0x0330D4u
#define dark_horse_animations_poses_72_ADDRESS 0x0330D6u
#define dark_horse_animations_poses_72_array_2_ADDRESS 0x0330F4u
#define dark_horse_animations_poses_72_array_4_ADDRESS 0x0330F6u
#define dark_horse_animations_poses_73_ADDRESS 0x0330F8u
#define dark_horse_animations_poses_73_array_2_ADDRESS 0x033116u
#define dark_horse_animations_poses_73_array_4_ADDRESS 0x033118u
#define dark_horse_animations_poses_74_ADDRESS 0x03311Au
#define dark_horse_animations_poses_74_array_4_ADDRESS 0x033138u
#define dark_horse_animations_poses_75_ADDRESS 0x03313Au
#define dark_horse_animations_poses_75_array_0_ADDRESS 0x033158u
#define pose_array_033159_ADDRESS 0x033159u
#define dark_horse_animations_poses_75_array_2_ADDRESS 0x03315Au
#define dark_horse_animations_poses_75_array_4_ADDRESS 0x03315Cu
#define dark_horse_animations_poses_75_array_6_ADDRESS 0x03315Eu
#define dark_horse_animations_poses_76_ADDRESS 0x033162u
#define dark_horse_animations_poses_76_array_2_ADDRESS 0x033180u
#define dark_horse_animations_poses_76_array_4_ADDRESS 0x033182u
#define dark_horse_animations_poses_76_array_6_ADDRESS 0x033184u
#define dark_horse_animations_poses_77_ADDRESS 0x033188u
#define dark_horse_animations_poses_77_array_0_ADDRESS 0x0331A6u
#define pose_array_0331a7_ADDRESS 0x0331A7u
#define dark_horse_animations_poses_77_array_2_ADDRESS 0x0331A8u
#define dark_horse_animations_poses_77_array_4_ADDRESS 0x0331AAu
#define dark_horse_animations_poses_78_ADDRESS 0x0331ACu
#define dark_horse_animations_poses_78_array_2_ADDRESS 0x0331CAu
#define dark_horse_animations_poses_78_array_4_ADDRESS 0x0331CCu
#define dark_horse_animations_poses_79_ADDRESS 0x0331CEu
#define dark_horse_animations_poses_79_array_2_ADDRESS 0x0331ECu
#define dark_horse_animations_poses_79_array_4_ADDRESS 0x0331EEu
#define dark_horse_animations_poses_80_ADDRESS 0x0331F0u
#define dark_horse_animations_poses_80_array_0_ADDRESS 0x03320Eu
#define dark_horse_animations_poses_80_array_1_ADDRESS 0x03321Eu
#define dark_horse_animations_poses_80_array_2_ADDRESS 0x03322Eu
#define dark_horse_animations_poses_80_array_4_ADDRESS 0x03324Eu
#define dark_horse_animations_poses_80_array_3_ADDRESS 0x03326Eu
#define dark_horse_animations_poses_80_array_5_ADDRESS 0x03327Eu
#define dark_horse_animations_poses_80_array_6_ADDRESS 0x03328Eu
#define dark_horse_animations_poses_87_ADDRESS 0x0332CEu
#define dark_horse_animations_poses_87_array_0_ADDRESS 0x0332ECu
#define dark_horse_animations_poses_87_array_2_ADDRESS 0x0332FCu
#define dark_horse_animations_poses_87_array_4_ADDRESS 0x03331Cu
#define dark_horse_animations_poses_81_ADDRESS 0x03333Cu
#define dark_horse_animations_poses_81_array_0_ADDRESS 0x03335Au
#define dark_horse_animations_poses_81_array_2_ADDRESS 0x03336Au
#define dark_horse_animations_poses_81_array_4_ADDRESS 0x03338Au
#define dark_horse_animations_poses_82_ADDRESS 0x0333AAu
#define dark_horse_animations_poses_82_array_0_ADDRESS 0x0333C8u
#define dark_horse_animations_poses_82_array_2_ADDRESS 0x0333D8u
#define dark_horse_animations_poses_82_array_4_ADDRESS 0x0333F8u
#define dark_horse_animations_poses_83_ADDRESS 0x033418u
#define dark_horse_animations_poses_83_array_0_ADDRESS 0x033436u
#define dark_horse_animations_poses_83_array_2_ADDRESS 0x033446u
#define dark_horse_animations_poses_83_array_4_ADDRESS 0x033466u
#define dark_horse_animations_poses_84_ADDRESS 0x033486u
#define dark_horse_animations_poses_84_array_0_ADDRESS 0x0334A4u
#define dark_horse_animations_poses_84_array_2_ADDRESS 0x0334B4u
#define dark_horse_animations_poses_84_array_4_ADDRESS 0x0334D4u
#define dark_horse_animations_poses_85_ADDRESS 0x0334F4u
#define dark_horse_animations_poses_85_array_0_ADDRESS 0x033512u
#define dark_horse_animations_poses_85_array_2_ADDRESS 0x033522u
#define dark_horse_animations_poses_85_array_4_ADDRESS 0x033542u
#define dark_horse_animations_poses_86_ADDRESS 0x033562u
#define dark_horse_animations_poses_86_array_0_ADDRESS 0x033580u
#define dark_horse_animations_poses_86_array_2_ADDRESS 0x033590u
#define dark_horse_animations_poses_86_array_4_ADDRESS 0x0335B0u
#define dark_horse_animations_poses_88_ADDRESS 0x0335D0u
#define dark_horse_animations_poses_89_ADDRESS 0x0335EEu
#define dark_horse_animations_poses_89_array_2_ADDRESS 0x03360Cu
#define dark_horse_animations_poses_90_ADDRESS 0x03360Eu
#define dark_horse_animations_poses_90_array_2_ADDRESS 0x03362Cu
#define dark_horse_animations_poses_90_array_4_ADDRESS 0x03362Eu
#define dark_horse_animations_poses_91_ADDRESS 0x033630u
#define dark_horse_animations_poses_91_array_2_ADDRESS 0x03364Eu
#define dark_horse_animations_poses_91_array_4_ADDRESS 0x033650u
#define dark_horse_animations_poses_92_ADDRESS 0x033652u
#define dark_horse_animations_poses_92_array_2_ADDRESS 0x033670u
#define dark_horse_animations_poses_92_array_4_ADDRESS 0x033672u
#define dark_horse_animations_poses_93_ADDRESS 0x033674u
#define dark_horse_animations_poses_93_array_2_ADDRESS 0x033692u
#define dark_horse_animations_poses_94_ADDRESS 0x033694u
#define dark_horse_animations_poses_94_array_2_ADDRESS 0x0336B2u
#define dark_horse_animations_poses_95_ADDRESS 0x0336B4u
#define dark_horse_animations_poses_95_array_2_ADDRESS 0x0336D2u
#define dark_horse_animations_poses_95_array_4_ADDRESS 0x0336D4u
#define dark_horse_animations_poses_96_ADDRESS 0x0336D6u
#define dark_horse_animations_poses_96_array_2_ADDRESS 0x0336F4u
#define dark_horse_animations_poses_96_array_4_ADDRESS 0x0336F6u
#define dark_horse_animations_poses_97_ADDRESS 0x0336F8u
#define dark_horse_animations_poses_97_array_2_ADDRESS 0x033716u
#define dark_horse_animations_poses_97_array_4_ADDRESS 0x033718u
#define dark_horse_animations_poses_98_ADDRESS 0x03371Au
#define dark_horse_animations_poses_98_array_0_ADDRESS 0x033738u
#define pose_array_033739_ADDRESS 0x033739u
#define dark_horse_animations_poses_98_array_2_ADDRESS 0x03373Au
#define dark_horse_animations_poses_98_array_4_ADDRESS 0x03373Cu
#define dark_horse_animations_poses_99_ADDRESS 0x03373Eu
#define dark_horse_animations_poses_99_array_0_ADDRESS 0x03375Cu
#define pose_array_03375d_ADDRESS 0x03375Du
#define dark_horse_animations_poses_99_array_2_ADDRESS 0x03375Eu
#define dark_horse_animations_poses_99_array_4_ADDRESS 0x033760u
#define dark_horse_animations_poses_100_ADDRESS 0x033762u
#define dark_horse_animations_poses_100_array_2_ADDRESS 0x033780u
#define dark_horse_animations_poses_100_array_4_ADDRESS 0x033782u
#define dark_horse_animations_poses_101_ADDRESS 0x033784u
#define dark_horse_animations_poses_101_array_2_ADDRESS 0x0337A2u
#define dark_horse_animations_poses_102_ADDRESS 0x0337A4u
#define dark_horse_animations_poses_102_array_2_ADDRESS 0x0337C2u
#define dark_horse_animations_poses_103_ADDRESS 0x0337C4u
#define dark_horse_animations_poses_103_array_2_ADDRESS 0x0337E2u
#define dark_horse_animations_poses_103_array_4_ADDRESS 0x0337E4u
#define dark_horse_animations_poses_104_ADDRESS 0x0337E6u
#define dark_horse_animations_poses_104_array_0_ADDRESS 0x033804u
#define pose_array_033805_ADDRESS 0x033805u
#define dark_horse_animations_poses_104_array_2_ADDRESS 0x033806u
#define dark_horse_animations_poses_104_array_4_ADDRESS 0x033808u
#define dark_horse_animations_poses_105_ADDRESS 0x03380Au
#define dark_horse_animations_poses_105_array_2_ADDRESS 0x033828u
#define dark_horse_animations_poses_105_array_4_ADDRESS 0x03382Au
#define dark_horse_animations_poses_106_ADDRESS 0x03382Cu
#define dark_horse_animations_poses_106_array_2_ADDRESS 0x03384Au
#define dark_horse_animations_poses_106_array_4_ADDRESS 0x03384Cu
#define dark_horse_animations_poses_107_ADDRESS 0x03384Eu
#define dark_horse_animations_poses_107_array_2_ADDRESS 0x03386Cu
#define dark_horse_animations_poses_107_array_4_ADDRESS 0x03386Eu
#define dark_horse_animations_poses_108_ADDRESS 0x033870u
#define dark_horse_animations_poses_108_array_2_ADDRESS 0x03388Eu
#define dark_horse_animations_poses_109_ADDRESS 0x033890u
#define dark_horse_animations_poses_109_array_2_ADDRESS 0x0338AEu
#define dark_horse_animations_poses_110_ADDRESS 0x0338B0u
#define dark_horse_animations_poses_110_array_2_ADDRESS 0x0338CEu
#define dark_horse_animations_poses_110_array_4_ADDRESS 0x0338D0u
#define dark_horse_animations_poses_111_ADDRESS 0x0338D2u
#define dark_horse_animations_poses_111_array_2_ADDRESS 0x0338F0u
#define dark_horse_animations_poses_111_array_4_ADDRESS 0x0338F2u
#define dark_horse_animations_poses_112_ADDRESS 0x0338F4u
#define dark_horse_animations_poses_112_array_2_ADDRESS 0x033912u
#define dark_horse_animations_poses_113_ADDRESS 0x033914u
#define dark_horse_animations_poses_113_array_0_ADDRESS 0x033932u
#define dark_horse_animations_poses_113_array_1_ADDRESS 0x033933u
#define dark_horse_animations_poses_113_array_2_ADDRESS 0x033934u
#define dark_horse_animations_poses_113_array_4_ADDRESS 0x033936u
#define dark_horse_animations_poses_113_array_6_ADDRESS 0x033938u
#define dark_horse_animations_poses_114_ADDRESS 0x03393Cu
#define dark_horse_animations_poses_114_array_2_ADDRESS 0x03395Au
#define dark_horse_animations_poses_115_ADDRESS 0x03395Cu
#define dark_horse_animations_poses_115_array_2_ADDRESS 0x03397Au
#define dark_horse_animations_poses_115_array_4_ADDRESS 0x03397Cu
#define dark_horse_animations_poses_115_array_6_ADDRESS 0x03397Eu
#define dark_horse_animations_poses_116_ADDRESS 0x033982u
#define dark_horse_animations_poses_116_array_4_ADDRESS 0x0339A0u
#define dark_horse_animations_poses_116_array_6_ADDRESS 0x0339A2u
#define dark_horse_animations_poses_117_ADDRESS 0x0339A6u
#define dark_horse_animations_poses_117_array_2_ADDRESS 0x0339C4u
#define dark_horse_animations_poses_118_ADDRESS 0x0339C6u
#define dark_horse_animations_poses_118_array_4_ADDRESS 0x0339E4u
#define dark_horse_animations_poses_118_array_6_ADDRESS 0x0339E6u
#define dark_horse_animations_poses_119_ADDRESS 0x0339EAu
#define dark_horse_animations_poses_119_array_0_ADDRESS 0x033A08u
#define pose_array_033a09_ADDRESS 0x033A09u
#define dark_horse_animations_poses_119_array_2_ADDRESS 0x033A0Au
#define dark_horse_animations_poses_119_array_4_ADDRESS 0x033A0Cu
#define dark_horse_animations_poses_119_array_6_ADDRESS 0x033A0Eu
#define dark_horse_animations_poses_120_ADDRESS 0x033A12u
#define dark_horse_animations_poses_120_array_2_ADDRESS 0x033A30u
#define dark_horse_animations_poses_120_array_4_ADDRESS 0x033A32u
#define dark_horse_animations_poses_120_array_6_ADDRESS 0x033A34u
#define dark_horse_animations_poses_121_ADDRESS 0x033A38u
#define dark_horse_animations_poses_121_array_2_ADDRESS 0x033A56u
#define dark_horse_animations_poses_121_array_4_ADDRESS 0x033A58u
#define dark_horse_animations_poses_121_array_6_ADDRESS 0x033A5Au
#define dark_horse_animations_poses_122_ADDRESS 0x033A5Eu
#define dark_horse_animations_poses_122_array_4_ADDRESS 0x033A7Cu
#define dark_horse_animations_poses_122_array_6_ADDRESS 0x033A7Eu
#define dark_horse_animations_poses_123_ADDRESS 0x033A82u
#define dark_horse_animations_poses_123_array_2_ADDRESS 0x033AA0u
#define dark_horse_animations_poses_123_array_4_ADDRESS 0x033AA2u
#define dark_horse_animations_poses_123_array_6_ADDRESS 0x033AA4u
#define dark_horse_animations_poses_124_ADDRESS 0x033AA8u
#define dark_horse_animations_poses_124_array_4_ADDRESS 0x033AC6u
#define dark_horse_animations_poses_124_array_6_ADDRESS 0x033AC8u
#define dark_horse_animations_poses_125_ADDRESS 0x033ACCu
#define dark_horse_animations_poses_125_array_2_ADDRESS 0x033AEAu
#define dark_horse_animations_poses_125_array_4_ADDRESS 0x033AECu
#define dark_horse_animations_poses_125_array_6_ADDRESS 0x033AEEu
#define dark_horse_animations_poses_126_ADDRESS 0x033AF2u
#define dark_horse_animations_poses_126_array_2_ADDRESS 0x033B10u
#define dark_horse_animations_poses_126_array_4_ADDRESS 0x033B12u
#define dark_horse_animations_poses_126_array_6_ADDRESS 0x033B14u
#define dark_horse_animations_poses_127_ADDRESS 0x033B18u
#define dark_horse_animations_poses_127_array_0_ADDRESS 0x033B36u
#define pose_array_033b37_ADDRESS 0x033B37u
#define dark_horse_animations_poses_127_array_2_ADDRESS 0x033B38u
#define dark_horse_animations_poses_127_array_4_ADDRESS 0x033B3Au
#define dark_horse_animations_poses_127_array_6_ADDRESS 0x033B3Cu
#define dark_horse_animations_poses_128_ADDRESS 0x033B40u
#define dark_horse_animations_poses_128_array_2_ADDRESS 0x033B5Eu
#define dark_horse_animations_poses_128_array_4_ADDRESS 0x033B60u
#define dark_horse_animations_poses_128_array_6_ADDRESS 0x033B62u
#define dark_horse_animations_poses_129_ADDRESS 0x033B66u
#define dark_horse_animations_poses_129_array_4_ADDRESS 0x033B84u
#define dark_horse_animations_poses_129_array_6_ADDRESS 0x033B86u
#define dark_horse_animations_poses_130_ADDRESS 0x033B8Au
#define dark_horse_animations_poses_130_array_4_ADDRESS 0x033BA8u
#define dark_horse_animations_poses_130_array_6_ADDRESS 0x033BAAu
#define dark_horse_animations_poses_131_ADDRESS 0x033BAEu
#define dark_horse_animations_poses_131_array_4_ADDRESS 0x033BCCu
#define dark_horse_animations_poses_131_array_6_ADDRESS 0x033BCEu
#define dark_horse_animations_poses_132_ADDRESS 0x033BD2u
#define dark_horse_animations_poses_132_array_4_ADDRESS 0x033BF0u
#define dark_horse_animations_poses_132_array_6_ADDRESS 0x033BF2u
#define dark_horse_animations_poses_133_ADDRESS 0x033BF6u
#define dark_horse_animations_poses_133_array_4_ADDRESS 0x033C14u
#define dark_horse_animations_poses_133_array_6_ADDRESS 0x033C16u
#define dark_horse_animations_poses_134_ADDRESS 0x033C1Au
#define dark_horse_animations_poses_134_array_4_ADDRESS 0x033C38u
#define dark_horse_animations_poses_134_array_6_ADDRESS 0x033C3Au
#define dark_horse_animations_poses_135_ADDRESS 0x033C3Eu
#define dark_horse_animations_poses_135_array_4_ADDRESS 0x033C5Cu
#define dark_horse_animations_poses_135_array_6_ADDRESS 0x033C5Eu
#define dark_horse_animations_poses_136_ADDRESS 0x033C62u
#define dark_horse_animations_poses_136_array_4_ADDRESS 0x033C80u
#define dark_horse_animations_poses_136_array_6_ADDRESS 0x033C82u
#define dark_horse_animations_poses_137_ADDRESS 0x033C86u
#define dark_horse_animations_poses_137_array_2_ADDRESS 0x033CA4u
#define dark_horse_animations_poses_137_array_4_ADDRESS 0x033CA6u
#define dark_horse_animations_poses_137_array_6_ADDRESS 0x033CA8u
#define dark_horse_animations_poses_138_ADDRESS 0x033CACu
#define dark_horse_animations_poses_138_array_4_ADDRESS 0x033CCAu
#define dark_horse_animations_poses_138_array_6_ADDRESS 0x033CCCu
#define dark_horse_animations_poses_139_ADDRESS 0x033CD0u
#define dark_horse_animations_poses_139_array_2_ADDRESS 0x033CEEu
#define dark_horse_animations_poses_139_array_4_ADDRESS 0x033CF0u
#define dark_horse_animations_poses_139_array_6_ADDRESS 0x033CF2u
#define dark_horse_animations_poses_140_ADDRESS 0x033CF6u
#define dark_horse_animations_poses_140_array_2_ADDRESS 0x033D14u
#define dark_horse_animations_poses_140_array_4_ADDRESS 0x033D16u
#define dark_horse_animations_poses_140_array_6_ADDRESS 0x033D18u
#define dark_horse_animations_poses_141_ADDRESS 0x033D1Cu
#define dark_horse_animations_poses_141_array_2_ADDRESS 0x033D3Au
#define dark_horse_animations_poses_141_array_4_ADDRESS 0x033D3Cu
#define dark_horse_animations_poses_141_array_6_ADDRESS 0x033D3Eu
#define dark_horse_animations_poses_142_ADDRESS 0x033D42u
#define dark_horse_animations_poses_142_array_4_ADDRESS 0x033D60u
#define dark_horse_animations_poses_142_array_6_ADDRESS 0x033D62u
#define dark_horse_animations_poses_143_ADDRESS 0x033D66u
#define dark_horse_animations_poses_143_array_4_ADDRESS 0x033D84u
#define dark_horse_animations_poses_143_array_6_ADDRESS 0x033D86u
#define dark_horse_animations_poses_144_ADDRESS 0x033D8Au
#define dark_horse_animations_poses_144_array_4_ADDRESS 0x033DA8u
#define dark_horse_animations_poses_144_array_6_ADDRESS 0x033DAAu
#define dark_horse_animations_poses_145_ADDRESS 0x033DAEu
#define dark_horse_animations_poses_145_array_2_ADDRESS 0x033DCCu
#define dark_horse_animations_poses_145_array_4_ADDRESS 0x033DCEu
#define dark_horse_animations_poses_145_array_6_ADDRESS 0x033DD0u
#define dark_horse_animations_poses_146_ADDRESS 0x033DD4u
#define dark_horse_animations_poses_146_array_4_ADDRESS 0x033DF2u
#define dark_horse_animations_poses_146_array_6_ADDRESS 0x033DF4u
#define dark_horse_animations_poses_147_ADDRESS 0x033DF8u
#define dark_horse_animations_poses_147_array_4_ADDRESS 0x033E16u
#define dark_horse_animations_poses_147_array_6_ADDRESS 0x033E18u
#define dark_horse_animations_poses_148_ADDRESS 0x033E1Cu
#define dark_horse_animations_poses_148_array_4_ADDRESS 0x033E3Au
#define dark_horse_animations_poses_148_array_6_ADDRESS 0x033E3Cu
#define dark_horse_animations_poses_149_ADDRESS 0x033E40u
#define dark_horse_animations_poses_149_array_4_ADDRESS 0x033E5Eu
#define dark_horse_animations_poses_149_array_6_ADDRESS 0x033E60u
#define dark_horse_animations_poses_150_ADDRESS 0x033E64u
#define dark_horse_animations_poses_150_array_2_ADDRESS 0x033E82u
#define dark_horse_animations_poses_150_array_4_ADDRESS 0x033E84u
#define dark_horse_animations_poses_150_array_6_ADDRESS 0x033E86u
#define dark_horse_animations_poses_151_ADDRESS 0x033E8Au
#define dark_horse_animations_poses_151_array_4_ADDRESS 0x033EA8u
#define pose_array_033eaa_ADDRESS 0x033EAAu
#define dark_horse_animations_poses_152_ADDRESS 0x033EAEu
#define dark_horse_animations_poses_152_array_2_ADDRESS 0x033ECCu
#define dark_horse_animations_poses_152_array_4_ADDRESS 0x033ECEu
#define dark_horse_animations_poses_152_array_6_ADDRESS 0x033ED0u
#define type_62_animations_ADDRESS 0x033ED4u
#define type_62_first_animation_ADDRESS 0x033ED8u
#define type_62_animations_0_ADDRESS 0x033EDCu
#define type_62_animations_0_stream_ADDRESS 0x033EE0u
#define type_62_animations_poses_ADDRESS 0x033EEAu
#define type_62_animations_poses_0_ADDRESS 0x033EF2u
#define type_62_animations_poses_1_ADDRESS 0x033F00u
#define el_greco_animations_ADDRESS 0x033F0Eu
#define el_greco_first_animation_ADDRESS 0x033F12u
#define el_greco_animations_0_ADDRESS 0x033F3Au
#define el_greco_animations_0_stream_0_ADDRESS 0x033F66u
#define el_greco_animations_0_stream_6_ADDRESS 0x033F6Au
#define el_greco_animations_0_stream_7_ADDRESS 0x033F78u
#define el_greco_animations_0_stream_8_ADDRESS 0x033F86u
#define el_greco_animations_1_ADDRESS 0x033FA4u
#define el_greco_animations_1_stream_6_ADDRESS 0x033FD0u
#define el_greco_animations_1_stream_7_ADDRESS 0x033FD6u
#define el_greco_animations_1_stream_8_ADDRESS 0x033FDCu
#define el_greco_animations_1_stream_9_ADDRESS 0x033FE2u
#define el_greco_animations_1_stream_10_ADDRESS 0x033FE8u
#define el_greco_animations_2_ADDRESS 0x033FEEu
#define el_greco_animations_2_stream_0_ADDRESS 0x03401Au
#define el_greco_animations_2_stream_1_ADDRESS 0x03401Eu
#define el_greco_animations_2_stream_2_ADDRESS 0x034040u
#define el_greco_animations_2_stream_3_ADDRESS 0x03405Au
#define el_greco_animations_2_stream_4_ADDRESS 0x034074u
#define el_greco_animations_2_stream_5_ADDRESS 0x03408Eu
#define el_greco_animations_2_stream_6_ADDRESS 0x0340A8u
#define el_greco_animations_2_stream_7_ADDRESS 0x0340C2u
#define el_greco_animations_2_stream_8_ADDRESS 0x0340DCu
#define el_greco_animations_2_stream_9_ADDRESS 0x0340F6u
#define el_greco_animations_2_stream_10_ADDRESS 0x034110u
#define el_greco_animations_3_ADDRESS 0x03412Au
#define el_greco_animations_3_stream_0_ADDRESS 0x034156u
#define el_greco_animations_3_stream_1_ADDRESS 0x03415Au
#define el_greco_animations_3_stream_2_ADDRESS 0x03417Cu
#define el_greco_animations_3_stream_3_ADDRESS 0x034196u
#define el_greco_animations_3_stream_4_ADDRESS 0x0341B0u
#define el_greco_animations_3_stream_5_ADDRESS 0x0341CAu
#define el_greco_animations_3_stream_6_ADDRESS 0x0341E4u
#define el_greco_animations_3_stream_7_ADDRESS 0x0341FEu
#define el_greco_animations_3_stream_8_ADDRESS 0x034218u
#define el_greco_animations_3_stream_9_ADDRESS 0x034232u
#define el_greco_animations_3_stream_10_ADDRESS 0x03424Cu
#define el_greco_animations_4_ADDRESS 0x034266u
#define el_greco_animations_4_stream_0_ADDRESS 0x034292u
#define el_greco_animations_4_stream_6_ADDRESS 0x0342A6u
#define el_greco_animations_4_stream_7_ADDRESS 0x0342BAu
#define el_greco_animations_4_stream_8_ADDRESS 0x0342CEu
#define el_greco_animations_4_stream_9_ADDRESS 0x0342E2u
#define el_greco_animations_4_stream_10_ADDRESS 0x0342F6u
#define el_greco_animations_5_ADDRESS 0x03430Au
#define el_greco_animations_5_stream_6_ADDRESS 0x034336u
#define el_greco_animations_5_stream_7_ADDRESS 0x034354u
#define el_greco_animations_5_stream_8_ADDRESS 0x034372u
#define el_greco_animations_5_stream_9_ADDRESS 0x034390u
#define el_greco_animations_6_ADDRESS 0x0343BAu
#define el_greco_animations_6_stream_6_ADDRESS 0x0343E6u
#define el_greco_animations_6_stream_7_ADDRESS 0x034404u
#define el_greco_animations_6_stream_8_ADDRESS 0x034422u
#define el_greco_animations_6_stream_9_ADDRESS 0x034440u
#define el_greco_animations_7_ADDRESS 0x03445Eu
#define el_greco_animations_7_stream_ADDRESS 0x034462u
#define el_greco_animations_8_ADDRESS 0x034474u
#define el_greco_animations_8_stream_ADDRESS 0x034478u
#define el_greco_animations_9_ADDRESS 0x034486u
#define el_greco_animations_9_stream_ADDRESS 0x03448Au
#define el_greco_animations_poses_ADDRESS 0x034494u
#define el_greco_animations_poses_0_ADDRESS 0x0347ACu
#define el_greco_animations_poses_1_ADDRESS 0x0347BAu
#define el_greco_animations_poses_2_ADDRESS 0x0347C8u
#define el_greco_animations_poses_3_ADDRESS 0x0347D6u
#define el_greco_animations_poses_4_ADDRESS 0x0347E4u
#define el_greco_animations_poses_5_ADDRESS 0x0347F2u
#define el_greco_animations_poses_6_ADDRESS 0x034800u
#define el_greco_animations_poses_7_ADDRESS 0x03480Eu
#define el_greco_animations_poses_8_ADDRESS 0x03481Cu
#define el_greco_animations_poses_9_ADDRESS 0x03482Au
#define el_greco_animations_poses_10_ADDRESS 0x034838u
#define el_greco_animations_poses_11_ADDRESS 0x034846u
#define el_greco_animations_poses_12_ADDRESS 0x034854u
#define el_greco_animations_poses_13_ADDRESS 0x034862u
#define el_greco_animations_poses_14_ADDRESS 0x034870u
#define el_greco_animations_poses_15_ADDRESS 0x03487Eu
#define el_greco_animations_poses_16_ADDRESS 0x03488Cu
#define el_greco_animations_poses_17_ADDRESS 0x03489Au
#define el_greco_animations_poses_18_ADDRESS 0x0348A8u
#define el_greco_animations_poses_19_ADDRESS 0x0348B6u
#define el_greco_animations_poses_20_ADDRESS 0x0348C4u
#define el_greco_animations_poses_21_ADDRESS 0x0348D2u
#define el_greco_animations_poses_22_ADDRESS 0x0348E0u
#define el_greco_animations_poses_23_ADDRESS 0x0348EEu
#define el_greco_animations_poses_24_ADDRESS 0x0348FCu
#define el_greco_animations_poses_25_ADDRESS 0x03490Au
#define el_greco_animations_poses_26_ADDRESS 0x034918u
#define el_greco_animations_poses_27_ADDRESS 0x034926u
#define el_greco_animations_poses_28_ADDRESS 0x034934u
#define el_greco_animations_poses_29_ADDRESS 0x034942u
#define el_greco_animations_poses_30_ADDRESS 0x034950u
#define el_greco_animations_poses_31_ADDRESS 0x03495Eu
#define el_greco_animations_poses_32_ADDRESS 0x03496Cu
#define el_greco_animations_poses_33_ADDRESS 0x03497Au
#define el_greco_animations_poses_34_ADDRESS 0x034988u
#define el_greco_animations_poses_35_ADDRESS 0x034996u
#define el_greco_animations_poses_36_ADDRESS 0x0349A4u
#define el_greco_animations_poses_37_ADDRESS 0x0349B2u
#define el_greco_animations_poses_38_ADDRESS 0x0349C0u
#define el_greco_animations_poses_39_ADDRESS 0x0349CEu
#define el_greco_animations_poses_40_ADDRESS 0x0349DCu
#define el_greco_animations_poses_41_ADDRESS 0x0349EAu
#define el_greco_animations_poses_42_ADDRESS 0x0349F8u
#define el_greco_animations_poses_43_ADDRESS 0x034A06u
#define el_greco_animations_poses_44_ADDRESS 0x034A14u
#define el_greco_animations_poses_45_ADDRESS 0x034A22u
#define el_greco_animations_poses_46_ADDRESS 0x034A30u
#define el_greco_animations_poses_47_ADDRESS 0x034A3Eu
#define el_greco_animations_poses_48_ADDRESS 0x034A4Cu
#define el_greco_animations_poses_49_ADDRESS 0x034A5Au
#define el_greco_animations_poses_50_ADDRESS 0x034A68u
#define el_greco_animations_poses_51_ADDRESS 0x034A76u
#define el_greco_animations_poses_52_ADDRESS 0x034A84u
#define el_greco_animations_poses_53_ADDRESS 0x034A92u
#define el_greco_animations_poses_54_ADDRESS 0x034AA0u
#define el_greco_animations_poses_55_ADDRESS 0x034AAEu
#define el_greco_animations_poses_56_ADDRESS 0x034ABCu
#define el_greco_animations_poses_57_ADDRESS 0x034ACAu
#define el_greco_animations_poses_58_ADDRESS 0x034AD8u
#define el_greco_animations_poses_59_ADDRESS 0x034AE6u
#define el_greco_animations_poses_60_ADDRESS 0x034AF4u
#define el_greco_animations_poses_61_ADDRESS 0x034B02u
#define el_greco_animations_poses_62_ADDRESS 0x034B10u
#define el_greco_animations_poses_63_ADDRESS 0x034B1Eu
#define el_greco_animations_poses_64_ADDRESS 0x034B2Cu
#define el_greco_animations_poses_65_ADDRESS 0x034B3Au
#define el_greco_animations_poses_66_ADDRESS 0x034B48u
#define el_greco_animations_poses_67_ADDRESS 0x034B56u
#define el_greco_animations_poses_68_ADDRESS 0x034B64u
#define el_greco_animations_poses_69_ADDRESS 0x034B72u
#define el_greco_animations_poses_70_ADDRESS 0x034B80u
#define el_greco_animations_poses_71_ADDRESS 0x034B8Eu
#define el_greco_animations_poses_72_ADDRESS 0x034B9Cu
#define el_greco_animations_poses_73_ADDRESS 0x034BAAu
#define el_greco_animations_poses_74_ADDRESS 0x034BB8u
#define el_greco_animations_poses_75_ADDRESS 0x034BC6u
#define el_greco_animations_poses_76_ADDRESS 0x034BD4u
#define el_greco_animations_poses_77_ADDRESS 0x034BE2u
#define el_greco_animations_poses_78_ADDRESS 0x034BF0u
#define el_greco_animations_poses_79_ADDRESS 0x034BFEu
#define el_greco_animations_poses_80_ADDRESS 0x034C0Cu
#define el_greco_animations_poses_81_ADDRESS 0x034C1Au
#define el_greco_animations_poses_82_ADDRESS 0x034C28u
#define el_greco_animations_poses_83_ADDRESS 0x034C36u
#define el_greco_animations_poses_84_ADDRESS 0x034C44u
#define el_greco_animations_poses_85_ADDRESS 0x034C52u
#define el_greco_animations_poses_86_ADDRESS 0x034C60u
#define el_greco_animations_poses_87_ADDRESS 0x034C6Eu
#define el_greco_animations_poses_88_ADDRESS 0x034C7Cu
#define el_greco_animations_poses_89_ADDRESS 0x034C8Au
#define el_greco_animations_poses_90_ADDRESS 0x034C98u
#define el_greco_animations_poses_91_ADDRESS 0x034CA6u
#define el_greco_animations_poses_92_ADDRESS 0x034CB4u
#define el_greco_animations_poses_93_ADDRESS 0x034CC2u
#define el_greco_animations_poses_94_ADDRESS 0x034CD0u
#define el_greco_animations_poses_95_ADDRESS 0x034CDEu
#define el_greco_animations_poses_96_ADDRESS 0x034CECu
#define el_greco_animations_poses_97_ADDRESS 0x034CFAu
#define el_greco_animations_poses_98_ADDRESS 0x034D08u
#define el_greco_animations_poses_99_ADDRESS 0x034D16u
#define el_greco_animations_poses_100_ADDRESS 0x034D24u
#define el_greco_animations_poses_101_ADDRESS 0x034D32u
#define el_greco_animations_poses_102_ADDRESS 0x034D40u
#define el_greco_animations_poses_103_ADDRESS 0x034D4Eu
#define el_greco_animations_poses_104_ADDRESS 0x034D5Cu
#define el_greco_animations_poses_105_ADDRESS 0x034D6Au
#define el_greco_animations_poses_106_ADDRESS 0x034D78u
#define el_greco_animations_poses_107_ADDRESS 0x034D86u
#define el_greco_animations_poses_108_ADDRESS 0x034D94u
#define el_greco_animations_poses_109_ADDRESS 0x034DA2u
#define el_greco_animations_poses_110_ADDRESS 0x034DB0u
#define el_greco_animations_poses_111_ADDRESS 0x034DBEu
#define el_greco_animations_poses_112_ADDRESS 0x034DCCu
#define el_greco_animations_poses_113_ADDRESS 0x034DDAu
#define el_greco_animations_poses_114_ADDRESS 0x034DE8u
#define el_greco_animations_poses_115_ADDRESS 0x034DF6u
#define el_greco_animations_poses_116_ADDRESS 0x034E04u
#define el_greco_animations_poses_117_ADDRESS 0x034E12u
#define el_greco_animations_poses_118_ADDRESS 0x034E20u
#define el_greco_animations_poses_119_ADDRESS 0x034E2Eu
#define el_greco_animations_poses_120_ADDRESS 0x034E3Cu
#define el_greco_animations_poses_121_ADDRESS 0x034E4Au
#define el_greco_animations_poses_122_ADDRESS 0x034E58u
#define el_greco_animations_poses_123_ADDRESS 0x034E66u
#define el_greco_animations_poses_124_ADDRESS 0x034E74u
#define el_greco_animations_poses_125_ADDRESS 0x034E82u
#define el_greco_animations_poses_126_ADDRESS 0x034E90u
#define el_greco_animations_poses_127_ADDRESS 0x034E9Eu
#define el_greco_animations_poses_128_ADDRESS 0x034EACu
#define el_greco_animations_poses_129_ADDRESS 0x034EBAu
#define el_greco_animations_poses_130_ADDRESS 0x034EC8u
#define el_greco_animations_poses_131_ADDRESS 0x034ED6u
#define el_greco_animations_poses_132_ADDRESS 0x034EE4u
#define el_greco_animations_poses_133_ADDRESS 0x034EF2u
#define el_greco_animations_poses_134_ADDRESS 0x034F00u
#define el_greco_animations_poses_135_ADDRESS 0x034F0Eu
#define el_greco_animations_poses_136_ADDRESS 0x034F1Cu
#define el_greco_animations_poses_137_ADDRESS 0x034F2Au
#define el_greco_animations_poses_138_ADDRESS 0x034F38u
#define el_greco_animations_poses_139_ADDRESS 0x034F46u
#define el_greco_animations_poses_140_ADDRESS 0x034F54u
#define el_greco_animations_poses_141_ADDRESS 0x034F62u
#define el_greco_animations_poses_142_ADDRESS 0x034F70u
#define el_greco_animations_poses_143_ADDRESS 0x034F7Eu
#define el_greco_animations_poses_144_ADDRESS 0x034F8Cu
#define el_greco_animations_poses_145_ADDRESS 0x034F9Au
#define el_greco_animations_poses_146_ADDRESS 0x034FA8u
#define el_greco_animations_poses_147_ADDRESS 0x034FB6u
#define el_greco_animations_poses_148_ADDRESS 0x034FC4u
#define el_greco_animations_poses_149_ADDRESS 0x034FD2u
#define el_greco_animations_poses_150_ADDRESS 0x034FE0u
#define el_greco_animations_poses_151_ADDRESS 0x034FEEu
#define el_greco_animations_poses_152_ADDRESS 0x034FFCu
#define el_greco_animations_poses_153_ADDRESS 0x03500Au
#define el_greco_animations_poses_154_ADDRESS 0x035018u
#define el_greco_animations_poses_155_ADDRESS 0x035026u
#define el_greco_animations_poses_156_ADDRESS 0x035034u
#define el_greco_animations_poses_157_ADDRESS 0x035042u
#define el_greco_animations_poses_158_ADDRESS 0x035050u
#define el_greco_animations_poses_159_ADDRESS 0x03505Eu
#define el_greco_animations_poses_160_ADDRESS 0x03506Cu
#define el_greco_animations_poses_161_ADDRESS 0x03507Au
#define el_greco_animations_poses_162_ADDRESS 0x035088u
#define el_greco_animations_poses_163_ADDRESS 0x035096u
#define el_greco_animations_poses_164_ADDRESS 0x0350A4u
#define el_greco_animations_poses_165_ADDRESS 0x0350B2u
#define el_greco_animations_poses_166_ADDRESS 0x0350C0u
#define el_greco_animations_poses_167_ADDRESS 0x0350CEu
#define el_greco_animations_poses_168_ADDRESS 0x0350DCu
#define el_greco_animations_poses_169_ADDRESS 0x0350EAu
#define el_greco_animations_poses_170_ADDRESS 0x0350F8u
#define el_greco_animations_poses_171_ADDRESS 0x035106u
#define el_greco_animations_poses_172_ADDRESS 0x035114u
#define el_greco_animations_poses_173_ADDRESS 0x035122u
#define el_greco_animations_poses_174_ADDRESS 0x035130u
#define el_greco_animations_poses_175_ADDRESS 0x03513Eu
#define el_greco_animations_poses_176_ADDRESS 0x03514Cu
#define el_greco_animations_poses_177_ADDRESS 0x03515Au
#define el_greco_animations_poses_178_ADDRESS 0x035168u
#define el_greco_animations_poses_179_ADDRESS 0x035176u
#define el_greco_animations_poses_180_ADDRESS 0x035184u
#define el_greco_animations_poses_181_ADDRESS 0x035192u
#define el_greco_animations_poses_182_ADDRESS 0x0351A0u
#define el_greco_animations_poses_183_ADDRESS 0x0351AEu
#define el_greco_animations_poses_184_ADDRESS 0x0351BCu
#define el_greco_animations_poses_185_ADDRESS 0x0351CAu
#define el_greco_animations_poses_186_ADDRESS 0x0351D8u
#define el_greco_animations_poses_187_ADDRESS 0x0351E6u
#define el_greco_animations_poses_188_ADDRESS 0x0351F4u
#define el_greco_animations_poses_189_ADDRESS 0x035202u
#define el_greco_animations_poses_190_ADDRESS 0x035210u
#define el_greco_animations_poses_191_ADDRESS 0x03521Eu
#define el_greco_animations_poses_192_ADDRESS 0x03522Cu
#define el_greco_animations_poses_193_ADDRESS 0x03523Au
#define el_greco_animations_poses_194_ADDRESS 0x035248u
#define el_greco_animations_poses_195_ADDRESS 0x035256u
#define el_greco_animations_poses_196_ADDRESS 0x035264u
#define el_greco_animations_poses_197_ADDRESS 0x035272u
#define type_48_animations_ADDRESS 0x035280u
#define type_48_first_animation_ADDRESS 0x035284u
#define type_48_animations_0_ADDRESS 0x035320u
#define type_48_animations_0_stream_0_ADDRESS 0x035330u
#define type_48_animations_0_stream_1_ADDRESS 0x035334u
#define type_48_animations_0_stream_2_ADDRESS 0x035338u
#define type_48_animations_1_ADDRESS 0x035342u
#define type_48_animations_1_stream_0_ADDRESS 0x035352u
#define type_48_animations_1_stream_1_ADDRESS 0x035364u
#define type_48_animations_2_ADDRESS 0x035376u
#define type_48_animations_2_stream_2_ADDRESS 0x035386u
#define type_48_animations_2_stream_2_call_goto_1_ADDRESS 0x035392u
#define type_48_animations_5_ADDRESS 0x0353A8u
#define type_48_animations_5_stream_0_ADDRESS 0x0353B8u
#define type_48_animations_5_stream_1_ADDRESS 0x0353C0u
#define type_48_animations_7_ADDRESS 0x0353C4u
#define type_48_animations_7_stream_0_ADDRESS 0x0353D4u
#define type_48_animations_7_stream_1_ADDRESS 0x0353D8u
#define type_48_animations_10_ADDRESS 0x0353DCu
#define type_48_animations_10_stream_0_ADDRESS 0x0353ECu
#define type_48_animations_10_stream_1_ADDRESS 0x0353F0u
#define type_48_animations_12_ADDRESS 0x0353F4u
#define type_48_animations_12_stream_0_ADDRESS 0x035404u
#define type_48_animations_12_stream_1_ADDRESS 0x035416u
#define type_48_animations_13_ADDRESS 0x035428u
#define type_48_animations_13_stream_0_ADDRESS 0x035438u
#define type_48_animations_13_stream_1_ADDRESS 0x03544Au
#define type_48_animations_14_ADDRESS 0x03545Cu
#define type_48_animations_14_stream_0_ADDRESS 0x03546Cu
#define type_48_animations_14_stream_1_ADDRESS 0x035472u
#define type_48_animations_15_ADDRESS 0x035476u
#define type_48_animations_15_stream_2_ADDRESS 0x035486u
#define type_48_animations_16_ADDRESS 0x0354AAu
#define type_48_animations_16_stream_0_ADDRESS 0x0354BAu
#define type_48_animations_16_stream_1_ADDRESS 0x0354DEu
#define type_48_animations_22_ADDRESS 0x0354F4u
#define type_48_animations_22_stream_2_ADDRESS 0x035504u
#define type_48_animations_22_stream_2_call_goto_1_ADDRESS 0x035510u
#define type_48_animations_24_ADDRESS 0x035552u
#define type_48_animations_24_stream_0_ADDRESS 0x035562u
#define type_48_animations_25_stream_0_ADDRESS 0x03556Eu
#define type_48_animations_24_stream_1_ADDRESS 0x035574u
#define type_48_animations_25_stream_1_ADDRESS 0x035580u
#define type_48_animations_24_stream_2_ADDRESS 0x035586u
#define type_48_animations_25_stream_2_ADDRESS 0x035596u
#define type_48_animations_24_stream_3_ADDRESS 0x03559Cu
#define type_48_animations_25_stream_3_ADDRESS 0x0355AAu
#define type_48_animations_25_ADDRESS 0x0355B0u
#define type_48_animations_25_stream_4_ADDRESS 0x0355E0u
#define type_48_animations_28_stream_0_ADDRESS 0x0355ECu
#define type_48_animations_25_stream_5_ADDRESS 0x0355F2u
#define type_48_animations_28_stream_1_ADDRESS 0x0355FEu
#define type_48_animations_25_stream_6_ADDRESS 0x035604u
#define type_48_animations_28_stream_2_ADDRESS 0x035614u
#define type_48_animations_25_stream_7_ADDRESS 0x03561Au
#define type_48_animations_28_stream_3_ADDRESS 0x035628u
#define type_48_animations_28_ADDRESS 0x03562Eu
#define type_48_animations_28_stream_4_ADDRESS 0x03565Eu
#define type_48_animations_31_stream_0_ADDRESS 0x03566Au
#define type_48_animations_28_stream_5_ADDRESS 0x035670u
#define type_48_animations_31_stream_1_ADDRESS 0x03567Cu
#define type_48_animations_28_stream_6_ADDRESS 0x035682u
#define type_48_animations_31_stream_2_ADDRESS 0x035692u
#define type_48_animations_28_stream_7_ADDRESS 0x035698u
#define type_48_animations_31_stream_3_ADDRESS 0x0356A6u
#define type_48_animations_31_ADDRESS 0x0356ACu
#define type_48_animations_31_stream_4_ADDRESS 0x0356DCu
#define type_48_animations_31_stream_5_ADDRESS 0x0356EEu
#define type_48_animations_33_ADDRESS 0x035700u
#define type_48_animations_33_stream_0_ADDRESS 0x035710u
#define type_48_animations_33_stream_1_ADDRESS 0x035718u
#define type_48_animations_33_stream_2_ADDRESS 0x035720u
#define type_48_animations_34_ADDRESS 0x035746u
#define type_48_animations_34_stream_0_ADDRESS 0x035756u
#define type_48_animations_34_stream_0_call_goto_1_ADDRESS 0x035762u
#define type_48_animations_34_stream_1_ADDRESS 0x035792u
#define type_48_animations_34_stream_2_ADDRESS 0x0357BEu
#define type_48_animations_37_ADDRESS 0x0357E2u
#define type_48_animations_37_stream_0_ADDRESS 0x0357F2u
#define type_48_animations_37_stream_1_ADDRESS 0x0357FAu
#define type_48_animations_poses_ADDRESS 0x035802u
#define type_48_animations_poses_0_ADDRESS 0x035A42u
#define type_48_animations_poses_1_ADDRESS 0x035A50u
#define type_48_animations_poses_2_ADDRESS 0x035A6Au
#define type_48_animations_poses_3_ADDRESS 0x035A84u
#define type_48_animations_poses_4_ADDRESS 0x035A9Eu
#define type_48_animations_poses_5_ADDRESS 0x035AB8u
#define type_48_animations_poses_6_ADDRESS 0x035AD2u
#define type_48_animations_poses_7_ADDRESS 0x035AECu
#define type_48_animations_poses_8_ADDRESS 0x035B06u
#define type_48_animations_poses_9_ADDRESS 0x035B20u
#define type_48_animations_poses_10_ADDRESS 0x035B3Au
#define type_48_animations_poses_11_ADDRESS 0x035B54u
#define type_48_animations_poses_12_ADDRESS 0x035B6Eu
#define type_48_animations_poses_13_ADDRESS 0x035B88u
#define type_48_animations_poses_14_ADDRESS 0x035BA2u
#define type_48_animations_poses_15_ADDRESS 0x035BBCu
#define type_48_animations_poses_16_ADDRESS 0x035BD6u
#define type_48_animations_poses_17_ADDRESS 0x035BF0u
#define type_48_animations_poses_18_ADDRESS 0x035C0Au
#define type_48_animations_poses_19_ADDRESS 0x035C24u
#define type_48_animations_poses_20_ADDRESS 0x035C3Eu
#define type_48_animations_poses_21_ADDRESS 0x035C58u
#define type_48_animations_poses_22_ADDRESS 0x035C72u
#define type_48_animations_poses_23_ADDRESS 0x035C8Cu
#define type_48_animations_poses_24_ADDRESS 0x035CA6u
#define type_48_animations_poses_25_ADDRESS 0x035CC0u
#define type_48_animations_poses_26_ADDRESS 0x035CDAu
#define type_48_animations_poses_27_ADDRESS 0x035CF4u
#define type_48_animations_poses_28_ADDRESS 0x035D0Eu
#define type_48_animations_poses_29_ADDRESS 0x035D28u
#define type_48_animations_poses_30_ADDRESS 0x035D42u
#define type_48_animations_poses_31_ADDRESS 0x035D5Cu
#define type_48_animations_poses_32_ADDRESS 0x035D76u
#define type_48_animations_poses_33_ADDRESS 0x035D90u
#define type_48_animations_poses_34_ADDRESS 0x035DAAu
#define type_48_animations_poses_35_ADDRESS 0x035DC4u
#define type_48_animations_poses_35_array_0_ADDRESS 0x035DE2u
#define type_48_animations_poses_35_array_1_ADDRESS 0x035DF2u
#define type_48_animations_poses_35_array_2_ADDRESS 0x035E02u
#define type_48_animations_poses_35_array_4_ADDRESS 0x035E22u
#define type_48_animations_poses_36_ADDRESS 0x035E42u
#define type_48_animations_poses_36_array_2_ADDRESS 0x035E60u
#define type_48_animations_poses_37_ADDRESS 0x035E80u
#define type_48_animations_poses_37_array_2_ADDRESS 0x035E9Eu
#define type_48_animations_poses_38_ADDRESS 0x035EBEu
#define type_48_animations_poses_38_array_4_ADDRESS 0x035EDCu
#define type_48_animations_poses_39_ADDRESS 0x035EFCu
#define type_48_animations_poses_40_ADDRESS 0x035F1Au
#define type_48_animations_poses_41_ADDRESS 0x035F38u
#define type_48_animations_poses_42_ADDRESS 0x035F52u
#define type_48_animations_poses_43_ADDRESS 0x035F6Cu
#define type_48_animations_poses_44_ADDRESS 0x035F86u
#define type_48_animations_poses_45_ADDRESS 0x035FA0u
#define type_48_animations_poses_46_ADDRESS 0x035FBAu
#define type_48_animations_poses_47_ADDRESS 0x035FD4u
#define type_48_animations_poses_48_ADDRESS 0x035FEEu
#define type_48_animations_poses_49_ADDRESS 0x036008u
#define type_48_animations_poses_50_ADDRESS 0x036022u
#define type_48_animations_poses_51_ADDRESS 0x03603Cu
#define type_48_animations_poses_52_ADDRESS 0x036056u
#define type_48_animations_poses_53_ADDRESS 0x036070u
#define type_48_animations_poses_54_ADDRESS 0x03608Au
#define type_48_animations_poses_55_ADDRESS 0x0360A4u
#define type_48_animations_poses_56_ADDRESS 0x0360BEu
#define type_48_animations_poses_57_ADDRESS 0x0360D8u
#define type_48_animations_poses_57_array_0_ADDRESS 0x0360F6u
#define type_48_animations_poses_57_array_1_ADDRESS 0x036106u
#define type_48_animations_poses_57_array_2_ADDRESS 0x036116u
#define type_48_animations_poses_57_array_4_ADDRESS 0x036136u
#define type_48_animations_poses_35_array_3_ADDRESS 0x036156u
#define type_48_animations_poses_35_array_5_ADDRESS 0x036166u
#define type_48_animations_poses_35_array_6_ADDRESS 0x036176u
#define type_48_animations_poses_58_ADDRESS 0x0361B6u
#define type_48_animations_poses_58_array_2_ADDRESS 0x0361D4u
#define type_48_animations_poses_59_ADDRESS 0x0361F4u
#define type_48_animations_poses_60_ADDRESS 0x03620Eu
#define type_48_animations_poses_61_ADDRESS 0x036228u
#define type_48_animations_poses_62_ADDRESS 0x036242u
#define type_48_animations_poses_63_ADDRESS 0x03625Cu
#define type_48_animations_poses_64_ADDRESS 0x036276u
#define type_48_animations_poses_64_array_0_ADDRESS 0x036294u
#define type_48_animations_poses_64_array_2_ADDRESS 0x0362A4u
#define type_48_animations_poses_64_array_4_ADDRESS 0x0362C4u
#define type_48_animations_poses_65_ADDRESS 0x0362E4u
#define type_48_animations_poses_65_array_0_ADDRESS 0x036302u
#define type_48_animations_poses_65_array_2_ADDRESS 0x036312u
#define type_48_animations_poses_65_array_4_ADDRESS 0x036332u
#define type_48_animations_poses_66_ADDRESS 0x036352u
#define type_48_animations_poses_66_array_0_ADDRESS 0x036370u
#define type_48_animations_poses_66_array_2_ADDRESS 0x036380u
#define type_48_animations_poses_66_array_4_ADDRESS 0x0363A0u
#define type_48_animations_poses_67_ADDRESS 0x0363C0u
#define type_48_animations_poses_67_array_0_ADDRESS 0x0363DEu
#define type_48_animations_poses_67_array_2_ADDRESS 0x0363EEu
#define type_48_animations_poses_67_array_4_ADDRESS 0x03640Eu
#define type_48_animations_poses_68_ADDRESS 0x03642Eu
#define type_48_animations_poses_68_array_0_ADDRESS 0x03644Cu
#define type_48_animations_poses_68_array_2_ADDRESS 0x03645Cu
#define type_48_animations_poses_68_array_4_ADDRESS 0x03647Cu
#define type_48_animations_poses_69_ADDRESS 0x03649Cu
#define type_48_animations_poses_69_array_0_ADDRESS 0x0364BAu
#define type_48_animations_poses_69_array_2_ADDRESS 0x0364CAu
#define type_48_animations_poses_69_array_4_ADDRESS 0x0364EAu
#define type_48_animations_poses_70_ADDRESS 0x03650Au
#define type_48_animations_poses_70_array_0_ADDRESS 0x036528u
#define type_48_animations_poses_70_array_2_ADDRESS 0x036538u
#define type_48_animations_poses_70_array_4_ADDRESS 0x036558u
#define type_48_animations_poses_71_ADDRESS 0x036578u
#define type_48_animations_poses_71_array_0_ADDRESS 0x036596u
#define type_48_animations_poses_71_array_2_ADDRESS 0x0365A6u
#define type_48_animations_poses_71_array_4_ADDRESS 0x0365C6u
#define type_48_animations_poses_72_ADDRESS 0x0365E6u
#define type_48_animations_poses_72_array_0_ADDRESS 0x036604u
#define type_48_animations_poses_72_array_2_ADDRESS 0x036614u
#define type_48_animations_poses_72_array_4_ADDRESS 0x036634u
#define type_48_animations_poses_73_ADDRESS 0x036654u
#define type_48_animations_poses_73_array_0_ADDRESS 0x036672u
#define type_48_animations_poses_73_array_2_ADDRESS 0x036682u
#define type_48_animations_poses_73_array_4_ADDRESS 0x0366A2u
#define type_48_animations_poses_74_ADDRESS 0x0366C2u
#define type_48_animations_poses_74_array_2_ADDRESS 0x0366E0u
#define type_48_animations_poses_74_array_4_ADDRESS 0x036700u
#define type_48_animations_poses_75_ADDRESS 0x036720u
#define type_48_animations_poses_75_array_2_ADDRESS 0x03673Eu
#define type_48_animations_poses_76_ADDRESS 0x03675Eu
#define type_48_animations_poses_77_ADDRESS 0x036778u
#define type_48_animations_poses_78_ADDRESS 0x036792u
#define type_48_animations_poses_79_ADDRESS 0x0367ACu
#define type_48_animations_poses_131_ADDRESS 0x0367C6u
#define type_48_animations_poses_132_ADDRESS 0x0367E0u
#define type_48_animations_poses_133_ADDRESS 0x0367FAu
#define type_48_animations_poses_133_array_4_ADDRESS 0x036818u
#define type_48_animations_poses_134_ADDRESS 0x036838u
#define type_48_animations_poses_135_ADDRESS 0x036856u
#define type_48_animations_poses_136_ADDRESS 0x036874u
#define type_48_animations_poses_137_ADDRESS 0x03688Eu
#define type_48_animations_poses_138_ADDRESS 0x0368A8u
#define type_48_animations_poses_139_ADDRESS 0x0368C2u
#define type_48_animations_poses_140_ADDRESS 0x0368DCu
#define type_48_animations_poses_141_ADDRESS 0x0368F6u
#define type_48_animations_poses_142_ADDRESS 0x036910u
#define type_48_animations_poses_143_ADDRESS 0x03692Au
#define paco_loco_animations_ADDRESS 0x036944u
#define paco_loco_first_animation_ADDRESS 0x036948u
#define paco_loco_animations_0_ADDRESS 0x036968u
#define paco_loco_animations_0_stream_4_ADDRESS 0x036988u
#define paco_loco_animations_0_stream_0_ADDRESS 0x03698Cu
#define paco_loco_animations_0_stream_1_ADDRESS 0x036990u
#define paco_loco_animations_0_stream_2_ADDRESS 0x036998u
#define paco_loco_animations_0_stream_3_ADDRESS 0x0369A0u
#define paco_loco_animations_1_ADDRESS 0x0369BEu
#define paco_loco_animations_1_stream_1_ADDRESS 0x0369DEu
#define paco_loco_animations_1_stream_2_ADDRESS 0x0369F0u
#define paco_loco_animations_1_stream_3_ADDRESS 0x036A12u
#define paco_loco_animations_2_ADDRESS 0x036A24u
#define paco_loco_animations_2_stream_1_ADDRESS 0x036A44u
#define paco_loco_animations_2_stream_2_ADDRESS 0x036A50u
#define paco_loco_animations_2_stream_3_ADDRESS 0x036A5Cu
#define paco_loco_animations_2_stream_4_ADDRESS 0x036A68u
#define paco_loco_animations_3_ADDRESS 0x036A70u
#define paco_loco_animations_3_stream_1_ADDRESS 0x036A8Eu
#define paco_loco_animations_3_stream_2_ADDRESS 0x036A9Au
#define paco_loco_animations_3_stream_3_ADDRESS 0x036AA6u
#define paco_loco_animations_4_ADDRESS 0x036AB2u
#define paco_loco_animations_4_stream_ADDRESS 0x036AC4u
#define paco_loco_animations_5_ADDRESS 0x036AD0u
#define paco_loco_animations_5_stream_0_ADDRESS 0x036AF0u
#define paco_loco_animations_5_stream_1_ADDRESS 0x036B10u
#define paco_loco_animations_5_stream_2_ADDRESS 0x036B2Au
#define paco_loco_animations_5_stream_3_ADDRESS 0x036B44u
#define paco_loco_animations_5_stream_4_ADDRESS 0x036B60u
#define paco_loco_animations_5_stream_5_ADDRESS 0x036B7Cu
#define paco_loco_animations_5_stream_6_ADDRESS 0x036B98u
#define paco_loco_animations_5_stream_7_ADDRESS 0x036BB4u
#define paco_loco_animations_6_ADDRESS 0x036BE6u
#define paco_loco_animations_6_stream_0_ADDRESS 0x036C00u
#define paco_loco_animations_6_stream_1_ADDRESS 0x036C0Cu
#define paco_loco_animations_6_stream_2_ADDRESS 0x036C18u
#define paco_loco_animations_6_stream_3_ADDRESS 0x036C24u
#define paco_loco_animations_6_stream_4_ADDRESS 0x036C30u
#define paco_loco_animations_7_ADDRESS 0x036C3Cu
#define paco_loco_animations_7_stream_0_ADDRESS 0x036C5Cu
#define paco_loco_animations_7_stream_1_ADDRESS 0x036C64u
#define paco_loco_animations_7_stream_2_ADDRESS 0x036C6Cu
#define paco_loco_animations_7_stream_3_ADDRESS 0x036C74u
#define paco_loco_animations_7_stream_4_ADDRESS 0x036C7Cu
#define paco_loco_animations_7_stream_5_ADDRESS 0x036C84u
#define paco_loco_animations_7_stream_6_ADDRESS 0x036C8Cu
#define paco_loco_animations_7_stream_7_ADDRESS 0x036C94u
#define paco_loco_animations_poses_ADDRESS 0x036C9Cu
#define paco_loco_animations_poses_0_ADDRESS 0x036DE8u
#define paco_loco_animations_poses_1_ADDRESS 0x036DF6u
#define paco_loco_animations_poses_2_ADDRESS 0x036E04u
#define paco_loco_animations_poses_3_ADDRESS 0x036E12u
#define paco_loco_animations_poses_4_ADDRESS 0x036E20u
#define paco_loco_animations_poses_5_ADDRESS 0x036E2Eu
#define paco_loco_animations_poses_6_ADDRESS 0x036E3Cu
#define paco_loco_animations_poses_7_ADDRESS 0x036E4Au
#define paco_loco_animations_poses_8_ADDRESS 0x036E58u
#define paco_loco_animations_poses_9_ADDRESS 0x036E66u
#define paco_loco_animations_poses_10_ADDRESS 0x036E74u
#define paco_loco_animations_poses_11_ADDRESS 0x036E82u
#define paco_loco_animations_poses_12_ADDRESS 0x036E90u
#define paco_loco_animations_poses_13_ADDRESS 0x036E9Eu
#define paco_loco_animations_poses_14_ADDRESS 0x036EACu
#define paco_loco_animations_poses_15_ADDRESS 0x036EBAu
#define paco_loco_animations_poses_16_ADDRESS 0x036EC8u
#define paco_loco_animations_poses_17_ADDRESS 0x036ED6u
#define paco_loco_animations_poses_18_ADDRESS 0x036EE4u
#define paco_loco_animations_poses_19_ADDRESS 0x036EF2u
#define paco_loco_animations_poses_20_ADDRESS 0x036F00u
#define paco_loco_animations_poses_21_ADDRESS 0x036F0Eu
#define paco_loco_animations_poses_22_ADDRESS 0x036F1Cu
#define paco_loco_animations_poses_23_ADDRESS 0x036F2Au
#define paco_loco_animations_poses_24_ADDRESS 0x036F38u
#define paco_loco_animations_poses_24_array_0_ADDRESS 0x036F56u
#define paco_loco_animations_poses_24_array_1_ADDRESS 0x036F59u
#define paco_loco_animations_poses_24_array_5_ADDRESS 0x036F5Cu
#define paco_loco_animations_poses_24_array_3_ADDRESS 0x036F5Fu
#define paco_loco_animations_poses_24_array_2_ADDRESS 0x036F62u
#define paco_loco_animations_poses_24_array_4_ADDRESS 0x036F68u
#define paco_loco_animations_poses_24_array_6_ADDRESS 0x036F6Eu
#define paco_loco_animations_poses_25_ADDRESS 0x036F7Au
#define paco_loco_animations_poses_25_array_0_ADDRESS 0x036F98u
#define paco_loco_animations_poses_25_array_2_ADDRESS 0x036F9Cu
#define paco_loco_animations_poses_25_array_4_ADDRESS 0x036FA2u
#define paco_loco_animations_poses_26_ADDRESS 0x036FA8u
#define paco_loco_animations_poses_26_array_0_ADDRESS 0x036FC6u
#define paco_loco_animations_poses_26_array_2_ADDRESS 0x036FCAu
#define paco_loco_animations_poses_26_array_4_ADDRESS 0x036FD0u
#define paco_loco_animations_poses_27_ADDRESS 0x036FD6u
#define paco_loco_animations_poses_27_array_2_ADDRESS 0x036FF4u
#define paco_loco_animations_poses_27_array_4_ADDRESS 0x036FFAu
#define paco_loco_animations_poses_28_ADDRESS 0x037000u
#define paco_loco_animations_poses_28_array_2_ADDRESS 0x03701Eu
#define paco_loco_animations_poses_28_array_4_ADDRESS 0x037024u
#define paco_loco_animations_poses_29_ADDRESS 0x03702Au
#define paco_loco_animations_poses_29_array_2_ADDRESS 0x037048u
#define paco_loco_animations_poses_29_array_4_ADDRESS 0x03704Eu
#define paco_loco_animations_poses_30_ADDRESS 0x037054u
#define paco_loco_animations_poses_30_array_0_ADDRESS 0x037072u
#define paco_loco_animations_poses_30_array_2_ADDRESS 0x037076u
#define paco_loco_animations_poses_30_array_4_ADDRESS 0x03707Cu
#define paco_loco_animations_poses_31_ADDRESS 0x037082u
#define paco_loco_animations_poses_32_ADDRESS 0x037090u
#define paco_loco_animations_poses_33_ADDRESS 0x03709Eu
#define paco_loco_animations_poses_34_ADDRESS 0x0370ACu
#define paco_loco_animations_poses_35_ADDRESS 0x0370BAu
#define paco_loco_animations_poses_36_ADDRESS 0x0370C8u
#define paco_loco_animations_poses_37_ADDRESS 0x0370D6u
#define paco_loco_animations_poses_38_ADDRESS 0x0370E4u
#define paco_loco_animations_poses_39_ADDRESS 0x0370F2u
#define paco_loco_animations_poses_40_ADDRESS 0x037100u
#define paco_loco_animations_poses_41_ADDRESS 0x03710Eu
#define paco_loco_animations_poses_42_ADDRESS 0x03711Cu
#define paco_loco_animations_poses_43_ADDRESS 0x03712Au
#define paco_loco_animations_poses_44_ADDRESS 0x037138u
#define paco_loco_animations_poses_45_ADDRESS 0x037146u
#define paco_loco_animations_poses_46_ADDRESS 0x037154u
#define paco_loco_animations_poses_47_ADDRESS 0x037162u
#define paco_loco_animations_poses_48_ADDRESS 0x037170u
#define paco_loco_animations_poses_49_ADDRESS 0x03717Eu
#define paco_loco_animations_poses_50_ADDRESS 0x03718Cu
#define paco_loco_animations_poses_51_ADDRESS 0x03719Au
#define paco_loco_animations_poses_52_ADDRESS 0x0371A8u
#define paco_loco_animations_poses_53_ADDRESS 0x0371B6u
#define paco_loco_animations_poses_54_ADDRESS 0x0371C4u
#define paco_loco_animations_poses_55_ADDRESS 0x0371D2u
#define paco_loco_animations_poses_56_ADDRESS 0x0371E0u
#define paco_loco_animations_poses_57_ADDRESS 0x0371EEu
#define paco_loco_animations_poses_58_ADDRESS 0x0371FCu
#define paco_loco_animations_poses_59_ADDRESS 0x03720Au
#define paco_loco_animations_poses_60_ADDRESS 0x037218u
#define paco_loco_animations_poses_61_ADDRESS 0x037226u
#define paco_loco_animations_poses_62_ADDRESS 0x037234u
#define paco_loco_animations_poses_63_ADDRESS 0x037242u
#define paco_loco_animations_poses_64_ADDRESS 0x037250u
#define paco_loco_animations_poses_65_ADDRESS 0x03725Eu
#define paco_loco_animations_poses_66_ADDRESS 0x03726Cu
#define paco_loco_animations_poses_67_ADDRESS 0x03727Au
#define paco_loco_animations_poses_67_array_0_ADDRESS 0x037298u
#define paco_loco_animations_poses_67_array_2_ADDRESS 0x03729Au
#define paco_loco_animations_poses_67_array_4_ADDRESS 0x03729Eu
#define paco_loco_animations_poses_68_ADDRESS 0x0372A2u
#define paco_loco_animations_poses_68_array_0_ADDRESS 0x0372C0u
#define paco_loco_animations_poses_68_array_2_ADDRESS 0x0372C2u
#define paco_loco_animations_poses_68_array_4_ADDRESS 0x0372C6u
#define paco_loco_animations_poses_69_ADDRESS 0x0372CAu
#define paco_loco_animations_poses_69_array_0_ADDRESS 0x0372E8u
#define paco_loco_animations_poses_69_array_2_ADDRESS 0x0372EAu
#define paco_loco_animations_poses_69_array_4_ADDRESS 0x0372EEu
#define paco_loco_animations_poses_70_ADDRESS 0x0372F2u
#define paco_loco_animations_poses_71_ADDRESS 0x037300u
#define paco_loco_animations_poses_72_ADDRESS 0x03730Eu
#define paco_loco_animations_poses_73_ADDRESS 0x03731Cu
#define paco_loco_animations_poses_74_ADDRESS 0x03732Au
#define paco_loco_animations_poses_75_ADDRESS 0x037338u
#define paco_loco_animations_poses_76_ADDRESS 0x037346u
#define paco_loco_animations_poses_77_ADDRESS 0x037354u
#define paco_loco_animations_poses_77_array_0_ADDRESS 0x037372u
#define paco_loco_animations_poses_77_array_2_ADDRESS 0x037374u
#define paco_loco_animations_poses_77_array_4_ADDRESS 0x037378u
#define paco_loco_animations_poses_78_ADDRESS 0x03737Cu
#define paco_loco_animations_poses_79_ADDRESS 0x03738Au
#define paco_loco_animations_poses_79_array_4_ADDRESS 0x0373A8u
#define paco_loco_animations_poses_80_ADDRESS 0x0373ACu
#define paco_loco_animations_poses_80_array_4_ADDRESS 0x0373CAu
#define paco_loco_animations_poses_81_ADDRESS 0x0373CEu
#define paco_loco_animations_poses_81_array_4_ADDRESS 0x0373ECu
#define paco_loco_animations_poses_82_ADDRESS 0x0373F0u
#define paco_loco_animations_poses_82_array_4_ADDRESS 0x03740Eu
#define common_animations_type_minus_98_ADDRESS 0x037412u
#define common_type_minus_98_first_animation_ADDRESS 0x037416u
#define common_animations_type_minus_98_0_ADDRESS 0x037492u
#define common_animations_type_minus_98_0_stream_ADDRESS 0x037496u
#define common_animations_type_minus_98_1_ADDRESS 0x0374AEu
#define common_animations_type_minus_98_1_stream_ADDRESS 0x0374B2u
#define common_animations_type_minus_98_2_ADDRESS 0x0374CAu
#define common_animations_type_minus_98_2_stream_ADDRESS 0x0374CEu
#define common_animations_type_minus_98_3_ADDRESS 0x0374D2u
#define common_animations_type_minus_98_3_stream_ADDRESS 0x0374D6u
#define common_animations_type_minus_98_4_ADDRESS 0x0374E8u
#define common_animations_type_minus_98_4_stream_ADDRESS 0x0374ECu
#define common_animations_type_minus_98_5_ADDRESS 0x0374F2u
#define common_animations_type_minus_98_5_stream_ADDRESS 0x0374F6u
#define common_animations_type_minus_98_6_ADDRESS 0x0374FAu
#define common_animations_type_minus_98_6_stream_ADDRESS 0x0374FEu
#define common_animations_type_minus_98_7_ADDRESS 0x037506u
#define common_animations_type_minus_98_7_stream_ADDRESS 0x03750Au
#define common_animations_type_minus_98_8_ADDRESS 0x037520u
#define common_animations_type_minus_98_8_stream_ADDRESS 0x037524u
#define common_animations_type_minus_98_9_ADDRESS 0x03752Au
#define common_animations_type_minus_98_9_stream_ADDRESS 0x03752Eu
#define common_animations_type_minus_98_10_ADDRESS 0x037532u
#define common_animations_type_minus_98_10_stream_ADDRESS 0x037536u
#define common_animations_type_minus_98_11_ADDRESS 0x0375EAu
#define common_animations_type_minus_98_11_stream_ADDRESS 0x0375EEu
#define common_animations_type_minus_98_12_ADDRESS 0x0376A2u
#define common_animations_type_minus_98_12_stream_0_ADDRESS 0x0376B2u
#define common_animations_type_minus_98_12_stream_1_ADDRESS 0x037708u
#define common_animations_type_minus_98_12_stream_2_ADDRESS 0x03771Cu
#define common_animations_type_minus_98_12_stream_3_ADDRESS 0x037730u
#define common_animations_type_minus_98_13_ADDRESS 0x037756u
#define common_animations_type_minus_98_13_stream_0_ADDRESS 0x037762u
#define common_animations_type_minus_98_13_stream_1_ADDRESS 0x037818u
#define common_animations_type_minus_98_14_ADDRESS 0x037822u
#define common_animations_type_minus_98_14_stream_0_ADDRESS 0x03782Eu
#define common_animations_type_minus_98_15_ADDRESS 0x0378E4u
#define common_animations_type_minus_98_15_stream_0_ADDRESS 0x0378F0u
#define common_animations_type_minus_98_16_ADDRESS 0x0378F4u
#define common_animations_type_minus_98_16_stream_ADDRESS 0x0378F8u
#define common_animations_type_minus_98_17_ADDRESS 0x037910u
#define common_animations_type_minus_98_17_stream_ADDRESS 0x037914u
#define common_animations_type_minus_98_18_ADDRESS 0x03792Cu
#define common_animations_type_minus_98_18_stream_ADDRESS 0x037930u
#define common_animations_type_minus_98_19_ADDRESS 0x03793Cu
#define common_animations_type_minus_98_19_stream_ADDRESS 0x037940u
#define common_animations_type_minus_98_20_ADDRESS 0x037954u
#define common_animations_type_minus_98_20_stream_ADDRESS 0x037958u
#define common_animations_type_minus_98_21_ADDRESS 0x037960u
#define common_animations_type_minus_98_21_stream_ADDRESS 0x037964u
#define common_animations_type_minus_98_22_ADDRESS 0x03796Cu
#define common_animations_type_minus_98_22_stream_ADDRESS 0x037970u
#define common_animations_type_minus_98_23_ADDRESS 0x037978u
#define common_animations_type_minus_98_23_stream_ADDRESS 0x03797Cu
#define common_animations_type_minus_98_24_ADDRESS 0x037984u
#define common_animations_type_minus_98_24_stream_ADDRESS 0x037988u
#define common_animations_type_minus_98_25_ADDRESS 0x037990u
#define common_animations_type_minus_98_25_stream_ADDRESS 0x037994u
#define common_animations_type_minus_98_26_ADDRESS 0x0379A8u
#define common_animations_type_minus_98_26_stream_ADDRESS 0x0379ACu
#define common_animations_type_minus_98_27_ADDRESS 0x0379B4u
#define common_animations_type_minus_98_27_stream_ADDRESS 0x0379B8u
#define common_animations_type_minus_98_28_ADDRESS 0x0379C0u
#define common_animations_type_minus_98_28_stream_ADDRESS 0x0379C4u
#define common_animations_type_minus_98_29_ADDRESS 0x0379CCu
#define common_animations_type_minus_98_29_stream_0_ADDRESS 0x0379D8u
#define common_animations_type_minus_98_30_ADDRESS 0x0379E8u
#define common_animations_type_minus_98_30_stream_ADDRESS 0x0379ECu
#define common_animations_type_minus_98_poses_ADDRESS 0x037A04u
#define common_animations_type_minus_98_poses_0_ADDRESS 0x037B5Cu
#define common_animations_type_minus_98_poses_1_ADDRESS 0x037B6Au
#define common_animations_type_minus_98_poses_2_ADDRESS 0x037B78u
#define common_animations_type_minus_98_poses_3_ADDRESS 0x037B86u
#define common_animations_type_minus_98_poses_4_ADDRESS 0x037B94u
#define common_animations_type_minus_98_poses_5_ADDRESS 0x037BA2u
#define common_animations_type_minus_98_poses_6_ADDRESS 0x037BB0u
#define common_animations_type_minus_98_poses_7_ADDRESS 0x037BBEu
#define common_animations_type_minus_98_poses_8_ADDRESS 0x037BCCu
#define common_animations_type_minus_98_poses_9_ADDRESS 0x037BDAu
#define common_animations_type_minus_98_poses_10_ADDRESS 0x037BE8u
#define common_animations_type_minus_98_poses_11_ADDRESS 0x037BF6u
#define common_animations_type_minus_98_poses_12_ADDRESS 0x037C04u
#define common_animations_type_minus_98_poses_13_ADDRESS 0x037C12u
#define common_animations_type_minus_98_poses_14_ADDRESS 0x037C20u
#define common_animations_type_minus_98_poses_15_ADDRESS 0x037C2Eu
#define common_animations_type_minus_98_poses_16_ADDRESS 0x037C3Cu
#define common_animations_type_minus_98_poses_17_ADDRESS 0x037C4Au
#define common_animations_type_minus_98_poses_18_ADDRESS 0x037C58u
#define common_animations_type_minus_98_poses_19_ADDRESS 0x037C66u
#define common_animations_type_minus_98_poses_20_ADDRESS 0x037C74u
#define common_animations_type_minus_98_poses_21_ADDRESS 0x037C82u
#define common_animations_type_minus_98_poses_22_ADDRESS 0x037C90u
#define common_animations_type_minus_98_poses_23_ADDRESS 0x037C9Eu
#define common_animations_type_minus_98_poses_24_ADDRESS 0x037CACu
#define common_animations_type_minus_98_poses_25_ADDRESS 0x037CBAu
#define common_animations_type_minus_98_poses_26_ADDRESS 0x037CC8u
#define common_animations_type_minus_98_poses_27_ADDRESS 0x037CD6u
#define common_animations_type_minus_98_poses_28_ADDRESS 0x037CE4u
#define common_animations_type_minus_98_poses_29_ADDRESS 0x037CF2u
#define common_animations_type_minus_98_poses_30_ADDRESS 0x037D00u
#define common_animations_type_minus_98_poses_31_ADDRESS 0x037D0Eu
#define common_animations_type_minus_98_poses_32_ADDRESS 0x037D1Cu
#define common_animations_type_minus_98_poses_33_ADDRESS 0x037D2Au
#define common_animations_type_minus_98_poses_34_ADDRESS 0x037D38u
#define common_animations_type_minus_98_poses_35_ADDRESS 0x037D46u
#define common_animations_type_minus_98_poses_36_ADDRESS 0x037D54u
#define common_animations_type_minus_98_poses_37_ADDRESS 0x037D62u
#define common_animations_type_minus_98_poses_38_ADDRESS 0x037D70u
#define common_animations_type_minus_98_poses_39_ADDRESS 0x037D7Eu
#define common_animations_type_minus_98_poses_40_ADDRESS 0x037D8Cu
#define common_animations_type_minus_98_poses_41_ADDRESS 0x037D9Au
#define common_animations_type_minus_98_poses_42_ADDRESS 0x037DA8u
#define common_animations_type_minus_98_poses_43_ADDRESS 0x037DB6u
#define common_animations_type_minus_98_poses_44_ADDRESS 0x037DC4u
#define common_animations_type_minus_98_poses_45_ADDRESS 0x037DD2u
#define common_animations_type_minus_98_poses_46_ADDRESS 0x037DE0u
#define common_animations_type_minus_98_poses_47_ADDRESS 0x037DEEu
#define common_animations_type_minus_98_poses_48_ADDRESS 0x037DFCu
#define common_animations_type_minus_98_poses_49_ADDRESS 0x037E0Au
#define common_animations_type_minus_98_poses_50_ADDRESS 0x037E18u
#define common_animations_type_minus_98_poses_51_ADDRESS 0x037E26u
#define common_animations_type_minus_98_poses_52_ADDRESS 0x037E34u
#define common_animations_type_minus_98_poses_53_ADDRESS 0x037E42u
#define common_animations_type_minus_98_poses_54_ADDRESS 0x037E50u
#define common_animations_type_minus_98_poses_55_ADDRESS 0x037E5Eu
#define common_animations_type_minus_98_poses_56_ADDRESS 0x037E6Cu
#define common_animations_type_minus_98_poses_57_ADDRESS 0x037E7Au
#define common_animations_type_minus_98_poses_58_ADDRESS 0x037E88u
#define common_animations_type_minus_98_poses_59_ADDRESS 0x037E96u
#define common_animations_type_minus_98_poses_60_ADDRESS 0x037EA4u
#define common_animations_type_minus_98_poses_61_ADDRESS 0x037EB2u
#define common_animations_type_minus_98_poses_62_ADDRESS 0x037EC0u
#define common_animations_type_minus_98_poses_63_ADDRESS 0x037ECEu
#define common_animations_type_minus_98_poses_64_ADDRESS 0x037EDCu
#define common_animations_type_minus_98_poses_65_ADDRESS 0x037EEAu
#define common_animations_type_minus_98_poses_66_ADDRESS 0x037EF8u
#define common_animations_type_minus_98_poses_67_ADDRESS 0x037F06u
#define common_animations_type_minus_98_poses_68_ADDRESS 0x037F14u
#define common_animations_type_minus_98_poses_69_ADDRESS 0x037F22u
#define common_animations_type_minus_98_poses_70_ADDRESS 0x037F30u
#define common_animations_type_minus_98_poses_71_ADDRESS 0x037F3Eu
#define common_animations_type_minus_98_poses_72_ADDRESS 0x037F4Cu
#define common_animations_type_minus_98_poses_73_ADDRESS 0x037F5Au
#define common_animations_type_minus_98_poses_74_ADDRESS 0x037F68u
#define common_animations_type_minus_98_poses_75_ADDRESS 0x037F76u
#define common_animations_type_minus_98_poses_76_ADDRESS 0x037F84u
#define common_animations_type_minus_98_poses_77_ADDRESS 0x037F92u
#define common_animations_type_minus_98_poses_78_ADDRESS 0x037FA0u
#define common_animations_type_minus_98_poses_79_ADDRESS 0x037FAEu
#define common_animations_type_minus_98_poses_80_ADDRESS 0x037FBCu
#define common_animations_type_minus_98_poses_81_ADDRESS 0x037FCAu
#define common_animations_type_minus_98_poses_82_ADDRESS 0x037FD8u
#define common_animations_type_minus_98_poses_83_ADDRESS 0x037FE6u
#define common_animations_type_minus_98_poses_84_ADDRESS 0x037FF4u
#define common_animations_type_minus_98_poses_85_ADDRESS 0x038002u
#define type_minus_44_animations_ADDRESS 0x038010u
#define type_minus_44_first_animation_ADDRESS 0x038014u
#define type_minus_44_animations_0_ADDRESS 0x038018u
#define type_minus_44_animations_0_stream_0_ADDRESS 0x038020u
#define type_minus_44_animations_0_stream_1_ADDRESS 0x038048u
#define type_minus_44_animations_poses_ADDRESS 0x038064u
#define object_link_0380c0_ADDRESS 0x0380C0u
#define type_minus_44_animations_poses_0_ADDRESS 0x0380C4u
#define type_minus_44_animations_poses_1_ADDRESS 0x0380D2u
#define type_minus_44_animations_poses_2_ADDRESS 0x0380E0u
#define type_minus_44_animations_poses_3_ADDRESS 0x0380EEu
#define type_minus_44_animations_poses_4_ADDRESS 0x0380FCu
#define type_minus_44_animations_poses_5_ADDRESS 0x03810Au
#define type_minus_44_animations_poses_6_ADDRESS 0x038118u
#define type_minus_44_animations_poses_7_ADDRESS 0x038126u
#define type_minus_44_animations_poses_8_ADDRESS 0x038134u
#define type_minus_44_animations_poses_9_ADDRESS 0x038142u
#define type_minus_44_animations_poses_10_ADDRESS 0x038150u
#define type_minus_44_animations_poses_11_ADDRESS 0x03815Eu
#define type_minus_44_animations_poses_12_ADDRESS 0x03816Cu
#define type_minus_44_animations_poses_13_ADDRESS 0x03817Au
#define type_minus_44_animations_poses_14_ADDRESS 0x038188u
#define type_minus_44_animations_poses_15_ADDRESS 0x038196u
#define type_minus_44_animations_poses_16_ADDRESS 0x0381A4u
#define type_minus_44_animations_poses_17_ADDRESS 0x0381B2u
#define type_minus_44_animations_poses_18_ADDRESS 0x0381C0u
#define type_minus_44_animations_poses_19_ADDRESS 0x0381CEu
#define type_minus_44_animations_poses_20_ADDRESS 0x0381DCu
#define type_minus_44_animations_poses_21_ADDRESS 0x0381EAu
#define type_minus_44_animations_poses_22_ADDRESS 0x0381F8u
#define common_animations_type_minus_8_ADDRESS 0x038206u
#define common_type_minus_8_first_animation_ADDRESS 0x03820Au
#define common_animations_type_minus_8_0_ADDRESS 0x038282u
#define common_animations_type_minus_8_0_stream_ADDRESS 0x038286u
#define common_animations_type_minus_8_1_ADDRESS 0x0382A4u
#define common_animations_type_minus_8_1_stream_0_ADDRESS 0x0382B0u
#define common_animations_type_minus_8_1_stream_1_ADDRESS 0x0382C2u
#define common_animations_type_minus_8_1_stream_2_ADDRESS 0x0382D0u
#define common_animations_type_minus_8_2_ADDRESS 0x0382DEu
#define common_animations_type_minus_8_2_stream_0_ADDRESS 0x0382EAu
#define common_animations_type_minus_8_2_stream_1_ADDRESS 0x038304u
#define common_animations_type_minus_8_2_stream_2_ADDRESS 0x03830Cu
#define common_animations_type_minus_8_3_ADDRESS 0x038312u
#define common_animations_type_minus_8_3_stream_0_ADDRESS 0x03831Eu
#define common_animations_type_minus_8_3_stream_2_ADDRESS 0x038330u
#define common_animations_type_minus_8_4_ADDRESS 0x038334u
#define common_animations_type_minus_8_4_stream_0_ADDRESS 0x038340u
#define common_animations_type_minus_8_4_stream_2_ADDRESS 0x038346u
#define common_animations_type_minus_8_5_ADDRESS 0x038352u
#define common_animations_type_minus_8_5_stream_0_ADDRESS 0x03835Eu
#define common_animations_type_minus_8_5_stream_1_ADDRESS 0x038376u
#define common_animations_type_minus_8_5_stream_2_ADDRESS 0x03837Cu
#define common_animations_type_minus_8_6_ADDRESS 0x038394u
#define common_animations_type_minus_8_6_stream_0_ADDRESS 0x0383A0u
#define common_animations_type_minus_8_6_stream_2_ADDRESS 0x0383C0u
#define common_animations_type_minus_8_7_ADDRESS 0x0383E0u
#define common_animations_type_minus_8_7_stream_0_ADDRESS 0x0383E8u
#define common_animations_type_minus_8_7_stream_1_ADDRESS 0x0383FAu
#define common_animations_type_minus_8_8_ADDRESS 0x038408u
#define common_animations_type_minus_8_8_stream_10_ADDRESS 0x03843Cu
#define common_animations_type_minus_8_8_stream_11_ADDRESS 0x03845Au
#define common_animations_type_minus_8_8_stream_12_ADDRESS 0x03847Au
#define common_animations_type_minus_8_14_ADDRESS 0x03849Cu
#define common_animations_type_minus_8_14_stream_0_ADDRESS 0x0384A8u
#define common_animations_type_minus_8_14_stream_1_ADDRESS 0x0384BCu
#define common_animations_type_minus_8_14_stream_2_ADDRESS 0x0384C4u
#define common_animations_type_minus_8_15_ADDRESS 0x0384DEu
#define common_animations_type_minus_8_15_stream_1_ADDRESS 0x0384EAu
#define common_animations_type_minus_8_16_ADDRESS 0x0384EEu
#define common_animations_type_minus_8_16_stream_0_ADDRESS 0x0384FAu
#define common_animations_type_minus_8_16_stream_1_ADDRESS 0x038512u
#define common_animations_type_minus_8_17_ADDRESS 0x038548u
#define common_animations_type_minus_8_17_stream_0_ADDRESS 0x038554u
#define common_animations_type_minus_8_17_stream_1_ADDRESS 0x038574u
#define common_animations_type_minus_8_17_stream_2_ADDRESS 0x03858Au
#define common_animations_type_minus_8_18_ADDRESS 0x0385A0u
#define common_animations_type_minus_8_18_stream_0_ADDRESS 0x0385ACu
#define common_animations_type_minus_8_19_stream_0_ADDRESS 0x0385C2u
#define common_animations_type_minus_8_18_stream_1_ADDRESS 0x0385CCu
#define common_animations_type_minus_8_18_stream_2_ADDRESS 0x0385D8u
#define common_animations_type_minus_8_19_ADDRESS 0x0385E4u
#define common_animations_type_minus_8_19_stream_1_ADDRESS 0x0385F0u
#define common_animations_type_minus_8_20_ADDRESS 0x0385F6u
#define common_animations_type_minus_8_20_stream_0_ADDRESS 0x038602u
#define common_animations_type_minus_8_20_stream_1_ADDRESS 0x038620u
#define common_animations_type_minus_8_20_stream_2_ADDRESS 0x038636u
#define common_animations_type_minus_8_21_ADDRESS 0x03864Cu
#define common_animations_type_minus_8_21_stream_3_ADDRESS 0x038684u
#define common_animations_type_minus_8_21_stream_4_ADDRESS 0x0386A2u
#define common_animations_type_minus_8_21_stream_5_ADDRESS 0x0386C2u
#define common_animations_type_minus_8_26_ADDRESS 0x0386E4u
#define common_animations_type_minus_8_26_stream_0_ADDRESS 0x0386F0u
#define common_animations_type_minus_8_26_stream_2_ADDRESS 0x038704u
#define common_animations_type_minus_8_27_ADDRESS 0x03871Eu
#define common_animations_type_minus_8_27_stream_0_ADDRESS 0x03872Au
#define common_animations_type_minus_8_27_stream_2_ADDRESS 0x03873Eu
#define common_animations_type_minus_8_28_ADDRESS 0x03874Cu
#define common_animations_type_minus_8_28_stream_2_ADDRESS 0x038758u
#define common_animations_type_minus_8_29_ADDRESS 0x038778u
#define common_animations_type_minus_8_29_stream_0_ADDRESS 0x038780u
#define common_animations_type_minus_8_29_stream_1_ADDRESS 0x03879Cu
#define common_animations_type_minus_8_poses_ADDRESS 0x0387A6u
#define common_animations_type_minus_8_poses_0_ADDRESS 0x0388FAu
#define common_animations_type_minus_8_poses_1_ADDRESS 0x038908u
#define common_animations_type_minus_8_poses_2_ADDRESS 0x038916u
#define common_animations_type_minus_8_poses_3_ADDRESS 0x038924u
#define common_animations_type_minus_8_poses_4_ADDRESS 0x038932u
#define common_animations_type_minus_8_poses_5_ADDRESS 0x038940u
#define common_animations_type_minus_8_poses_6_ADDRESS 0x03894Eu
#define common_animations_type_minus_8_poses_7_ADDRESS 0x03895Cu
#define common_animations_type_minus_8_poses_8_ADDRESS 0x03897Au
#define common_animations_type_minus_8_poses_9_ADDRESS 0x038998u
#define common_animations_type_minus_8_poses_10_ADDRESS 0x0389B6u
#define common_animations_type_minus_8_poses_11_ADDRESS 0x0389D4u
#define common_animations_type_minus_8_poses_12_ADDRESS 0x0389F2u
#define common_animations_type_minus_8_poses_13_ADDRESS 0x038A00u
#define common_animations_type_minus_8_poses_14_ADDRESS 0x038A0Eu
#define common_animations_type_minus_8_poses_15_ADDRESS 0x038A1Cu
#define common_animations_type_minus_8_poses_16_ADDRESS 0x038A2Au
#define common_animations_type_minus_8_poses_17_ADDRESS 0x038A38u
#define common_animations_type_minus_8_poses_18_ADDRESS 0x038A46u
#define common_animations_type_minus_8_poses_19_ADDRESS 0x038A54u
#define common_animations_type_minus_8_poses_20_ADDRESS 0x038A62u
#define common_animations_type_minus_8_poses_21_ADDRESS 0x038A70u
#define common_animations_type_minus_8_poses_22_ADDRESS 0x038A7Eu
#define common_animations_type_minus_8_poses_23_ADDRESS 0x038A8Cu
#define common_animations_type_minus_8_poses_24_ADDRESS 0x038A9Au
#define common_animations_type_minus_8_poses_25_ADDRESS 0x038AA8u
#define common_animations_type_minus_8_poses_26_ADDRESS 0x038AB6u
#define common_animations_type_minus_8_poses_27_ADDRESS 0x038AC4u
#define common_animations_type_minus_8_poses_28_ADDRESS 0x038AD2u
#define common_animations_type_minus_8_poses_29_ADDRESS 0x038AE0u
#define common_animations_type_minus_8_poses_30_ADDRESS 0x038AEEu
#define common_animations_type_minus_8_poses_31_ADDRESS 0x038AFCu
#define common_animations_type_minus_8_poses_32_ADDRESS 0x038B0Au
#define common_animations_type_minus_8_poses_33_ADDRESS 0x038B18u
#define common_animations_type_minus_8_poses_34_ADDRESS 0x038B26u
#define common_animations_type_minus_8_poses_35_ADDRESS 0x038B34u
#define common_animations_type_minus_8_poses_36_ADDRESS 0x038B42u
#define common_animations_type_minus_8_poses_37_ADDRESS 0x038B50u
#define common_animations_type_minus_8_poses_38_ADDRESS 0x038B5Eu
#define common_animations_type_minus_8_poses_39_ADDRESS 0x038B6Cu
#define common_animations_type_minus_8_poses_40_ADDRESS 0x038B7Au
#define common_animations_type_minus_8_poses_41_ADDRESS 0x038B88u
#define common_animations_type_minus_8_poses_42_ADDRESS 0x038B96u
#define common_animations_type_minus_8_poses_43_ADDRESS 0x038BA4u
#define common_animations_type_minus_8_poses_44_ADDRESS 0x038BB2u
#define common_animations_type_minus_8_poses_45_ADDRESS 0x038BC0u
#define common_animations_type_minus_8_poses_46_ADDRESS 0x038BCEu
#define common_animations_type_minus_8_poses_47_ADDRESS 0x038BDCu
#define common_animations_type_minus_8_poses_48_ADDRESS 0x038BEAu
#define common_animations_type_minus_8_poses_49_ADDRESS 0x038BF8u
#define common_animations_type_minus_8_poses_50_ADDRESS 0x038C06u
#define common_animations_type_minus_8_poses_51_ADDRESS 0x038C14u
#define common_animations_type_minus_8_poses_52_ADDRESS 0x038C22u
#define common_animations_type_minus_8_poses_53_ADDRESS 0x038C30u
#define common_animations_type_minus_8_poses_54_ADDRESS 0x038C3Eu
#define common_animations_type_minus_8_poses_55_ADDRESS 0x038C4Cu
#define common_animations_type_minus_8_poses_56_ADDRESS 0x038C5Au
#define common_animations_type_minus_8_poses_57_ADDRESS 0x038C68u
#define common_animations_type_minus_8_poses_58_ADDRESS 0x038C76u
#define common_animations_type_minus_8_poses_59_ADDRESS 0x038C84u
#define common_animations_type_minus_8_poses_60_ADDRESS 0x038C92u
#define common_animations_type_minus_8_poses_61_ADDRESS 0x038CA0u
#define common_animations_type_minus_8_poses_62_ADDRESS 0x038CAEu
#define common_animations_type_minus_8_poses_63_ADDRESS 0x038CBCu
#define common_animations_type_minus_8_poses_64_ADDRESS 0x038CCAu
#define common_animations_type_minus_8_poses_65_ADDRESS 0x038CD8u
#define common_animations_type_minus_8_poses_66_ADDRESS 0x038CE6u
#define common_animations_type_minus_8_poses_67_ADDRESS 0x038CF4u
#define common_animations_type_minus_8_poses_68_ADDRESS 0x038D02u
#define common_animations_type_minus_8_poses_69_ADDRESS 0x038D10u
#define common_animations_type_minus_8_poses_70_ADDRESS 0x038D1Eu
#define common_animations_type_minus_8_poses_71_ADDRESS 0x038D2Cu
#define common_animations_type_minus_8_poses_72_ADDRESS 0x038D3Au
#define common_animations_type_minus_8_poses_73_ADDRESS 0x038D48u
#define common_animations_type_minus_8_poses_74_ADDRESS 0x038D56u
#define common_animations_type_minus_8_poses_75_ADDRESS 0x038D64u
#define common_animations_type_minus_8_poses_76_ADDRESS 0x038D72u
#define common_animations_type_minus_8_poses_77_ADDRESS 0x038D80u
#define common_animations_type_minus_8_poses_78_ADDRESS 0x038D8Eu
#define common_animations_type_minus_8_poses_79_ADDRESS 0x038D9Cu
#define common_animations_type_minus_8_poses_80_ADDRESS 0x038DAAu
#define common_animations_type_minus_8_poses_81_ADDRESS 0x038DB8u
#define common_animations_type_minus_8_poses_82_ADDRESS 0x038DC6u
#define common_animations_type_minus_8_poses_83_ADDRESS 0x038DD4u
#define common_animations_type_minus_8_poses_84_ADDRESS 0x038DE2u
#define common_animations_type_minus_8_poses_9_array_0_ADDRESS 0x038DF0u
#define common_animations_type_minus_8_poses_7_array_0_ADDRESS 0x038E00u
#define common_animations_type_minus_8_poses_7_array_1_ADDRESS 0x038E10u
#define common_animations_type_minus_8_poses_7_array_2_ADDRESS 0x038E20u
#define common_animations_type_minus_8_poses_8_array_2_ADDRESS 0x038E40u
#define common_animations_type_minus_8_poses_9_array_2_ADDRESS 0x038E60u
#define common_animations_type_minus_8_poses_10_array_2_ADDRESS 0x038E80u
#define common_animations_type_minus_8_poses_11_array_2_ADDRESS 0x038EA0u
#define common_animations_type_minus_8_poses_7_array_3_ADDRESS 0x038EC0u
#define common_animations_type_minus_8_poses_7_array_4_ADDRESS 0x038ED0u
#define common_animations_type_minus_8_poses_9_array_4_ADDRESS 0x038EF0u
#define common_animations_type_minus_8_poses_7_array_5_ADDRESS 0x038F10u
#define common_animations_type_minus_8_poses_7_array_6_ADDRESS 0x038F20u
#define common_animations_type_minus_3_ADDRESS 0x038F60u
#define common_type_minus_3_first_animation_ADDRESS 0x038F64u
#define common_animations_type_minus_3_0_ADDRESS 0x039034u
#define common_animations_type_minus_3_0_stream_ADDRESS 0x039038u
#define common_animations_type_minus_3_1_ADDRESS 0x039076u
#define common_animations_type_minus_3_1_stream_ADDRESS 0x03907Au
#define common_animations_type_minus_3_2_ADDRESS 0x039090u
#define common_animations_type_minus_3_2_stream_ADDRESS 0x039094u
#define common_animations_type_minus_3_3_ADDRESS 0x0390AAu
#define common_animations_type_minus_3_3_stream_ADDRESS 0x0390AEu
#define common_animations_type_minus_3_4_ADDRESS 0x0390C4u
#define common_animations_type_minus_3_4_stream_ADDRESS 0x0390C8u
#define common_animations_type_minus_3_5_ADDRESS 0x0390DEu
#define common_animations_type_minus_3_5_stream_ADDRESS 0x0390E2u
#define common_animations_type_minus_3_6_ADDRESS 0x0390F8u
#define common_animations_type_minus_3_6_stream_ADDRESS 0x0390FCu
#define common_animations_type_minus_3_7_ADDRESS 0x039112u
#define common_animations_type_minus_3_7_stream_ADDRESS 0x039116u
#define common_animations_type_minus_3_8_ADDRESS 0x03912Cu
#define common_animations_type_minus_3_8_stream_ADDRESS 0x039130u
#define common_animations_type_minus_3_9_ADDRESS 0x039144u
#define common_animations_type_minus_3_9_stream_ADDRESS 0x039148u
#define common_animations_type_minus_3_10_ADDRESS 0x03914Cu
#define common_animations_type_minus_3_10_stream_ADDRESS 0x039150u
#define common_animations_type_minus_3_11_ADDRESS 0x03918Cu
#define common_animations_type_minus_3_11_stream_ADDRESS 0x039190u
#define common_animations_type_minus_3_12_ADDRESS 0x03919Au
#define common_animations_type_minus_3_12_stream_0_ADDRESS 0x0391A2u
#define common_animations_type_minus_3_12_stream_1_ADDRESS 0x039216u
#define common_animations_type_minus_3_13_ADDRESS 0x03928Au
#define common_animations_type_minus_3_13_stream_0_ADDRESS 0x039296u
#define common_animations_type_minus_3_13_stream_1_ADDRESS 0x0392A2u
#define common_animations_type_minus_3_13_stream_2_ADDRESS 0x0392AEu
#define common_animations_type_minus_3_14_ADDRESS 0x0392BAu
#define common_animations_type_minus_3_14_stream_0_ADDRESS 0x0392C6u
#define common_animations_type_minus_3_14_stream_1_ADDRESS 0x0392D8u
#define common_animations_type_minus_3_14_stream_2_ADDRESS 0x039344u
#define common_animations_type_minus_3_15_ADDRESS 0x039348u
#define common_animations_type_minus_3_15_stream_0_ADDRESS 0x039358u
#define common_animations_type_minus_3_15_stream_1_ADDRESS 0x0393AAu
#define common_animations_type_minus_3_17_ADDRESS 0x0393AEu
#define common_animations_type_minus_3_17_stream_0_ADDRESS 0x0393B6u
#define common_animations_type_minus_3_18_ADDRESS 0x0393FAu
#define common_animations_type_minus_3_18_stream_0_ADDRESS 0x03940Au
#define common_animations_type_minus_3_18_stream_1_ADDRESS 0x03940Eu
#define common_animations_type_minus_3_18_stream_2_ADDRESS 0x039412u
#define common_animations_type_minus_3_18_stream_3_ADDRESS 0x039416u
#define common_animations_type_minus_3_19_ADDRESS 0x03941Au
#define common_animations_type_minus_3_19_stream_0_ADDRESS 0x039426u
#define common_animations_type_minus_3_19_stream_1_ADDRESS 0x039440u
#define common_animations_type_minus_3_20_ADDRESS 0x03945Au
#define common_animations_type_minus_3_20_stream_0_ADDRESS 0x039466u
#define common_animations_type_minus_3_20_stream_1_ADDRESS 0x0394DAu
#define common_animations_type_minus_3_20_stream_2_ADDRESS 0x03952Eu
#define common_animations_type_minus_3_21_ADDRESS 0x039574u
#define common_animations_type_minus_3_21_stream_0_ADDRESS 0x039580u
#define common_animations_type_minus_3_21_stream_1_ADDRESS 0x03958Au
#define common_animations_type_minus_3_22_ADDRESS 0x0395A2u
#define common_animations_type_minus_3_22_stream_1_ADDRESS 0x0395AEu
#define common_animations_type_minus_3_23_ADDRESS 0x0395B8u
#define common_animations_type_minus_3_23_stream_1_ADDRESS 0x0395C4u
#define common_animations_type_minus_3_24_ADDRESS 0x0395CEu
#define common_animations_type_minus_3_24_stream_0_ADDRESS 0x0395DAu
#define common_animations_type_minus_3_24_stream_1_ADDRESS 0x0395E4u
#define common_animations_type_minus_3_25_ADDRESS 0x0395EEu
#define common_animations_type_minus_3_25_stream_0_ADDRESS 0x0395FAu
#define common_animations_type_minus_3_26_ADDRESS 0x039604u
#define common_animations_type_minus_3_26_stream_ADDRESS 0x039608u
#define common_animations_type_minus_3_27_ADDRESS 0x03961Eu
#define common_animations_type_minus_3_27_stream_0_ADDRESS 0x03962Au
#define common_animations_type_minus_3_28_ADDRESS 0x039640u
#define common_animations_type_minus_3_28_stream_ADDRESS 0x039644u
#define common_animations_type_minus_3_29_ADDRESS 0x03965Au
#define common_animations_type_minus_3_29_stream_ADDRESS 0x03965Eu
#define common_animations_type_minus_3_30_ADDRESS 0x03966Au
#define common_animations_type_minus_3_30_stream_ADDRESS 0x03966Eu
#define common_animations_type_minus_3_31_ADDRESS 0x03967Cu
#define common_animations_type_minus_3_31_stream_0_ADDRESS 0x03968Cu
#define common_animations_type_minus_3_31_stream_1_ADDRESS 0x039694u
#define common_animations_type_minus_3_31_stream_2_ADDRESS 0x03969Cu
#define common_animations_type_minus_3_31_stream_3_ADDRESS 0x0396A4u
#define common_animations_type_minus_3_32_ADDRESS 0x0396ACu
#define common_animations_type_minus_3_32_stream_0_ADDRESS 0x0396B4u
#define common_animations_type_minus_3_32_stream_1_ADDRESS 0x0396B8u
#define common_animations_type_minus_3_33_ADDRESS 0x0396BCu
#define common_animations_type_minus_3_33_stream_0_ADDRESS 0x0396C4u
#define common_animations_type_minus_3_34_ADDRESS 0x0396CEu
#define common_animations_type_minus_3_34_stream_0_ADDRESS 0x0396D6u
#define common_animations_type_minus_3_34_stream_1_ADDRESS 0x0396F6u
#define common_animations_type_minus_3_35_ADDRESS 0x039716u
#define common_animations_type_minus_3_35_stream_0_ADDRESS 0x039722u
#define common_animations_type_minus_3_35_stream_2_ADDRESS 0x03972Au
#define common_animations_type_minus_3_36_ADDRESS 0x03973Cu
#define common_animations_type_minus_3_36_stream_0_ADDRESS 0x039748u
#define common_animations_type_minus_3_36_stream_1_ADDRESS 0x03974Cu
#define common_animations_type_minus_3_37_ADDRESS 0x039754u
#define common_animations_type_minus_3_37_stream_0_ADDRESS 0x039760u
#define common_animations_type_minus_3_37_stream_1_ADDRESS 0x03976Eu
#define common_animations_type_minus_3_37_stream_2_ADDRESS 0x039778u
#define common_animations_type_minus_3_38_ADDRESS 0x039786u
#define common_animations_type_minus_3_38_stream_0_ADDRESS 0x039792u
#define common_animations_type_minus_3_38_stream_1_ADDRESS 0x03979Eu
#define common_animations_type_minus_3_38_stream_2_ADDRESS 0x0397A6u
#define common_animations_type_minus_3_39_ADDRESS 0x0397B2u
#define common_animations_type_minus_3_39_stream_0_ADDRESS 0x0397BEu
#define common_animations_type_minus_3_39_stream_1_ADDRESS 0x0397CEu
#define common_animations_type_minus_3_39_stream_2_ADDRESS 0x0397DAu
#define common_animations_type_minus_3_40_ADDRESS 0x0397EAu
#define common_animations_type_minus_3_40_stream_0_ADDRESS 0x0397F6u
#define common_animations_type_minus_3_40_stream_1_ADDRESS 0x039804u
#define common_animations_type_minus_3_40_stream_2_ADDRESS 0x039810u
#define common_animations_type_minus_3_41_ADDRESS 0x03981Eu
#define common_animations_type_minus_3_41_stream_0_ADDRESS 0x03982Au
#define common_animations_type_minus_3_41_stream_1_ADDRESS 0x03982Eu
#define common_animations_type_minus_3_41_stream_2_ADDRESS 0x039832u
#define common_animations_type_minus_3_42_ADDRESS 0x039836u
#define common_animations_type_minus_3_42_stream_0_ADDRESS 0x039846u
#define common_animations_type_minus_3_42_stream_1_ADDRESS 0x03984Au
#define common_animations_type_minus_3_42_stream_2_ADDRESS 0x03984Eu
#define common_animations_type_minus_3_42_stream_3_ADDRESS 0x039852u
#define common_animations_type_minus_3_43_ADDRESS 0x039856u
#define common_animations_type_minus_3_43_stream_0_ADDRESS 0x039866u
#define common_animations_type_minus_3_43_stream_1_ADDRESS 0x03986Au
#define common_animations_type_minus_3_43_stream_2_ADDRESS 0x03986Eu
#define common_animations_type_minus_3_43_stream_3_ADDRESS 0x039872u
#define common_animations_type_minus_3_44_ADDRESS 0x039876u
#define common_animations_type_minus_3_44_stream_0_ADDRESS 0x03987Eu
#define common_animations_type_minus_3_44_stream_1_ADDRESS 0x039882u
#define common_animations_type_minus_3_45_ADDRESS 0x039886u
#define common_animations_type_minus_3_45_stream_0_ADDRESS 0x03988Eu
#define common_animations_type_minus_3_45_stream_1_ADDRESS 0x039892u
#define common_animations_type_minus_3_46_ADDRESS 0x039896u
#define common_animations_type_minus_3_46_stream_ADDRESS 0x03989Au
#define common_animations_type_minus_3_47_ADDRESS 0x0398B0u
#define common_animations_type_minus_3_47_stream_ADDRESS 0x0398B4u
#define common_animations_type_minus_3_48_ADDRESS 0x0398CCu
#define common_animations_type_minus_3_48_stream_ADDRESS 0x0398D0u
#define common_animations_type_minus_3_49_ADDRESS 0x0398E8u
#define common_animations_type_minus_3_49_stream_ADDRESS 0x0398ECu
#define common_animations_type_minus_3_50_ADDRESS 0x039904u
#define common_animations_type_minus_3_50_stream_ADDRESS 0x039908u
#define common_animations_type_minus_3_51_ADDRESS 0x039920u
#define common_animations_type_minus_3_51_stream_ADDRESS 0x039924u
#define common_animations_type_minus_3_poses_ADDRESS 0x03992Cu
#define common_animations_type_minus_3_poses_0_ADDRESS 0x039CB8u
#define common_animations_type_minus_3_poses_1_ADDRESS 0x039CC6u
#define common_animations_type_minus_3_poses_2_ADDRESS 0x039CD4u
#define common_animations_type_minus_3_poses_3_ADDRESS 0x039CE2u
#define common_animations_type_minus_3_poses_4_ADDRESS 0x039CF0u
#define common_animations_type_minus_3_poses_5_ADDRESS 0x039CFEu
#define common_animations_type_minus_3_poses_6_ADDRESS 0x039D0Cu
#define common_animations_type_minus_3_poses_7_ADDRESS 0x039D1Au
#define common_animations_type_minus_3_poses_8_ADDRESS 0x039D28u
#define common_animations_type_minus_3_poses_9_ADDRESS 0x039D36u
#define common_animations_type_minus_3_poses_10_ADDRESS 0x039D44u
#define common_animations_type_minus_3_poses_11_ADDRESS 0x039D52u
#define common_animations_type_minus_3_poses_12_ADDRESS 0x039D60u
#define common_animations_type_minus_3_poses_13_ADDRESS 0x039D6Eu
#define common_animations_type_minus_3_poses_14_ADDRESS 0x039D7Cu
#define common_animations_type_minus_3_poses_15_ADDRESS 0x039D8Au
#define common_animations_type_minus_3_poses_16_ADDRESS 0x039D98u
#define common_animations_type_minus_3_poses_17_ADDRESS 0x039DA6u
#define common_animations_type_minus_3_poses_18_ADDRESS 0x039DB4u
#define common_animations_type_minus_3_poses_19_ADDRESS 0x039DC2u
#define common_animations_type_minus_3_poses_20_ADDRESS 0x039DD0u
#define common_animations_type_minus_3_poses_21_ADDRESS 0x039DDEu
#define common_animations_type_minus_3_poses_22_ADDRESS 0x039DECu
#define common_animations_type_minus_3_poses_23_ADDRESS 0x039DFAu
#define common_animations_type_minus_3_poses_24_ADDRESS 0x039E08u
#define common_animations_type_minus_3_poses_25_ADDRESS 0x039E16u
#define common_animations_type_minus_3_poses_26_ADDRESS 0x039E24u
#define common_animations_type_minus_3_poses_27_ADDRESS 0x039E32u
#define common_animations_type_minus_3_poses_28_ADDRESS 0x039E40u
#define common_animations_type_minus_3_poses_29_ADDRESS 0x039E4Eu
#define common_animations_type_minus_3_poses_30_ADDRESS 0x039E5Cu
#define common_animations_type_minus_3_poses_31_ADDRESS 0x039E6Au
#define common_animations_type_minus_3_poses_32_ADDRESS 0x039E78u
#define common_animations_type_minus_3_poses_33_ADDRESS 0x039E86u
#define common_animations_type_minus_3_poses_34_ADDRESS 0x039E94u
#define common_animations_type_minus_3_poses_35_ADDRESS 0x039EA2u
#define common_animations_type_minus_3_poses_36_ADDRESS 0x039EB0u
#define common_animations_type_minus_3_poses_37_ADDRESS 0x039EBEu
#define common_animations_type_minus_3_poses_38_ADDRESS 0x039ECCu
#define common_animations_type_minus_3_poses_39_ADDRESS 0x039EDAu
#define common_animations_type_minus_3_poses_40_ADDRESS 0x039EE8u
#define common_animations_type_minus_3_poses_41_ADDRESS 0x039EF6u
#define common_animations_type_minus_3_poses_42_ADDRESS 0x039F04u
#define common_animations_type_minus_3_poses_43_ADDRESS 0x039F12u
#define common_animations_type_minus_3_poses_44_ADDRESS 0x039F20u
#define common_animations_type_minus_3_poses_45_ADDRESS 0x039F2Eu
#define common_animations_type_minus_3_poses_46_ADDRESS 0x039F3Cu
#define common_animations_type_minus_3_poses_47_ADDRESS 0x039F4Au
#define common_animations_type_minus_3_poses_48_ADDRESS 0x039F58u
#define common_animations_type_minus_3_poses_49_ADDRESS 0x039F66u
#define common_animations_type_minus_3_poses_50_ADDRESS 0x039F74u
#define common_animations_type_minus_3_poses_51_ADDRESS 0x039F82u
#define common_animations_type_minus_3_poses_52_ADDRESS 0x039F90u
#define common_animations_type_minus_3_poses_53_ADDRESS 0x039F9Eu
#define common_animations_type_minus_3_poses_54_ADDRESS 0x039FACu
#define common_animations_type_minus_3_poses_55_ADDRESS 0x039FBAu
#define common_animations_type_minus_3_poses_56_ADDRESS 0x039FC8u
#define common_animations_type_minus_3_poses_57_ADDRESS 0x039FD6u
#define common_animations_type_minus_3_poses_58_ADDRESS 0x039FE4u
#define common_animations_type_minus_3_poses_59_ADDRESS 0x039FF2u
#define common_animations_type_minus_3_poses_60_ADDRESS 0x03A000u
#define common_animations_type_minus_3_poses_61_ADDRESS 0x03A00Eu
#define common_animations_type_minus_3_poses_62_ADDRESS 0x03A01Cu
#define common_animations_type_minus_3_poses_63_ADDRESS 0x03A02Au
#define common_animations_type_minus_3_poses_64_ADDRESS 0x03A038u
#define common_animations_type_minus_3_poses_65_ADDRESS 0x03A046u
#define common_animations_type_minus_3_poses_66_ADDRESS 0x03A054u
#define common_animations_type_minus_3_poses_67_ADDRESS 0x03A062u
#define common_animations_type_minus_3_poses_68_ADDRESS 0x03A070u
#define common_animations_type_minus_3_poses_69_ADDRESS 0x03A07Eu
#define common_animations_type_minus_3_poses_70_ADDRESS 0x03A08Cu
#define common_animations_type_minus_3_poses_71_ADDRESS 0x03A09Au
#define common_animations_type_minus_3_poses_72_ADDRESS 0x03A0A8u
#define common_animations_type_minus_3_poses_73_ADDRESS 0x03A0B6u
#define common_animations_type_minus_3_poses_74_ADDRESS 0x03A0C4u
#define common_animations_type_minus_3_poses_75_ADDRESS 0x03A0D2u
#define common_animations_type_minus_3_poses_76_ADDRESS 0x03A0E0u
#define common_animations_type_minus_3_poses_77_ADDRESS 0x03A0EEu
#define common_animations_type_minus_3_poses_78_ADDRESS 0x03A0FCu
#define common_animations_type_minus_3_poses_79_ADDRESS 0x03A10Au
#define common_animations_type_minus_3_poses_80_ADDRESS 0x03A118u
#define common_animations_type_minus_3_poses_81_ADDRESS 0x03A126u
#define common_animations_type_minus_3_poses_82_ADDRESS 0x03A134u
#define common_animations_type_minus_3_poses_83_ADDRESS 0x03A142u
#define common_animations_type_minus_3_poses_84_ADDRESS 0x03A150u
#define common_animations_type_minus_3_poses_85_ADDRESS 0x03A15Eu
#define common_animations_type_minus_3_poses_86_ADDRESS 0x03A16Cu
#define common_animations_type_minus_3_poses_87_ADDRESS 0x03A17Au
#define common_animations_type_minus_3_poses_88_ADDRESS 0x03A188u
#define common_animations_type_minus_3_poses_89_ADDRESS 0x03A196u
#define common_animations_type_minus_3_poses_90_ADDRESS 0x03A1B4u
#define common_animations_type_minus_3_poses_91_ADDRESS 0x03A1D2u
#define common_animations_type_minus_3_poses_92_ADDRESS 0x03A1F0u
#define common_animations_type_minus_3_poses_93_ADDRESS 0x03A20Eu
#define common_animations_type_minus_3_poses_94_ADDRESS 0x03A22Cu
#define common_animations_type_minus_3_poses_95_ADDRESS 0x03A24Au
#define common_animations_type_minus_3_poses_96_ADDRESS 0x03A268u
#define common_animations_type_minus_3_poses_97_ADDRESS 0x03A286u
#define common_animations_type_minus_3_poses_98_ADDRESS 0x03A2A4u
#define common_animations_type_minus_3_poses_99_ADDRESS 0x03A2C2u
#define common_animations_type_minus_3_poses_100_ADDRESS 0x03A2D0u
#define common_animations_type_minus_3_poses_101_ADDRESS 0x03A2DEu
#define common_animations_type_minus_3_poses_102_ADDRESS 0x03A2ECu
#define common_animations_type_minus_3_poses_103_ADDRESS 0x03A30Au
#define common_animations_type_minus_3_poses_104_ADDRESS 0x03A328u
#define common_animations_type_minus_3_poses_105_ADDRESS 0x03A346u
#define common_animations_type_minus_3_poses_106_ADDRESS 0x03A364u
#define common_animations_type_minus_3_poses_107_ADDRESS 0x03A382u
#define common_animations_type_minus_3_poses_108_ADDRESS 0x03A3A0u
#define common_animations_type_minus_3_poses_109_ADDRESS 0x03A3BEu
#define common_animations_type_minus_3_poses_110_ADDRESS 0x03A3DCu
#define common_animations_type_minus_3_poses_111_ADDRESS 0x03A3FAu
#define common_animations_type_minus_3_poses_112_ADDRESS 0x03A418u
#define common_animations_type_minus_3_poses_113_ADDRESS 0x03A436u
#define common_animations_type_minus_3_poses_114_ADDRESS 0x03A454u
#define common_animations_type_minus_3_poses_115_ADDRESS 0x03A472u
#define common_animations_type_minus_3_poses_116_ADDRESS 0x03A480u
#define common_animations_type_minus_3_poses_117_ADDRESS 0x03A48Eu
#define common_animations_type_minus_3_poses_118_ADDRESS 0x03A49Cu
#define common_animations_type_minus_3_poses_119_ADDRESS 0x03A4AAu
#define common_animations_type_minus_3_poses_120_ADDRESS 0x03A4B8u
#define common_animations_type_minus_3_poses_121_ADDRESS 0x03A4D6u
#define common_animations_type_minus_3_poses_122_ADDRESS 0x03A4F4u
#define common_animations_type_minus_3_poses_123_ADDRESS 0x03A512u
#define common_animations_type_minus_3_poses_124_ADDRESS 0x03A520u
#define common_animations_type_minus_3_poses_125_ADDRESS 0x03A52Eu
#define common_animations_type_minus_3_poses_126_ADDRESS 0x03A54Cu
#define common_animations_type_minus_3_poses_127_ADDRESS 0x03A55Au
#define common_animations_type_minus_3_poses_128_ADDRESS 0x03A568u
#define common_animations_type_minus_3_poses_129_ADDRESS 0x03A576u
#define common_animations_type_minus_3_poses_130_ADDRESS 0x03A584u
#define common_animations_type_minus_3_poses_131_ADDRESS 0x03A592u
#define common_animations_type_minus_3_poses_132_ADDRESS 0x03A5A0u
#define common_animations_type_minus_3_poses_133_ADDRESS 0x03A5AEu
#define common_animations_type_minus_3_poses_134_ADDRESS 0x03A5BCu
#define common_animations_type_minus_3_poses_135_ADDRESS 0x03A5CAu
#define common_animations_type_minus_3_poses_136_ADDRESS 0x03A5D8u
#define common_animations_type_minus_3_poses_137_ADDRESS 0x03A5E6u
#define common_animations_type_minus_3_poses_138_ADDRESS 0x03A5F4u
#define common_animations_type_minus_3_poses_139_ADDRESS 0x03A602u
#define common_animations_type_minus_3_poses_140_ADDRESS 0x03A610u
#define common_animations_type_minus_3_poses_141_ADDRESS 0x03A61Eu
#define common_animations_type_minus_3_poses_142_ADDRESS 0x03A62Cu
#define common_animations_type_minus_3_poses_143_ADDRESS 0x03A63Au
#define common_animations_type_minus_3_poses_144_ADDRESS 0x03A648u
#define common_animations_type_minus_3_poses_145_ADDRESS 0x03A656u
#define common_animations_type_minus_3_poses_146_ADDRESS 0x03A664u
#define common_animations_type_minus_3_poses_147_ADDRESS 0x03A672u
#define common_animations_type_minus_3_poses_148_ADDRESS 0x03A680u
#define common_animations_type_minus_3_poses_149_ADDRESS 0x03A68Eu
#define common_animations_type_minus_3_poses_150_ADDRESS 0x03A69Cu
#define common_animations_type_minus_3_poses_151_ADDRESS 0x03A6AAu
#define common_animations_type_minus_3_poses_152_ADDRESS 0x03A6B8u
#define common_animations_type_minus_3_poses_153_ADDRESS 0x03A6C6u
#define common_animations_type_minus_3_poses_154_ADDRESS 0x03A6D4u
#define common_animations_type_minus_3_poses_155_ADDRESS 0x03A6E2u
#define common_animations_type_minus_3_poses_156_ADDRESS 0x03A6F0u
#define common_animations_type_minus_3_poses_157_ADDRESS 0x03A6FEu
#define common_animations_type_minus_3_poses_158_ADDRESS 0x03A70Cu
#define common_animations_type_minus_3_poses_159_ADDRESS 0x03A71Au
#define common_animations_type_minus_3_poses_160_ADDRESS 0x03A728u
#define common_animations_type_minus_3_poses_161_ADDRESS 0x03A736u
#define common_animations_type_minus_3_poses_162_ADDRESS 0x03A744u
#define common_animations_type_minus_3_poses_163_ADDRESS 0x03A752u
#define common_animations_type_minus_3_poses_164_ADDRESS 0x03A760u
#define common_animations_type_minus_3_poses_165_ADDRESS 0x03A76Eu
#define common_animations_type_minus_3_poses_166_ADDRESS 0x03A77Cu
#define common_animations_type_minus_3_poses_167_ADDRESS 0x03A78Au
#define common_animations_type_minus_3_poses_168_ADDRESS 0x03A798u
#define common_animations_type_minus_3_poses_169_ADDRESS 0x03A7A6u
#define common_animations_type_minus_3_poses_170_ADDRESS 0x03A7B4u
#define common_animations_type_minus_3_poses_171_ADDRESS 0x03A7C2u
#define common_animations_type_minus_3_poses_172_ADDRESS 0x03A7D0u
#define common_animations_type_minus_3_poses_173_ADDRESS 0x03A7DEu
#define common_animations_type_minus_3_poses_174_ADDRESS 0x03A7ECu
#define common_animations_type_minus_3_poses_175_ADDRESS 0x03A7FAu
#define common_animations_type_minus_3_poses_176_ADDRESS 0x03A808u
#define common_animations_type_minus_3_poses_177_ADDRESS 0x03A816u
#define common_animations_type_minus_3_poses_178_ADDRESS 0x03A824u
#define common_animations_type_minus_3_poses_179_ADDRESS 0x03A832u
#define common_animations_type_minus_3_poses_180_ADDRESS 0x03A840u
#define common_animations_type_minus_3_poses_181_ADDRESS 0x03A84Eu
#define common_animations_type_minus_3_poses_182_ADDRESS 0x03A85Cu
#define common_animations_type_minus_3_poses_183_ADDRESS 0x03A86Au
#define common_animations_type_minus_3_poses_184_ADDRESS 0x03A878u
#define common_animations_type_minus_3_poses_185_ADDRESS 0x03A886u
#define common_animations_type_minus_3_poses_186_ADDRESS 0x03A894u
#define common_animations_type_minus_3_poses_187_ADDRESS 0x03A8A2u
#define common_animations_type_minus_3_poses_188_ADDRESS 0x03A8B0u
#define common_animations_type_minus_3_poses_189_ADDRESS 0x03A8BEu
#define common_animations_type_minus_3_poses_190_ADDRESS 0x03A8CCu
#define common_animations_type_minus_3_poses_191_ADDRESS 0x03A8DAu
#define common_animations_type_minus_3_poses_192_ADDRESS 0x03A8E8u
#define common_animations_type_minus_3_poses_193_ADDRESS 0x03A8F6u
#define common_animations_type_minus_3_poses_194_ADDRESS 0x03A904u
#define common_animations_type_minus_3_poses_195_ADDRESS 0x03A912u
#define common_animations_type_minus_3_poses_196_ADDRESS 0x03A920u
#define common_animations_type_minus_3_poses_197_ADDRESS 0x03A92Eu
#define common_animations_type_minus_3_poses_198_ADDRESS 0x03A93Cu
#define common_animations_type_minus_3_poses_199_ADDRESS 0x03A94Au
#define common_animations_type_minus_3_poses_200_ADDRESS 0x03A958u
#define common_animations_type_minus_3_poses_201_ADDRESS 0x03A966u
#define common_animations_type_minus_3_poses_202_ADDRESS 0x03A974u
#define common_animations_type_minus_3_poses_203_ADDRESS 0x03A982u
#define common_animations_type_minus_3_poses_204_ADDRESS 0x03A990u
#define common_animations_type_minus_3_poses_205_ADDRESS 0x03A99Eu
#define common_animations_type_minus_3_poses_206_ADDRESS 0x03A9ACu
#define common_animations_type_minus_3_poses_207_ADDRESS 0x03A9BAu
#define common_animations_type_minus_3_poses_208_ADDRESS 0x03A9C8u
#define common_animations_type_minus_3_poses_209_ADDRESS 0x03A9D6u
#define common_animations_type_minus_3_poses_210_ADDRESS 0x03A9E4u
#define common_animations_type_minus_3_poses_211_ADDRESS 0x03A9F2u
#define common_animations_type_minus_3_poses_212_ADDRESS 0x03AA00u
#define common_animations_type_minus_3_poses_213_ADDRESS 0x03AA0Eu
#define common_animations_type_minus_3_poses_214_ADDRESS 0x03AA1Cu
#define common_animations_type_minus_3_poses_215_ADDRESS 0x03AA2Au
#define common_animations_type_minus_3_poses_216_ADDRESS 0x03AA38u
#define common_animations_type_minus_3_poses_217_ADDRESS 0x03AA46u
#define common_animations_type_minus_3_poses_218_ADDRESS 0x03AA54u
#define common_animations_type_minus_3_poses_219_ADDRESS 0x03AA62u
#define common_animations_type_minus_3_poses_220_ADDRESS 0x03AA70u
#define common_animations_type_minus_3_poses_221_ADDRESS 0x03AA7Eu
#define common_animations_type_minus_3_poses_222_ADDRESS 0x03AA8Cu
#define common_animations_type_minus_3_poses_223_ADDRESS 0x03AA9Au
#define common_animations_type_minus_3_poses_224_ADDRESS 0x03AAA8u
#define common_animations_type_minus_3_poses_225_ADDRESS 0x03AAB6u
#define common_animations_type_minus_3_poses_226_ADDRESS 0x03AAC4u
#define common_animations_type_minus_3_poses_103_array_0_ADDRESS 0x03AAD2u
#define common_animations_type_minus_3_poses_89_array_0_ADDRESS 0x03AAD4u
#define common_animations_type_minus_3_poses_120_array_0_ADDRESS 0x03AAD6u
#define common_animations_type_minus_3_poses_105_array_0_ADDRESS 0x03AAD8u
#define common_animations_type_minus_3_poses_91_array_0_ADDRESS 0x03AADAu
#define common_animations_type_minus_3_poses_89_array_1_ADDRESS 0x03AADCu
#define common_animations_type_minus_3_poses_89_array_2_ADDRESS 0x03AADEu
#define common_animations_type_minus_3_poses_90_array_2_ADDRESS 0x03AAE2u
#define common_animations_type_minus_3_poses_91_array_2_ADDRESS 0x03AAE6u
#define common_animations_type_minus_3_poses_92_array_2_ADDRESS 0x03AAEAu
#define common_animations_type_minus_3_poses_93_array_2_ADDRESS 0x03AAEEu
#define common_animations_type_minus_3_poses_94_array_2_ADDRESS 0x03AAF2u
#define common_animations_type_minus_3_poses_95_array_2_ADDRESS 0x03AAF6u
#define common_animations_type_minus_3_poses_96_array_2_ADDRESS 0x03AAFAu
#define common_animations_type_minus_3_poses_97_array_2_ADDRESS 0x03AAFEu
#define common_animations_type_minus_3_poses_98_array_2_ADDRESS 0x03AB02u
#define common_animations_type_minus_3_poses_102_array_2_ADDRESS 0x03AB06u
#define common_animations_type_minus_3_poses_103_array_2_ADDRESS 0x03AB0Au
#define common_animations_type_minus_3_poses_104_array_2_ADDRESS 0x03AB0Eu
#define common_animations_type_minus_3_poses_105_array_2_ADDRESS 0x03AB12u
#define common_animations_type_minus_3_poses_106_array_2_ADDRESS 0x03AB16u
#define common_animations_type_minus_3_poses_107_array_2_ADDRESS 0x03AB1Au
#define common_animations_type_minus_3_poses_108_array_2_ADDRESS 0x03AB1Eu
#define common_animations_type_minus_3_poses_109_array_2_ADDRESS 0x03AB22u
#define common_animations_type_minus_3_poses_110_array_2_ADDRESS 0x03AB26u
#define common_animations_type_minus_3_poses_111_array_2_ADDRESS 0x03AB2Au
#define common_animations_type_minus_3_poses_112_array_2_ADDRESS 0x03AB2Eu
#define common_animations_type_minus_3_poses_113_array_2_ADDRESS 0x03AB32u
#define common_animations_type_minus_3_poses_114_array_2_ADDRESS 0x03AB36u
#define common_animations_type_minus_3_poses_120_array_2_ADDRESS 0x03AB3Au
#define common_animations_type_minus_3_poses_121_array_2_ADDRESS 0x03AB3Eu
#define common_animations_type_minus_3_poses_122_array_2_ADDRESS 0x03AB42u
#define common_animations_type_minus_3_poses_89_array_3_ADDRESS 0x03AB46u
#define common_animations_type_minus_3_poses_89_array_4_ADDRESS 0x03AB48u
#define common_animations_type_minus_3_poses_91_array_4_ADDRESS 0x03AB4Cu
#define common_animations_type_minus_3_poses_103_array_4_ADDRESS 0x03AB50u
#define common_animations_type_minus_3_poses_120_array_4_ADDRESS 0x03AB54u
#define common_animations_type_minus_3_poses_105_array_4_ADDRESS 0x03AB58u
#define common_animations_type_minus_3_poses_107_array_4_ADDRESS 0x03AB5Cu
#define common_animations_type_minus_3_poses_108_array_4_ADDRESS 0x03AB60u
#define common_animations_type_minus_3_poses_111_array_4_ADDRESS 0x03AB64u
#define common_animations_type_minus_3_poses_114_array_4_ADDRESS 0x03AB68u
#define common_animations_type_minus_3_poses_122_array_4_ADDRESS 0x03AB6Cu
#define common_animations_type_minus_3_poses_125_array_4_ADDRESS 0x03AB70u
#define common_animations_type_minus_3_poses_89_array_5_ADDRESS 0x03AB74u
#define common_animations_type_minus_3_poses_89_array_6_ADDRESS 0x03AB76u
#define common_animations_type_minus_3_poses_120_array_6_ADDRESS 0x03AB7Eu
#define common_animations_type_minus_26_ADDRESS 0x03AB86u
#define common_type_minus_26_first_animation_ADDRESS 0x03AB8Au
#define common_animations_type_minus_26_0_ADDRESS 0x03AC02u
#define common_animations_type_minus_26_0_stream_0_ADDRESS 0x03AC0Au
#define common_animations_type_minus_26_0_stream_1_ADDRESS 0x03AC1Cu
#define common_animations_type_minus_26_1_ADDRESS 0x03AC32u
#define common_animations_type_minus_26_1_stream_0_ADDRESS 0x03AC3Eu
#define common_animations_type_minus_26_1_stream_1_ADDRESS 0x03AC46u
#define common_animations_type_minus_26_1_stream_2_ADDRESS 0x03AC4Eu
#define common_animations_type_minus_26_2_ADDRESS 0x03AC56u
#define common_animations_type_minus_26_2_stream_1_ADDRESS 0x03AC62u
#define common_animations_type_minus_26_3_ADDRESS 0x03AC6Au
#define common_animations_type_minus_26_3_stream_0_ADDRESS 0x03AC76u
#define common_animations_type_minus_26_3_stream_1_ADDRESS 0x03AC88u
#define common_animations_type_minus_26_3_stream_2_ADDRESS 0x03AC9Au
#define common_animations_type_minus_26_4_ADDRESS 0x03AC9Eu
#define common_animations_type_minus_26_4_stream_2_ADDRESS 0x03ACAAu
#define common_animations_type_minus_26_7_ADDRESS 0x03ACC8u
#define common_animations_type_minus_26_7_stream_0_ADDRESS 0x03ACD4u
#define common_animations_type_minus_26_7_stream_1_ADDRESS 0x03ACE0u
#define common_animations_type_minus_26_8_ADDRESS 0x03ACECu
#define common_animations_type_minus_26_8_stream_0_ADDRESS 0x03ACF8u
#define common_animations_type_minus_26_8_stream_1_ADDRESS 0x03AD04u
#define common_animations_type_minus_26_9_ADDRESS 0x03AD10u
#define common_animations_type_minus_26_9_stream_0_ADDRESS 0x03AD1Cu
#define common_animations_type_minus_26_9_stream_1_ADDRESS 0x03AD20u
#define common_animations_type_minus_26_10_ADDRESS 0x03AD24u
#define common_animations_type_minus_26_10_stream_0_ADDRESS 0x03AD30u
#define common_animations_type_minus_26_10_stream_1_ADDRESS 0x03AD80u
#define common_animations_type_minus_26_11_ADDRESS 0x03ADA4u
#define common_animations_type_minus_26_11_stream_0_ADDRESS 0x03ADB0u
#define common_animations_type_minus_26_11_stream_1_ADDRESS 0x03ADC0u
#define common_animations_type_minus_26_12_ADDRESS 0x03ADD0u
#define common_animations_type_minus_26_12_stream_0_ADDRESS 0x03ADDCu
#define common_animations_type_minus_26_13_ADDRESS 0x03ADE2u
#define common_animations_type_minus_26_13_stream_2_ADDRESS 0x03ADEEu
#define common_animations_type_minus_26_14_ADDRESS 0x03AE08u
#define common_animations_type_minus_26_14_stream_0_ADDRESS 0x03AE14u
#define common_animations_type_minus_26_14_stream_1_ADDRESS 0x03AE42u
#define common_animations_type_minus_26_15_ADDRESS 0x03AE5Eu
#define common_animations_type_minus_26_15_stream_2_ADDRESS 0x03AE6Au
#define common_animations_type_minus_26_16_ADDRESS 0x03AEAAu
#define common_animations_type_minus_26_16_stream_2_ADDRESS 0x03AEB6u
#define common_animations_type_minus_26_17_ADDRESS 0x03AEF6u
#define common_animations_type_minus_26_17_stream_0_ADDRESS 0x03AF02u
#define common_animations_type_minus_26_17_stream_1_ADDRESS 0x03AF16u
#define common_animations_type_minus_26_17_stream_2_ADDRESS 0x03AF32u
#define common_animations_type_minus_26_18_ADDRESS 0x03AF48u
#define common_animations_type_minus_26_18_stream_0_ADDRESS 0x03AF54u
#define common_animations_type_minus_26_18_stream_1_ADDRESS 0x03AF68u
#define common_animations_type_minus_26_18_stream_2_ADDRESS 0x03AF84u
#define common_animations_type_minus_26_19_ADDRESS 0x03AF9Au
#define common_animations_type_minus_26_19_stream_0_ADDRESS 0x03AFA6u
#define common_animations_type_minus_26_19_stream_1_ADDRESS 0x03AFB8u
#define common_animations_type_minus_26_20_ADDRESS 0x03AFCAu
#define common_animations_type_minus_26_20_stream_0_ADDRESS 0x03AFD6u
#define common_animations_type_minus_26_20_stream_1_ADDRESS 0x03AFDEu
#define common_animations_type_minus_26_20_stream_2_ADDRESS 0x03AFE6u
#define common_animations_type_minus_26_21_ADDRESS 0x03B002u
#define common_animations_type_minus_26_21_stream_0_ADDRESS 0x03B00Eu
#define common_animations_type_minus_26_21_stream_1_ADDRESS 0x03B038u
#define common_animations_type_minus_26_21_stream_2_ADDRESS 0x03B062u
#define common_animations_type_minus_26_22_ADDRESS 0x03B07Au
#define common_animations_type_minus_26_22_stream_0_ADDRESS 0x03B086u
#define common_animations_type_minus_26_22_stream_1_ADDRESS 0x03B092u
#define common_animations_type_minus_26_22_stream_2_ADDRESS 0x03B0BCu
#define common_animations_type_minus_26_23_ADDRESS 0x03B0E6u
#define common_animations_type_minus_26_23_stream_0_ADDRESS 0x03B0F2u
#define common_animations_type_minus_26_23_stream_1_ADDRESS 0x03B108u
#define common_animations_type_minus_26_24_ADDRESS 0x03B11Eu
#define common_animations_type_minus_26_24_stream_0_ADDRESS 0x03B12Au
#define common_animations_type_minus_26_24_stream_1_ADDRESS 0x03B132u
#define common_animations_type_minus_26_25_ADDRESS 0x03B13Au
#define common_animations_type_minus_26_25_stream_0_ADDRESS 0x03B146u
#define common_animations_type_minus_26_25_stream_1_ADDRESS 0x03B158u
#define common_animations_type_minus_26_25_stream_2_ADDRESS 0x03B16Au
#define common_animations_type_minus_26_26_ADDRESS 0x03B182u
#define common_animations_type_minus_26_26_stream_0_ADDRESS 0x03B18Eu
#define common_animations_type_minus_26_26_stream_1_ADDRESS 0x03B1A0u
#define common_animations_type_minus_26_26_stream_2_ADDRESS 0x03B1B2u
#define common_animations_type_minus_26_27_ADDRESS 0x03B1CAu
#define common_animations_type_minus_26_27_stream_0_ADDRESS 0x03B1D6u
#define common_animations_type_minus_26_27_stream_1_ADDRESS 0x03B1DAu
#define common_animations_type_minus_26_28_ADDRESS 0x03B1DEu
#define common_animations_type_minus_26_28_stream_0_ADDRESS 0x03B1E6u
#define common_animations_type_minus_26_29_ADDRESS 0x03B1EEu
#define common_animations_type_minus_26_29_stream_ADDRESS 0x03B1F2u
#define common_animations_type_minus_26_poses_ADDRESS 0x03B204u
#define common_animations_type_minus_26_poses_0_ADDRESS 0x03B4DCu
#define common_animations_type_minus_26_poses_1_ADDRESS 0x03B4EAu
#define common_animations_type_minus_26_poses_2_ADDRESS 0x03B4F8u
#define common_animations_type_minus_26_poses_3_ADDRESS 0x03B506u
#define common_animations_type_minus_26_poses_4_ADDRESS 0x03B514u
#define common_animations_type_minus_26_poses_5_ADDRESS 0x03B522u
#define common_animations_type_minus_26_poses_6_ADDRESS 0x03B530u
#define common_animations_type_minus_26_poses_7_ADDRESS 0x03B53Eu
#define common_animations_type_minus_26_poses_8_ADDRESS 0x03B54Cu
#define common_animations_type_minus_26_poses_9_ADDRESS 0x03B55Au
#define common_animations_type_minus_26_poses_10_ADDRESS 0x03B568u
#define common_animations_type_minus_26_poses_11_ADDRESS 0x03B576u
#define common_animations_type_minus_26_poses_12_ADDRESS 0x03B584u
#define common_animations_type_minus_26_poses_13_ADDRESS 0x03B592u
#define common_animations_type_minus_26_poses_14_ADDRESS 0x03B5A0u
#define common_animations_type_minus_26_poses_15_ADDRESS 0x03B5AEu
#define common_animations_type_minus_26_poses_16_ADDRESS 0x03B5BCu
#define common_animations_type_minus_26_poses_17_ADDRESS 0x03B5CAu
#define common_animations_type_minus_26_poses_18_ADDRESS 0x03B5D8u
#define common_animations_type_minus_26_poses_19_ADDRESS 0x03B5E6u
#define common_animations_type_minus_26_poses_20_ADDRESS 0x03B5F4u
#define common_animations_type_minus_26_poses_21_ADDRESS 0x03B602u
#define common_animations_type_minus_26_poses_22_ADDRESS 0x03B610u
#define common_animations_type_minus_26_poses_23_ADDRESS 0x03B61Eu
#define common_animations_type_minus_26_poses_24_ADDRESS 0x03B62Cu
#define common_animations_type_minus_26_poses_25_ADDRESS 0x03B63Au
#define common_animations_type_minus_26_poses_26_ADDRESS 0x03B648u
#define common_animations_type_minus_26_poses_27_ADDRESS 0x03B656u
#define common_animations_type_minus_26_poses_28_ADDRESS 0x03B664u
#define common_animations_type_minus_26_poses_29_ADDRESS 0x03B672u
#define common_animations_type_minus_26_poses_30_ADDRESS 0x03B680u
#define common_animations_type_minus_26_poses_31_ADDRESS 0x03B68Eu
#define common_animations_type_minus_26_poses_32_ADDRESS 0x03B69Cu
#define common_animations_type_minus_26_poses_33_ADDRESS 0x03B6AAu
#define common_animations_type_minus_26_poses_34_ADDRESS 0x03B6B8u
#define common_animations_type_minus_26_poses_35_ADDRESS 0x03B6C6u
#define common_animations_type_minus_26_poses_36_ADDRESS 0x03B6D4u
#define common_animations_type_minus_26_poses_37_ADDRESS 0x03B6E2u
#define common_animations_type_minus_26_poses_38_ADDRESS 0x03B6F0u
#define common_animations_type_minus_26_poses_39_ADDRESS 0x03B6FEu
#define common_animations_type_minus_26_poses_40_ADDRESS 0x03B70Cu
#define common_animations_type_minus_26_poses_41_ADDRESS 0x03B71Au
#define common_animations_type_minus_26_poses_42_ADDRESS 0x03B728u
#define common_animations_type_minus_26_poses_43_ADDRESS 0x03B736u
#define common_animations_type_minus_26_poses_44_ADDRESS 0x03B744u
#define common_animations_type_minus_26_poses_45_ADDRESS 0x03B752u
#define common_animations_type_minus_26_poses_46_ADDRESS 0x03B760u
#define common_animations_type_minus_26_poses_47_ADDRESS 0x03B76Eu
#define common_animations_type_minus_26_poses_48_ADDRESS 0x03B77Cu
#define common_animations_type_minus_26_poses_49_ADDRESS 0x03B78Au
#define common_animations_type_minus_26_poses_50_ADDRESS 0x03B798u
#define common_animations_type_minus_26_poses_51_ADDRESS 0x03B7A6u
#define common_animations_type_minus_26_poses_52_ADDRESS 0x03B7B4u
#define common_animations_type_minus_26_poses_53_ADDRESS 0x03B7C2u
#define common_animations_type_minus_26_poses_54_ADDRESS 0x03B7D0u
#define common_animations_type_minus_26_poses_55_ADDRESS 0x03B7DEu
#define common_animations_type_minus_26_poses_56_ADDRESS 0x03B7ECu
#define common_animations_type_minus_26_poses_57_ADDRESS 0x03B7FAu
#define common_animations_type_minus_26_poses_58_ADDRESS 0x03B808u
#define common_animations_type_minus_26_poses_59_ADDRESS 0x03B816u
#define common_animations_type_minus_26_poses_60_ADDRESS 0x03B824u
#define common_animations_type_minus_26_poses_61_ADDRESS 0x03B832u
#define common_animations_type_minus_26_poses_62_ADDRESS 0x03B840u
#define common_animations_type_minus_26_poses_63_ADDRESS 0x03B84Eu
#define common_animations_type_minus_26_poses_64_ADDRESS 0x03B85Cu
#define common_animations_type_minus_26_poses_65_ADDRESS 0x03B86Au
#define common_animations_type_minus_26_poses_66_ADDRESS 0x03B878u
#define common_animations_type_minus_26_poses_67_ADDRESS 0x03B886u
#define common_animations_type_minus_26_poses_68_ADDRESS 0x03B894u
#define common_animations_type_minus_26_poses_69_ADDRESS 0x03B8A2u
#define common_animations_type_minus_26_poses_70_ADDRESS 0x03B8B0u
#define common_animations_type_minus_26_poses_71_ADDRESS 0x03B8BEu
#define common_animations_type_minus_26_poses_72_ADDRESS 0x03B8CCu
#define common_animations_type_minus_26_poses_73_ADDRESS 0x03B8DAu
#define common_animations_type_minus_26_poses_74_ADDRESS 0x03B8E8u
#define common_animations_type_minus_26_poses_75_ADDRESS 0x03B8F6u
#define common_animations_type_minus_26_poses_76_ADDRESS 0x03B904u
#define common_animations_type_minus_26_poses_77_ADDRESS 0x03B912u
#define common_animations_type_minus_26_poses_78_ADDRESS 0x03B920u
#define common_animations_type_minus_26_poses_79_ADDRESS 0x03B92Eu
#define common_animations_type_minus_26_poses_80_ADDRESS 0x03B93Cu
#define common_animations_type_minus_26_poses_81_ADDRESS 0x03B94Au
#define common_animations_type_minus_26_poses_82_ADDRESS 0x03B958u
#define common_animations_type_minus_26_poses_83_ADDRESS 0x03B966u
#define common_animations_type_minus_26_poses_84_ADDRESS 0x03B974u
#define common_animations_type_minus_26_poses_85_ADDRESS 0x03B982u
#define common_animations_type_minus_26_poses_86_ADDRESS 0x03B990u
#define common_animations_type_minus_26_poses_87_ADDRESS 0x03B99Eu
#define common_animations_type_minus_26_poses_88_ADDRESS 0x03B9ACu
#define common_animations_type_minus_26_poses_89_ADDRESS 0x03B9BAu
#define common_animations_type_minus_26_poses_90_ADDRESS 0x03B9C8u
#define common_animations_type_minus_26_poses_91_ADDRESS 0x03B9D6u
#define common_animations_type_minus_26_poses_92_ADDRESS 0x03B9E4u
#define common_animations_type_minus_26_poses_93_ADDRESS 0x03B9F2u
#define common_animations_type_minus_26_poses_94_ADDRESS 0x03BA00u
#define common_animations_type_minus_26_poses_95_ADDRESS 0x03BA0Eu
#define common_animations_type_minus_26_poses_96_ADDRESS 0x03BA1Cu
#define common_animations_type_minus_26_poses_97_ADDRESS 0x03BA2Au
#define common_animations_type_minus_26_poses_98_ADDRESS 0x03BA38u
#define common_animations_type_minus_26_poses_99_ADDRESS 0x03BA46u
#define common_animations_type_minus_26_poses_100_ADDRESS 0x03BA54u
#define common_animations_type_minus_26_poses_101_ADDRESS 0x03BA62u
#define common_animations_type_minus_26_poses_102_ADDRESS 0x03BA70u
#define common_animations_type_minus_26_poses_103_ADDRESS 0x03BA7Eu
#define common_animations_type_minus_26_poses_104_ADDRESS 0x03BA8Cu
#define common_animations_type_minus_26_poses_105_ADDRESS 0x03BA9Au
#define common_animations_type_minus_26_poses_106_ADDRESS 0x03BAA8u
#define common_animations_type_minus_26_poses_107_ADDRESS 0x03BAB6u
#define common_animations_type_minus_26_poses_108_ADDRESS 0x03BAC4u
#define common_animations_type_minus_26_poses_109_ADDRESS 0x03BAD2u
#define common_animations_type_minus_26_poses_110_ADDRESS 0x03BAE0u
#define common_animations_type_minus_26_poses_111_ADDRESS 0x03BAEEu
#define common_animations_type_minus_26_poses_112_ADDRESS 0x03BAFCu
#define common_animations_type_minus_26_poses_113_ADDRESS 0x03BB0Au
#define common_animations_type_minus_26_poses_114_ADDRESS 0x03BB18u
#define common_animations_type_minus_26_poses_115_ADDRESS 0x03BB26u
#define common_animations_type_minus_26_poses_116_ADDRESS 0x03BB34u
#define common_animations_type_minus_26_poses_117_ADDRESS 0x03BB42u
#define common_animations_type_minus_26_poses_118_ADDRESS 0x03BB50u
#define common_animations_type_minus_26_poses_119_ADDRESS 0x03BB5Eu
#define common_animations_type_minus_26_poses_120_ADDRESS 0x03BB6Cu
#define common_animations_type_minus_26_poses_121_ADDRESS 0x03BB7Au
#define common_animations_type_minus_26_poses_122_ADDRESS 0x03BB88u
#define common_animations_type_minus_26_poses_123_ADDRESS 0x03BB96u
#define common_animations_type_minus_26_poses_124_ADDRESS 0x03BBA4u
#define common_animations_type_minus_26_poses_125_ADDRESS 0x03BBB2u
#define common_animations_type_minus_26_poses_126_ADDRESS 0x03BBC0u
#define common_animations_type_minus_26_poses_127_ADDRESS 0x03BBCEu
#define common_animations_type_minus_26_poses_156_ADDRESS 0x03BBDCu
#define common_animations_type_minus_26_poses_157_ADDRESS 0x03BBEAu
#define common_animations_type_minus_26_poses_158_ADDRESS 0x03BBF8u
#define common_animations_type_minus_26_poses_159_ADDRESS 0x03BC06u
#define common_animations_type_minus_26_poses_160_ADDRESS 0x03BC14u
#define common_animations_type_minus_26_poses_161_ADDRESS 0x03BC22u
#define common_animations_type_minus_26_poses_162_ADDRESS 0x03BC30u
#define common_animations_type_minus_26_poses_163_ADDRESS 0x03BC3Eu
#define common_animations_type_minus_26_poses_164_ADDRESS 0x03BC4Cu
#define common_animations_type_minus_26_poses_165_ADDRESS 0x03BC5Au
#define common_animations_type_minus_26_poses_166_ADDRESS 0x03BC68u
#define common_animations_type_minus_26_poses_167_ADDRESS 0x03BC76u
#define common_animations_type_minus_26_poses_168_ADDRESS 0x03BC84u
#define common_animations_type_minus_26_poses_169_ADDRESS 0x03BC92u
#define common_animations_type_minus_26_poses_170_ADDRESS 0x03BCA0u
#define common_animations_type_minus_26_poses_171_ADDRESS 0x03BCAEu
#define common_animations_type_minus_26_poses_172_ADDRESS 0x03BCBCu
#define common_animations_type_minus_26_poses_173_ADDRESS 0x03BCCAu
#define common_animations_type_minus_26_poses_174_ADDRESS 0x03BCD8u
#define common_animations_type_minus_26_poses_175_ADDRESS 0x03BCE6u
#define common_animations_type_minus_26_poses_176_ADDRESS 0x03BCF4u
#define common_animations_type_minus_26_poses_177_ADDRESS 0x03BD02u
#define common_animations_type_minus_26_poses_178_ADDRESS 0x03BD10u
#define common_animations_type_minus_26_poses_179_ADDRESS 0x03BD1Eu
#define common_animations_type_minus_26_poses_180_ADDRESS 0x03BD2Cu
#define common_animations_type_minus_26_poses_181_ADDRESS 0x03BD3Au
#define hawkeye_hank_hatfield_animations_ADDRESS 0x03BD48u
#define hawkeye_hank_hatfield_first_animation_ADDRESS 0x03BD4Cu
#define hawkeye_hank_hatfield_animations_0_ADDRESS 0x03BD7Cu
#define hawkeye_hank_hatfield_animations_0_stream_0_ADDRESS 0x03BD8Cu
#define hawkeye_hank_hatfield_animations_0_stream_1_ADDRESS 0x03BD9Cu
#define hawkeye_hank_hatfield_animations_0_stream_2_ADDRESS 0x03BDACu
#define hawkeye_hank_hatfield_animations_0_stream_3_ADDRESS 0x03BDBCu
#define hawkeye_hank_hatfield_animations_1_ADDRESS 0x03BDCCu
#define hawkeye_hank_hatfield_animations_1_stream_0_ADDRESS 0x03BDDCu
#define hawkeye_hank_hatfield_animations_1_stream_1_ADDRESS 0x03BE02u
#define hawkeye_hank_hatfield_animations_1_stream_2_ADDRESS 0x03BE20u
#define hawkeye_hank_hatfield_animations_1_stream_3_ADDRESS 0x03BE3Eu
#define hawkeye_hank_hatfield_animations_2_ADDRESS 0x03BE5Cu
#define hawkeye_hank_hatfield_animations_2_stream_0_ADDRESS 0x03BE6Cu
#define hawkeye_hank_hatfield_animations_2_stream_1_ADDRESS 0x03BE78u
#define hawkeye_hank_hatfield_animations_2_stream_2_ADDRESS 0x03BE80u
#define hawkeye_hank_hatfield_animations_2_stream_3_ADDRESS 0x03BE88u
#define hawkeye_hank_hatfield_animations_3_ADDRESS 0x03BE94u
#define hawkeye_hank_hatfield_animations_3_stream_0_ADDRESS 0x03BEA4u
#define hawkeye_hank_hatfield_animations_3_stream_1_ADDRESS 0x03BEB4u
#define hawkeye_hank_hatfield_animations_3_stream_2_ADDRESS 0x03BEC4u
#define hawkeye_hank_hatfield_animations_3_stream_3_ADDRESS 0x03BED4u
#define hawkeye_hank_hatfield_animations_4_ADDRESS 0x03BEF4u
#define hawkeye_hank_hatfield_animations_4_stream_0_ADDRESS 0x03BF04u
#define hawkeye_hank_hatfield_animations_4_stream_1_ADDRESS 0x03BF28u
#define hawkeye_hank_hatfield_animations_4_stream_2_ADDRESS 0x03BF44u
#define hawkeye_hank_hatfield_animations_4_stream_3_ADDRESS 0x03BF5Eu
#define hawkeye_hank_hatfield_animations_5_ADDRESS 0x03BF74u
#define hawkeye_hank_hatfield_animations_5_stream_0_ADDRESS 0x03BF84u
#define hawkeye_hank_hatfield_animations_5_stream_1_ADDRESS 0x03BF8Eu
#define hawkeye_hank_hatfield_animations_5_stream_2_ADDRESS 0x03BF98u
#define hawkeye_hank_hatfield_animations_5_stream_3_ADDRESS 0x03BFA2u
#define hawkeye_hank_hatfield_animations_6_ADDRESS 0x03BFACu
#define hawkeye_hank_hatfield_animations_6_stream_0_ADDRESS 0x03BFBCu
#define hawkeye_hank_hatfield_animations_6_stream_1_ADDRESS 0x03BFCCu
#define hawkeye_hank_hatfield_animations_6_stream_2_ADDRESS 0x03BFDCu
#define hawkeye_hank_hatfield_animations_6_stream_3_ADDRESS 0x03BFECu
#define hawkeye_hank_hatfield_animations_7_ADDRESS 0x03BFFCu
#define hawkeye_hank_hatfield_animations_7_stream_0_ADDRESS 0x03C00Cu
#define hawkeye_hank_hatfield_animations_7_stream_1_ADDRESS 0x03C01Eu
#define hawkeye_hank_hatfield_animations_7_stream_2_ADDRESS 0x03C030u
#define hawkeye_hank_hatfield_animations_7_stream_3_ADDRESS 0x03C042u
#define hawkeye_hank_hatfield_animations_8_ADDRESS 0x03C054u
#define hawkeye_hank_hatfield_animations_8_stream_0_ADDRESS 0x03C064u
#define hawkeye_hank_hatfield_animations_8_stream_1_ADDRESS 0x03C08Au
#define hawkeye_hank_hatfield_animations_8_stream_2_ADDRESS 0x03C0A8u
#define hawkeye_hank_hatfield_animations_8_stream_3_ADDRESS 0x03C0C6u
#define hawkeye_hank_hatfield_animations_9_ADDRESS 0x03C0E4u
#define hawkeye_hank_hatfield_animations_9_stream_ADDRESS 0x03C0E8u
#define hawkeye_hank_hatfield_animations_10_ADDRESS 0x03C0F4u
#define hawkeye_hank_hatfield_animations_10_stream_ADDRESS 0x03C0F8u
#define hawkeye_hank_hatfield_animations_11_ADDRESS 0x03C0FCu
#define hawkeye_hank_hatfield_animations_11_stream_0_ADDRESS 0x03C10Cu
#define hawkeye_hank_hatfield_animations_11_stream_1_ADDRESS 0x03C110u
#define hawkeye_hank_hatfield_animations_11_stream_2_ADDRESS 0x03C114u
#define hawkeye_hank_hatfield_animations_11_stream_3_ADDRESS 0x03C118u
#define hawkeye_hank_hatfield_animations_poses_ADDRESS 0x03C11Cu
#define hawkeye_hank_hatfield_animations_poses_0_ADDRESS 0x03C2B4u
#define hawkeye_hank_hatfield_animations_poses_1_ADDRESS 0x03C2D2u
#define hawkeye_hank_hatfield_animations_poses_2_ADDRESS 0x03C2F0u
#define hawkeye_hank_hatfield_animations_poses_3_ADDRESS 0x03C30Eu
#define hawkeye_hank_hatfield_animations_poses_4_ADDRESS 0x03C32Cu
#define hawkeye_hank_hatfield_animations_poses_5_ADDRESS 0x03C34Au
#define hawkeye_hank_hatfield_animations_poses_6_ADDRESS 0x03C368u
#define hawkeye_hank_hatfield_animations_poses_7_ADDRESS 0x03C386u
#define hawkeye_hank_hatfield_animations_poses_8_ADDRESS 0x03C3A4u
#define hawkeye_hank_hatfield_animations_poses_9_ADDRESS 0x03C3C2u
#define hawkeye_hank_hatfield_animations_poses_10_ADDRESS 0x03C3E0u
#define hawkeye_hank_hatfield_animations_poses_11_ADDRESS 0x03C3FEu
#define hawkeye_hank_hatfield_animations_poses_12_ADDRESS 0x03C41Cu
#define hawkeye_hank_hatfield_animations_poses_13_ADDRESS 0x03C43Au
#define hawkeye_hank_hatfield_animations_poses_14_ADDRESS 0x03C458u
#define hawkeye_hank_hatfield_animations_poses_15_ADDRESS 0x03C476u
#define hawkeye_hank_hatfield_animations_poses_16_ADDRESS 0x03C494u
#define hawkeye_hank_hatfield_animations_poses_17_ADDRESS 0x03C4B2u
#define hawkeye_hank_hatfield_animations_poses_18_ADDRESS 0x03C4D0u
#define hawkeye_hank_hatfield_animations_poses_19_ADDRESS 0x03C4EEu
#define hawkeye_hank_hatfield_animations_poses_20_ADDRESS 0x03C50Cu
#define hawkeye_hank_hatfield_animations_poses_21_ADDRESS 0x03C52Au
#define hawkeye_hank_hatfield_animations_poses_22_ADDRESS 0x03C548u
#define hawkeye_hank_hatfield_animations_poses_23_ADDRESS 0x03C566u
#define hawkeye_hank_hatfield_animations_poses_24_ADDRESS 0x03C584u
#define hawkeye_hank_hatfield_animations_poses_25_ADDRESS 0x03C5A2u
#define hawkeye_hank_hatfield_animations_poses_26_ADDRESS 0x03C5C0u
#define hawkeye_hank_hatfield_animations_poses_27_ADDRESS 0x03C5DEu
#define hawkeye_hank_hatfield_animations_poses_28_ADDRESS 0x03C5FCu
#define hawkeye_hank_hatfield_animations_poses_29_ADDRESS 0x03C61Au
#define hawkeye_hank_hatfield_animations_poses_30_ADDRESS 0x03C638u
#define hawkeye_hank_hatfield_animations_poses_31_ADDRESS 0x03C656u
#define hawkeye_hank_hatfield_animations_poses_32_ADDRESS 0x03C674u
#define hawkeye_hank_hatfield_animations_poses_33_ADDRESS 0x03C692u
#define hawkeye_hank_hatfield_animations_poses_34_ADDRESS 0x03C6B0u
#define hawkeye_hank_hatfield_animations_poses_35_ADDRESS 0x03C6CEu
#define hawkeye_hank_hatfield_animations_poses_36_ADDRESS 0x03C6ECu
#define hawkeye_hank_hatfield_animations_poses_37_ADDRESS 0x03C70Au
#define hawkeye_hank_hatfield_animations_poses_38_ADDRESS 0x03C728u
#define hawkeye_hank_hatfield_animations_poses_39_ADDRESS 0x03C746u
#define hawkeye_hank_hatfield_animations_poses_40_ADDRESS 0x03C764u
#define hawkeye_hank_hatfield_animations_poses_41_ADDRESS 0x03C782u
#define hawkeye_hank_hatfield_animations_poses_42_ADDRESS 0x03C7A0u
#define hawkeye_hank_hatfield_animations_poses_43_ADDRESS 0x03C7BEu
#define hawkeye_hank_hatfield_animations_poses_44_ADDRESS 0x03C7DCu
#define hawkeye_hank_hatfield_animations_poses_45_ADDRESS 0x03C7FAu
#define hawkeye_hank_hatfield_animations_poses_46_ADDRESS 0x03C818u
#define hawkeye_hank_hatfield_animations_poses_47_ADDRESS 0x03C836u
#define hawkeye_hank_hatfield_animations_poses_48_ADDRESS 0x03C854u
#define hawkeye_hank_hatfield_animations_poses_49_ADDRESS 0x03C872u
#define hawkeye_hank_hatfield_animations_poses_50_ADDRESS 0x03C890u
#define hawkeye_hank_hatfield_animations_poses_51_ADDRESS 0x03C8AEu
#define hawkeye_hank_hatfield_animations_poses_52_ADDRESS 0x03C8CCu
#define hawkeye_hank_hatfield_animations_poses_53_ADDRESS 0x03C8EAu
#define hawkeye_hank_hatfield_animations_poses_54_ADDRESS 0x03C908u
#define hawkeye_hank_hatfield_animations_poses_55_ADDRESS 0x03C926u
#define hawkeye_hank_hatfield_animations_poses_56_ADDRESS 0x03C944u
#define hawkeye_hank_hatfield_animations_poses_57_ADDRESS 0x03C962u
#define hawkeye_hank_hatfield_animations_poses_58_ADDRESS 0x03C980u
#define hawkeye_hank_hatfield_animations_poses_59_ADDRESS 0x03C99Eu
#define hawkeye_hank_hatfield_animations_poses_60_ADDRESS 0x03C9BCu
#define hawkeye_hank_hatfield_animations_poses_61_ADDRESS 0x03C9DAu
#define hawkeye_hank_hatfield_animations_poses_62_ADDRESS 0x03C9F8u
#define hawkeye_hank_hatfield_animations_poses_63_ADDRESS 0x03CA16u
#define hawkeye_hank_hatfield_animations_poses_64_ADDRESS 0x03CA34u
#define hawkeye_hank_hatfield_animations_poses_65_ADDRESS 0x03CA52u
#define hawkeye_hank_hatfield_animations_poses_66_ADDRESS 0x03CA70u
#define hawkeye_hank_hatfield_animations_poses_67_ADDRESS 0x03CA8Eu
#define hawkeye_hank_hatfield_animations_poses_68_ADDRESS 0x03CAACu
#define hawkeye_hank_hatfield_animations_poses_69_ADDRESS 0x03CACAu
#define hawkeye_hank_hatfield_animations_poses_70_ADDRESS 0x03CAE8u
#define hawkeye_hank_hatfield_animations_poses_71_ADDRESS 0x03CB06u
#define hawkeye_hank_hatfield_animations_poses_72_ADDRESS 0x03CB24u
#define hawkeye_hank_hatfield_animations_poses_73_ADDRESS 0x03CB42u
#define hawkeye_hank_hatfield_animations_poses_74_ADDRESS 0x03CB60u
#define hawkeye_hank_hatfield_animations_poses_75_ADDRESS 0x03CB7Eu
#define hawkeye_hank_hatfield_animations_poses_76_ADDRESS 0x03CB9Cu
#define hawkeye_hank_hatfield_animations_poses_77_ADDRESS 0x03CBBAu
#define hawkeye_hank_hatfield_animations_poses_78_ADDRESS 0x03CBD8u
#define hawkeye_hank_hatfield_animations_poses_79_ADDRESS 0x03CBF6u
#define hawkeye_hank_hatfield_animations_poses_80_ADDRESS 0x03CC14u
#define hawkeye_hank_hatfield_animations_poses_81_ADDRESS 0x03CC32u
#define hawkeye_hank_hatfield_animations_poses_82_ADDRESS 0x03CC50u
#define hawkeye_hank_hatfield_animations_poses_83_ADDRESS 0x03CC6Eu
#define hawkeye_hank_hatfield_animations_poses_84_ADDRESS 0x03CC8Cu
#define hawkeye_hank_hatfield_animations_poses_85_ADDRESS 0x03CCAAu
#define hawkeye_hank_hatfield_animations_poses_86_ADDRESS 0x03CCC8u
#define hawkeye_hank_hatfield_animations_poses_87_ADDRESS 0x03CCE6u
#define hawkeye_hank_hatfield_animations_poses_88_ADDRESS 0x03CD04u
#define hawkeye_hank_hatfield_animations_poses_89_ADDRESS 0x03CD22u
#define hawkeye_hank_hatfield_animations_poses_90_ADDRESS 0x03CD40u
#define hawkeye_hank_hatfield_animations_poses_91_ADDRESS 0x03CD5Eu
#define hawkeye_hank_hatfield_animations_poses_92_ADDRESS 0x03CD7Cu
#define hawkeye_hank_hatfield_animations_poses_93_ADDRESS 0x03CD9Au
#define hawkeye_hank_hatfield_animations_poses_94_ADDRESS 0x03CDB8u
#define hawkeye_hank_hatfield_animations_poses_95_ADDRESS 0x03CDD6u
#define hawkeye_hank_hatfield_animations_poses_96_ADDRESS 0x03CDF4u
#define hawkeye_hank_hatfield_animations_poses_97_ADDRESS 0x03CE12u
#define hawkeye_hank_hatfield_animations_poses_98_ADDRESS 0x03CE30u
#define hawkeye_hank_hatfield_animations_poses_99_ADDRESS 0x03CE4Eu
#define hawkeye_hank_hatfield_animations_poses_100_ADDRESS 0x03CE6Cu
#define hawkeye_hank_hatfield_animations_poses_101_ADDRESS 0x03CE8Au
#define hawkeye_hank_hatfield_animations_poses_0_array_0_ADDRESS 0x03CEA8u
#define hawkeye_hank_hatfield_animations_poses_1_array_0_ADDRESS 0x03CEB1u
#define hawkeye_hank_hatfield_animations_poses_4_array_0_ADDRESS 0x03CEB3u
#define hawkeye_hank_hatfield_animations_poses_48_array_0_ADDRESS 0x03CEB7u
#define pose_array_03ceb9_ADDRESS 0x03CEB9u
#define hawkeye_hank_hatfield_animations_poses_2_array_0_ADDRESS 0x03CEBCu
#define hawkeye_hank_hatfield_animations_poses_47_array_0_ADDRESS 0x03CEC0u
#define pose_array_03cec2_ADDRESS 0x03CEC2u
#define hawkeye_hank_hatfield_animations_poses_40_array_0_ADDRESS 0x03CEC5u
#define hawkeye_hank_hatfield_animations_poses_41_array_0_ADDRESS 0x03CEC7u
#define hawkeye_hank_hatfield_animations_poses_69_array_0_ADDRESS 0x03CEC8u
#define hawkeye_hank_hatfield_animations_poses_50_array_0_ADDRESS 0x03CED0u
#define pose_array_03ced2_ADDRESS 0x03CED2u
#define hawkeye_hank_hatfield_animations_poses_70_array_0_ADDRESS 0x03CED8u
#define hawkeye_hank_hatfield_animations_poses_71_array_0_ADDRESS 0x03CEE8u
#define hawkeye_hank_hatfield_animations_poses_72_array_0_ADDRESS 0x03CEF8u
#define hawkeye_hank_hatfield_animations_poses_75_array_0_ADDRESS 0x03CF08u
#define hawkeye_hank_hatfield_animations_poses_98_array_0_ADDRESS 0x03CF18u
#define hawkeye_hank_hatfield_animations_poses_0_array_1_ADDRESS 0x03CF19u
#define hawkeye_hank_hatfield_animations_poses_1_array_1_ADDRESS 0x03CF1Au
#define hawkeye_hank_hatfield_animations_poses_98_array_1_ADDRESS 0x03CF2Au
#define hawkeye_hank_hatfield_animations_poses_101_array_1_ADDRESS 0x03CF2Bu
#define hawkeye_hank_hatfield_animations_poses_0_array_2_ADDRESS 0x03CF2Cu
#define hawkeye_hank_hatfield_animations_poses_1_array_2_ADDRESS 0x03CF2Eu
#define hawkeye_hank_hatfield_animations_poses_5_array_2_ADDRESS 0x03CF30u
#define hawkeye_hank_hatfield_animations_poses_6_array_2_ADDRESS 0x03CF32u
#define hawkeye_hank_hatfield_animations_poses_7_array_2_ADDRESS 0x03CF34u
#define hawkeye_hank_hatfield_animations_poses_8_array_2_ADDRESS 0x03CF36u
#define hawkeye_hank_hatfield_animations_poses_9_array_2_ADDRESS 0x03CF38u
#define hawkeye_hank_hatfield_animations_poses_10_array_2_ADDRESS 0x03CF3Au
#define hawkeye_hank_hatfield_animations_poses_11_array_2_ADDRESS 0x03CF3Cu
#define hawkeye_hank_hatfield_animations_poses_12_array_2_ADDRESS 0x03CF3Eu
#define hawkeye_hank_hatfield_animations_poses_13_array_2_ADDRESS 0x03CF40u
#define hawkeye_hank_hatfield_animations_poses_14_array_2_ADDRESS 0x03CF42u
#define hawkeye_hank_hatfield_animations_poses_15_array_2_ADDRESS 0x03CF44u
#define hawkeye_hank_hatfield_animations_poses_4_array_2_ADDRESS 0x03CF46u
#define hawkeye_hank_hatfield_animations_poses_17_array_2_ADDRESS 0x03CF58u
#define hawkeye_hank_hatfield_animations_poses_18_array_2_ADDRESS 0x03CF6Au
#define hawkeye_hank_hatfield_animations_poses_19_array_2_ADDRESS 0x03CF7Cu
#define hawkeye_hank_hatfield_animations_poses_20_array_2_ADDRESS 0x03CF8Eu
#define hawkeye_hank_hatfield_animations_poses_21_array_2_ADDRESS 0x03CFA0u
#define hawkeye_hank_hatfield_animations_poses_22_array_2_ADDRESS 0x03CFB2u
#define hawkeye_hank_hatfield_animations_poses_23_array_2_ADDRESS 0x03CFC4u
#define hawkeye_hank_hatfield_animations_poses_24_array_2_ADDRESS 0x03CFD6u
#define hawkeye_hank_hatfield_animations_poses_25_array_2_ADDRESS 0x03CFD8u
#define hawkeye_hank_hatfield_animations_poses_26_array_2_ADDRESS 0x03CFDAu
#define hawkeye_hank_hatfield_animations_poses_27_array_2_ADDRESS 0x03CFDCu
#define hawkeye_hank_hatfield_animations_poses_28_array_2_ADDRESS 0x03CFDEu
#define hawkeye_hank_hatfield_animations_poses_29_array_2_ADDRESS 0x03CFE0u
#define hawkeye_hank_hatfield_animations_poses_30_array_2_ADDRESS 0x03CFE2u
#define hawkeye_hank_hatfield_animations_poses_31_array_2_ADDRESS 0x03CFE4u
#define hawkeye_hank_hatfield_animations_poses_32_array_2_ADDRESS 0x03CFE6u
#define hawkeye_hank_hatfield_animations_poses_33_array_2_ADDRESS 0x03CFE8u
#define hawkeye_hank_hatfield_animations_poses_34_array_2_ADDRESS 0x03CFEAu
#define hawkeye_hank_hatfield_animations_poses_35_array_2_ADDRESS 0x03CFECu
#define hawkeye_hank_hatfield_animations_poses_36_array_2_ADDRESS 0x03CFEEu
#define hawkeye_hank_hatfield_animations_poses_37_array_2_ADDRESS 0x03CFF0u
#define pose_array_03cff2_ADDRESS 0x03CFF2u
#define hawkeye_hank_hatfield_animations_poses_39_array_2_ADDRESS 0x03CFF4u
#define hawkeye_hank_hatfield_animations_poses_40_array_2_ADDRESS 0x03CFF6u
#define hawkeye_hank_hatfield_animations_poses_41_array_2_ADDRESS 0x03CFF8u
#define hawkeye_hank_hatfield_animations_poses_42_array_2_ADDRESS 0x03CFFAu
#define hawkeye_hank_hatfield_animations_poses_2_array_2_ADDRESS 0x03CFFCu
#define hawkeye_hank_hatfield_animations_poses_3_array_2_ADDRESS 0x03D00Eu
#define hawkeye_hank_hatfield_animations_poses_43_array_2_ADDRESS 0x03D020u
#define hawkeye_hank_hatfield_animations_poses_44_array_2_ADDRESS 0x03D022u
#define hawkeye_hank_hatfield_animations_poses_45_array_2_ADDRESS 0x03D024u
#define hawkeye_hank_hatfield_animations_poses_46_array_2_ADDRESS 0x03D028u
#define hawkeye_hank_hatfield_animations_poses_47_array_2_ADDRESS 0x03D02Cu
#define hawkeye_hank_hatfield_animations_poses_48_array_2_ADDRESS 0x03D030u
#define hawkeye_hank_hatfield_animations_poses_49_array_2_ADDRESS 0x03D034u
#define hawkeye_hank_hatfield_animations_poses_50_array_2_ADDRESS 0x03D038u
#define hawkeye_hank_hatfield_animations_poses_51_array_2_ADDRESS 0x03D03Cu
#define hawkeye_hank_hatfield_animations_poses_52_array_2_ADDRESS 0x03D040u
#define hawkeye_hank_hatfield_animations_poses_53_array_2_ADDRESS 0x03D044u
#define hawkeye_hank_hatfield_animations_poses_54_array_2_ADDRESS 0x03D048u
#define hawkeye_hank_hatfield_animations_poses_55_array_2_ADDRESS 0x03D04Cu
#define hawkeye_hank_hatfield_animations_poses_56_array_2_ADDRESS 0x03D04Eu
#define hawkeye_hank_hatfield_animations_poses_57_array_2_ADDRESS 0x03D050u
#define hawkeye_hank_hatfield_animations_poses_58_array_2_ADDRESS 0x03D052u
#define hawkeye_hank_hatfield_animations_poses_59_array_2_ADDRESS 0x03D054u
#define hawkeye_hank_hatfield_animations_poses_60_array_2_ADDRESS 0x03D056u
#define hawkeye_hank_hatfield_animations_poses_61_array_2_ADDRESS 0x03D05Au
#define hawkeye_hank_hatfield_animations_poses_62_array_2_ADDRESS 0x03D05Eu
#define hawkeye_hank_hatfield_animations_poses_63_array_2_ADDRESS 0x03D062u
#define hawkeye_hank_hatfield_animations_poses_64_array_2_ADDRESS 0x03D066u
#define hawkeye_hank_hatfield_animations_poses_65_array_2_ADDRESS 0x03D06Au
#define hawkeye_hank_hatfield_animations_poses_66_array_2_ADDRESS 0x03D06Eu
#define hawkeye_hank_hatfield_animations_poses_81_array_2_ADDRESS 0x03D072u
#define hawkeye_hank_hatfield_animations_poses_82_array_2_ADDRESS 0x03D074u
#define hawkeye_hank_hatfield_animations_poses_83_array_2_ADDRESS 0x03D076u
#define hawkeye_hank_hatfield_animations_poses_84_array_2_ADDRESS 0x03D078u
#define hawkeye_hank_hatfield_animations_poses_85_array_2_ADDRESS 0x03D07Au
#define hawkeye_hank_hatfield_animations_poses_69_array_2_ADDRESS 0x03D07Cu
#define hawkeye_hank_hatfield_animations_poses_70_array_2_ADDRESS 0x03D09Cu
#define hawkeye_hank_hatfield_animations_poses_71_array_2_ADDRESS 0x03D0BCu
#define hawkeye_hank_hatfield_animations_poses_72_array_2_ADDRESS 0x03D0DCu
#define hawkeye_hank_hatfield_animations_poses_73_array_2_ADDRESS 0x03D0FCu
#define hawkeye_hank_hatfield_animations_poses_74_array_2_ADDRESS 0x03D11Cu
#define hawkeye_hank_hatfield_animations_poses_75_array_2_ADDRESS 0x03D13Cu
#define hawkeye_hank_hatfield_animations_poses_76_array_2_ADDRESS 0x03D15Cu
#define hawkeye_hank_hatfield_animations_poses_77_array_2_ADDRESS 0x03D17Cu
#define hawkeye_hank_hatfield_animations_poses_78_array_2_ADDRESS 0x03D19Cu
#define hawkeye_hank_hatfield_animations_poses_79_array_2_ADDRESS 0x03D1BCu
#define hawkeye_hank_hatfield_animations_poses_80_array_2_ADDRESS 0x03D1DCu
#define hawkeye_hank_hatfield_animations_poses_86_array_2_ADDRESS 0x03D1FCu
#define hawkeye_hank_hatfield_animations_poses_87_array_2_ADDRESS 0x03D1FEu
#define hawkeye_hank_hatfield_animations_poses_88_array_2_ADDRESS 0x03D200u
#define hawkeye_hank_hatfield_animations_poses_89_array_2_ADDRESS 0x03D202u
#define hawkeye_hank_hatfield_animations_poses_90_array_2_ADDRESS 0x03D204u
#define hawkeye_hank_hatfield_animations_poses_91_array_2_ADDRESS 0x03D206u
#define hawkeye_hank_hatfield_animations_poses_92_array_2_ADDRESS 0x03D208u
#define hawkeye_hank_hatfield_animations_poses_93_array_2_ADDRESS 0x03D20Au
#define hawkeye_hank_hatfield_animations_poses_94_array_2_ADDRESS 0x03D20Cu
#define hawkeye_hank_hatfield_animations_poses_95_array_2_ADDRESS 0x03D20Eu
#define hawkeye_hank_hatfield_animations_poses_96_array_2_ADDRESS 0x03D210u
#define hawkeye_hank_hatfield_animations_poses_97_array_2_ADDRESS 0x03D212u
#define hawkeye_hank_hatfield_animations_poses_98_array_2_ADDRESS 0x03D214u
#define hawkeye_hank_hatfield_animations_poses_99_array_2_ADDRESS 0x03D216u
#define hawkeye_hank_hatfield_animations_poses_100_array_2_ADDRESS 0x03D218u
#define hawkeye_hank_hatfield_animations_poses_101_array_2_ADDRESS 0x03D21Au
#define hawkeye_hank_hatfield_animations_poses_0_array_3_ADDRESS 0x03D21Cu
#define hawkeye_hank_hatfield_animations_poses_0_array_4_ADDRESS 0x03D22Cu
#define hawkeye_hank_hatfield_animations_poses_5_array_4_ADDRESS 0x03D230u
#define hawkeye_hank_hatfield_animations_poses_6_array_4_ADDRESS 0x03D232u
#define hawkeye_hank_hatfield_animations_poses_7_array_4_ADDRESS 0x03D234u
#define hawkeye_hank_hatfield_animations_poses_9_array_4_ADDRESS 0x03D236u
#define hawkeye_hank_hatfield_animations_poses_4_array_4_ADDRESS 0x03D238u
#define hawkeye_hank_hatfield_animations_poses_19_array_4_ADDRESS 0x03D24Au
#define hawkeye_hank_hatfield_animations_poses_21_array_4_ADDRESS 0x03D25Cu
#define hawkeye_hank_hatfield_animations_poses_23_array_4_ADDRESS 0x03D26Eu
#define hawkeye_hank_hatfield_animations_poses_26_array_4_ADDRESS 0x03D280u
#define hawkeye_hank_hatfield_animations_poses_27_array_4_ADDRESS 0x03D282u
#define hawkeye_hank_hatfield_animations_poses_28_array_4_ADDRESS 0x03D284u
#define hawkeye_hank_hatfield_animations_poses_29_array_4_ADDRESS 0x03D286u
#define hawkeye_hank_hatfield_animations_poses_30_array_4_ADDRESS 0x03D288u
#define hawkeye_hank_hatfield_animations_poses_31_array_4_ADDRESS 0x03D28Au
#define hawkeye_hank_hatfield_animations_poses_35_array_4_ADDRESS 0x03D28Cu
#define hawkeye_hank_hatfield_animations_poses_39_array_4_ADDRESS 0x03D28Eu
#define hawkeye_hank_hatfield_animations_poses_40_array_4_ADDRESS 0x03D290u
#define hawkeye_hank_hatfield_animations_poses_18_array_4_ADDRESS 0x03D292u
#define hawkeye_hank_hatfield_animations_poses_2_array_4_ADDRESS 0x03D2A4u
#define hawkeye_hank_hatfield_animations_poses_41_array_4_ADDRESS 0x03D2B6u
#define hawkeye_hank_hatfield_animations_poses_47_array_4_ADDRESS 0x03D2B8u
#define hawkeye_hank_hatfield_animations_poses_48_array_4_ADDRESS 0x03D2BCu
#define hawkeye_hank_hatfield_animations_poses_49_array_4_ADDRESS 0x03D2C0u
#define hawkeye_hank_hatfield_animations_poses_50_array_4_ADDRESS 0x03D2C4u
#define hawkeye_hank_hatfield_animations_poses_51_array_4_ADDRESS 0x03D2C8u
#define hawkeye_hank_hatfield_animations_poses_52_array_4_ADDRESS 0x03D2CCu
#define hawkeye_hank_hatfield_animations_poses_53_array_4_ADDRESS 0x03D2D0u
#define hawkeye_hank_hatfield_animations_poses_54_array_4_ADDRESS 0x03D2D4u
#define hawkeye_hank_hatfield_animations_poses_55_array_4_ADDRESS 0x03D2D8u
#define hawkeye_hank_hatfield_animations_poses_56_array_4_ADDRESS 0x03D2DAu
#define hawkeye_hank_hatfield_animations_poses_57_array_4_ADDRESS 0x03D2DCu
#define hawkeye_hank_hatfield_animations_poses_58_array_4_ADDRESS 0x03D2DEu
#define hawkeye_hank_hatfield_animations_poses_59_array_4_ADDRESS 0x03D2E0u
#define hawkeye_hank_hatfield_animations_poses_66_array_4_ADDRESS 0x03D2E2u
#define hawkeye_hank_hatfield_animations_poses_67_array_4_ADDRESS 0x03D2E6u
#define hawkeye_hank_hatfield_animations_poses_42_array_4_ADDRESS 0x03D2EAu
#define hawkeye_hank_hatfield_animations_poses_60_array_4_ADDRESS 0x03D2ECu
#define hawkeye_hank_hatfield_animations_poses_68_array_4_ADDRESS 0x03D2F0u
#define hawkeye_hank_hatfield_animations_poses_69_array_4_ADDRESS 0x03D2F4u
#define hawkeye_hank_hatfield_animations_poses_70_array_4_ADDRESS 0x03D314u
#define hawkeye_hank_hatfield_animations_poses_71_array_4_ADDRESS 0x03D334u
#define hawkeye_hank_hatfield_animations_poses_72_array_4_ADDRESS 0x03D354u
#define hawkeye_hank_hatfield_animations_poses_74_array_4_ADDRESS 0x03D374u
#define hawkeye_hank_hatfield_animations_poses_75_array_4_ADDRESS 0x03D394u
#define hawkeye_hank_hatfield_animations_poses_76_array_4_ADDRESS 0x03D3B4u
#define hawkeye_hank_hatfield_animations_poses_79_array_4_ADDRESS 0x03D3D4u
#define hawkeye_hank_hatfield_animations_poses_80_array_4_ADDRESS 0x03D3F4u
#define hawkeye_hank_hatfield_animations_poses_88_array_4_ADDRESS 0x03D414u
#define hawkeye_hank_hatfield_animations_poses_89_array_4_ADDRESS 0x03D416u
#define hawkeye_hank_hatfield_animations_poses_90_array_4_ADDRESS 0x03D418u
#define hawkeye_hank_hatfield_animations_poses_91_array_4_ADDRESS 0x03D41Au
#define hawkeye_hank_hatfield_animations_poses_92_array_4_ADDRESS 0x03D41Cu
#define hawkeye_hank_hatfield_animations_poses_93_array_4_ADDRESS 0x03D41Eu
#define hawkeye_hank_hatfield_animations_poses_94_array_4_ADDRESS 0x03D420u
#define hawkeye_hank_hatfield_animations_poses_0_array_5_ADDRESS 0x03D422u
#define hawkeye_hank_hatfield_animations_poses_0_array_6_ADDRESS 0x03D432u
#define hawkeye_hank_hatfield_animations_poses_2_array_6_ADDRESS 0x03D43Au
#define hawkeye_hank_hatfield_animations_poses_60_array_6_ADDRESS 0x03D45Eu
#define hawkeye_hank_hatfield_animations_poses_98_array_6_ADDRESS 0x03D49Eu
#define hawkeye_hank_hatfield_animations_poses_101_array_6_ADDRESS 0x03D4A2u
#define common_animations_type_minus_18_ADDRESS 0x03D4A6u
#define common_type_minus_18_first_animation_ADDRESS 0x03D4AAu
#define common_animations_type_minus_18_0_ADDRESS 0x03D4D6u
#define common_animations_type_minus_18_0_stream_0_ADDRESS 0x03D4E6u
#define common_animations_type_minus_18_0_stream_1_ADDRESS 0x03D510u
#define common_animations_type_minus_18_0_stream_2_ADDRESS 0x03D52Au
#define common_animations_type_minus_18_0_stream_3_ADDRESS 0x03D544u
#define common_animations_type_minus_18_1_ADDRESS 0x03D548u
#define common_animations_type_minus_18_1_stream_0_ADDRESS 0x03D558u
#define common_animations_type_minus_18_1_stream_1_ADDRESS 0x03D58Au
#define common_animations_type_minus_18_1_stream_2_ADDRESS 0x03D5B4u
#define common_animations_type_minus_18_2_ADDRESS 0x03D5DEu
#define common_animations_type_minus_18_2_stream_0_ADDRESS 0x03D5EEu
#define common_animations_type_minus_18_2_stream_1_ADDRESS 0x03D606u
#define common_animations_type_minus_18_2_stream_2_ADDRESS 0x03D61Eu
#define common_animations_type_minus_18_2_stream_3_ADDRESS 0x03D636u
#define common_animations_type_minus_18_3_ADDRESS 0x03D64Eu
#define common_animations_type_minus_18_3_stream_1_ADDRESS 0x03D65Eu
#define common_animations_type_minus_18_3_stream_2_ADDRESS 0x03D676u
#define common_animations_type_minus_18_3_stream_3_ADDRESS 0x03D68Eu
#define common_animations_type_minus_18_4_ADDRESS 0x03D6A6u
#define common_animations_type_minus_18_4_stream_0_ADDRESS 0x03D6B6u
#define common_animations_type_minus_18_4_stream_1_ADDRESS 0x03D6D4u
#define common_animations_type_minus_18_4_stream_2_ADDRESS 0x03D6E4u
#define common_animations_type_minus_18_5_ADDRESS 0x03D6F4u
#define common_animations_type_minus_18_5_stream_0_ADDRESS 0x03D704u
#define common_animations_type_minus_18_5_stream_1_ADDRESS 0x03D70Eu
#define common_animations_type_minus_18_6_ADDRESS 0x03D718u
#define common_animations_type_minus_18_6_stream_0_ADDRESS 0x03D720u
#define common_animations_type_minus_18_7_ADDRESS 0x03D724u
#define common_animations_type_minus_18_7_stream_0_ADDRESS 0x03D734u
#define common_animations_type_minus_18_7_stream_1_ADDRESS 0x03D738u
#define common_animations_type_minus_18_7_stream_2_ADDRESS 0x03D73Cu
#define common_animations_type_minus_18_8_ADDRESS 0x03D740u
#define common_animations_type_minus_18_8_stream_0_ADDRESS 0x03D750u
#define common_animations_type_minus_18_8_stream_1_ADDRESS 0x03D758u
#define common_animations_type_minus_18_9_ADDRESS 0x03D760u
#define common_animations_type_minus_18_9_stream_0_ADDRESS 0x03D770u
#define common_animations_type_minus_18_10_ADDRESS 0x03D780u
#define common_animations_type_minus_18_10_stream_0_ADDRESS 0x03D788u
#define common_animations_type_minus_18_10_stream_1_ADDRESS 0x03D7A4u
#define common_animations_type_minus_18_poses_ADDRESS 0x03D7C0u
#define common_animations_type_minus_18_poses_0_ADDRESS 0x03D8D8u
#define common_animations_type_minus_18_poses_1_ADDRESS 0x03D8E6u
#define common_animations_type_minus_18_poses_2_ADDRESS 0x03D8F4u
#define common_animations_type_minus_18_poses_3_ADDRESS 0x03D902u
#define common_animations_type_minus_18_poses_4_ADDRESS 0x03D910u
#define common_animations_type_minus_18_poses_5_ADDRESS 0x03D91Eu
#define common_animations_type_minus_18_poses_6_ADDRESS 0x03D92Cu
#define common_animations_type_minus_18_poses_7_ADDRESS 0x03D93Au
#define common_animations_type_minus_18_poses_8_ADDRESS 0x03D948u
#define common_animations_type_minus_18_poses_9_ADDRESS 0x03D956u
#define common_animations_type_minus_18_poses_10_ADDRESS 0x03D964u
#define common_animations_type_minus_18_poses_11_ADDRESS 0x03D972u
#define common_animations_type_minus_18_poses_12_ADDRESS 0x03D980u
#define common_animations_type_minus_18_poses_13_ADDRESS 0x03D98Eu
#define common_animations_type_minus_18_poses_14_ADDRESS 0x03D99Cu
#define common_animations_type_minus_18_poses_15_ADDRESS 0x03D9AAu
#define common_animations_type_minus_18_poses_16_ADDRESS 0x03D9B8u
#define common_animations_type_minus_18_poses_17_ADDRESS 0x03D9C6u
#define common_animations_type_minus_18_poses_18_ADDRESS 0x03D9D4u
#define common_animations_type_minus_18_poses_19_ADDRESS 0x03D9E2u
#define common_animations_type_minus_18_poses_20_ADDRESS 0x03D9F0u
#define common_animations_type_minus_18_poses_21_ADDRESS 0x03D9FEu
#define common_animations_type_minus_18_poses_22_ADDRESS 0x03DA0Cu
#define common_animations_type_minus_18_poses_23_ADDRESS 0x03DA1Au
#define common_animations_type_minus_18_poses_24_ADDRESS 0x03DA28u
#define common_animations_type_minus_18_poses_25_ADDRESS 0x03DA36u
#define common_animations_type_minus_18_poses_26_ADDRESS 0x03DA44u
#define common_animations_type_minus_18_poses_27_ADDRESS 0x03DA52u
#define common_animations_type_minus_18_poses_28_ADDRESS 0x03DA60u
#define common_animations_type_minus_18_poses_29_ADDRESS 0x03DA6Eu
#define common_animations_type_minus_18_poses_30_ADDRESS 0x03DA7Cu
#define common_animations_type_minus_18_poses_31_ADDRESS 0x03DA8Au
#define common_animations_type_minus_18_poses_32_ADDRESS 0x03DA98u
#define common_animations_type_minus_18_poses_33_ADDRESS 0x03DAA6u
#define common_animations_type_minus_18_poses_34_ADDRESS 0x03DAB4u
#define common_animations_type_minus_18_poses_35_ADDRESS 0x03DAC2u
#define common_animations_type_minus_18_poses_36_ADDRESS 0x03DAD0u
#define common_animations_type_minus_18_poses_37_ADDRESS 0x03DADEu
#define common_animations_type_minus_18_poses_38_ADDRESS 0x03DAECu
#define common_animations_type_minus_18_poses_39_ADDRESS 0x03DAFAu
#define common_animations_type_minus_18_poses_40_ADDRESS 0x03DB08u
#define common_animations_type_minus_18_poses_41_ADDRESS 0x03DB16u
#define common_animations_type_minus_18_poses_42_ADDRESS 0x03DB24u
#define common_animations_type_minus_18_poses_43_ADDRESS 0x03DB32u
#define common_animations_type_minus_18_poses_44_ADDRESS 0x03DB40u
#define common_animations_type_minus_18_poses_45_ADDRESS 0x03DB4Eu
#define common_animations_type_minus_18_poses_46_ADDRESS 0x03DB5Cu
#define common_animations_type_minus_18_poses_47_ADDRESS 0x03DB6Au
#define common_animations_type_minus_18_poses_48_ADDRESS 0x03DB78u
#define common_animations_type_minus_18_poses_49_ADDRESS 0x03DB86u
#define common_animations_type_minus_18_poses_50_ADDRESS 0x03DB94u
#define common_animations_type_minus_18_poses_51_ADDRESS 0x03DBA2u
#define common_animations_type_minus_18_poses_52_ADDRESS 0x03DBB0u
#define common_animations_type_minus_18_poses_53_ADDRESS 0x03DBBEu
#define common_animations_type_minus_18_poses_54_ADDRESS 0x03DBCCu
#define common_animations_type_minus_18_poses_55_ADDRESS 0x03DBDAu
#define common_animations_type_minus_18_poses_56_ADDRESS 0x03DBE8u
#define common_animations_type_minus_18_poses_57_ADDRESS 0x03DBF6u
#define common_animations_type_minus_18_poses_58_ADDRESS 0x03DC04u
#define common_animations_type_minus_18_poses_59_ADDRESS 0x03DC12u
#define common_animations_type_minus_18_poses_60_ADDRESS 0x03DC20u
#define common_animations_type_minus_18_poses_61_ADDRESS 0x03DC2Eu
#define common_animations_type_minus_18_poses_62_ADDRESS 0x03DC3Cu
#define common_animations_type_minus_18_poses_63_ADDRESS 0x03DC4Au
#define common_animations_type_minus_18_poses_64_ADDRESS 0x03DC58u
#define common_animations_type_minus_18_poses_65_ADDRESS 0x03DC66u
#define common_animations_type_minus_18_poses_66_ADDRESS 0x03DC74u
#define common_animations_type_minus_18_poses_67_ADDRESS 0x03DC82u
#define common_animations_type_minus_18_poses_68_ADDRESS 0x03DC90u
#define common_animations_type_minus_18_poses_69_ADDRESS 0x03DC9Eu
#define types_minus_58_minus_63_animations_ADDRESS 0x03DCACu
#define types_minus_58_minus_63_first_animation_ADDRESS 0x03DCB0u
#define types_minus_58_minus_63_animations_0_ADDRESS 0x03DD28u
#define types_minus_58_minus_63_animations_0_stream_ADDRESS 0x03DD2Cu
#define types_minus_58_minus_63_animations_1_ADDRESS 0x03DD38u
#define types_minus_58_minus_63_animations_1_stream_0_ADDRESS 0x03DD44u
#define types_minus_58_minus_63_animations_1_stream_1_ADDRESS 0x03DD48u
#define types_minus_58_minus_63_animations_1_stream_2_ADDRESS 0x03DD4Cu
#define types_minus_58_minus_63_animations_1_stream_2_call_goto_1_ADDRESS 0x03DD58u
#define types_minus_58_minus_63_animations_3_ADDRESS 0x03DD60u
#define types_minus_58_minus_63_animations_3_stream_0_ADDRESS 0x03DD6Cu
#define types_minus_58_minus_63_animations_3_stream_1_ADDRESS 0x03DD7Eu
#define types_minus_58_minus_63_animations_4_ADDRESS 0x03DD90u
#define types_minus_58_minus_63_animations_4_stream_2_ADDRESS 0x03DD9Cu
#define types_minus_58_minus_63_animations_4_stream_2_call_goto_1_ADDRESS 0x03DDA8u
#define types_minus_58_minus_63_animations_7_ADDRESS 0x03DDBEu
#define types_minus_58_minus_63_animations_7_stream_0_ADDRESS 0x03DDCAu
#define types_minus_58_minus_63_animations_7_stream_1_ADDRESS 0x03DDD2u
#define types_minus_58_minus_63_animations_9_ADDRESS 0x03DDD6u
#define types_minus_58_minus_63_animations_9_stream_0_ADDRESS 0x03DDE2u
#define types_minus_58_minus_63_animations_9_stream_1_ADDRESS 0x03DDE6u
#define types_minus_58_minus_63_animations_10_ADDRESS 0x03DDEAu
#define types_minus_58_minus_63_animations_10_stream_0_ADDRESS 0x03DDF6u
#define types_minus_58_minus_63_animations_10_stream_1_ADDRESS 0x03DE12u
#define types_minus_58_minus_63_animations_11_ADDRESS 0x03DE28u
#define types_minus_58_minus_63_animations_11_stream_0_ADDRESS 0x03DE34u
#define types_minus_58_minus_63_animations_11_stream_1_ADDRESS 0x03DE44u
#define types_minus_58_minus_63_animations_12_ADDRESS 0x03DE54u
#define types_minus_58_minus_63_animations_12_stream_0_ADDRESS 0x03DE60u
#define types_minus_58_minus_63_animations_12_stream_1_ADDRESS 0x03DE66u
#define types_minus_58_minus_63_animations_13_ADDRESS 0x03DE6Au
#define types_minus_58_minus_63_animations_13_stream_2_ADDRESS 0x03DE76u
#define types_minus_58_minus_63_animations_14_ADDRESS 0x03DE9Au
#define types_minus_58_minus_63_animations_14_stream_0_ADDRESS 0x03DEA6u
#define types_minus_58_minus_63_animations_14_stream_1_ADDRESS 0x03DECAu
#define types_minus_58_minus_63_animations_15_ADDRESS 0x03DEE0u
#define types_minus_58_minus_63_animations_15_stream_2_ADDRESS 0x03DEECu
#define types_minus_58_minus_63_animations_15_stream_2_call_goto_1_ADDRESS 0x03DEF8u
#define types_minus_58_minus_63_animations_16_ADDRESS 0x03DF3Au
#define types_minus_58_minus_63_animations_16_stream_2_ADDRESS 0x03DF46u
#define types_minus_58_minus_63_animations_16_stream_2_call_goto_1_ADDRESS 0x03DF52u
#define types_minus_58_minus_63_animations_17_ADDRESS 0x03DF94u
#define types_minus_58_minus_63_animations_17_stream_0_ADDRESS 0x03DFA0u
#define types_minus_58_minus_63_animations_17_stream_1_ADDRESS 0x03DFC8u
#define types_minus_58_minus_63_animations_17_stream_2_ADDRESS 0x03DFE8u
#define types_minus_58_minus_63_animations_18_ADDRESS 0x03E006u
#define types_minus_58_minus_63_animations_18_stream_0_ADDRESS 0x03E012u
#define types_minus_58_minus_63_animations_18_stream_1_ADDRESS 0x03E03Au
#define types_minus_58_minus_63_animations_18_stream_2_ADDRESS 0x03E05Au
#define types_minus_58_minus_63_animations_19_ADDRESS 0x03E078u
#define types_minus_58_minus_63_animations_19_stream_0_ADDRESS 0x03E084u
#define types_minus_58_minus_63_animations_19_stream_1_ADDRESS 0x03E096u
#define types_minus_58_minus_63_animations_20_ADDRESS 0x03E0A8u
#define types_minus_58_minus_63_animations_20_stream_0_ADDRESS 0x03E0B4u
#define types_minus_58_minus_63_animations_20_stream_1_ADDRESS 0x03E0BCu
#define types_minus_58_minus_63_animations_20_stream_2_ADDRESS 0x03E0C4u
#define types_minus_58_minus_63_animations_21_ADDRESS 0x03E0EAu
#define types_minus_58_minus_63_animations_21_stream_0_ADDRESS 0x03E0F6u
#define types_minus_58_minus_63_animations_21_stream_1_ADDRESS 0x03E122u
#define types_minus_58_minus_63_animations_21_stream_2_ADDRESS 0x03E14Eu
#define types_minus_58_minus_63_animations_22_ADDRESS 0x03E168u
#define types_minus_58_minus_63_animations_22_stream_0_ADDRESS 0x03E174u
#define types_minus_58_minus_63_animations_22_stream_1_ADDRESS 0x03E182u
#define types_minus_58_minus_63_animations_22_stream_2_ADDRESS 0x03E1AEu
#define types_minus_58_minus_63_animations_24_ADDRESS 0x03E1DAu
#define types_minus_58_minus_63_animations_24_stream_0_ADDRESS 0x03E1E6u
#define types_minus_58_minus_63_animations_24_stream_1_ADDRESS 0x03E1EEu
#define types_minus_58_minus_63_animations_26_ADDRESS 0x03E1F6u
#define types_minus_58_minus_63_animations_26_stream_0_ADDRESS 0x03E202u
#define types_minus_58_minus_63_animations_26_stream_1_ADDRESS 0x03E216u
#define types_minus_58_minus_63_animations_26_stream_2_ADDRESS 0x03E22Au
#define types_minus_58_minus_63_animations_27_ADDRESS 0x03E246u
#define types_minus_58_minus_63_animations_27_stream_0_ADDRESS 0x03E252u
#define types_minus_58_minus_63_animations_27_stream_1_ADDRESS 0x03E264u
#define types_minus_58_minus_63_animations_28_ADDRESS 0x03E276u
#define types_minus_58_minus_63_animations_28_stream_0_ADDRESS 0x03E282u
#define types_minus_58_minus_63_animations_28_stream_1_ADDRESS 0x03E294u
#define types_minus_58_minus_63_animations_29_ADDRESS 0x03E2A6u
#define types_minus_58_minus_63_animations_29_stream_ADDRESS 0x03E2AAu
#define types_minus_58_minus_63_animations_poses_ADDRESS 0x03E2C4u
#define types_minus_58_minus_63_animations_poses_0_ADDRESS 0x03E4F4u
#define types_minus_58_minus_63_animations_poses_1_ADDRESS 0x03E502u
#define types_minus_58_minus_63_animations_poses_2_ADDRESS 0x03E510u
#define types_minus_58_minus_63_animations_poses_3_ADDRESS 0x03E51Eu
#define types_minus_58_minus_63_animations_poses_4_ADDRESS 0x03E52Cu
#define types_minus_58_minus_63_animations_poses_5_ADDRESS 0x03E53Au
#define types_minus_58_minus_63_animations_poses_6_ADDRESS 0x03E548u
#define types_minus_58_minus_63_animations_poses_7_ADDRESS 0x03E556u
#define types_minus_58_minus_63_animations_poses_8_ADDRESS 0x03E564u
#define types_minus_58_minus_63_animations_poses_9_ADDRESS 0x03E572u
#define types_minus_58_minus_63_animations_poses_10_ADDRESS 0x03E580u
#define types_minus_58_minus_63_animations_poses_11_ADDRESS 0x03E58Eu
#define types_minus_58_minus_63_animations_poses_12_ADDRESS 0x03E59Cu
#define types_minus_58_minus_63_animations_poses_13_ADDRESS 0x03E5AAu
#define types_minus_58_minus_63_animations_poses_14_ADDRESS 0x03E5B8u
#define types_minus_58_minus_63_animations_poses_15_ADDRESS 0x03E5C6u
#define types_minus_58_minus_63_animations_poses_16_ADDRESS 0x03E5D4u
#define types_minus_58_minus_63_animations_poses_17_ADDRESS 0x03E5E2u
#define types_minus_58_minus_63_animations_poses_18_ADDRESS 0x03E5F0u
#define types_minus_58_minus_63_animations_poses_19_ADDRESS 0x03E5FEu
#define types_minus_58_minus_63_animations_poses_20_ADDRESS 0x03E60Cu
#define types_minus_58_minus_63_animations_poses_21_ADDRESS 0x03E61Au
#define types_minus_58_minus_63_animations_poses_22_ADDRESS 0x03E628u
#define types_minus_58_minus_63_animations_poses_23_ADDRESS 0x03E636u
#define types_minus_58_minus_63_animations_poses_24_ADDRESS 0x03E644u
#define types_minus_58_minus_63_animations_poses_25_ADDRESS 0x03E652u
#define types_minus_58_minus_63_animations_poses_26_ADDRESS 0x03E660u
#define types_minus_58_minus_63_animations_poses_27_ADDRESS 0x03E66Eu
#define types_minus_58_minus_63_animations_poses_28_ADDRESS 0x03E67Cu
#define types_minus_58_minus_63_animations_poses_29_ADDRESS 0x03E68Au
#define types_minus_58_minus_63_animations_poses_30_ADDRESS 0x03E698u
#define types_minus_58_minus_63_animations_poses_31_ADDRESS 0x03E6A6u
#define types_minus_58_minus_63_animations_poses_32_ADDRESS 0x03E6B4u
#define types_minus_58_minus_63_animations_poses_33_ADDRESS 0x03E6C2u
#define types_minus_58_minus_63_animations_poses_34_ADDRESS 0x03E6D0u
#define types_minus_58_minus_63_animations_poses_35_ADDRESS 0x03E6DEu
#define types_minus_58_minus_63_animations_poses_36_ADDRESS 0x03E6ECu
#define types_minus_58_minus_63_animations_poses_37_ADDRESS 0x03E6FAu
#define types_minus_58_minus_63_animations_poses_38_ADDRESS 0x03E708u
#define types_minus_58_minus_63_animations_poses_39_ADDRESS 0x03E716u
#define types_minus_58_minus_63_animations_poses_40_ADDRESS 0x03E724u
#define types_minus_58_minus_63_animations_poses_41_ADDRESS 0x03E732u
#define types_minus_58_minus_63_animations_poses_42_ADDRESS 0x03E740u
#define types_minus_58_minus_63_animations_poses_43_ADDRESS 0x03E74Eu
#define types_minus_58_minus_63_animations_poses_44_ADDRESS 0x03E75Cu
#define types_minus_58_minus_63_animations_poses_45_ADDRESS 0x03E76Au
#define types_minus_58_minus_63_animations_poses_46_ADDRESS 0x03E778u
#define types_minus_58_minus_63_animations_poses_47_ADDRESS 0x03E786u
#define types_minus_58_minus_63_animations_poses_48_ADDRESS 0x03E794u
#define types_minus_58_minus_63_animations_poses_49_ADDRESS 0x03E7A2u
#define types_minus_58_minus_63_animations_poses_50_ADDRESS 0x03E7B0u
#define types_minus_58_minus_63_animations_poses_51_ADDRESS 0x03E7BEu
#define types_minus_58_minus_63_animations_poses_52_ADDRESS 0x03E7CCu
#define types_minus_58_minus_63_animations_poses_53_ADDRESS 0x03E7DAu
#define types_minus_58_minus_63_animations_poses_54_ADDRESS 0x03E7E8u
#define types_minus_58_minus_63_animations_poses_55_ADDRESS 0x03E7F6u
#define types_minus_58_minus_63_animations_poses_56_ADDRESS 0x03E804u
#define types_minus_58_minus_63_animations_poses_57_ADDRESS 0x03E812u
#define types_minus_58_minus_63_animations_poses_58_ADDRESS 0x03E820u
#define types_minus_58_minus_63_animations_poses_59_ADDRESS 0x03E82Eu
#define types_minus_58_minus_63_animations_poses_60_ADDRESS 0x03E83Cu
#define types_minus_58_minus_63_animations_poses_61_ADDRESS 0x03E84Au
#define types_minus_58_minus_63_animations_poses_62_ADDRESS 0x03E858u
#define types_minus_58_minus_63_animations_poses_63_ADDRESS 0x03E866u
#define types_minus_58_minus_63_animations_poses_64_ADDRESS 0x03E874u
#define types_minus_58_minus_63_animations_poses_65_ADDRESS 0x03E882u
#define types_minus_58_minus_63_animations_poses_66_ADDRESS 0x03E890u
#define types_minus_58_minus_63_animations_poses_67_ADDRESS 0x03E89Eu
#define types_minus_58_minus_63_animations_poses_68_ADDRESS 0x03E8ACu
#define types_minus_58_minus_63_animations_poses_69_ADDRESS 0x03E8BAu
#define types_minus_58_minus_63_animations_poses_70_ADDRESS 0x03E8C8u
#define types_minus_58_minus_63_animations_poses_71_ADDRESS 0x03E8D6u
#define types_minus_58_minus_63_animations_poses_72_ADDRESS 0x03E8E4u
#define types_minus_58_minus_63_animations_poses_73_ADDRESS 0x03E8F2u
#define types_minus_58_minus_63_animations_poses_74_ADDRESS 0x03E900u
#define types_minus_58_minus_63_animations_poses_75_ADDRESS 0x03E90Eu
#define types_minus_58_minus_63_animations_poses_76_ADDRESS 0x03E91Cu
#define types_minus_58_minus_63_animations_poses_77_ADDRESS 0x03E92Au
#define types_minus_58_minus_63_animations_poses_78_ADDRESS 0x03E938u
#define types_minus_58_minus_63_animations_poses_79_ADDRESS 0x03E946u
#define types_minus_58_minus_63_animations_poses_80_ADDRESS 0x03E954u
#define types_minus_58_minus_63_animations_poses_81_ADDRESS 0x03E962u
#define types_minus_58_minus_63_animations_poses_82_ADDRESS 0x03E970u
#define types_minus_58_minus_63_animations_poses_83_ADDRESS 0x03E97Eu
#define types_minus_58_minus_63_animations_poses_84_ADDRESS 0x03E98Cu
#define types_minus_58_minus_63_animations_poses_85_ADDRESS 0x03E99Au
#define types_minus_58_minus_63_animations_poses_86_ADDRESS 0x03E9A8u
#define types_minus_58_minus_63_animations_poses_87_ADDRESS 0x03E9B6u
#define types_minus_58_minus_63_animations_poses_88_ADDRESS 0x03E9C4u
#define chief_scalpem_animations_ADDRESS 0x03E9D2u
#define chief_scalpem_first_animation_ADDRESS 0x03E9D6u
#define chief_scalpem_animations_0_ADDRESS 0x03EA1Eu
#define chief_scalpem_animations_0_stream_0_ADDRESS 0x03EA36u
#define chief_scalpem_animations_0_stream_1_ADDRESS 0x03EA3Au
#define chief_scalpem_animations_0_stream_2_ADDRESS 0x03EA3Eu
#define chief_scalpem_animations_0_stream_3_ADDRESS 0x03EA7Cu
#define chief_scalpem_animations_15_ADDRESS 0x03EA80u
#define chief_scalpem_animations_15_stream_0_ADDRESS 0x03EA98u
#define chief_scalpem_animations_15_stream_1_ADDRESS 0x03EA9Cu
#define chief_scalpem_animations_15_stream_2_ADDRESS 0x03EAA0u
#define chief_scalpem_animations_15_stream_3_ADDRESS 0x03EAB0u
#define chief_scalpem_animations_15_stream_4_ADDRESS 0x03EAC0u
#define chief_scalpem_animations_15_stream_5_ADDRESS 0x03EAD0u
#define chief_scalpem_animations_2_ADDRESS 0x03EAE0u
#define chief_scalpem_animations_2_stream_0_ADDRESS 0x03EAF8u
#define chief_scalpem_animations_2_stream_1_ADDRESS 0x03EAFCu
#define chief_scalpem_animations_2_stream_2_ADDRESS 0x03EB00u
#define chief_scalpem_animations_3_ADDRESS 0x03EB04u
#define chief_scalpem_animations_3_stream_0_ADDRESS 0x03EB1Cu
#define chief_scalpem_animations_3_stream_1_ADDRESS 0x03EB20u
#define chief_scalpem_animations_3_stream_2_ADDRESS 0x03EB24u
#define chief_scalpem_animations_4_ADDRESS 0x03EB28u
#define chief_scalpem_animations_4_stream_0_ADDRESS 0x03EB40u
#define chief_scalpem_animations_4_stream_1_ADDRESS 0x03EB44u
#define chief_scalpem_animations_5_ADDRESS 0x03EB48u
#define chief_scalpem_animations_5_stream_0_ADDRESS 0x03EB60u
#define chief_scalpem_animations_5_stream_1_ADDRESS 0x03EB76u
#define chief_scalpem_animations_5_stream_2_ADDRESS 0x03EB88u
#define chief_scalpem_animations_6_ADDRESS 0x03EB9Au
#define chief_scalpem_animations_6_stream_0_ADDRESS 0x03EBB2u
#define chief_scalpem_animations_6_stream_1_ADDRESS 0x03EBD6u
#define chief_scalpem_animations_6_stream_2_ADDRESS 0x03EBF4u
#define chief_scalpem_animations_6_stream_3_ADDRESS 0x03EC06u
#define chief_scalpem_animations_7_ADDRESS 0x03EC18u
#define chief_scalpem_animations_7_stream_0_ADDRESS 0x03EC30u
#define chief_scalpem_animations_7_stream_1_ADDRESS 0x03EC36u
#define chief_scalpem_animations_8_ADDRESS 0x03EC3Cu
#define chief_scalpem_animations_8_stream_0_ADDRESS 0x03EC54u
#define chief_scalpem_animations_8_stream_1_ADDRESS 0x03EC58u
#define chief_scalpem_animations_8_stream_2_ADDRESS 0x03EC5Cu
#define chief_scalpem_animations_9_ADDRESS 0x03EC68u
#define chief_scalpem_animations_9_stream_2_ADDRESS 0x03EC80u
#define chief_scalpem_animations_9_stream_3_ADDRESS 0x03EC84u
#define chief_scalpem_animations_10_ADDRESS 0x03EC88u
#define chief_scalpem_animations_10_stream_0_ADDRESS 0x03EC98u
#define chief_scalpem_animations_10_stream_1_ADDRESS 0x03EC9Cu
#define chief_scalpem_animations_10_stream_2_ADDRESS 0x03ECA0u
#define chief_scalpem_animations_10_stream_3_ADDRESS 0x03ECA4u
#define chief_scalpem_animations_11_ADDRESS 0x03ECB4u
#define chief_scalpem_animations_11_stream_2_ADDRESS 0x03ECC4u
#define chief_scalpem_animations_11_stream_3_ADDRESS 0x03ECC8u
#define chief_scalpem_animations_12_ADDRESS 0x03ECD6u
#define chief_scalpem_animations_12_stream_0_ADDRESS 0x03ECE6u
#define chief_scalpem_animations_12_stream_1_ADDRESS 0x03ECF8u
#define chief_scalpem_animations_12_stream_2_ADDRESS 0x03ED0Au
#define chief_scalpem_animations_12_stream_3_ADDRESS 0x03ED1Cu
#define chief_scalpem_animations_13_ADDRESS 0x03ED2Eu
#define chief_scalpem_animations_13_stream_0_ADDRESS 0x03ED46u
#define chief_scalpem_animations_13_stream_1_ADDRESS 0x03ED4Cu
#define chief_scalpem_animations_13_stream_2_ADDRESS 0x03ED52u
#define chief_scalpem_animations_14_ADDRESS 0x03ED58u
#define chief_scalpem_animations_14_stream_0_ADDRESS 0x03ED70u
#define chief_scalpem_animations_14_stream_1_ADDRESS 0x03ED7Au
#define chief_scalpem_animations_14_stream_2_ADDRESS 0x03ED84u
#define chief_scalpem_animations_14_stream_3_ADDRESS 0x03ED8Eu
#define chief_scalpem_animations_1_ADDRESS 0x03ED98u
#define chief_scalpem_animations_1_stream_ADDRESS 0x03ED9Cu
#define chief_scalpem_animations_16_ADDRESS 0x03EDA0u
#define chief_scalpem_animations_16_stream_ADDRESS 0x03EDA4u
#define chief_scalpem_animations_17_ADDRESS 0x03EDB4u
#define chief_scalpem_animations_17_stream_ADDRESS 0x03EDB8u
#define chief_scalpem_animations_poses_ADDRESS 0x03EDC8u
#define chief_scalpem_animations_poses_0_ADDRESS 0x03EF88u
#define chief_scalpem_animations_poses_1_ADDRESS 0x03EF96u
#define chief_scalpem_animations_poses_2_ADDRESS 0x03EFA4u
#define chief_scalpem_animations_poses_3_ADDRESS 0x03EFB2u
#define chief_scalpem_animations_poses_4_ADDRESS 0x03EFC0u
#define chief_scalpem_animations_poses_5_ADDRESS 0x03EFCEu
#define chief_scalpem_animations_poses_6_ADDRESS 0x03EFDCu
#define chief_scalpem_animations_poses_7_ADDRESS 0x03EFEAu
#define chief_scalpem_animations_poses_8_ADDRESS 0x03EFF8u
#define chief_scalpem_animations_poses_9_ADDRESS 0x03F006u
#define chief_scalpem_animations_poses_10_ADDRESS 0x03F014u
#define chief_scalpem_animations_poses_11_ADDRESS 0x03F022u
#define chief_scalpem_animations_poses_12_ADDRESS 0x03F030u
#define chief_scalpem_animations_poses_13_ADDRESS 0x03F03Eu
#define chief_scalpem_animations_poses_14_ADDRESS 0x03F04Cu
#define chief_scalpem_animations_poses_15_ADDRESS 0x03F05Au
#define chief_scalpem_animations_poses_16_ADDRESS 0x03F068u
#define chief_scalpem_animations_poses_17_ADDRESS 0x03F076u
#define chief_scalpem_animations_poses_18_ADDRESS 0x03F084u
#define chief_scalpem_animations_poses_19_ADDRESS 0x03F092u
#define chief_scalpem_animations_poses_20_ADDRESS 0x03F0A0u
#define chief_scalpem_animations_poses_21_ADDRESS 0x03F0AEu
#define chief_scalpem_animations_poses_22_ADDRESS 0x03F0BCu
#define chief_scalpem_animations_poses_23_ADDRESS 0x03F0CAu
#define chief_scalpem_animations_poses_24_ADDRESS 0x03F0D8u
#define chief_scalpem_animations_poses_25_ADDRESS 0x03F0E6u
#define chief_scalpem_animations_poses_26_ADDRESS 0x03F0F4u
#define chief_scalpem_animations_poses_27_ADDRESS 0x03F102u
#define chief_scalpem_animations_poses_28_ADDRESS 0x03F110u
#define chief_scalpem_animations_poses_29_ADDRESS 0x03F11Eu
#define chief_scalpem_animations_poses_30_ADDRESS 0x03F12Cu
#define chief_scalpem_animations_poses_31_ADDRESS 0x03F13Au
#define chief_scalpem_animations_poses_32_ADDRESS 0x03F148u
#define chief_scalpem_animations_poses_33_ADDRESS 0x03F156u
#define chief_scalpem_animations_poses_34_ADDRESS 0x03F164u
#define chief_scalpem_animations_poses_35_ADDRESS 0x03F172u
#define chief_scalpem_animations_poses_36_ADDRESS 0x03F180u
#define chief_scalpem_animations_poses_37_ADDRESS 0x03F18Eu
#define chief_scalpem_animations_poses_38_ADDRESS 0x03F19Cu
#define chief_scalpem_animations_poses_39_ADDRESS 0x03F1AAu
#define chief_scalpem_animations_poses_40_ADDRESS 0x03F1B8u
#define chief_scalpem_animations_poses_41_ADDRESS 0x03F1D6u
#define chief_scalpem_animations_poses_42_ADDRESS 0x03F1E4u
#define chief_scalpem_animations_poses_43_ADDRESS 0x03F1F2u
#define chief_scalpem_animations_poses_44_ADDRESS 0x03F200u
#define chief_scalpem_animations_poses_45_ADDRESS 0x03F20Eu
#define chief_scalpem_animations_poses_46_ADDRESS 0x03F21Cu
#define chief_scalpem_animations_poses_47_ADDRESS 0x03F22Au
#define chief_scalpem_animations_poses_48_ADDRESS 0x03F238u
#define chief_scalpem_animations_poses_49_ADDRESS 0x03F246u
#define chief_scalpem_animations_poses_50_ADDRESS 0x03F254u
#define chief_scalpem_animations_poses_51_ADDRESS 0x03F262u
#define chief_scalpem_animations_poses_52_ADDRESS 0x03F270u
#define chief_scalpem_animations_poses_53_ADDRESS 0x03F27Eu
#define chief_scalpem_animations_poses_54_ADDRESS 0x03F28Cu
#define chief_scalpem_animations_poses_55_ADDRESS 0x03F29Au
#define chief_scalpem_animations_poses_56_ADDRESS 0x03F2A8u
#define chief_scalpem_animations_poses_57_ADDRESS 0x03F2B6u
#define chief_scalpem_animations_poses_58_ADDRESS 0x03F2C4u
#define chief_scalpem_animations_poses_59_ADDRESS 0x03F2D2u
#define chief_scalpem_animations_poses_60_ADDRESS 0x03F2E0u
#define chief_scalpem_animations_poses_61_ADDRESS 0x03F2EEu
#define chief_scalpem_animations_poses_62_ADDRESS 0x03F2FCu
#define chief_scalpem_animations_poses_63_ADDRESS 0x03F30Au
#define chief_scalpem_animations_poses_64_ADDRESS 0x03F318u
#define chief_scalpem_animations_poses_65_ADDRESS 0x03F326u
#define chief_scalpem_animations_poses_66_ADDRESS 0x03F334u
#define chief_scalpem_animations_poses_67_ADDRESS 0x03F342u
#define chief_scalpem_animations_poses_68_ADDRESS 0x03F350u
#define chief_scalpem_animations_poses_69_ADDRESS 0x03F35Eu
#define chief_scalpem_animations_poses_70_ADDRESS 0x03F36Cu
#define chief_scalpem_animations_poses_71_ADDRESS 0x03F37Au
#define chief_scalpem_animations_poses_72_ADDRESS 0x03F388u
#define chief_scalpem_animations_poses_73_ADDRESS 0x03F396u
#define chief_scalpem_animations_poses_74_ADDRESS 0x03F3A4u
#define chief_scalpem_animations_poses_75_ADDRESS 0x03F3B2u
#define chief_scalpem_animations_poses_76_ADDRESS 0x03F3C0u
#define chief_scalpem_animations_poses_77_ADDRESS 0x03F3CEu
#define chief_scalpem_animations_poses_78_ADDRESS 0x03F3DCu
#define chief_scalpem_animations_poses_79_ADDRESS 0x03F3EAu
#define chief_scalpem_animations_poses_80_ADDRESS 0x03F3F8u
#define chief_scalpem_animations_poses_81_ADDRESS 0x03F406u
#define chief_scalpem_animations_poses_82_ADDRESS 0x03F414u
#define chief_scalpem_animations_poses_83_ADDRESS 0x03F422u
#define chief_scalpem_animations_poses_84_ADDRESS 0x03F430u
#define chief_scalpem_animations_poses_85_ADDRESS 0x03F43Eu
#define chief_scalpem_animations_poses_86_ADDRESS 0x03F44Cu
#define chief_scalpem_animations_poses_87_ADDRESS 0x03F45Au
#define chief_scalpem_animations_poses_88_ADDRESS 0x03F468u
#define chief_scalpem_animations_poses_89_ADDRESS 0x03F476u
#define chief_scalpem_animations_poses_90_ADDRESS 0x03F484u
#define chief_scalpem_animations_poses_91_ADDRESS 0x03F492u
#define chief_scalpem_animations_poses_92_ADDRESS 0x03F4A0u
#define chief_scalpem_animations_poses_93_ADDRESS 0x03F4AEu
#define chief_scalpem_animations_poses_94_ADDRESS 0x03F4BCu
#define chief_scalpem_animations_poses_95_ADDRESS 0x03F4CAu
#define chief_scalpem_animations_poses_96_ADDRESS 0x03F4D8u
#define chief_scalpem_animations_poses_97_ADDRESS 0x03F4E6u
#define chief_scalpem_animations_poses_98_ADDRESS 0x03F4F4u
#define chief_scalpem_animations_poses_99_ADDRESS 0x03F502u
#define chief_scalpem_animations_poses_100_ADDRESS 0x03F510u
#define chief_scalpem_animations_poses_101_ADDRESS 0x03F51Eu
#define chief_scalpem_animations_poses_102_ADDRESS 0x03F52Cu
#define chief_scalpem_animations_poses_103_ADDRESS 0x03F53Au
#define chief_scalpem_animations_poses_104_ADDRESS 0x03F548u
#define chief_scalpem_animations_poses_105_ADDRESS 0x03F556u
#define chief_scalpem_animations_poses_106_ADDRESS 0x03F564u
#define chief_scalpem_animations_poses_107_ADDRESS 0x03F572u
#define chief_scalpem_animations_poses_108_ADDRESS 0x03F580u
#define chief_scalpem_animations_poses_109_ADDRESS 0x03F58Eu
#define chief_scalpem_animations_poses_110_ADDRESS 0x03F59Cu
#define chief_scalpem_animations_poses_111_ADDRESS 0x03F5AAu
#define chief_scalpem_animations_poses_40_array_0_ADDRESS 0x03F5B8u
#define chief_scalpem_animations_poses_40_array_1_ADDRESS 0x03F5C8u
#define chief_scalpem_animations_poses_40_array_2_ADDRESS 0x03F5D8u
#define chief_scalpem_animations_poses_40_array_3_ADDRESS 0x03F5F8u
#define chief_scalpem_animations_poses_40_array_4_ADDRESS 0x03F608u
#define chief_scalpem_animations_poses_40_array_5_ADDRESS 0x03F628u
#define chief_scalpem_animations_poses_40_array_6_ADDRESS 0x03F638u
#define animation_table_03f678_ADDRESS 0x03F678u
#define types_minus_60_minus_61_first_animation_ADDRESS 0x03F67Cu
#define pose_table_03f6ac_ADDRESS 0x03F6ACu
#define pose_03f718_ADDRESS 0x03F718u
#define pose_03f726_ADDRESS 0x03F726u
#define pose_03f734_ADDRESS 0x03F734u
#define pose_03f742_ADDRESS 0x03F742u
#define pose_03f750_ADDRESS 0x03F750u
#define pose_03f75e_ADDRESS 0x03F75Eu
#define pose_03f76c_ADDRESS 0x03F76Cu
#define pose_03f77a_ADDRESS 0x03F77Au
#define pose_03f788_ADDRESS 0x03F788u
#define pose_03f796_ADDRESS 0x03F796u
#define pose_03f7a4_ADDRESS 0x03F7A4u
#define pose_03f7b2_ADDRESS 0x03F7B2u
#define pose_03f7c0_ADDRESS 0x03F7C0u
#define pose_03f7ce_ADDRESS 0x03F7CEu
#define pose_03f7dc_ADDRESS 0x03F7DCu
#define pose_03f7ea_ADDRESS 0x03F7EAu
#define pose_03f7f8_ADDRESS 0x03F7F8u
#define sir_richard_rose_animations_ADDRESS 0x03F806u
#define sir_richard_rose_first_animation_ADDRESS 0x03F80Au
#define sir_richard_rose_animations_0_ADDRESS 0x03F84Eu
#define sir_richard_rose_animations_0_stream_0_ADDRESS 0x03F86Eu
#define sir_richard_rose_animations_0_stream_1_ADDRESS 0x03F872u
#define sir_richard_rose_animations_0_stream_2_ADDRESS 0x03F8A2u
#define sir_richard_rose_animations_0_stream_3_ADDRESS 0x03F8CAu
#define sir_richard_rose_animations_0_stream_4_ADDRESS 0x03F8F2u
#define sir_richard_rose_animations_0_stream_5_ADDRESS 0x03F91Au
#define sir_richard_rose_animations_1_ADDRESS 0x03F922u
#define sir_richard_rose_animations_1_stream_1_ADDRESS 0x03F942u
#define sir_richard_rose_animations_1_stream_2_ADDRESS 0x03F95Au
#define sir_richard_rose_animations_1_stream_3_ADDRESS 0x03F972u
#define sir_richard_rose_animations_1_stream_4_ADDRESS 0x03F98Au
#define sir_richard_rose_animations_2_ADDRESS 0x03F9A2u
#define sir_richard_rose_animations_2_stream_0_ADDRESS 0x03F9C2u
#define sir_richard_rose_animations_2_stream_1_ADDRESS 0x03F9D4u
#define sir_richard_rose_animations_2_stream_2_ADDRESS 0x03F9E6u
#define sir_richard_rose_animations_2_stream_3_ADDRESS 0x03F9F8u
#define sir_richard_rose_animations_3_ADDRESS 0x03FA0Au
#define sir_richard_rose_animations_3_stream_0_ADDRESS 0x03FA2Au
#define sir_richard_rose_animations_3_stream_1_ADDRESS 0x03FA38u
#define sir_richard_rose_animations_3_stream_2_ADDRESS 0x03FA3Cu
#define sir_richard_rose_animations_3_stream_3_ADDRESS 0x03FA40u
#define sir_richard_rose_animations_3_stream_4_ADDRESS 0x03FA44u
#define sir_richard_rose_animations_3_stream_5_ADDRESS 0x03FA52u
#define sir_richard_rose_animations_3_stream_6_ADDRESS 0x03FA56u
#define sir_richard_rose_animations_3_stream_7_ADDRESS 0x03FA5Au
#define sir_richard_rose_animations_4_ADDRESS 0x03FA68u
#define sir_richard_rose_animations_4_stream_0_ADDRESS 0x03FA88u
#define sir_richard_rose_animations_4_stream_1_ADDRESS 0x03FA96u
#define sir_richard_rose_animations_4_stream_2_ADDRESS 0x03FA9Au
#define sir_richard_rose_animations_4_stream_3_ADDRESS 0x03FA9Eu
#define sir_richard_rose_animations_5_ADDRESS 0x03FAA2u
#define sir_richard_rose_animations_5_stream_0_ADDRESS 0x03FAC2u
#define sir_richard_rose_animations_5_stream_1_ADDRESS 0x03FAF0u
#define sir_richard_rose_animations_5_stream_2_ADDRESS 0x03FB08u
#define sir_richard_rose_animations_6_ADDRESS 0x03FB20u
#define sir_richard_rose_animations_6_stream_0_ADDRESS 0x03FB40u
#define sir_richard_rose_animations_6_stream_1_ADDRESS 0x03FB48u
#define sir_richard_rose_animations_6_stream_2_ADDRESS 0x03FB50u
#define sir_richard_rose_animations_6_stream_3_ADDRESS 0x03FB58u
#define sir_richard_rose_animations_7_ADDRESS 0x03FB60u
#define sir_richard_rose_animations_7_stream_0_ADDRESS 0x03FB80u
#define sir_richard_rose_animations_7_stream_1_ADDRESS 0x03FB8Eu
#define sir_richard_rose_animations_7_stream_2_ADDRESS 0x03FB9Cu
#define sir_richard_rose_animations_7_stream_3_ADDRESS 0x03FBAAu
#define sir_richard_rose_animations_8_ADDRESS 0x03FBB8u
#define sir_richard_rose_animations_8_stream_0_ADDRESS 0x03FBD8u
#define sir_richard_rose_animations_8_stream_1_ADDRESS 0x03FBECu
#define sir_richard_rose_animations_8_stream_2_ADDRESS 0x03FBFAu
#define sir_richard_rose_animations_8_stream_3_ADDRESS 0x03FC08u
#define sir_richard_rose_animations_9_ADDRESS 0x03FC1Eu
#define sir_richard_rose_animations_9_stream_0_ADDRESS 0x03FC3Eu
#define sir_richard_rose_animations_10_ADDRESS 0x03FC44u
#define sir_richard_rose_animations_10_stream_0_ADDRESS 0x03FC64u
#define sir_richard_rose_animations_10_stream_1_ADDRESS 0x03FC6Au
#define sir_richard_rose_animations_11_ADDRESS 0x03FC70u
#define sir_richard_rose_animations_11_stream_0_ADDRESS 0x03FC90u
#define sir_richard_rose_animations_12_ADDRESS 0x03FC94u
#define sir_richard_rose_animations_12_stream_0_ADDRESS 0x03FCB4u
#define sir_richard_rose_animations_12_stream_1_ADDRESS 0x03FCC2u
#define sir_richard_rose_animations_12_stream_2_ADDRESS 0x03FCCAu
#define sir_richard_rose_animations_13_ADDRESS 0x03FCD2u
#define sir_richard_rose_animations_13_stream_ADDRESS 0x03FCD6u
#define sir_richard_rose_animations_14_ADDRESS 0x03FCDAu
#define sir_richard_rose_animations_14_stream_0_ADDRESS 0x03FCFAu
#define sir_richard_rose_animations_14_stream_1_ADDRESS 0x03FD8Au
#define sir_richard_rose_animations_14_stream_2_ADDRESS 0x03FE04u
#define sir_richard_rose_animations_14_stream_3_ADDRESS 0x03FE7Eu
#define sir_richard_rose_animations_14_stream_4_ADDRESS 0x03FEF8u
#define sir_richard_rose_animations_15_ADDRESS 0x03FF72u
#define sir_richard_rose_animations_15_stream_ADDRESS 0x03FF76u
#define sir_richard_rose_animations_16_ADDRESS 0x03FF82u
#define sir_richard_rose_animations_16_stream_ADDRESS 0x03FF86u
#define sir_richard_rose_animations_poses_ADDRESS 0x03FF8Au
#define sir_richard_rose_animations_poses_0_ADDRESS 0x040206u
#define sir_richard_rose_animations_poses_1_ADDRESS 0x040214u
#define sir_richard_rose_animations_poses_2_ADDRESS 0x040222u
#define sir_richard_rose_animations_poses_3_ADDRESS 0x040230u
#define sir_richard_rose_animations_poses_4_ADDRESS 0x04023Eu
#define sir_richard_rose_animations_poses_5_ADDRESS 0x04024Cu
#define sir_richard_rose_animations_poses_6_ADDRESS 0x04025Au
#define sir_richard_rose_animations_poses_7_ADDRESS 0x040268u
#define sir_richard_rose_animations_poses_8_ADDRESS 0x040276u
#define sir_richard_rose_animations_poses_9_ADDRESS 0x040284u
#define sir_richard_rose_animations_poses_10_ADDRESS 0x040292u
#define sir_richard_rose_animations_poses_11_ADDRESS 0x0402A0u
#define sir_richard_rose_animations_poses_12_ADDRESS 0x0402AEu
#define sir_richard_rose_animations_poses_13_ADDRESS 0x0402BCu
#define sir_richard_rose_animations_poses_14_ADDRESS 0x0402CAu
#define sir_richard_rose_animations_poses_15_ADDRESS 0x0402D8u
#define sir_richard_rose_animations_poses_16_ADDRESS 0x0402E6u
#define sir_richard_rose_animations_poses_17_ADDRESS 0x0402F4u
#define sir_richard_rose_animations_poses_18_ADDRESS 0x040302u
#define sir_richard_rose_animations_poses_19_ADDRESS 0x040310u
#define sir_richard_rose_animations_poses_20_ADDRESS 0x04031Eu
#define sir_richard_rose_animations_poses_21_ADDRESS 0x04032Cu
#define sir_richard_rose_animations_poses_22_ADDRESS 0x04033Au
#define sir_richard_rose_animations_poses_23_ADDRESS 0x040348u
#define sir_richard_rose_animations_poses_24_ADDRESS 0x040356u
#define sir_richard_rose_animations_poses_25_ADDRESS 0x040364u
#define sir_richard_rose_animations_poses_26_ADDRESS 0x040372u
#define sir_richard_rose_animations_poses_27_ADDRESS 0x040380u
#define sir_richard_rose_animations_poses_28_ADDRESS 0x04038Eu
#define sir_richard_rose_animations_poses_29_ADDRESS 0x04039Cu
#define sir_richard_rose_animations_poses_30_ADDRESS 0x0403AAu
#define sir_richard_rose_animations_poses_31_ADDRESS 0x0403B8u
#define sir_richard_rose_animations_poses_32_ADDRESS 0x0403C6u
#define sir_richard_rose_animations_poses_33_ADDRESS 0x0403D4u
#define sir_richard_rose_animations_poses_34_ADDRESS 0x0403E2u
#define sir_richard_rose_animations_poses_35_ADDRESS 0x0403F0u
#define sir_richard_rose_animations_poses_36_ADDRESS 0x0403FEu
#define sir_richard_rose_animations_poses_37_ADDRESS 0x04040Cu
#define sir_richard_rose_animations_poses_38_ADDRESS 0x04041Au
#define sir_richard_rose_animations_poses_39_ADDRESS 0x040428u
#define sir_richard_rose_animations_poses_40_ADDRESS 0x040436u
#define sir_richard_rose_animations_poses_41_ADDRESS 0x040444u
#define sir_richard_rose_animations_poses_42_ADDRESS 0x040452u
#define sir_richard_rose_animations_poses_43_ADDRESS 0x040470u
#define sir_richard_rose_animations_poses_44_ADDRESS 0x04048Eu
#define sir_richard_rose_animations_poses_45_ADDRESS 0x0404ACu
#define sir_richard_rose_animations_poses_46_ADDRESS 0x0404CAu
#define sir_richard_rose_animations_poses_47_ADDRESS 0x0404E8u
#define sir_richard_rose_animations_poses_48_ADDRESS 0x040506u
#define sir_richard_rose_animations_poses_49_ADDRESS 0x040524u
#define sir_richard_rose_animations_poses_50_ADDRESS 0x040542u
#define sir_richard_rose_animations_poses_51_ADDRESS 0x040560u
#define sir_richard_rose_animations_poses_52_ADDRESS 0x04057Eu
#define sir_richard_rose_animations_poses_53_ADDRESS 0x04059Cu
#define sir_richard_rose_animations_poses_54_ADDRESS 0x0405BAu
#define sir_richard_rose_animations_poses_55_ADDRESS 0x0405D8u
#define sir_richard_rose_animations_poses_56_ADDRESS 0x0405F6u
#define sir_richard_rose_animations_poses_57_ADDRESS 0x040614u
#define sir_richard_rose_animations_poses_58_ADDRESS 0x040622u
#define sir_richard_rose_animations_poses_59_ADDRESS 0x040630u
#define sir_richard_rose_animations_poses_60_ADDRESS 0x04063Eu
#define sir_richard_rose_animations_poses_61_ADDRESS 0x04064Cu
#define sir_richard_rose_animations_poses_62_ADDRESS 0x04065Au
#define sir_richard_rose_animations_poses_63_ADDRESS 0x040668u
#define sir_richard_rose_animations_poses_64_ADDRESS 0x040676u
#define sir_richard_rose_animations_poses_65_ADDRESS 0x040684u
#define sir_richard_rose_animations_poses_66_ADDRESS 0x040692u
#define sir_richard_rose_animations_poses_67_ADDRESS 0x0406A0u
#define sir_richard_rose_animations_poses_68_ADDRESS 0x0406AEu
#define sir_richard_rose_animations_poses_69_ADDRESS 0x0406BCu
#define sir_richard_rose_animations_poses_70_ADDRESS 0x0406CAu
#define sir_richard_rose_animations_poses_71_ADDRESS 0x0406D8u
#define sir_richard_rose_animations_poses_72_ADDRESS 0x0406E6u
#define sir_richard_rose_animations_poses_73_ADDRESS 0x0406F4u
#define sir_richard_rose_animations_poses_74_ADDRESS 0x040702u
#define sir_richard_rose_animations_poses_75_ADDRESS 0x040710u
#define sir_richard_rose_animations_poses_76_ADDRESS 0x04071Eu
#define sir_richard_rose_animations_poses_77_ADDRESS 0x04072Cu
#define sir_richard_rose_animations_poses_78_ADDRESS 0x04073Au
#define sir_richard_rose_animations_poses_79_ADDRESS 0x040748u
#define sir_richard_rose_animations_poses_80_ADDRESS 0x040756u
#define sir_richard_rose_animations_poses_81_ADDRESS 0x040764u
#define sir_richard_rose_animations_poses_82_ADDRESS 0x040772u
#define sir_richard_rose_animations_poses_83_ADDRESS 0x040780u
#define sir_richard_rose_animations_poses_84_ADDRESS 0x04078Eu
#define sir_richard_rose_animations_poses_85_ADDRESS 0x04079Cu
#define sir_richard_rose_animations_poses_86_ADDRESS 0x0407AAu
#define sir_richard_rose_animations_poses_87_ADDRESS 0x0407B8u
#define sir_richard_rose_animations_poses_88_ADDRESS 0x0407C6u
#define sir_richard_rose_animations_poses_89_ADDRESS 0x0407D4u
#define sir_richard_rose_animations_poses_90_ADDRESS 0x0407E2u
#define sir_richard_rose_animations_poses_91_ADDRESS 0x0407F0u
#define sir_richard_rose_animations_poses_92_ADDRESS 0x0407FEu
#define sir_richard_rose_animations_poses_93_ADDRESS 0x04080Cu
#define sir_richard_rose_animations_poses_94_ADDRESS 0x04081Au
#define sir_richard_rose_animations_poses_95_ADDRESS 0x040828u
#define sir_richard_rose_animations_poses_96_ADDRESS 0x040836u
#define sir_richard_rose_animations_poses_97_ADDRESS 0x040844u
#define sir_richard_rose_animations_poses_98_ADDRESS 0x040852u
#define sir_richard_rose_animations_poses_99_ADDRESS 0x040860u
#define sir_richard_rose_animations_poses_100_ADDRESS 0x04086Eu
#define sir_richard_rose_animations_poses_101_ADDRESS 0x04087Cu
#define sir_richard_rose_animations_poses_102_ADDRESS 0x04088Au
#define sir_richard_rose_animations_poses_103_ADDRESS 0x040898u
#define sir_richard_rose_animations_poses_104_ADDRESS 0x0408A6u
#define sir_richard_rose_animations_poses_105_ADDRESS 0x0408B4u
#define sir_richard_rose_animations_poses_106_ADDRESS 0x0408C2u
#define sir_richard_rose_animations_poses_107_ADDRESS 0x0408D0u
#define sir_richard_rose_animations_poses_108_ADDRESS 0x0408DEu
#define sir_richard_rose_animations_poses_109_ADDRESS 0x0408ECu
#define sir_richard_rose_animations_poses_110_ADDRESS 0x0408FAu
#define sir_richard_rose_animations_poses_111_ADDRESS 0x040908u
#define sir_richard_rose_animations_poses_112_ADDRESS 0x040916u
#define sir_richard_rose_animations_poses_113_ADDRESS 0x040924u
#define sir_richard_rose_animations_poses_114_ADDRESS 0x040932u
#define sir_richard_rose_animations_poses_115_ADDRESS 0x040940u
#define sir_richard_rose_animations_poses_116_ADDRESS 0x04094Eu
#define sir_richard_rose_animations_poses_117_ADDRESS 0x04095Cu
#define sir_richard_rose_animations_poses_118_ADDRESS 0x04096Au
#define sir_richard_rose_animations_poses_119_ADDRESS 0x040978u
#define sir_richard_rose_animations_poses_120_ADDRESS 0x040986u
#define sir_richard_rose_animations_poses_121_ADDRESS 0x040994u
#define sir_richard_rose_animations_poses_122_ADDRESS 0x0409A2u
#define sir_richard_rose_animations_poses_123_ADDRESS 0x0409B0u
#define sir_richard_rose_animations_poses_124_ADDRESS 0x0409BEu
#define sir_richard_rose_animations_poses_125_ADDRESS 0x0409CCu
#define sir_richard_rose_animations_poses_126_ADDRESS 0x0409DAu
#define sir_richard_rose_animations_poses_127_ADDRESS 0x0409E8u
#define sir_richard_rose_animations_poses_128_ADDRESS 0x0409F6u
#define sir_richard_rose_animations_poses_129_ADDRESS 0x040A04u
#define sir_richard_rose_animations_poses_130_ADDRESS 0x040A12u
#define sir_richard_rose_animations_poses_131_ADDRESS 0x040A20u
#define sir_richard_rose_animations_poses_132_ADDRESS 0x040A2Eu
#define sir_richard_rose_animations_poses_133_ADDRESS 0x040A3Cu
#define sir_richard_rose_animations_poses_134_ADDRESS 0x040A4Au
#define sir_richard_rose_animations_poses_135_ADDRESS 0x040A58u
#define sir_richard_rose_animations_poses_136_ADDRESS 0x040A66u
#define sir_richard_rose_animations_poses_137_ADDRESS 0x040A74u
#define sir_richard_rose_animations_poses_138_ADDRESS 0x040A82u
#define sir_richard_rose_animations_poses_139_ADDRESS 0x040A90u
#define sir_richard_rose_animations_poses_140_ADDRESS 0x040A9Eu
#define sir_richard_rose_animations_poses_141_ADDRESS 0x040AACu
#define sir_richard_rose_animations_poses_142_ADDRESS 0x040ABAu
#define sir_richard_rose_animations_poses_143_ADDRESS 0x040AC8u
#define sir_richard_rose_animations_poses_144_ADDRESS 0x040AD6u
#define sir_richard_rose_animations_poses_145_ADDRESS 0x040AE4u
#define sir_richard_rose_animations_poses_146_ADDRESS 0x040AF2u
#define sir_richard_rose_animations_poses_147_ADDRESS 0x040B00u
#define sir_richard_rose_animations_poses_148_ADDRESS 0x040B0Eu
#define sir_richard_rose_animations_poses_149_ADDRESS 0x040B1Cu
#define sir_richard_rose_animations_poses_150_ADDRESS 0x040B2Au
#define sir_richard_rose_animations_poses_151_ADDRESS 0x040B38u
#define sir_richard_rose_animations_poses_152_ADDRESS 0x040B46u
#define sir_richard_rose_animations_poses_153_ADDRESS 0x040B54u
#define sir_richard_rose_animations_poses_154_ADDRESS 0x040B62u
#define sir_richard_rose_animations_poses_155_ADDRESS 0x040B70u
#define sir_richard_rose_animations_poses_156_ADDRESS 0x040B7Eu
#define sir_richard_rose_animations_poses_157_ADDRESS 0x040B8Cu
#define sir_richard_rose_animations_poses_158_ADDRESS 0x040B9Au
#define unused_pose_data_040ba8_ADDRESS 0x040BA8u
#define sir_richard_rose_animations_poses_52_array_0_ADDRESS 0x040BAAu
#define sir_richard_rose_animations_poses_53_array_0_ADDRESS 0x040BACu
#define pose_array_040bae_ADDRESS 0x040BAEu
#define sir_richard_rose_animations_poses_55_array_0_ADDRESS 0x040BB0u
#define sir_richard_rose_animations_poses_42_array_0_ADDRESS 0x040BB2u
#define sir_richard_rose_animations_poses_43_array_0_ADDRESS 0x040BC2u
#define sir_richard_rose_animations_poses_44_array_0_ADDRESS 0x040BD2u
#define sir_richard_rose_animations_poses_46_array_0_ADDRESS 0x040BE2u
#define sir_richard_rose_animations_poses_48_array_0_ADDRESS 0x040BF2u
#define sir_richard_rose_animations_poses_50_array_0_ADDRESS 0x040C02u
#define sir_richard_rose_animations_poses_51_array_0_ADDRESS 0x040C12u
#define sir_richard_rose_animations_poses_42_array_1_ADDRESS 0x040C22u
#define unused_pose_data_040c32_ADDRESS 0x040C32u
#define sir_richard_rose_animations_poses_42_array_2_ADDRESS 0x040C82u
#define sir_richard_rose_animations_poses_43_array_2_ADDRESS 0x040CA2u
#define sir_richard_rose_animations_poses_44_array_2_ADDRESS 0x040CC2u
#define sir_richard_rose_animations_poses_45_array_2_ADDRESS 0x040CE2u
#define sir_richard_rose_animations_poses_46_array_2_ADDRESS 0x040D02u
#define sir_richard_rose_animations_poses_47_array_2_ADDRESS 0x040D22u
#define sir_richard_rose_animations_poses_48_array_2_ADDRESS 0x040D42u
#define sir_richard_rose_animations_poses_49_array_2_ADDRESS 0x040D62u
#define sir_richard_rose_animations_poses_50_array_2_ADDRESS 0x040D82u
#define sir_richard_rose_animations_poses_51_array_2_ADDRESS 0x040DA2u
#define sir_richard_rose_animations_poses_52_array_2_ADDRESS 0x040DC2u
#define sir_richard_rose_animations_poses_53_array_2_ADDRESS 0x040DC6u
#define sir_richard_rose_animations_poses_54_array_2_ADDRESS 0x040DCAu
#define sir_richard_rose_animations_poses_55_array_2_ADDRESS 0x040DCEu
#define sir_richard_rose_animations_poses_56_array_2_ADDRESS 0x040DD2u
#define sir_richard_rose_animations_poses_42_array_3_ADDRESS 0x040DD6u
#define sir_richard_rose_animations_poses_56_array_4_ADDRESS 0x040DE6u
#define sir_richard_rose_animations_poses_54_array_4_ADDRESS 0x040DEAu
#define pose_array_040dee_ADDRESS 0x040DEEu
#define sir_richard_rose_animations_poses_53_array_4_ADDRESS 0x040DF2u
#define pose_array_040df6_ADDRESS 0x040DF6u
#define sir_richard_rose_animations_poses_42_array_4_ADDRESS 0x040DFEu
#define sir_richard_rose_animations_poses_43_array_4_ADDRESS 0x040E1Eu
#define sir_richard_rose_animations_poses_44_array_4_ADDRESS 0x040E3Eu
#define sir_richard_rose_animations_poses_45_array_4_ADDRESS 0x040E5Eu
#define sir_richard_rose_animations_poses_46_array_4_ADDRESS 0x040E7Eu
#define sir_richard_rose_animations_poses_49_array_4_ADDRESS 0x040E9Eu
#define sir_richard_rose_animations_poses_50_array_4_ADDRESS 0x040EBEu
#define sir_richard_rose_animations_poses_51_array_4_ADDRESS 0x040EDEu
#define sir_richard_rose_animations_poses_52_array_4_ADDRESS 0x040EFEu
#define sir_richard_rose_animations_poses_42_array_5_ADDRESS 0x040F02u
#define sir_richard_rose_animations_poses_42_array_6_ADDRESS 0x040F12u
#define pose_array_040f52_ADDRESS 0x040F52u
#define sir_richard_rose_animations_poses_43_array_6_ADDRESS 0x040F62u
#define sir_richard_rose_animations_poses_52_array_6_ADDRESS 0x040FA2u
#define pose_array_040faa_ADDRESS 0x040FAAu
#define type_2_states_ADDRESS 0x040FFAu
#define type_2_parts_ADDRESS 0x041024u
#define type_2_colour_165_states_ADDRESS 0x041050u
#define type_2_colour_166_states_ADDRESS 0x041086u
#define type_2_colour_167_states_ADDRESS 0x0410BEu
#define type_9_states_ADDRESS 0x0410EAu
#define type_9_parts_ADDRESS 0x04111Cu
#define type_14_states_ADDRESS 0x041150u
#define code_table_041174_ADDRESS 0x041174u
#define type_31_parts_ADDRESS 0x0411A4u
#define code_table_041216_ADDRESS 0x041216u
#define type_35_parts_ADDRESS 0x041244u
#define code_table_041262_ADDRESS 0x041262u
#define type_38_parts_ADDRESS 0x0412BEu
#define code_table_0413b4_ADDRESS 0x0413B4u
#define code_table_0413d2_ADDRESS 0x0413D2u
#define code_table_0413f0_ADDRESS 0x0413F0u
#define type_43_parts_ADDRESS 0x04144Eu
#define code_table_0414f4_ADDRESS 0x0414F4u
#define types_1_66_parts_ADDRESS 0x041528u
#define code_table_04158a_ADDRESS 0x04158Au
#define type_17_states_ADDRESS 0x041630u
#define type_17_parts_ADDRESS 0x04165Au
#define code_table_0416dc_ADDRESS 0x0416DCu
#define hit_flicker_sequence_pointers_ADDRESS 0x041752u
#define child_wave_script_indexes_ADDRESS 0x041826u
#define child_script_table_04182a_ADDRESS 0x04182Au
#define child_script_041832_ADDRESS 0x041832u
#define child_script_04183c_ADDRESS 0x04183Cu
#define code_table_041880_ADDRESS 0x041880u
#define type_20_children_script_ADDRESS 0x041966u
#define child_script_0419e4_ADDRESS 0x0419E4u
#define child_script_0419ee_ADDRESS 0x0419EEu
#define code_table_041a04_ADDRESS 0x041A04u
#define type_18_parts_ADDRESS 0x041A38u
#define code_table_041a66_ADDRESS 0x041A66u
#define type_21_parts_ADDRESS 0x041A9Eu
#define code_table_041aee_ADDRESS 0x041AEEu
#define part_records_041b40_ADDRESS 0x041B40u
#define code_table_041bbe_ADDRESS 0x041BBEu
#define code_table_041c0e_ADDRESS 0x041C0Eu
#define type_22_parts_ADDRESS 0x041C48u
#define code_table_041c7a_ADDRESS 0x041C7Au
#define type_23_parts_ADDRESS 0x041CAEu
#define code_table_041cd6_ADDRESS 0x041CD6u
#define type_24_parts_ADDRESS 0x041D4Cu
#define code_table_041d72_ADDRESS 0x041D72u
#define type_25_parts_ADDRESS 0x041DB4u
#define child_script_041dbc_ADDRESS 0x041DBCu
#define code_table_041e26_ADDRESS 0x041E26u
#define type_26_parts_ADDRESS 0x041E6Au
#define code_table_041e80_ADDRESS 0x041E80u
#define type_30_parts_ADDRESS 0x041EE8u
#define code_table_042006_ADDRESS 0x042006u
#define type_39_parts_ADDRESS 0x04207Au
#define child_script_0420f4_ADDRESS 0x0420F4u
#define code_table_042140_ADDRESS 0x042140u
#define type_40_parts_ADDRESS 0x042180u
#define code_table_04223a_ADDRESS 0x04223Au
#define type_41_parts_ADDRESS 0x04227Au
#define code_table_0422a0_ADDRESS 0x0422A0u
#define code_table_0422bc_ADDRESS 0x0422BCu
#define type_50_parts_ADDRESS 0x0422F2u
#define code_table_042354_ADDRESS 0x042354u
#define type_51_parts_ADDRESS 0x04237Cu
#define code_table_04239a_ADDRESS 0x04239Au
#define code_table_0423be_ADDRESS 0x0423BEu
#define code_table_042418_ADDRESS 0x042418u
#define type_54_parts_ADDRESS 0x042474u
#define child_script_04255c_ADDRESS 0x04255Cu
#define code_table_042588_ADDRESS 0x042588u
#define part_records_0425ae_ADDRESS 0x0425AEu
#define code_table_0425ec_ADDRESS 0x0425ECu
#define types_56_57_parts_ADDRESS 0x042618u
#define code_table_0426f0_ADDRESS 0x0426F0u
#define code_table_04279e_ADDRESS 0x04279Eu
#define part_records_0427ee_ADDRESS 0x0427EEu
#define child_script_0428e8_ADDRESS 0x0428E8u
#define type_60_states_ADDRESS 0x042974u
#define type_60_parts_ADDRESS 0x0429ACu
#define code_table_042a6e_ADDRESS 0x042A6Eu
#define part_records_042a94_ADDRESS 0x042A94u
#define code_table_042ac2_ADDRESS 0x042AC2u
#define part_records_042b06_ADDRESS 0x042B06u
#define type_2_animations_ADDRESS 0x042BFEu
#define type_2_first_animation_ADDRESS 0x042C02u
#define type_2_animations_0_ADDRESS 0x042C06u
#define type_2_animations_0_stream_0_ADDRESS 0x042C0Eu
#define type_2_animations_0_stream_1_ADDRESS 0x042C2Cu
#define type_2_animations_poses_ADDRESS 0x042C42u
#define type_2_animations_poses_0_ADDRESS 0x042C82u
#define type_2_animations_poses_1_ADDRESS 0x042C90u
#define type_2_animations_poses_2_ADDRESS 0x042C9Eu
#define type_2_animations_poses_3_ADDRESS 0x042CACu
#define type_2_animations_poses_4_ADDRESS 0x042CBAu
#define type_2_animations_poses_5_ADDRESS 0x042CC8u
#define type_2_animations_poses_6_ADDRESS 0x042CD6u
#define type_2_animations_poses_7_ADDRESS 0x042CE4u
#define type_2_animations_poses_8_ADDRESS 0x042CF2u
#define type_2_animations_poses_9_ADDRESS 0x042D00u
#define type_2_animations_poses_10_ADDRESS 0x042D0Eu
#define type_2_animations_poses_11_ADDRESS 0x042D1Cu
#define type_2_animations_poses_12_ADDRESS 0x042D2Au
#define type_2_animations_poses_13_ADDRESS 0x042D38u
#define type_2_animations_poses_14_ADDRESS 0x042D46u
#define type_2_animations_poses_15_ADDRESS 0x042D54u
#define type_9_animations_ADDRESS 0x042D62u
#define type_9_first_animation_ADDRESS 0x042D66u
#define type_9_animations_0_ADDRESS 0x042D72u
#define type_9_animations_0_stream_ADDRESS 0x042D76u
#define type_9_animations_1_ADDRESS 0x042D8Cu
#define type_9_animations_1_stream_ADDRESS 0x042D90u
#define type_9_animations_2_ADDRESS 0x042D9Au
#define type_9_animations_2_stream_ADDRESS 0x042D9Eu
#define type_9_animations_poses_ADDRESS 0x042DA8u
#define type_9_animations_poses_0_ADDRESS 0x042DC8u
#define type_9_animations_poses_1_ADDRESS 0x042DD6u
#define type_9_animations_poses_2_ADDRESS 0x042DE4u
#define type_9_animations_poses_3_ADDRESS 0x042DF2u
#define type_9_animations_poses_4_ADDRESS 0x042E00u
#define type_9_animations_poses_5_ADDRESS 0x042E0Eu
#define type_9_animations_poses_6_ADDRESS 0x042E1Cu
#define type_9_animations_poses_7_ADDRESS 0x042E2Au
#define type_31_animations_ADDRESS 0x042E38u
#define type_31_first_animation_ADDRESS 0x042E3Cu
#define type_31_animations_0_ADDRESS 0x042E44u
#define type_31_animations_0_stream_ADDRESS 0x042E48u
#define type_31_animations_1_ADDRESS 0x042E56u
#define type_31_animations_1_stream_ADDRESS 0x042E5Au
#define type_31_animations_poses_ADDRESS 0x042E6Au
#define type_31_animations_poses_0_ADDRESS 0x042E7Au
#define type_31_animations_poses_1_ADDRESS 0x042E88u
#define type_31_animations_poses_2_ADDRESS 0x042E96u
#define type_31_animations_poses_3_ADDRESS 0x042EA4u
#define type_35_animations_ADDRESS 0x042EB2u
#define type_35_first_animation_ADDRESS 0x042EB6u
#define type_35_animations_0_ADDRESS 0x042EBAu
#define type_35_animations_0_stream_0_ADDRESS 0x042EC2u
#define type_35_animations_0_stream_1_ADDRESS 0x042ED0u
#define type_35_animations_poses_ADDRESS 0x042EDEu
#define type_35_animations_poses_0_ADDRESS 0x042EEEu
#define type_35_animations_poses_1_ADDRESS 0x042EFCu
#define type_35_animations_poses_2_ADDRESS 0x042F0Au
#define type_35_animations_poses_3_ADDRESS 0x042F18u
#define type_38_animations_ADDRESS 0x042F26u
#define type_38_first_animation_ADDRESS 0x042F2Au
#define type_38_animations_0_ADDRESS 0x042F36u
#define type_38_animations_0_stream_ADDRESS 0x042F3Au
#define type_38_animations_1_ADDRESS 0x042F3Eu
#define type_38_animations_1_stream_ADDRESS 0x042F42u
#define type_38_animations_2_ADDRESS 0x042F46u
#define type_38_animations_2_stream_ADDRESS 0x042F4Au
#define type_38_animations_poses_ADDRESS 0x042F4Eu
#define type_38_animations_poses_0_ADDRESS 0x042F5Eu
#define type_38_animations_poses_1_ADDRESS 0x042F6Cu
#define type_38_animations_poses_2_ADDRESS 0x042F7Au
#define type_38_animations_poses_3_ADDRESS 0x042F88u
#define type_43_animations_ADDRESS 0x042F96u
#define type_43_first_animation_ADDRESS 0x042F9Au
#define type_43_animations_0_ADDRESS 0x042F9Eu
#define type_43_animations_0_stream_ADDRESS 0x042FA2u
#define type_43_animations_poses_ADDRESS 0x042FA6u
#define type_43_animations_poses_0_ADDRESS 0x042FAAu
#define type_43_animations_poses_0_array_0_ADDRESS 0x042FC8u
#define type_43_animations_poses_0_array_1_ADDRESS 0x042FD0u
#define type_43_animations_poses_0_array_2_ADDRESS 0x042FD8u
#define type_43_animations_poses_0_array_4_ADDRESS 0x042FE8u
#define type_43_animations_poses_0_array_3_ADDRESS 0x042FF8u
#define type_43_animations_poses_0_array_5_ADDRESS 0x043000u
#define type_43_animations_poses_0_array_6_ADDRESS 0x043008u
#define type_1_animations_ADDRESS 0x043028u
#define type_1_first_animation_ADDRESS 0x04302Cu
#define type_1_animations_0_ADDRESS 0x043030u
#define type_1_animations_0_stream_ADDRESS 0x043034u
#define type_1_animations_poses_ADDRESS 0x043038u
#define type_1_animations_poses_0_ADDRESS 0x04303Cu
#define type_66_animations_ADDRESS 0x04304Au
#define type_66_first_animation_ADDRESS 0x04304Eu
#define type_66_animations_0_ADDRESS 0x043052u
#define type_66_animations_0_stream_ADDRESS 0x043056u
#define type_66_animations_poses_ADDRESS 0x04305Au
#define type_66_animations_poses_0_ADDRESS 0x04305Eu
#define type_17_animations_ADDRESS 0x04306Cu
#define type_17_first_animation_ADDRESS 0x043070u
#define type_17_animations_0_ADDRESS 0x043078u
#define type_17_animations_0_stream_0_ADDRESS 0x04309Cu
#define type_17_animations_0_stream_1_ADDRESS 0x0430A0u
#define type_17_animations_0_stream_3_ADDRESS 0x0430B6u
#define type_17_animations_0_stream_4_ADDRESS 0x0430BAu
#define type_17_animations_0_stream_5_ADDRESS 0x0430C4u
#define type_17_animations_0_stream_6_ADDRESS 0x0430C8u
#define type_17_animations_0_stream_7_ADDRESS 0x0430D4u
#define type_17_animations_0_stream_2_ADDRESS 0x0430E0u
#define type_17_animations_0_stream_8_ADDRESS 0x043106u
#define type_17_animations_1_ADDRESS 0x043110u
#define type_17_animations_1_stream_0_ADDRESS 0x043134u
#define type_17_animations_1_stream_3_ADDRESS 0x043138u
#define type_17_animations_1_stream_4_ADDRESS 0x04313Cu
#define type_17_animations_1_stream_5_ADDRESS 0x043146u
#define type_17_animations_1_stream_6_ADDRESS 0x04314Au
#define type_17_animations_poses_ADDRESS 0x04314Eu
#define object_link_043232_ADDRESS 0x043232u
#define object_link_043236_ADDRESS 0x043236u
#define object_link_04323a_ADDRESS 0x04323Au
#define type_17_animations_poses_0_ADDRESS 0x04323Eu
#define type_17_animations_poses_1_ADDRESS 0x04324Cu
#define type_17_animations_poses_2_ADDRESS 0x04325Au
#define type_17_animations_poses_3_ADDRESS 0x043268u
#define type_17_animations_poses_4_ADDRESS 0x043276u
#define type_17_animations_poses_5_ADDRESS 0x043284u
#define type_17_animations_poses_6_ADDRESS 0x043292u
#define type_17_animations_poses_7_ADDRESS 0x0432A0u
#define type_17_animations_poses_8_ADDRESS 0x0432AEu
#define type_17_animations_poses_9_ADDRESS 0x0432BCu
#define type_17_animations_poses_10_ADDRESS 0x0432CAu
#define type_17_animations_poses_11_ADDRESS 0x0432D8u
#define type_17_animations_poses_12_ADDRESS 0x0432E6u
#define type_17_animations_poses_13_ADDRESS 0x0432F4u
#define type_17_animations_poses_17_ADDRESS 0x043302u
#define type_17_animations_poses_18_ADDRESS 0x043310u
#define type_17_animations_poses_19_ADDRESS 0x04331Eu
#define type_17_animations_poses_20_ADDRESS 0x04332Cu
#define type_17_animations_poses_21_ADDRESS 0x04333Au
#define type_17_animations_poses_22_ADDRESS 0x043348u
#define type_17_animations_poses_23_ADDRESS 0x043356u
#define type_17_animations_poses_24_ADDRESS 0x043364u
#define type_17_animations_poses_33_ADDRESS 0x043372u
#define type_17_animations_poses_34_ADDRESS 0x043380u
#define type_17_animations_poses_35_ADDRESS 0x04338Eu
#define type_17_animations_poses_36_ADDRESS 0x04339Cu
#define type_17_animations_poses_37_ADDRESS 0x0433AAu
#define type_17_animations_poses_49_ADDRESS 0x0433B8u
#define type_17_animations_poses_50_ADDRESS 0x0433C6u
#define type_17_animations_poses_51_ADDRESS 0x0433D4u
#define type_17_animations_poses_52_ADDRESS 0x0433E2u
#define type_17_animations_poses_53_ADDRESS 0x0433F0u
#define type_17_animations_poses_54_ADDRESS 0x0433FEu
#define type_17_animations_poses_55_ADDRESS 0x04340Cu
#define type_17_animations_poses_56_ADDRESS 0x04341Au
#define type_18_animations_ADDRESS 0x043428u
#define type_18_first_animation_ADDRESS 0x04342Cu
#define type_18_animations_0_ADDRESS 0x043430u
#define type_18_animations_0_stream_ADDRESS 0x043434u
#define type_18_animations_poses_ADDRESS 0x043440u
#define type_18_animations_poses_1_ADDRESS 0x043450u
#define type_18_animations_poses_2_ADDRESS 0x04345Eu
#define type_18_animations_poses_3_ADDRESS 0x04346Cu
#define type_21_animations_ADDRESS 0x04347Au
#define type_21_first_animation_ADDRESS 0x04347Eu
#define type_21_animations_0_ADDRESS 0x043482u
#define type_21_animations_0_stream_ADDRESS 0x043486u
#define type_21_animations_poses_ADDRESS 0x043494u
#define type_21_animations_poses_1_ADDRESS 0x0434A8u
#define type_21_animations_poses_2_ADDRESS 0x0434B6u
#define type_21_animations_poses_3_ADDRESS 0x0434C4u
#define type_21_animations_poses_4_ADDRESS 0x0434D2u
#define types_22_23_animations_ADDRESS 0x0434E0u
#define types_22_23_first_animation_ADDRESS 0x0434E4u
#define types_22_23_animations_0_ADDRESS 0x0434E8u
#define types_22_23_animations_0_stream_0_ADDRESS 0x0434F4u
#define types_22_23_animations_0_stream_1_ADDRESS 0x0434F8u
#define types_22_23_animations_0_stream_2_ADDRESS 0x0434FCu
#define types_22_23_animations_poses_ADDRESS 0x043500u
#define types_22_23_animations_poses_1_ADDRESS 0x043510u
#define types_22_23_animations_poses_2_ADDRESS 0x04351Eu
#define types_22_23_animations_poses_3_ADDRESS 0x04352Cu
#define type_24_animations_ADDRESS 0x04353Au
#define type_24_first_animation_ADDRESS 0x04353Eu
#define type_24_animations_0_ADDRESS 0x043542u
#define type_24_animations_0_stream_0_ADDRESS 0x04354Eu
#define type_24_animations_0_stream_1_ADDRESS 0x043552u
#define type_24_animations_0_stream_2_ADDRESS 0x043556u
#define type_24_animations_poses_ADDRESS 0x04355Au
#define type_24_animations_poses_1_ADDRESS 0x04356Au
#define type_24_animations_poses_2_ADDRESS 0x043578u
#define type_24_animations_poses_3_ADDRESS 0x043586u
#define type_25_animations_ADDRESS 0x043594u
#define type_25_first_animation_ADDRESS 0x043598u
#define type_25_animations_0_ADDRESS 0x04359Cu
#define type_25_animations_0_stream_ADDRESS 0x0435A0u
#define type_26_animations_ADDRESS 0x0435A4u
#define type_26_first_animation_ADDRESS 0x0435A8u
#define type_26_animations_0_ADDRESS 0x0435ACu
#define type_26_animations_0_stream_ADDRESS 0x0435B0u
#define type_25_animations_poses_ADDRESS 0x0435C8u
#define type_25_animations_poses_1_ADDRESS 0x0435ECu
#define type_25_animations_poses_2_ADDRESS 0x0435FAu
#define type_25_animations_poses_3_ADDRESS 0x043608u
#define type_25_animations_poses_4_ADDRESS 0x043616u
#define type_25_animations_poses_5_ADDRESS 0x043624u
#define type_25_animations_poses_6_ADDRESS 0x043632u
#define type_25_animations_poses_7_ADDRESS 0x043640u
#define type_25_animations_poses_8_ADDRESS 0x04364Eu
#define type_27_animations_ADDRESS 0x04365Cu
#define type_27_first_animation_ADDRESS 0x043660u
#define type_27_animations_0_ADDRESS 0x043664u
#define type_27_animations_0_stream_0_ADDRESS 0x043674u
#define type_28_animations_0_stream_3_ADDRESS 0x04367Cu
#define type_28_animations_ADDRESS 0x043684u
#define type_28_first_animation_ADDRESS 0x043688u
#define type_28_animations_0_ADDRESS 0x04368Cu
#define type_27_animations_poses_ADDRESS 0x04369Cu
#define type_27_animations_poses_1_ADDRESS 0x0436A8u
#define type_27_animations_poses_2_ADDRESS 0x0436B6u
#define type_30_animations_ADDRESS 0x0436C4u
#define type_30_first_animation_ADDRESS 0x0436C8u
#define type_30_animations_0_ADDRESS 0x0436D4u
#define type_30_animations_0_stream_0_ADDRESS 0x043734u
#define type_30_animations_0_stream_1_ADDRESS 0x043764u
#define type_30_animations_0_stream_2_ADDRESS 0x043794u
#define type_30_animations_0_stream_3_ADDRESS 0x0437C4u
#define type_30_animations_0_stream_4_ADDRESS 0x0437F4u
#define type_30_animations_0_stream_5_ADDRESS 0x043824u
#define type_30_animations_0_stream_6_ADDRESS 0x043854u
#define type_30_animations_0_stream_7_ADDRESS 0x043884u
#define type_30_animations_0_stream_8_ADDRESS 0x0438B4u
#define type_30_animations_0_stream_9_ADDRESS 0x0438F0u
#define type_30_animations_0_stream_10_ADDRESS 0x04392Cu
#define type_30_animations_0_stream_11_ADDRESS 0x043968u
#define type_30_animations_0_stream_12_ADDRESS 0x0439A4u
#define type_30_animations_0_stream_13_ADDRESS 0x0439E0u
#define type_30_animations_0_stream_14_ADDRESS 0x043A1Cu
#define type_30_animations_0_stream_15_ADDRESS 0x043A58u
#define type_30_animations_poses_ADDRESS 0x043A94u
#define type_30_animations_poses_0_ADDRESS 0x043BB8u
#define type_30_animations_poses_1_ADDRESS 0x043BC6u
#define type_30_animations_poses_2_ADDRESS 0x043BD4u
#define type_30_animations_poses_3_ADDRESS 0x043BE2u
#define type_30_animations_poses_4_ADDRESS 0x043BF0u
#define type_30_animations_poses_5_ADDRESS 0x043BFEu
#define type_30_animations_poses_6_ADDRESS 0x043C0Cu
#define type_30_animations_poses_7_ADDRESS 0x043C1Au
#define type_30_animations_poses_8_ADDRESS 0x043C28u
#define type_30_animations_poses_9_ADDRESS 0x043C36u
#define type_30_animations_poses_10_ADDRESS 0x043C44u
#define type_30_animations_poses_11_ADDRESS 0x043C52u
#define type_30_animations_poses_12_ADDRESS 0x043C60u
#define type_30_animations_poses_13_ADDRESS 0x043C6Eu
#define type_30_animations_poses_14_ADDRESS 0x043C7Cu
#define type_30_animations_poses_15_ADDRESS 0x043C8Au
#define type_30_animations_poses_16_ADDRESS 0x043C98u
#define type_30_animations_poses_17_ADDRESS 0x043CA6u
#define type_30_animations_poses_18_ADDRESS 0x043CB4u
#define type_30_animations_poses_19_ADDRESS 0x043CC2u
#define type_30_animations_poses_20_ADDRESS 0x043CD0u
#define type_30_animations_poses_21_ADDRESS 0x043CDEu
#define type_30_animations_poses_22_ADDRESS 0x043CECu
#define type_30_animations_poses_23_ADDRESS 0x043CFAu
#define type_30_animations_poses_24_ADDRESS 0x043D08u
#define type_30_animations_poses_25_ADDRESS 0x043D16u
#define type_30_animations_poses_26_ADDRESS 0x043D24u
#define type_30_animations_poses_27_ADDRESS 0x043D32u
#define type_30_animations_poses_28_ADDRESS 0x043D40u
#define type_30_animations_poses_29_ADDRESS 0x043D4Eu
#define type_30_animations_poses_30_ADDRESS 0x043D5Cu
#define type_30_animations_poses_31_ADDRESS 0x043D6Au
#define type_30_animations_poses_32_ADDRESS 0x043D78u
#define type_30_animations_poses_33_ADDRESS 0x043D86u
#define type_30_animations_poses_34_ADDRESS 0x043D94u
#define type_30_animations_poses_35_ADDRESS 0x043DA2u
#define type_30_animations_poses_36_ADDRESS 0x043DB0u
#define type_30_animations_poses_37_ADDRESS 0x043DBEu
#define type_30_animations_poses_38_ADDRESS 0x043DCCu
#define type_30_animations_poses_39_ADDRESS 0x043DDAu
#define type_30_animations_poses_40_ADDRESS 0x043DE8u
#define type_30_animations_poses_41_ADDRESS 0x043DF6u
#define type_30_animations_poses_42_ADDRESS 0x043E04u
#define type_30_animations_poses_43_ADDRESS 0x043E12u
#define type_30_animations_poses_44_ADDRESS 0x043E20u
#define type_30_animations_poses_45_ADDRESS 0x043E2Eu
#define type_30_animations_poses_46_ADDRESS 0x043E3Cu
#define type_30_animations_poses_47_ADDRESS 0x043E4Au
#define type_30_animations_poses_48_ADDRESS 0x043E58u
#define type_30_animations_poses_49_ADDRESS 0x043E66u
#define type_30_animations_poses_50_ADDRESS 0x043E74u
#define type_30_animations_poses_51_ADDRESS 0x043E82u
#define type_30_animations_poses_52_ADDRESS 0x043E90u
#define type_30_animations_poses_53_ADDRESS 0x043E9Eu
#define type_30_animations_poses_54_ADDRESS 0x043EACu
#define type_30_animations_poses_55_ADDRESS 0x043EBAu
#define type_30_animations_poses_56_ADDRESS 0x043EC8u
#define type_30_animations_poses_57_ADDRESS 0x043ED6u
#define type_30_animations_poses_58_ADDRESS 0x043EE4u
#define type_30_animations_poses_59_ADDRESS 0x043EF2u
#define type_30_animations_poses_60_ADDRESS 0x043F00u
#define type_30_animations_poses_61_ADDRESS 0x043F0Eu
#define type_30_animations_poses_62_ADDRESS 0x043F1Cu
#define type_30_animations_poses_63_ADDRESS 0x043F2Au
#define type_30_animations_poses_65_ADDRESS 0x043F38u
#define type_30_animations_poses_66_ADDRESS 0x043F46u
#define type_30_animations_poses_67_ADDRESS 0x043F54u
#define type_30_animations_poses_68_ADDRESS 0x043F62u
#define type_30_animations_poses_69_ADDRESS 0x043F70u
#define type_30_animations_poses_70_ADDRESS 0x043F7Eu
#define type_30_animations_poses_71_ADDRESS 0x043F8Cu
#define type_30_animations_poses_72_ADDRESS 0x043F9Au
#define type_39_animations_ADDRESS 0x043FA8u
#define type_39_first_animation_ADDRESS 0x043FACu
#define type_39_animations_0_ADDRESS 0x043FB0u
#define type_39_animations_0_stream_0_ADDRESS 0x043FD8u
#define type_39_animations_0_stream_1_ADDRESS 0x043FDCu
#define type_39_animations_0_stream_2_ADDRESS 0x043FE0u
#define type_39_animations_0_stream_3_ADDRESS 0x043FE4u
#define type_39_animations_0_stream_4_ADDRESS 0x043FE8u
#define type_39_animations_0_stream_5_ADDRESS 0x043FECu
#define type_39_animations_0_stream_6_ADDRESS 0x043FF0u
#define type_39_animations_0_stream_7_ADDRESS 0x043FF4u
#define type_39_animations_0_stream_8_ADDRESS 0x043FF8u
#define type_39_animations_0_stream_9_ADDRESS 0x044002u
#define type_39_animations_poses_ADDRESS 0x04400Cu
#define type_39_animations_poses_0_ADDRESS 0x044038u
#define type_39_animations_poses_1_ADDRESS 0x044046u
#define type_39_animations_poses_2_ADDRESS 0x044054u
#define type_39_animations_poses_3_ADDRESS 0x044062u
#define type_39_animations_poses_4_ADDRESS 0x044070u
#define type_39_animations_poses_5_ADDRESS 0x04407Eu
#define type_39_animations_poses_6_ADDRESS 0x04408Cu
#define type_39_animations_poses_7_ADDRESS 0x04409Au
#define type_39_animations_poses_8_ADDRESS 0x0440A8u
#define type_39_animations_poses_9_ADDRESS 0x0440B6u
#define type_39_animations_poses_10_ADDRESS 0x0440C4u
#define type_40_animations_ADDRESS 0x0440D2u
#define type_40_first_animation_ADDRESS 0x0440D6u
#define type_40_animations_0_ADDRESS 0x0440DAu
#define type_40_animations_0_stream_0_ADDRESS 0x0440E2u
#define type_40_animations_0_stream_1_ADDRESS 0x0440ECu
#define type_40_animations_poses_ADDRESS 0x0440F0u
#define type_40_animations_poses_0_ADDRESS 0x0440FCu
#define type_40_animations_poses_1_ADDRESS 0x04410Au
#define type_40_animations_poses_2_ADDRESS 0x044118u
#define type_41_animations_ADDRESS 0x044126u
#define type_41_first_animation_ADDRESS 0x04412Au
#define type_41_animations_0_ADDRESS 0x044132u
#define type_41_animations_0_stream_0_ADDRESS 0x04413Eu
#define type_41_animations_0_stream_1_ADDRESS 0x044142u
#define type_41_animations_0_stream_2_ADDRESS 0x044146u
#define type_41_animations_1_ADDRESS 0x04414Au
#define type_41_animations_1_stream_0_ADDRESS 0x044156u
#define type_41_animations_1_stream_1_ADDRESS 0x04415Au
#define type_41_animations_1_stream_2_ADDRESS 0x04415Eu
#define type_41_animations_poses_ADDRESS 0x044162u
#define type_41_animations_poses_0_ADDRESS 0x04417Au
#define type_41_animations_poses_1_ADDRESS 0x044188u
#define type_41_animations_poses_2_ADDRESS 0x044196u
#define type_41_animations_poses_3_ADDRESS 0x0441A4u
#define type_41_animations_poses_4_ADDRESS 0x0441B2u
#define type_41_animations_poses_5_ADDRESS 0x0441C0u
#define type_50_animations_ADDRESS 0x0441CEu
#define type_50_first_animation_ADDRESS 0x0441D2u
#define type_50_animations_0_ADDRESS 0x0441D6u
#define type_50_animations_0_stream_ADDRESS 0x0441DAu
#define type_50_animations_poses_ADDRESS 0x0441EEu
#define type_50_animations_poses_1_ADDRESS 0x044202u
#define type_50_animations_poses_2_ADDRESS 0x044210u
#define type_50_animations_poses_3_ADDRESS 0x04421Eu
#define type_50_animations_poses_4_ADDRESS 0x04422Cu
#define type_51_animations_ADDRESS 0x04423Au
#define type_51_first_animation_ADDRESS 0x04423Eu
#define type_51_animations_0_ADDRESS 0x04424Au
#define type_51_animations_0_stream_ADDRESS 0x04424Eu
#define type_51_animations_0_stream_call_goto_1_ADDRESS 0x04425Au
#define type_51_animations_1_ADDRESS 0x044264u
#define type_51_animations_1_stream_ADDRESS 0x044268u
#define type_51_animations_2_ADDRESS 0x04426Cu
#define type_51_animations_2_stream_0_ADDRESS 0x044274u
#define type_51_animations_2_stream_1_ADDRESS 0x044282u
#define type_51_animations_poses_ADDRESS 0x044290u
#define type_51_animations_poses_0_ADDRESS 0x0442B8u
#define type_51_animations_poses_1_ADDRESS 0x0442C6u
#define type_51_animations_poses_2_ADDRESS 0x0442D4u
#define type_51_animations_poses_3_ADDRESS 0x0442E2u
#define type_51_animations_poses_4_ADDRESS 0x0442F0u
#define type_51_animations_poses_5_ADDRESS 0x0442FEu
#define type_51_animations_poses_6_ADDRESS 0x04430Cu
#define type_51_animations_poses_7_ADDRESS 0x04431Au
#define type_51_animations_poses_8_ADDRESS 0x044328u
#define type_51_animations_poses_9_ADDRESS 0x044336u
#define type_54_animations_ADDRESS 0x044344u
#define type_54_first_animation_ADDRESS 0x044348u
#define type_54_animations_0_ADDRESS 0x04434Cu
#define type_54_animations_0_stream_ADDRESS 0x044350u
#define type_54_animations_poses_ADDRESS 0x04435Au
#define type_54_animations_poses_0_ADDRESS 0x044366u
#define type_54_animations_poses_1_ADDRESS 0x044374u
#define type_54_animations_poses_2_ADDRESS 0x044382u
#define type_55_animations_ADDRESS 0x044390u
#define type_55_first_animation_ADDRESS 0x044394u
#define type_55_animations_0_ADDRESS 0x044398u
#define type_55_animations_0_stream_ADDRESS 0x04439Cu
#define type_55_animations_poses_ADDRESS 0x0443B8u
#define type_55_animations_poses_0_ADDRESS 0x0443E0u
#define type_55_animations_poses_1_ADDRESS 0x0443EEu
#define type_55_animations_poses_2_ADDRESS 0x0443FCu
#define type_55_animations_poses_3_ADDRESS 0x04440Au
#define type_55_animations_poses_4_ADDRESS 0x044418u
#define type_55_animations_poses_5_ADDRESS 0x044426u
#define type_55_animations_poses_6_ADDRESS 0x044434u
#define type_55_animations_poses_7_ADDRESS 0x044442u
#define type_55_animations_poses_8_ADDRESS 0x044450u
#define type_55_animations_poses_9_ADDRESS 0x04445Eu
#define types_56_57_animations_ADDRESS 0x04446Cu
#define types_56_57_first_animation_ADDRESS 0x044470u
#define types_56_57_animations_0_ADDRESS 0x044478u
#define types_56_57_animations_0_stream_0_ADDRESS 0x044494u
#define types_56_57_animations_0_stream_1_ADDRESS 0x0444A8u
#define types_56_57_animations_0_stream_2_ADDRESS 0x0444B2u
#define types_56_57_animations_0_stream_3_ADDRESS 0x0444C0u
#define types_56_57_animations_0_stream_4_ADDRESS 0x0444CAu
#define types_56_57_animations_0_stream_5_ADDRESS 0x0444D4u
#define types_56_57_animations_0_stream_6_ADDRESS 0x0444DEu
#define types_56_57_animations_0_stream_6_call_goto_1_ADDRESS 0x0444EAu
#define types_56_57_animations_1_ADDRESS 0x0444F4u
#define types_56_57_animations_1_stream_0_ADDRESS 0x044510u
#define types_56_57_animations_1_stream_2_ADDRESS 0x04451Au
#define types_56_57_animations_poses_ADDRESS 0x044524u
#define types_56_57_animations_poses_1_ADDRESS 0x04454Cu
#define types_56_57_animations_poses_2_ADDRESS 0x04455Au
#define types_56_57_animations_poses_3_ADDRESS 0x044568u
#define types_56_57_animations_poses_4_ADDRESS 0x044576u
#define types_56_57_animations_poses_5_ADDRESS 0x044584u
#define types_56_57_animations_poses_6_ADDRESS 0x044592u
#define types_56_57_animations_poses_7_ADDRESS 0x0445A0u
#define types_56_57_animations_poses_8_ADDRESS 0x0445AEu
#define types_56_57_animations_poses_9_ADDRESS 0x0445BCu
#define type_59_animations_ADDRESS 0x0445CAu
#define type_59_first_animation_ADDRESS 0x0445CEu
#define type_59_animations_0_ADDRESS 0x0445D6u
#define type_59_animations_0_stream_0_ADDRESS 0x0445E2u
#define type_59_animations_1_stream_0_ADDRESS 0x0445E6u
#define type_59_animations_0_stream_1_ADDRESS 0x0445EEu
#define type_59_animations_1_stream_1_ADDRESS 0x0445F2u
#define type_59_animations_0_stream_2_ADDRESS 0x0445FAu
#define type_59_animations_1_stream_2_ADDRESS 0x0445FEu
#define type_59_animations_1_ADDRESS 0x044606u
#define type_59_animations_poses_ADDRESS 0x044612u
#define type_59_animations_poses_0_ADDRESS 0x04462Au
#define type_59_animations_poses_1_ADDRESS 0x044638u
#define type_59_animations_poses_2_ADDRESS 0x044646u
#define type_59_animations_poses_2_array_0_ADDRESS 0x044664u
#define type_59_animations_poses_2_array_1_ADDRESS 0x044674u
#define type_59_animations_poses_2_array_2_ADDRESS 0x044684u
#define type_59_animations_poses_2_array_4_ADDRESS 0x0446A4u
#define type_59_animations_poses_2_array_3_ADDRESS 0x0446C4u
#define type_59_animations_poses_2_array_5_ADDRESS 0x0446D4u
#define type_59_animations_poses_2_array_6_ADDRESS 0x0446E4u
#define type_59_animations_poses_3_ADDRESS 0x044724u
#define type_59_animations_poses_3_array_4_ADDRESS 0x044742u
#define type_59_animations_poses_4_ADDRESS 0x044762u
#define type_59_animations_poses_4_array_0_ADDRESS 0x044780u
#define type_59_animations_poses_4_array_2_ADDRESS 0x044790u
#define type_59_animations_poses_4_array_4_ADDRESS 0x0447B0u
#define type_59_animations_poses_5_ADDRESS 0x0447D0u
#define type_59_animations_poses_5_array_4_ADDRESS 0x0447EEu
#define type_63_animations_ADDRESS 0x04480Eu
#define type_63_first_animation_ADDRESS 0x044812u
#define type_63_animations_0_ADDRESS 0x044816u
#define type_63_animations_0_stream_ADDRESS 0x04481Au
#define type_63_animations_poses_ADDRESS 0x044824u
#define type_63_animations_poses_1_ADDRESS 0x04482Cu
#define type_61_animations_ADDRESS 0x04483Au
#define type_61_first_animation_ADDRESS 0x04483Eu
#define type_61_animations_0_ADDRESS 0x044842u
#define type_61_animations_0_stream_0_ADDRESS 0x04485Au
#define type_61_animations_0_stream_1_ADDRESS 0x044870u
#define type_61_animations_0_stream_2_ADDRESS 0x044886u
#define type_61_animations_0_stream_3_ADDRESS 0x04489Cu
#define type_61_animations_0_stream_4_ADDRESS 0x0448B2u
#define type_61_animations_poses_ADDRESS 0x0448BAu
#define type_61_animations_poses_0_ADDRESS 0x0448FEu
#define type_61_animations_poses_1_ADDRESS 0x04490Cu
#define type_61_animations_poses_2_ADDRESS 0x04491Au
#define type_61_animations_poses_3_ADDRESS 0x044928u
#define type_61_animations_poses_4_ADDRESS 0x044936u
#define type_61_animations_poses_5_ADDRESS 0x044944u
#define type_61_animations_poses_6_ADDRESS 0x044952u
#define type_61_animations_poses_7_ADDRESS 0x044960u
#define type_61_animations_poses_8_ADDRESS 0x04496Eu
#define type_61_animations_poses_9_ADDRESS 0x04497Cu
#define type_61_animations_poses_10_ADDRESS 0x04498Au
#define type_61_animations_poses_11_ADDRESS 0x044998u
#define type_61_animations_poses_12_ADDRESS 0x0449A6u
#define type_61_animations_poses_13_ADDRESS 0x0449B4u
#define type_61_animations_poses_14_ADDRESS 0x0449C2u
#define type_61_animations_poses_15_ADDRESS 0x0449D0u
#define type_61_animations_poses_16_ADDRESS 0x0449DEu
#define last_blocks_kind_0_states_ADDRESS 0x0449F8u
#define fill_044a33_ADDRESS 0x044A33u
#define last_blocks_kind_1_states_ADDRESS 0x044AC0u
#define last_blocks_kind_5_states_ADDRESS 0x044B08u
#define last_blocks_kind_2_states_ADDRESS 0x044B76u
#define last_blocks_kind_3_and_4_states_ADDRESS 0x044CE2u
#define child_script_044de4_ADDRESS 0x044DE4u
#define animation_table_044dec_ADDRESS 0x044DECu
#define projectile_types_0_1_5_first_animation_ADDRESS 0x044DF0u
#define type_60_animations_0_ADDRESS 0x044E08u
#define type_60_animations_0_stream_ADDRESS 0x044E0Cu
#define animation_044e18_ADDRESS 0x044E18u
#define animation_stream_044e1c_ADDRESS 0x044E1Cu
#define type_60_animations_2_ADDRESS 0x044E2Au
#define type_60_animations_2_stream_ADDRESS 0x044E2Eu
#define type_60_animations_3_ADDRESS 0x044E3Eu
#define type_60_animations_3_stream_ADDRESS 0x044E42u
#define type_60_animations_4_ADDRESS 0x044E56u
#define type_60_animations_4_stream_ADDRESS 0x044E5Au
#define type_60_animations_5_ADDRESS 0x044E6Au
#define type_60_animations_5_stream_ADDRESS 0x044E6Eu
#define type_60_animations_poses_ADDRESS 0x044E7Eu
#define type_60_animations_poses_0_ADDRESS 0x044EF6u
#define type_60_animations_poses_0_array_0_ADDRESS 0x044F14u
#define type_60_animations_poses_0_array_1_ADDRESS 0x044F24u
#define type_60_animations_poses_0_array_2_ADDRESS 0x044F34u
#define type_60_animations_poses_0_array_4_ADDRESS 0x044F54u
#define type_60_animations_poses_0_array_3_ADDRESS 0x044F74u
#define type_60_animations_poses_0_array_5_ADDRESS 0x044F84u
#define type_60_animations_poses_0_array_6_ADDRESS 0x044F94u
#define type_60_animations_poses_1_ADDRESS 0x044FD4u
#define type_60_animations_poses_1_array_2_ADDRESS 0x044FF2u
#define type_60_animations_poses_2_ADDRESS 0x045012u
#define type_60_animations_poses_2_array_2_ADDRESS 0x045030u
#define type_60_animations_poses_3_ADDRESS 0x045050u
#define type_60_animations_poses_3_array_2_ADDRESS 0x04506Eu
#define type_60_animations_poses_4_ADDRESS 0x04508Eu
#define type_60_animations_poses_4_array_1_ADDRESS 0x0450ACu
#define type_60_animations_poses_4_array_2_ADDRESS 0x0450BCu
#define type_60_animations_poses_5_ADDRESS 0x0450DCu
#define type_60_animations_poses_5_array_2_ADDRESS 0x0450FAu
#define type_60_animations_poses_24_ADDRESS 0x04511Au
#define type_60_animations_poses_24_array_2_ADDRESS 0x045138u
#define type_60_animations_poses_25_ADDRESS 0x045158u
#define type_60_animations_poses_25_array_2_ADDRESS 0x045176u
#define type_60_animations_poses_26_ADDRESS 0x045196u
#define type_60_animations_poses_26_array_1_ADDRESS 0x0451B4u
#define type_60_animations_poses_26_array_2_ADDRESS 0x0451C4u
#define type_60_animations_poses_27_ADDRESS 0x0451E4u
#define type_60_animations_poses_27_array_2_ADDRESS 0x045202u
#define type_60_animations_poses_28_ADDRESS 0x045222u
#define type_60_animations_poses_28_array_2_ADDRESS 0x045240u
#define type_60_animations_poses_29_ADDRESS 0x045260u
#define type_60_animations_poses_29_array_2_ADDRESS 0x04527Eu
#define type_60_animations_poses_6_ADDRESS 0x04529Eu
#define type_60_animations_poses_6_array_2_ADDRESS 0x0452BCu
#define type_60_animations_poses_6_array_4_ADDRESS 0x0452BEu
#define type_60_animations_poses_7_ADDRESS 0x0452C0u
#define type_60_animations_poses_7_array_0_ADDRESS 0x0452DEu
#define pose_array_0452df_ADDRESS 0x0452DFu
#define type_60_animations_poses_7_array_2_ADDRESS 0x0452E0u
#define type_60_animations_poses_7_array_4_ADDRESS 0x0452E2u
#define type_60_animations_poses_8_ADDRESS 0x0452E4u
#define type_60_animations_poses_8_array_2_ADDRESS 0x045302u
#define type_60_animations_poses_9_ADDRESS 0x045304u
#define type_60_animations_poses_9_array_2_ADDRESS 0x045322u
#define type_60_animations_poses_10_ADDRESS 0x045324u
#define type_60_animations_poses_10_array_1_ADDRESS 0x045342u
#define pose_array_045343_ADDRESS 0x045343u
#define type_60_animations_poses_10_array_2_ADDRESS 0x045344u
#define type_60_animations_poses_11_ADDRESS 0x045346u
#define type_60_animations_poses_11_array_2_ADDRESS 0x045364u
#define type_60_animations_poses_12_ADDRESS 0x045366u
#define type_60_animations_poses_12_array_2_ADDRESS 0x045384u
#define type_60_animations_poses_13_ADDRESS 0x045386u
#define type_60_animations_poses_13_array_2_ADDRESS 0x0453A4u
#define type_60_animations_poses_14_ADDRESS 0x0453A6u
#define type_60_animations_poses_14_array_2_ADDRESS 0x0453C4u
#define type_60_animations_poses_15_ADDRESS 0x0453C6u
#define type_60_animations_poses_15_array_2_ADDRESS 0x0453E4u
#define type_60_animations_poses_16_ADDRESS 0x0453E6u
#define type_60_animations_poses_16_array_2_ADDRESS 0x045404u
#define type_60_animations_poses_17_ADDRESS 0x045406u
#define type_60_animations_poses_17_array_2_ADDRESS 0x045424u
#define type_60_animations_poses_18_ADDRESS 0x045426u
#define type_60_animations_poses_18_array_2_ADDRESS 0x045444u
#define type_60_animations_poses_19_ADDRESS 0x045446u
#define type_60_animations_poses_19_array_2_ADDRESS 0x045464u
#define type_60_animations_poses_20_ADDRESS 0x045466u
#define type_60_animations_poses_20_array_2_ADDRESS 0x045484u
#define type_60_animations_poses_21_ADDRESS 0x045486u
#define type_60_animations_poses_21_array_2_ADDRESS 0x0454A4u
#define type_60_animations_poses_22_ADDRESS 0x0454A6u
#define type_60_animations_poses_22_array_2_ADDRESS 0x0454C4u
#define type_60_animations_poses_23_ADDRESS 0x0454C6u
#define type_60_animations_poses_23_array_2_ADDRESS 0x0454E4u
#define type_60_animations_ADDRESS 0x0454E6u
#define type_60_first_animation_ADDRESS 0x0454EAu
#define type_60_animations_1_ADDRESS 0x045502u
#define type_60_animations_1_stream_ADDRESS 0x045506u
#define animation_table_045514_ADDRESS 0x045514u
#define projectile_type_2_first_animation_ADDRESS 0x045518u
#define animation_045530_ADDRESS 0x045530u
#define animation_stream_045534_ADDRESS 0x045534u
#define animation_table_045538_ADDRESS 0x045538u
#define projectile_types_3_4_first_animation_ADDRESS 0x04553Cu
#define animation_045554_ADDRESS 0x045554u
#define animation_stream_045558_ADDRESS 0x045558u
#define pose_table_045576_ADDRESS 0x045576u
#define pose_0455d6_ADDRESS 0x0455D6u
#define pose_array_0455f4_ADDRESS 0x0455F4u
#define pose_array_045604_ADDRESS 0x045604u
#define pose_array_045614_ADDRESS 0x045614u
#define pose_array_045634_ADDRESS 0x045634u
#define pose_045674_ADDRESS 0x045674u
#define pose_array_045692_ADDRESS 0x045692u
#define pose_0456b2_ADDRESS 0x0456B2u
#define pose_array_0456d0_ADDRESS 0x0456D0u
#define code_table_045b16_ADDRESS 0x045B16u
#define code_table_045d3c_ADDRESS 0x045D3Cu
#define code_table_045ec0_ADDRESS 0x045EC0u
#define code_table_04607a_ADDRESS 0x04607Au
#define code_table_046174_ADDRESS 0x046174u
#define code_table_0461f8_ADDRESS 0x0461F8u
#define code_table_046398_ADDRESS 0x046398u
#define code_table_046420_ADDRESS 0x046420u
#define code_table_0464de_ADDRESS 0x0464DEu
#define code_table_046666_ADDRESS 0x046666u
#define code_table_0466c6_ADDRESS 0x0466C6u
#define code_table_046768_ADDRESS 0x046768u
#define code_table_0467c2_ADDRESS 0x0467C2u
#define code_table_0469ca_ADDRESS 0x0469CAu
#define code_table_046a24_ADDRESS 0x046A24u
#define code_table_046ad4_ADDRESS 0x046AD4u
#define code_table_046c0e_ADDRESS 0x046C0Eu
#define code_table_046c6e_ADDRESS 0x046C6Eu
#define code_table_046cda_ADDRESS 0x046CDAu
#define code_table_046d3a_ADDRESS 0x046D3Au
#define code_table_046d9a_ADDRESS 0x046D9Au
#define code_table_046df4_ADDRESS 0x046DF4u
#define code_table_046f38_ADDRESS 0x046F38u
#define code_table_046f92_ADDRESS 0x046F92u
#define screen_window_box_ADDRESS 0x04720Eu
#define enemy_window_box_ADDRESS 0x047216u
#define screen_left_window_box_ADDRESS 0x04721Eu
#define code_table_04729e_ADDRESS 0x04729Eu
#define code_table_0472e0_ADDRESS 0x0472E0u
#define code_table_047492_ADDRESS 0x047492u
#define code_table_047574_ADDRESS 0x047574u
#define code_table_047708_ADDRESS 0x047708u
#define code_table_047762_ADDRESS 0x047762u
#define code_table_0477ce_ADDRESS 0x0477CEu
#define code_table_047844_ADDRESS 0x047844u
#define code_table_0478bc_ADDRESS 0x0478BCu
#define code_table_047ab8_ADDRESS 0x047AB8u
#define code_table_047b68_ADDRESS 0x047B68u
#define code_table_047d7a_ADDRESS 0x047D7Au
#define code_table_047d9a_ADDRESS 0x047D9Au
#define code_table_047e56_ADDRESS 0x047E56u
#define code_table_047e9c_ADDRESS 0x047E9Cu
#define code_table_047f22_ADDRESS 0x047F22u
#define code_table_047f84_ADDRESS 0x047F84u
#define code_table_0480ac_ADDRESS 0x0480ACu
#define code_table_04813a_ADDRESS 0x04813Au
#define code_table_048304_ADDRESS 0x048304u
#define code_table_048400_ADDRESS 0x048400u
#define code_table_04857c_ADDRESS 0x04857Cu
#define code_table_0485d2_ADDRESS 0x0485D2u
#define code_table_0489ce_ADDRESS 0x0489CEu
#define code_table_048ace_ADDRESS 0x048ACEu
#define code_table_048b44_ADDRESS 0x048B44u
#define code_table_048d44_ADDRESS 0x048D44u
#define code_table_048e8a_ADDRESS 0x048E8Au
#define code_table_048ed0_ADDRESS 0x048ED0u
#define rider_wave_script_low_bytes_ADDRESS 0x048F6Au
#define child_script_table_048f72_ADDRESS 0x048F72u
#define child_script_048f76_ADDRESS 0x048F76u
#define code_table_048fa2_ADDRESS 0x048FA2u
#define code_table_049250_ADDRESS 0x049250u
#define code_table_049438_ADDRESS 0x049438u
#define code_table_04955a_ADDRESS 0x04955Au
#define code_table_049704_ADDRESS 0x049704u
#define code_table_0497fe_ADDRESS 0x0497FEu
#define code_table_049882_ADDRESS 0x049882u
#define code_table_04996a_ADDRESS 0x04996Au
#define code_table_0499f2_ADDRESS 0x0499F2u
#define code_table_049ab0_ADDRESS 0x049AB0u
#define code_table_049b92_ADDRESS 0x049B92u
#define code_table_049bf2_ADDRESS 0x049BF2u
#define code_table_049c82_ADDRESS 0x049C82u
#define code_table_049cdc_ADDRESS 0x049CDCu
#define code_table_049edc_ADDRESS 0x049EDCu
#define code_table_049f36_ADDRESS 0x049F36u
#define code_table_049fe6_ADDRESS 0x049FE6u
#define code_table_04a11a_ADDRESS 0x04A11Au
#define code_table_04a17a_ADDRESS 0x04A17Au
#define code_table_04a1da_ADDRESS 0x04A1DAu
#define code_table_04a23a_ADDRESS 0x04A23Au
#define code_table_04a29a_ADDRESS 0x04A29Au
#define code_table_04a2f4_ADDRESS 0x04A2F4u
#define code_table_04a438_ADDRESS 0x04A438u
#define code_table_04a492_ADDRESS 0x04A492u
#define code_table_04a4d8_ADDRESS 0x04A4D8u
#define code_table_04a53c_ADDRESS 0x04A53Cu
#define code_table_04a5b4_ADDRESS 0x04A5B4u
#define code_table_04a80e_ADDRESS 0x04A80Eu
#define code_table_04a962_ADDRESS 0x04A962u
#define code_table_04a9b8_ADDRESS 0x04A9B8u
#define code_table_04aca4_ADDRESS 0x04ACA4u
#define code_table_04ad86_ADDRESS 0x04AD86u
#define code_table_04adf0_ADDRESS 0x04ADF0u
#define code_table_04b186_ADDRESS 0x04B186u
#define code_table_04b2d2_ADDRESS 0x04B2D2u
#define code_table_04b388_ADDRESS 0x04B388u
#define code_table_04b40a_ADDRESS 0x04B40Au
#define code_table_04b50e_ADDRESS 0x04B50Eu
#define code_table_04b62e_ADDRESS 0x04B62Eu
#define rider_parts_draw_order_by_y_ADDRESS 0x04B834u
#define code_table_04b9f2_ADDRESS 0x04B9F2u
#define code_table_04bbf2_ADDRESS 0x04BBF2u
#define code_table_04bd3a_ADDRESS 0x04BD3Au
#define code_table_04be8c_ADDRESS 0x04BE8Cu
#define code_table_04bf86_ADDRESS 0x04BF86u
#define code_table_04c00a_ADDRESS 0x04C00Au
#define code_table_04c1c8_ADDRESS 0x04C1C8u
#define code_table_04c250_ADDRESS 0x04C250u
#define code_table_04c30e_ADDRESS 0x04C30Eu
#define code_table_04c488_ADDRESS 0x04C488u
#define code_table_04c4e8_ADDRESS 0x04C4E8u
#define code_table_04c58a_ADDRESS 0x04C58Au
#define code_table_04c71a_ADDRESS 0x04C71Au
#define code_table_04c786_ADDRESS 0x04C786u
#define code_table_04c7e6_ADDRESS 0x04C7E6u
#define code_table_04c846_ADDRESS 0x04C846u
#define code_table_04c8a0_ADDRESS 0x04C8A0u
#define code_table_04c9bc_ADDRESS 0x04C9BCu
#define code_table_04cac2_ADDRESS 0x04CAC2u
#define code_table_04cb70_ADDRESS 0x04CB70u
#define code_table_04cc70_ADDRESS 0x04CC70u
#define code_table_04ccb8_ADDRESS 0x04CCB8u
#define code_table_04cd28_ADDRESS 0x04CD28u
#define code_table_04cde2_ADDRESS 0x04CDE2u
#define code_table_04ce5a_ADDRESS 0x04CE5Au
#define code_table_04cfcc_ADDRESS 0x04CFCCu
#define code_table_04d054_ADDRESS 0x04D054u
#define code_table_04d170_ADDRESS 0x04D170u
#define code_table_04d1c4_ADDRESS 0x04D1C4u
#define code_table_04d324_ADDRESS 0x04D324u
#define code_table_04d738_ADDRESS 0x04D738u
#define code_table_04d838_ADDRESS 0x04D838u
#define code_table_04d8ae_ADDRESS 0x04D8AEu
#define code_table_04dade_ADDRESS 0x04DADEu
#define code_table_04dcfa_ADDRESS 0x04DCFAu
#define code_table_04f2fe_ADDRESS 0x04F2FEu
#define scroll_layer_records_ADDRESS 0x04F352u
#define layer_a_scroll_handlers_ADDRESS 0x04F366u
#define scroll_layer_b_handler_record_ADDRESS 0x04F38Au
#define layer_b_scroll_handlers_ADDRESS 0x04F39Eu
#define code_table_04f51c_ADDRESS 0x04F51Cu
#define layer_render_records_ADDRESS 0x04F55Eu
#define layer_a_render_handlers_ADDRESS 0x04F572u
#define background_layer_b_handler_record_ADDRESS 0x04F586u
#define layer_b_render_handlers_ADDRESS 0x04F59Au
#define player_carrier_x_offsets_ADDRESS 0x04F8EEu
#define code_table_04fd84_ADDRESS 0x04FD84u
#define code_table_04ff40_ADDRESS 0x04FF40u
#define mounted_sprite_offset_pairs_ADDRESS 0x0505CAu
#define mounted_sprite_shared_offset_pairs_ADDRESS 0x0505E2u
#define mounted_sprite_tail_offset_pairs_ADDRESS 0x0505EEu
#define code_table_05073c_ADDRESS 0x05073Cu
#define code_table_05077c_ADDRESS 0x05077Cu
#define player_group_offset_pairs_ADDRESS 0x050C40u
#define player_group_tail_offset_pairs_ADDRESS 0x050C4Cu
#define code_table_051f60_ADDRESS 0x051F60u
#define data_053e22_ADDRESS 0x053E22u
#define code_table_053e76_ADDRESS 0x053E76u
#define horse_rider_spawn_action_handlers_ADDRESS 0x053F5Au
#define horse_rider_move_action_handlers_ADDRESS 0x053F7Au
#define horse_rider_attack_action_handlers_ADDRESS 0x053F9Au
#define data_0546f8_ADDRESS 0x0546F8u
#define horse_rider_facing_records_base_ADDRESS 0x054916u
#define unused_four_byte_records_before_horse_rider_init_ADDRESS 0x05491Au
#define player_sounds_ADDRESS 0x054ACAu
#define code_table_054b66_ADDRESS 0x054B66u
#define code_table_054ba6_ADDRESS 0x054BA6u
#define code_table_054be6_ADDRESS 0x054BE6u
#define player_rider_script_starts_third_ADDRESS 0x05504Au
#define player_rider_script_starts_second_ADDRESS 0x05505Au
#define player_rider_script_starts_first_ADDRESS 0x05506Au
#define player_rider_script_starts_third_facing_ADDRESS 0x05507Au
#define player_rider_script_starts_second_facing_ADDRESS 0x05508Au
#define player_rider_script_starts_first_facing_ADDRESS 0x05509Au
#define player_member_update_handlers_ADDRESS 0x0553CAu
#define player_member_update_handlers_0553ce_ADDRESS 0x0553CEu
#define animation_pairs_055b50_ADDRESS 0x055B50u
#define horse_rider_frame_velocities_ADDRESS 0x055F14u
#define child_script_057cc8_ADDRESS 0x057CC8u
#define player_type_minus_114_child_script_ADDRESS 0x058418u
#define child_script_05892e_ADDRESS 0x05892Eu
#define code_table_058bce_ADDRESS 0x058BCEu
#define player_shot_angle_sprite_streams_ADDRESS 0x058EDAu
#define player_shot_angle_sprite_streams_alternate_ADDRESS 0x058F3Au
#define data_058f9a_ADDRESS 0x058F9Au
#define data_058fea_ADDRESS 0x058FEAu
#define data_05900a_ADDRESS 0x05900Au
#define player_projectile_offset_pairs_ADDRESS 0x059FB2u
#define player_projectile_alternate_offset_pairs_ADDRESS 0x059FC2u
#define protection_maps_ADDRESS 0x05A4D0u
#define protection_records_ADDRESS 0x05A950u
#define protection_records_3_ADDRESS 0x05AB18u
#define protection_records_4_ADDRESS 0x05AB2Cu
#define protection_records_10_ADDRESS 0x05AB40u
#define protection_records_34_ADDRESS 0x05AB54u
#define protection_records_58_ADDRESS 0x05AB68u
#define protection_records_87_ADDRESS 0x05AB7Cu
#define protection_records_88_ADDRESS 0x05AB90u
#define protection_map_records_ADDRESS 0x05ADAEu
#define code_table_05b03e_ADDRESS 0x05B03Eu
#define child_script_05b0ca_ADDRESS 0x05B0CAu
#define code_table_05b216_ADDRESS 0x05B216u
#define child_script_05b34e_ADDRESS 0x05B34Eu
#define boss_wave_group_type_minus_110_step_ADDRESS 0x05B356u
#define boss_delayed_wave_type_minus_113_step_ADDRESS 0x05B35Eu
#define code_table_05b3ca_ADDRESS 0x05B3CAu
#define code_table_05b48e_ADDRESS 0x05B48Eu
#define wave_sequence_priority_flicker_steps_ADDRESS 0x05C18Cu
#define wave_sequence_triple_flash_steps_ADDRESS 0x05C1ACu
#define wave_sequence_double_flash_steps_ADDRESS 0x05C1E4u
#define code_table_05c386_ADDRESS 0x05C386u
#define code_table_05c4b4_ADDRESS 0x05C4B4u
#define scale_by_height_offset_ADDRESS 0x05CAEAu
#define code_table_05ceb4_ADDRESS 0x05CEB4u
#define character_select_portrait_sprite_offsets_ADDRESS 0x05D24Cu
#define character_select_cursor_sprite_data_ADDRESS 0x05D25Cu
#define code_table_05d33e_ADDRESS 0x05D33Eu
#define code_table_05d466_ADDRESS 0x05D466u
#define full_screen_tile_map_words_ADDRESS 0x05D502u
#define character_select_display_list_ADDRESS 0x05DF9Au
#define character_select_countdown_digits_ADDRESS 0x05DFE2u
#define steve_animations_ADDRESS 0x05EA60u
#define steve_animations_0_ADDRESS 0x05F0ACu
#define steve_animations_1_ADDRESS 0x05F0BAu
#define steve_animations_2_ADDRESS 0x05F0C2u
#define steve_animations_3_ADDRESS 0x05F0CAu
#define steve_animations_4_ADDRESS 0x05F0D8u
#define steve_animations_5_ADDRESS 0x05F0E6u
#define steve_animations_6_ADDRESS 0x05F0EEu
#define steve_animations_7_ADDRESS 0x05F0F6u
#define steve_animations_8_ADDRESS 0x05F0FEu
#define steve_animations_9_ADDRESS 0x05F106u
#define steve_animations_10_ADDRESS 0x05F10Eu
#define steve_animations_11_ADDRESS 0x05F116u
#define steve_animations_12_ADDRESS 0x05F11Eu
#define steve_animations_13_ADDRESS 0x05F126u
#define steve_animations_14_ADDRESS 0x05F12Eu
#define steve_animations_15_ADDRESS 0x05F13Cu
#define steve_animations_16_ADDRESS 0x05F144u
#define steve_animations_17_ADDRESS 0x05F152u
#define steve_animations_18_ADDRESS 0x05F15Au
#define steve_animations_19_ADDRESS 0x05F162u
#define steve_animations_20_ADDRESS 0x05F16Au
#define steve_animations_21_ADDRESS 0x05F172u
#define steve_animations_22_ADDRESS 0x05F186u
#define steve_animations_23_ADDRESS 0x05F19Au
#define steve_animations_24_ADDRESS 0x05F1A8u
#define steve_animations_25_ADDRESS 0x05F1BCu
#define steve_animations_26_ADDRESS 0x05F1D0u
#define steve_animations_27_ADDRESS 0x05F1E4u
#define steve_animations_28_ADDRESS 0x05F1F2u
#define steve_animations_29_ADDRESS 0x05F206u
#define steve_animations_30_ADDRESS 0x05F214u
#define steve_animations_31_ADDRESS 0x05F222u
#define steve_animations_32_ADDRESS 0x05F230u
#define steve_animations_33_ADDRESS 0x05F23Eu
#define steve_animations_34_ADDRESS 0x05F24Cu
#define steve_animations_35_ADDRESS 0x05F260u
#define steve_animations_36_ADDRESS 0x05F274u
#define steve_animations_37_ADDRESS 0x05F282u
#define steve_animations_38_ADDRESS 0x05F296u
#define steve_animations_39_ADDRESS 0x05F2AAu
#define steve_animations_40_ADDRESS 0x05F2B8u
#define steve_animations_41_ADDRESS 0x05F2C0u
#define steve_animations_42_ADDRESS 0x05F2C8u
#define steve_animations_43_ADDRESS 0x05F2DCu
#define steve_animations_44_ADDRESS 0x05F2E4u
#define steve_animations_45_ADDRESS 0x05F2ECu
#define steve_animations_46_ADDRESS 0x05F2FAu
#define steve_animations_47_ADDRESS 0x05F30Eu
#define steve_animations_48_ADDRESS 0x05F316u
#define steve_animations_49_ADDRESS 0x05F32Au
#define steve_animations_50_ADDRESS 0x05F332u
#define steve_animations_51_ADDRESS 0x05F340u
#define steve_animations_52_ADDRESS 0x05F34Eu
#define steve_animations_53_ADDRESS 0x05F362u
#define steve_animations_54_ADDRESS 0x05F376u
#define steve_animations_55_ADDRESS 0x05F38Au
#define steve_animations_56_ADDRESS 0x05F39Eu
#define steve_animations_57_ADDRESS 0x05F3B2u
#define steve_animations_58_ADDRESS 0x05F3BAu
#define steve_animations_59_ADDRESS 0x05F3C2u
#define steve_animations_60_ADDRESS 0x05F3D0u
#define steve_animations_61_ADDRESS 0x05F3D8u
#define steve_animations_62_ADDRESS 0x05F3E6u
#define steve_animations_63_ADDRESS 0x05F3EEu
#define steve_animations_64_ADDRESS 0x05F3FCu
#define steve_animations_65_ADDRESS 0x05F40Au
#define steve_animations_66_ADDRESS 0x05F41Eu
#define steve_animations_67_ADDRESS 0x05F432u
#define steve_animations_68_ADDRESS 0x05F446u
#define steve_animations_69_ADDRESS 0x05F45Au
#define steve_animations_70_ADDRESS 0x05F462u
#define steve_animations_71_ADDRESS 0x05F46Au
#define steve_animations_72_ADDRESS 0x05F478u
#define steve_animations_73_ADDRESS 0x05F486u
#define steve_animations_74_ADDRESS 0x05F494u
#define steve_animations_75_ADDRESS 0x05F4A2u
#define steve_animations_76_ADDRESS 0x05F4B0u
#define steve_animations_77_ADDRESS 0x05F4C4u
#define steve_animations_78_ADDRESS 0x05F4D2u
#define steve_animations_79_ADDRESS 0x05F4E0u
#define steve_animations_80_ADDRESS 0x05F4F4u
#define steve_animations_81_ADDRESS 0x05F508u
#define steve_animations_82_ADDRESS 0x05F51Cu
#define steve_animations_83_ADDRESS 0x05F524u
#define steve_animations_84_ADDRESS 0x05F52Cu
#define steve_animations_85_ADDRESS 0x05F534u
#define steve_animations_86_ADDRESS 0x05F53Cu
#define steve_animations_87_ADDRESS 0x05F544u
#define steve_animations_88_ADDRESS 0x05F552u
#define steve_animations_89_ADDRESS 0x05F560u
#define steve_animations_90_ADDRESS 0x05F56Eu
#define steve_animations_91_ADDRESS 0x05F57Cu
#define steve_animations_92_ADDRESS 0x05F584u
#define steve_animations_93_ADDRESS 0x05F58Cu
#define steve_animations_94_ADDRESS 0x05F594u
#define steve_animations_95_ADDRESS 0x05F59Cu
#define steve_animations_96_ADDRESS 0x05F5AAu
#define steve_animations_97_ADDRESS 0x05F5B8u
#define steve_animations_98_ADDRESS 0x05F5C0u
#define steve_animations_99_ADDRESS 0x05F5C8u
#define steve_animations_100_ADDRESS 0x05F5D0u
#define steve_animations_101_ADDRESS 0x05F5D8u
#define steve_animations_102_ADDRESS 0x05F5E0u
#define steve_animations_103_ADDRESS 0x05F5F4u
#define steve_animations_104_ADDRESS 0x05F608u
#define steve_animations_105_ADDRESS 0x05F61Cu
#define steve_animations_106_ADDRESS 0x05F630u
#define steve_animations_107_ADDRESS 0x05F63Eu
#define steve_animations_108_ADDRESS 0x05F64Cu
#define steve_animations_109_ADDRESS 0x05F65Au
#define steve_animations_110_ADDRESS 0x05F668u
#define steve_animations_111_ADDRESS 0x05F676u
#define steve_animations_112_ADDRESS 0x05F684u
#define steve_animations_113_ADDRESS 0x05F692u
#define steve_animations_114_ADDRESS 0x05F6A0u
#define steve_animations_115_ADDRESS 0x05F6B4u
#define steve_animations_116_ADDRESS 0x05F6C2u
#define steve_animations_117_ADDRESS 0x05F6D0u
#define steve_animations_118_ADDRESS 0x05F6DEu
#define steve_animations_119_ADDRESS 0x05F6F2u
#define steve_animations_120_ADDRESS 0x05F706u
#define steve_animations_121_ADDRESS 0x05F71Au
#define steve_animations_122_ADDRESS 0x05F72Eu
#define steve_animations_123_ADDRESS 0x05F748u
#define steve_animations_124_ADDRESS 0x05F762u
#define steve_animations_125_ADDRESS 0x05F77Cu
#define steve_animations_126_ADDRESS 0x05F796u
#define steve_animations_127_ADDRESS 0x05F7B0u
#define steve_animations_128_ADDRESS 0x05F7CAu
#define steve_animations_129_ADDRESS 0x05F7E4u
#define steve_animations_130_ADDRESS 0x05F7F8u
#define steve_animations_131_ADDRESS 0x05F80Cu
#define steve_animations_132_ADDRESS 0x05F820u
#define steve_animations_133_ADDRESS 0x05F834u
#define steve_animations_134_ADDRESS 0x05F848u
#define steve_animations_135_ADDRESS 0x05F85Cu
#define steve_animations_136_ADDRESS 0x05F870u
#define steve_animations_137_ADDRESS 0x05F884u
#define steve_animations_138_ADDRESS 0x05F898u
#define steve_animations_139_ADDRESS 0x05F8ACu
#define steve_animations_140_ADDRESS 0x05F8C0u
#define steve_animations_141_ADDRESS 0x05F8CEu
#define steve_animations_142_ADDRESS 0x05F8E8u
#define steve_animations_143_ADDRESS 0x05F902u
#define steve_animations_144_ADDRESS 0x05F91Cu
#define steve_animations_145_ADDRESS 0x05F936u
#define steve_animations_146_ADDRESS 0x05F950u
#define steve_animations_147_ADDRESS 0x05F96Au
#define steve_animations_148_ADDRESS 0x05F984u
#define steve_animations_149_ADDRESS 0x05F99Eu
#define steve_animations_150_ADDRESS 0x05F9ACu
#define steve_animations_151_ADDRESS 0x05F9BAu
#define steve_animations_152_ADDRESS 0x05F9C8u
#define steve_animations_153_ADDRESS 0x05F9D6u
#define steve_animations_154_ADDRESS 0x05F9EAu
#define steve_animations_155_ADDRESS 0x05FA04u
#define steve_animations_156_ADDRESS 0x05FA18u
#define steve_animations_157_ADDRESS 0x05FA2Cu
#define steve_animations_158_ADDRESS 0x05FA40u
#define steve_animations_159_ADDRESS 0x05FA54u
#define steve_animations_160_ADDRESS 0x05FA68u
#define steve_animations_161_ADDRESS 0x05FA7Cu
#define steve_animations_162_ADDRESS 0x05FA90u
#define steve_animations_163_ADDRESS 0x05FAA4u
#define steve_animations_164_ADDRESS 0x05FAB8u
#define steve_animations_165_ADDRESS 0x05FACCu
#define steve_animations_166_ADDRESS 0x05FADAu
#define steve_animations_167_ADDRESS 0x05FAEEu
#define steve_animations_168_ADDRESS 0x05FB02u
#define steve_animations_169_ADDRESS 0x05FB16u
#define steve_animations_170_ADDRESS 0x05FB2Au
#define steve_animations_171_ADDRESS 0x05FB3Eu
#define steve_animations_172_ADDRESS 0x05FB52u
#define steve_animations_173_ADDRESS 0x05FB6Cu
#define steve_animations_174_ADDRESS 0x05FB86u
#define steve_animations_175_ADDRESS 0x05FBA0u
#define steve_animations_176_ADDRESS 0x05FBBAu
#define steve_animations_177_ADDRESS 0x05FBC2u
#define steve_animations_178_ADDRESS 0x05FBCAu
#define steve_animations_179_ADDRESS 0x05FBD2u
#define steve_animations_180_ADDRESS 0x05FBE6u
#define steve_animations_181_ADDRESS 0x05FBFAu
#define steve_animations_182_ADDRESS 0x05FC0Eu
#define steve_animations_183_ADDRESS 0x05FC22u
#define steve_animations_184_ADDRESS 0x05FC36u
#define steve_animations_185_ADDRESS 0x05FC4Au
#define steve_animations_186_ADDRESS 0x05FC5Eu
#define steve_animations_187_ADDRESS 0x05FC6Cu
#define steve_animations_188_ADDRESS 0x05FC7Au
#define steve_animations_189_ADDRESS 0x05FC8Eu
#define steve_animations_190_ADDRESS 0x05FCA2u
#define steve_animations_191_ADDRESS 0x05FCBCu
#define steve_animations_192_ADDRESS 0x05FCDCu
#define steve_animations_193_ADDRESS 0x05FCF0u
#define steve_animations_194_ADDRESS 0x05FD04u
#define steve_animations_195_ADDRESS 0x05FD18u
#define steve_animations_196_ADDRESS 0x05FD32u
#define steve_animations_197_ADDRESS 0x05FD4Cu
#define steve_animations_198_ADDRESS 0x05FD5Au
#define steve_animations_199_ADDRESS 0x05FD68u
#define steve_animations_200_ADDRESS 0x05FD76u
#define steve_animations_201_ADDRESS 0x05FD84u
#define steve_animations_202_ADDRESS 0x05FD92u
#define steve_animations_203_ADDRESS 0x05FDACu
#define steve_animations_204_ADDRESS 0x05FDC6u
#define steve_animations_205_ADDRESS 0x05FDE0u
#define steve_animations_206_ADDRESS 0x05FDF4u
#define steve_animations_207_ADDRESS 0x05FE08u
#define steve_animations_208_ADDRESS 0x05FE1Cu
#define steve_animations_209_ADDRESS 0x05FE30u
#define steve_animations_210_ADDRESS 0x05FE44u
#define steve_animations_211_ADDRESS 0x05FE58u
#define steve_animations_212_ADDRESS 0x05FE6Cu
#define steve_animations_213_ADDRESS 0x05FE80u
#define steve_animations_214_ADDRESS 0x05FE8Eu
#define steve_animations_215_ADDRESS 0x05FE9Cu
#define steve_animations_216_ADDRESS 0x05FEAAu
#define steve_animations_217_ADDRESS 0x05FEB8u
#define steve_animations_218_ADDRESS 0x05FEC6u
#define steve_animations_219_ADDRESS 0x05FED4u
#define steve_animations_220_ADDRESS 0x05FEE2u
#define steve_animations_221_ADDRESS 0x05FEF0u
#define steve_animations_222_ADDRESS 0x05FF04u
#define steve_animations_223_ADDRESS 0x05FF18u
#define steve_animations_224_ADDRESS 0x05FF26u
#define steve_animations_225_ADDRESS 0x05FF34u
#define steve_animations_226_ADDRESS 0x05FF42u
#define steve_animations_227_ADDRESS 0x05FF50u
#define steve_animations_228_ADDRESS 0x05FF5Eu
#define steve_animations_229_ADDRESS 0x05FF6Cu
#define steve_animations_230_ADDRESS 0x05FF7Au
#define steve_animations_231_ADDRESS 0x05FF88u
#define steve_animations_232_ADDRESS 0x05FF96u
#define steve_animations_233_ADDRESS 0x05FFA4u
#define steve_animations_234_ADDRESS 0x05FFB2u
#define steve_animations_235_ADDRESS 0x05FFC0u
#define steve_animations_236_ADDRESS 0x05FFCEu
#define steve_animations_237_ADDRESS 0x05FFDCu
#define steve_animations_238_ADDRESS 0x05FFEAu
#define steve_animations_239_ADDRESS 0x05FFF8u
#define steve_animations_240_ADDRESS 0x06000Cu
#define steve_animations_241_ADDRESS 0x060020u
#define steve_animations_242_ADDRESS 0x060034u
#define steve_animations_243_ADDRESS 0x060048u
#define steve_animations_244_ADDRESS 0x06005Cu
#define steve_animations_245_ADDRESS 0x060070u
#define steve_animations_246_ADDRESS 0x060084u
#define steve_animations_247_ADDRESS 0x060098u
#define steve_animations_248_ADDRESS 0x0600ACu
#define steve_animations_249_ADDRESS 0x0600C0u
#define steve_animations_250_ADDRESS 0x0600D4u
#define steve_animations_251_ADDRESS 0x0600E8u
#define steve_animations_252_ADDRESS 0x0600F6u
#define steve_animations_253_ADDRESS 0x060104u
#define steve_animations_254_ADDRESS 0x060112u
#define steve_animations_255_ADDRESS 0x06011Au
#define steve_animations_256_ADDRESS 0x060122u
#define steve_animations_257_ADDRESS 0x06012Au
#define steve_animations_258_ADDRESS 0x060132u
#define steve_animations_259_ADDRESS 0x06013Au
#define steve_animations_260_ADDRESS 0x060142u
#define steve_animations_261_ADDRESS 0x060150u
#define steve_animations_262_ADDRESS 0x060158u
#define steve_animations_263_ADDRESS 0x060160u
#define steve_animations_264_ADDRESS 0x06016Eu
#define steve_animations_265_ADDRESS 0x06017Cu
#define steve_animations_266_ADDRESS 0x06018Au
#define steve_animations_267_ADDRESS 0x06019Eu
#define steve_animations_268_ADDRESS 0x0601B2u
#define steve_animations_269_ADDRESS 0x0601C6u
#define steve_animations_270_ADDRESS 0x0601DAu
#define steve_animations_271_ADDRESS 0x0601E8u
#define steve_animations_272_ADDRESS 0x0601F6u
#define steve_animations_273_ADDRESS 0x060204u
#define steve_animations_274_ADDRESS 0x060212u
#define steve_animations_275_ADDRESS 0x060220u
#define steve_animations_276_ADDRESS 0x06022Eu
#define steve_animations_277_ADDRESS 0x06023Cu
#define steve_animations_278_ADDRESS 0x06024Au
#define steve_animations_279_ADDRESS 0x06025Eu
#define steve_animations_280_ADDRESS 0x06026Cu
#define steve_animations_281_ADDRESS 0x06027Au
#define steve_animations_282_ADDRESS 0x060288u
#define steve_animations_283_ADDRESS 0x06029Cu
#define steve_animations_284_ADDRESS 0x0602B0u
#define steve_animations_285_ADDRESS 0x0602C4u
#define steve_animations_286_ADDRESS 0x0602D8u
#define steve_animations_287_ADDRESS 0x0602E6u
#define steve_animations_288_ADDRESS 0x0602F4u
#define steve_animations_289_ADDRESS 0x060302u
#define steve_animations_290_ADDRESS 0x060310u
#define steve_animations_291_ADDRESS 0x06031Eu
#define steve_animations_292_ADDRESS 0x06032Cu
#define steve_animations_293_ADDRESS 0x06033Au
#define steve_animations_294_ADDRESS 0x060348u
#define steve_animations_295_ADDRESS 0x060356u
#define steve_animations_296_ADDRESS 0x060364u
#define steve_animations_297_ADDRESS 0x060372u
#define steve_animations_298_ADDRESS 0x060386u
#define steve_animations_299_ADDRESS 0x06039Au
#define steve_animations_300_ADDRESS 0x0603A8u
#define steve_animations_301_ADDRESS 0x0603BCu
#define steve_animations_302_ADDRESS 0x0603D0u
#define steve_animations_303_ADDRESS 0x0603E4u
#define steve_animations_304_ADDRESS 0x0603F2u
#define steve_animations_305_ADDRESS 0x060400u
#define steve_animations_306_ADDRESS 0x06040Eu
#define steve_animations_307_ADDRESS 0x06041Cu
#define steve_animations_308_ADDRESS 0x06042Au
#define steve_animations_309_ADDRESS 0x060438u
#define steve_animations_310_ADDRESS 0x060446u
#define steve_animations_311_ADDRESS 0x060454u
#define steve_animations_312_ADDRESS 0x06045Cu
#define steve_animations_313_ADDRESS 0x060464u
#define steve_animations_314_ADDRESS 0x06046Cu
#define steve_animations_315_ADDRESS 0x060474u
#define steve_animations_316_ADDRESS 0x06047Cu
#define steve_animations_317_ADDRESS 0x060484u
#define steve_animations_318_ADDRESS 0x06048Cu
#define steve_animations_319_ADDRESS 0x060494u
#define steve_animations_320_ADDRESS 0x0604A2u
#define steve_animations_321_ADDRESS 0x0604B0u
#define steve_animations_322_ADDRESS 0x0604BEu
#define steve_animations_323_ADDRESS 0x0604CCu
#define steve_animations_324_ADDRESS 0x0604DAu
#define steve_animations_325_ADDRESS 0x0604E2u
#define steve_animations_326_ADDRESS 0x0604EAu
#define steve_animations_327_ADDRESS 0x0604F2u
#define steve_animations_328_ADDRESS 0x060500u
#define steve_animations_329_ADDRESS 0x060508u
#define steve_animations_330_ADDRESS 0x060510u
#define steve_animations_331_ADDRESS 0x060518u
#define steve_animations_332_ADDRESS 0x060526u
#define steve_animations_333_ADDRESS 0x060534u
#define steve_animations_334_ADDRESS 0x06053Cu
#define steve_animations_335_ADDRESS 0x060544u
#define steve_animations_336_ADDRESS 0x060552u
#define steve_animations_337_ADDRESS 0x060560u
#define steve_animations_338_ADDRESS 0x06056Eu
#define steve_animations_339_ADDRESS 0x06057Cu
#define steve_animations_340_ADDRESS 0x060584u
#define steve_animations_341_ADDRESS 0x06058Cu
#define steve_animations_342_ADDRESS 0x06059Au
#define steve_animations_343_ADDRESS 0x0605A8u
#define steve_animations_344_ADDRESS 0x0605B6u
#define steve_animations_345_ADDRESS 0x0605CAu
#define steve_animations_346_ADDRESS 0x0605DEu
#define steve_animations_347_ADDRESS 0x0605F2u
#define steve_animations_348_ADDRESS 0x060606u
#define steve_animations_349_ADDRESS 0x06061Au
#define steve_animations_350_ADDRESS 0x06062Eu
#define steve_animations_351_ADDRESS 0x060648u
#define steve_animations_352_ADDRESS 0x06065Cu
#define steve_animations_353_ADDRESS 0x060670u
#define steve_animations_354_ADDRESS 0x060684u
#define steve_animations_355_ADDRESS 0x060698u
#define steve_animations_356_ADDRESS 0x0606ACu
#define steve_animations_357_ADDRESS 0x0606C0u
#define steve_animations_358_ADDRESS 0x0606D4u
#define steve_animations_359_ADDRESS 0x0606E8u
#define steve_animations_360_ADDRESS 0x0606FCu
#define steve_animations_361_ADDRESS 0x060710u
#define steve_animations_362_ADDRESS 0x060724u
#define steve_animations_363_ADDRESS 0x060738u
#define steve_animations_364_ADDRESS 0x06074Cu
#define steve_animations_365_ADDRESS 0x06075Au
#define steve_animations_366_ADDRESS 0x060768u
#define steve_animations_367_ADDRESS 0x060776u
#define steve_animations_368_ADDRESS 0x060784u
#define steve_animations_369_ADDRESS 0x060792u
#define steve_animations_370_ADDRESS 0x0607A0u
#define steve_animations_371_ADDRESS 0x0607AEu
#define steve_animations_372_ADDRESS 0x0607C2u
#define steve_animations_373_ADDRESS 0x0607D6u
#define steve_animations_374_ADDRESS 0x0607F0u
#define steve_animations_375_ADDRESS 0x060804u
#define steve_animations_376_ADDRESS 0x060818u
#define steve_animations_377_ADDRESS 0x060832u
#define steve_animations_378_ADDRESS 0x060846u
#define steve_animations_379_ADDRESS 0x06085Au
#define steve_animations_380_ADDRESS 0x06086Eu
#define steve_animations_381_ADDRESS 0x06087Cu
#define steve_animations_382_ADDRESS 0x06088Au
#define steve_animations_383_ADDRESS 0x060898u
#define steve_animations_384_ADDRESS 0x0608A6u
#define steve_animations_385_ADDRESS 0x0608B4u
#define steve_animations_386_ADDRESS 0x0608C2u
#define steve_animations_387_ADDRESS 0x0608DCu
#define steve_animations_388_ADDRESS 0x0608F0u
#define steve_animations_389_ADDRESS 0x06090Au
#define steve_animations_390_ADDRESS 0x060924u
#define steve_animations_391_ADDRESS 0x060938u
#define steve_animations_392_ADDRESS 0x06094Cu
#define steve_animations_393_ADDRESS 0x060966u
#define steve_animations_394_ADDRESS 0x06097Au
#define steve_animations_395_ADDRESS 0x06098Eu
#define steve_animations_396_ADDRESS 0x0609A2u
#define steve_animations_397_ADDRESS 0x0609B6u
#define steve_animations_398_ADDRESS 0x0609D0u
#define steve_animations_399_ADDRESS 0x0609E4u
#define steve_animations_400_ADDRESS 0x0609F2u
#define steve_animations_401_ADDRESS 0x060A06u
#define steve_animations_402_ADDRESS 0x060A1Au
#define billy_animations_ADDRESS 0x060A2Eu
#define billy_animations_0_ADDRESS 0x06107Au
#define billy_animations_2_ADDRESS 0x06108Eu
#define billy_animations_3_ADDRESS 0x06109Cu
#define billy_animations_4_ADDRESS 0x0610AAu
#define billy_animations_11_ADDRESS 0x0610B8u
#define billy_animations_12_ADDRESS 0x0610C0u
#define billy_animations_13_ADDRESS 0x0610CEu
#define billy_animations_18_ADDRESS 0x0610D6u
#define billy_animations_19_ADDRESS 0x0610DEu
#define billy_animations_21_ADDRESS 0x0610E6u
#define billy_animations_22_ADDRESS 0x0610FAu
#define billy_animations_23_ADDRESS 0x06110Eu
#define billy_animations_24_ADDRESS 0x06111Cu
#define billy_animations_25_ADDRESS 0x061130u
#define billy_animations_26_ADDRESS 0x061144u
#define billy_animations_27_ADDRESS 0x061158u
#define billy_animations_28_ADDRESS 0x061166u
#define billy_animations_29_ADDRESS 0x06117Au
#define billy_animations_30_ADDRESS 0x061188u
#define billy_animations_31_ADDRESS 0x061196u
#define billy_animations_32_ADDRESS 0x0611AAu
#define billy_animations_33_ADDRESS 0x0611B8u
#define billy_animations_34_ADDRESS 0x0611C6u
#define billy_animations_35_ADDRESS 0x0611DAu
#define billy_animations_36_ADDRESS 0x0611EEu
#define billy_animations_37_ADDRESS 0x0611FCu
#define billy_animations_38_ADDRESS 0x061210u
#define billy_animations_39_ADDRESS 0x061224u
#define billy_animations_40_ADDRESS 0x061232u
#define billy_animations_41_ADDRESS 0x06123Au
#define billy_animations_42_ADDRESS 0x061248u
#define billy_animations_43_ADDRESS 0x06125Cu
#define billy_animations_44_ADDRESS 0x061264u
#define billy_animations_45_ADDRESS 0x06126Cu
#define billy_animations_46_ADDRESS 0x06127Au
#define billy_animations_47_ADDRESS 0x06128Eu
#define billy_animations_48_ADDRESS 0x061296u
#define billy_animations_49_ADDRESS 0x0612AAu
#define billy_animations_50_ADDRESS 0x0612B2u
#define billy_animations_51_ADDRESS 0x0612C0u
#define billy_animations_52_ADDRESS 0x0612CEu
#define billy_animations_53_ADDRESS 0x0612E2u
#define billy_animations_54_ADDRESS 0x0612F6u
#define billy_animations_55_ADDRESS 0x06130Au
#define billy_animations_56_ADDRESS 0x06131Eu
#define billy_animations_57_ADDRESS 0x061332u
#define billy_animations_58_ADDRESS 0x06133Au
#define billy_animations_59_ADDRESS 0x061342u
#define billy_animations_60_ADDRESS 0x061350u
#define billy_animations_61_ADDRESS 0x061358u
#define billy_animations_62_ADDRESS 0x061366u
#define billy_animations_63_ADDRESS 0x06136Eu
#define billy_animations_64_ADDRESS 0x06137Cu
#define billy_animations_65_ADDRESS 0x061390u
#define billy_animations_66_ADDRESS 0x0613A4u
#define billy_animations_67_ADDRESS 0x0613B8u
#define billy_animations_68_ADDRESS 0x0613CCu
#define billy_animations_71_ADDRESS 0x0613E0u
#define billy_animations_72_ADDRESS 0x0613F4u
#define billy_animations_73_ADDRESS 0x061408u
#define billy_animations_74_ADDRESS 0x06141Cu
#define billy_animations_75_ADDRESS 0x061430u
#define billy_animations_76_ADDRESS 0x061444u
#define billy_animations_77_ADDRESS 0x061458u
#define billy_animations_78_ADDRESS 0x06146Cu
#define billy_animations_79_ADDRESS 0x061480u
#define billy_animations_80_ADDRESS 0x061494u
#define billy_animations_81_ADDRESS 0x0614A8u
#define billy_animations_102_ADDRESS 0x0614BCu
#define billy_animations_103_ADDRESS 0x0614D0u
#define billy_animations_104_ADDRESS 0x0614E4u
#define billy_animations_105_ADDRESS 0x0614F8u
#define billy_animations_106_ADDRESS 0x061518u
#define billy_animations_107_ADDRESS 0x06152Cu
#define billy_animations_108_ADDRESS 0x061540u
#define billy_animations_109_ADDRESS 0x061554u
#define billy_animations_110_ADDRESS 0x061574u
#define billy_animations_111_ADDRESS 0x061588u
#define billy_animations_112_ADDRESS 0x06159Cu
#define billy_animations_114_ADDRESS 0x0615B0u
#define billy_animations_115_ADDRESS 0x0615C4u
#define billy_animations_116_ADDRESS 0x0615D8u
#define billy_animations_118_ADDRESS 0x0615ECu
#define billy_animations_119_ADDRESS 0x061600u
#define billy_animations_120_ADDRESS 0x061614u
#define billy_animations_122_ADDRESS 0x061628u
#define billy_animations_123_ADDRESS 0x061642u
#define billy_animations_124_ADDRESS 0x06165Cu
#define billy_animations_125_ADDRESS 0x061676u
#define billy_animations_126_ADDRESS 0x061690u
#define billy_animations_127_ADDRESS 0x0616AAu
#define billy_animations_129_ADDRESS 0x0616C4u
#define billy_animations_130_ADDRESS 0x0616D8u
#define billy_animations_131_ADDRESS 0x0616ECu
#define billy_animations_132_ADDRESS 0x061706u
#define billy_animations_133_ADDRESS 0x061720u
#define billy_animations_134_ADDRESS 0x061740u
#define billy_animations_135_ADDRESS 0x061760u
#define billy_animations_136_ADDRESS 0x061780u
#define billy_animations_138_ADDRESS 0x0617A0u
#define billy_animations_139_ADDRESS 0x0617BAu
#define billy_animations_140_ADDRESS 0x0617CEu
#define billy_animations_141_ADDRESS 0x0617DCu
#define billy_animations_142_ADDRESS 0x0617F6u
#define billy_animations_143_ADDRESS 0x061816u
#define billy_animations_144_ADDRESS 0x061836u
#define billy_animations_145_ADDRESS 0x061856u
#define billy_animations_146_ADDRESS 0x061876u
#define billy_animations_147_ADDRESS 0x061890u
#define billy_animations_148_ADDRESS 0x0618B0u
#define billy_animations_149_ADDRESS 0x0618D0u
#define billy_animations_150_ADDRESS 0x0618DEu
#define billy_animations_151_ADDRESS 0x0618ECu
#define billy_animations_152_ADDRESS 0x0618FAu
#define billy_animations_153_ADDRESS 0x061908u
#define billy_animations_154_ADDRESS 0x06191Cu
#define billy_animations_155_ADDRESS 0x061936u
#define billy_animations_156_ADDRESS 0x06194Au
#define billy_animations_157_ADDRESS 0x06195Eu
#define billy_animations_158_ADDRESS 0x061972u
#define billy_animations_159_ADDRESS 0x061986u
#define billy_animations_160_ADDRESS 0x06199Au
#define billy_animations_161_ADDRESS 0x0619AEu
#define billy_animations_162_ADDRESS 0x0619C2u
#define billy_animations_163_ADDRESS 0x0619D6u
#define billy_animations_164_ADDRESS 0x0619EAu
#define billy_animations_165_ADDRESS 0x0619FEu
#define billy_animations_166_ADDRESS 0x061A12u
#define billy_animations_167_ADDRESS 0x061A20u
#define billy_animations_168_ADDRESS 0x061A2Eu
#define billy_animations_169_ADDRESS 0x061A3Cu
#define billy_animations_172_ADDRESS 0x061A4Au
#define billy_animations_173_ADDRESS 0x061A64u
#define billy_animations_174_ADDRESS 0x061A7Eu
#define billy_animations_175_ADDRESS 0x061A98u
#define billy_animations_179_ADDRESS 0x061AB2u
#define billy_animations_180_ADDRESS 0x061AC6u
#define billy_animations_183_ADDRESS 0x061ADAu
#define billy_animations_184_ADDRESS 0x061AEEu
#define billy_animations_185_ADDRESS 0x061B02u
#define billy_animations_186_ADDRESS 0x061B16u
#define billy_animations_187_ADDRESS 0x061B24u
#define billy_animations_188_ADDRESS 0x061B32u
#define billy_animations_189_ADDRESS 0x061B46u
#define billy_animations_190_ADDRESS 0x061B5Au
#define billy_animations_191_ADDRESS 0x061B74u
#define billy_animations_192_ADDRESS 0x061B94u
#define billy_animations_193_ADDRESS 0x061BA8u
#define billy_animations_194_ADDRESS 0x061BBCu
#define billy_animations_195_ADDRESS 0x061BD0u
#define billy_animations_196_ADDRESS 0x061BEAu
#define billy_animations_197_ADDRESS 0x061C04u
#define billy_animations_198_ADDRESS 0x061C12u
#define billy_animations_199_ADDRESS 0x061C20u
#define billy_animations_200_ADDRESS 0x061C28u
#define billy_animations_201_ADDRESS 0x061C36u
#define billy_animations_202_ADDRESS 0x061C44u
#define billy_animations_203_ADDRESS 0x061C5Eu
#define billy_animations_204_ADDRESS 0x061C78u
#define billy_animations_205_ADDRESS 0x061C92u
#define billy_animations_206_ADDRESS 0x061CA6u
#define billy_animations_207_ADDRESS 0x061CBAu
#define billy_animations_208_ADDRESS 0x061CCEu
#define billy_animations_209_ADDRESS 0x061CE2u
#define billy_animations_210_ADDRESS 0x061CF6u
#define billy_animations_211_ADDRESS 0x061D0Au
#define billy_animations_212_ADDRESS 0x061D1Eu
#define billy_animations_221_ADDRESS 0x061D32u
#define billy_animations_222_ADDRESS 0x061D4Cu
#define billy_animations_223_ADDRESS 0x061D60u
#define billy_animations_224_ADDRESS 0x061D6Eu
#define billy_animations_225_ADDRESS 0x061D7Cu
#define billy_animations_226_ADDRESS 0x061D8Au
#define billy_animations_227_ADDRESS 0x061D98u
#define billy_animations_228_ADDRESS 0x061DA6u
#define billy_animations_230_ADDRESS 0x061DB4u
#define billy_animations_231_ADDRESS 0x061DC2u
#define billy_animations_233_ADDRESS 0x061DD0u
#define billy_animations_234_ADDRESS 0x061DDEu
#define billy_animations_236_ADDRESS 0x061DECu
#define billy_animations_237_ADDRESS 0x061DFAu
#define billy_animations_239_ADDRESS 0x061E08u
#define billy_animations_240_ADDRESS 0x061E1Cu
#define billy_animations_241_ADDRESS 0x061E30u
#define billy_animations_243_ADDRESS 0x061E44u
#define billy_animations_244_ADDRESS 0x061E58u
#define billy_animations_245_ADDRESS 0x061E6Cu
#define billy_animations_247_ADDRESS 0x061E80u
#define billy_animations_248_ADDRESS 0x061E94u
#define billy_animations_249_ADDRESS 0x061EA8u
#define billy_animations_251_ADDRESS 0x061EBCu
#define billy_animations_252_ADDRESS 0x061ECAu
#define billy_animations_254_ADDRESS 0x061ED8u
#define billy_animations_255_ADDRESS 0x061EE6u
#define billy_animations_257_ADDRESS 0x061EF4u
#define billy_animations_258_ADDRESS 0x061F02u
#define billy_animations_260_ADDRESS 0x061F10u
#define billy_animations_261_ADDRESS 0x061F1Eu
#define billy_animations_263_ADDRESS 0x061F2Cu
#define billy_animations_264_ADDRESS 0x061F3Au
#define billy_animations_266_ADDRESS 0x061F48u
#define billy_animations_267_ADDRESS 0x061F5Cu
#define billy_animations_268_ADDRESS 0x061F70u
#define billy_animations_270_ADDRESS 0x061F84u
#define billy_animations_271_ADDRESS 0x061F98u
#define billy_animations_272_ADDRESS 0x061FACu
#define billy_animations_274_ADDRESS 0x061FC0u
#define billy_animations_275_ADDRESS 0x061FD4u
#define billy_animations_276_ADDRESS 0x061FE8u
#define billy_animations_278_ADDRESS 0x061FFCu
#define billy_animations_279_ADDRESS 0x062010u
#define billy_animations_280_ADDRESS 0x062024u
#define billy_animations_282_ADDRESS 0x062038u
#define billy_animations_283_ADDRESS 0x06204Cu
#define billy_animations_284_ADDRESS 0x062060u
#define billy_animations_296_ADDRESS 0x062074u
#define billy_animations_297_ADDRESS 0x062082u
#define billy_animations_298_ADDRESS 0x062096u
#define billy_animations_299_ADDRESS 0x0620AAu
#define billy_animations_319_ADDRESS 0x0620BEu
#define billy_animations_320_ADDRESS 0x0620CCu
#define billy_animations_321_ADDRESS 0x0620DAu
#define billy_animations_323_ADDRESS 0x0620E8u
#define billy_animations_324_ADDRESS 0x0620F6u
#define billy_animations_325_ADDRESS 0x062104u
#define billy_animations_327_ADDRESS 0x062112u
#define billy_animations_328_ADDRESS 0x062120u
#define billy_animations_329_ADDRESS 0x06212Eu
#define billy_animations_331_ADDRESS 0x06213Cu
#define billy_animations_332_ADDRESS 0x06214Au
#define billy_animations_333_ADDRESS 0x062158u
#define billy_animations_335_ADDRESS 0x062166u
#define billy_animations_336_ADDRESS 0x062174u
#define billy_animations_337_ADDRESS 0x062182u
#define billy_animations_340_ADDRESS 0x062190u
#define billy_animations_341_ADDRESS 0x062198u
#define billy_animations_342_ADDRESS 0x0621A6u
#define billy_animations_343_ADDRESS 0x0621B4u
#define billy_animations_344_ADDRESS 0x0621C8u
#define billy_animations_345_ADDRESS 0x0621D6u
#define billy_animations_346_ADDRESS 0x0621E4u
#define billy_animations_347_ADDRESS 0x0621F2u
#define billy_animations_350_ADDRESS 0x062200u
#define billy_animations_352_ADDRESS 0x06221Au
#define billy_animations_353_ADDRESS 0x06222Eu
#define billy_animations_354_ADDRESS 0x062242u
#define billy_animations_355_ADDRESS 0x062256u
#define billy_animations_356_ADDRESS 0x06226Au
#define billy_animations_357_ADDRESS 0x06227Eu
#define billy_animations_358_ADDRESS 0x062292u
#define billy_animations_359_ADDRESS 0x0622A6u
#define billy_animations_360_ADDRESS 0x0622BAu
#define billy_animations_361_ADDRESS 0x0622CEu
#define billy_animations_362_ADDRESS 0x0622E2u
#define billy_animations_363_ADDRESS 0x0622F6u
#define billy_animations_364_ADDRESS 0x06230Au
#define billy_animations_365_ADDRESS 0x06231Eu
#define billy_animations_366_ADDRESS 0x062332u
#define billy_animations_367_ADDRESS 0x062346u
#define billy_animations_368_ADDRESS 0x06235Au
#define billy_animations_369_ADDRESS 0x06236Eu
#define billy_animations_370_ADDRESS 0x062382u
#define billy_animations_371_ADDRESS 0x062390u
#define billy_animations_372_ADDRESS 0x0623AAu
#define billy_animations_373_ADDRESS 0x0623C4u
#define billy_animations_374_ADDRESS 0x0623DEu
#define billy_animations_375_ADDRESS 0x0623F8u
#define billy_animations_376_ADDRESS 0x062412u
#define billy_animations_377_ADDRESS 0x06242Cu
#define billy_animations_378_ADDRESS 0x062446u
#define billy_animations_380_ADDRESS 0x062460u
#define billy_animations_381_ADDRESS 0x06246Eu
#define billy_animations_383_ADDRESS 0x06247Cu
#define billy_animations_384_ADDRESS 0x06248Au
#define billy_animations_385_ADDRESS 0x062498u
#define billy_animations_386_ADDRESS 0x0624A6u
#define billy_animations_387_ADDRESS 0x0624C0u
#define billy_animations_388_ADDRESS 0x0624DAu
#define billy_animations_389_ADDRESS 0x0624F4u
#define billy_animations_390_ADDRESS 0x06250Eu
#define billy_animations_391_ADDRESS 0x062528u
#define billy_animations_392_ADDRESS 0x062542u
#define billy_animations_393_ADDRESS 0x062550u
#define billy_animations_394_ADDRESS 0x06255Eu
#define billy_animations_395_ADDRESS 0x06256Cu
#define billy_animations_396_ADDRESS 0x062574u
#define billy_animations_397_ADDRESS 0x062582u
#define billy_animations_398_ADDRESS 0x06259Cu
#define billy_animations_399_ADDRESS 0x0625B6u
#define billy_animations_400_ADDRESS 0x0625CAu
#define billy_animations_401_ADDRESS 0x0625E4u
#define billy_animations_402_ADDRESS 0x0625FEu
#define bob_animations_ADDRESS 0x062618u
#define bob_animations_0_ADDRESS 0x062C64u
#define bob_animations_2_ADDRESS 0x062C72u
#define bob_animations_11_ADDRESS 0x062C80u
#define bob_animations_12_ADDRESS 0x062C88u
#define bob_animations_13_ADDRESS 0x062C90u
#define bob_animations_15_ADDRESS 0x062C98u
#define bob_animations_17_ADDRESS 0x062CA0u
#define bob_animations_18_ADDRESS 0x062CA8u
#define bob_animations_19_ADDRESS 0x062CB0u
#define bob_animations_21_ADDRESS 0x062CB8u
#define bob_animations_22_ADDRESS 0x062CCCu
#define bob_animations_23_ADDRESS 0x062CE0u
#define bob_animations_24_ADDRESS 0x062CEEu
#define bob_animations_25_ADDRESS 0x062D08u
#define bob_animations_26_ADDRESS 0x062D1Cu
#define bob_animations_27_ADDRESS 0x062D30u
#define bob_animations_28_ADDRESS 0x062D3Eu
#define bob_animations_29_ADDRESS 0x062D52u
#define bob_animations_30_ADDRESS 0x062D60u
#define bob_animations_31_ADDRESS 0x062D6Eu
#define bob_animations_32_ADDRESS 0x062D82u
#define bob_animations_33_ADDRESS 0x062D90u
#define bob_animations_34_ADDRESS 0x062D9Eu
#define bob_animations_35_ADDRESS 0x062DB2u
#define bob_animations_36_ADDRESS 0x062DC6u
#define bob_animations_37_ADDRESS 0x062DD4u
#define bob_animations_38_ADDRESS 0x062DE8u
#define bob_animations_39_ADDRESS 0x062DFCu
#define bob_animations_40_ADDRESS 0x062E0Au
#define bob_animations_41_ADDRESS 0x062E12u
#define bob_animations_42_ADDRESS 0x062E20u
#define bob_animations_43_ADDRESS 0x062E34u
#define bob_animations_44_ADDRESS 0x062E3Cu
#define bob_animations_45_ADDRESS 0x062E44u
#define bob_animations_46_ADDRESS 0x062E4Cu
#define bob_animations_47_ADDRESS 0x062E60u
#define bob_animations_48_ADDRESS 0x062E68u
#define bob_animations_49_ADDRESS 0x062E7Cu
#define bob_animations_50_ADDRESS 0x062E84u
#define bob_animations_51_ADDRESS 0x062E92u
#define bob_animations_52_ADDRESS 0x062EA0u
#define bob_animations_53_ADDRESS 0x062EB4u
#define bob_animations_54_ADDRESS 0x062EC8u
#define bob_animations_55_ADDRESS 0x062EDCu
#define bob_animations_56_ADDRESS 0x062EF0u
#define bob_animations_57_ADDRESS 0x062F04u
#define bob_animations_58_ADDRESS 0x062F12u
#define bob_animations_59_ADDRESS 0x062F1Au
#define bob_animations_60_ADDRESS 0x062F2Eu
#define bob_animations_61_ADDRESS 0x062F3Cu
#define bob_animations_62_ADDRESS 0x062F50u
#define bob_animations_63_ADDRESS 0x062F58u
#define bob_animations_64_ADDRESS 0x062F66u
#define bob_animations_65_ADDRESS 0x062F74u
#define bob_animations_66_ADDRESS 0x062F88u
#define bob_animations_67_ADDRESS 0x062F96u
#define bob_animations_71_ADDRESS 0x062FA4u
#define bob_animations_72_ADDRESS 0x062FB2u
#define bob_animations_74_ADDRESS 0x062FC0u
#define bob_animations_76_ADDRESS 0x062FCEu
#define bob_animations_77_ADDRESS 0x062FE2u
#define bob_animations_79_ADDRESS 0x062FF6u
#define bob_animations_80_ADDRESS 0x063004u
#define bob_animations_102_ADDRESS 0x063012u
#define bob_animations_103_ADDRESS 0x063026u
#define bob_animations_104_ADDRESS 0x06303Au
#define bob_animations_106_ADDRESS 0x06304Eu
#define bob_animations_107_ADDRESS 0x063062u
#define bob_animations_108_ADDRESS 0x063076u
#define bob_animations_110_ADDRESS 0x06308Au
#define bob_animations_111_ADDRESS 0x06309Eu
#define bob_animations_112_ADDRESS 0x0630B2u
#define bob_animations_114_ADDRESS 0x0630C6u
#define bob_animations_115_ADDRESS 0x0630DAu
#define bob_animations_116_ADDRESS 0x0630EEu
#define bob_animations_118_ADDRESS 0x063102u
#define bob_animations_119_ADDRESS 0x063116u
#define bob_animations_120_ADDRESS 0x06312Au
#define bob_animations_122_ADDRESS 0x06313Eu
#define bob_animations_123_ADDRESS 0x063152u
#define bob_animations_125_ADDRESS 0x063166u
#define bob_animations_126_ADDRESS 0x063180u
#define bob_animations_127_ADDRESS 0x06319Au
#define bob_animations_129_ADDRESS 0x0631B4u
#define bob_animations_131_ADDRESS 0x0631C8u
#define bob_animations_132_ADDRESS 0x0631D6u
#define bob_animations_135_ADDRESS 0x0631E4u
#define bob_animations_136_ADDRESS 0x0631F8u
#define bob_animations_137_ADDRESS 0x06320Cu
#define bob_animations_138_ADDRESS 0x063220u
#define bob_animations_139_ADDRESS 0x063234u
#define bob_animations_141_ADDRESS 0x063248u
#define bob_animations_142_ADDRESS 0x063256u
#define bob_animations_143_ADDRESS 0x06326Au
#define bob_animations_144_ADDRESS 0x063278u
#define bob_animations_145_ADDRESS 0x06328Cu
#define bob_animations_149_ADDRESS 0x0632A0u
#define bob_animations_150_ADDRESS 0x0632B4u
#define bob_animations_151_ADDRESS 0x0632C8u
#define bob_animations_152_ADDRESS 0x0632DCu
#define bob_animations_153_ADDRESS 0x0632F0u
#define bob_animations_154_ADDRESS 0x063304u
#define bob_animations_155_ADDRESS 0x06331Eu
#define bob_animations_156_ADDRESS 0x063332u
#define bob_animations_157_ADDRESS 0x063346u
#define bob_animations_158_ADDRESS 0x06335Au
#define bob_animations_159_ADDRESS 0x06336Eu
#define bob_animations_160_ADDRESS 0x063382u
#define bob_animations_161_ADDRESS 0x063396u
#define bob_animations_162_ADDRESS 0x0633AAu
#define bob_animations_163_ADDRESS 0x0633BEu
#define bob_animations_164_ADDRESS 0x0633D2u
#define bob_animations_165_ADDRESS 0x0633E6u
#define bob_animations_166_ADDRESS 0x0633F4u
#define bob_animations_167_ADDRESS 0x063408u
#define bob_animations_168_ADDRESS 0x06341Cu
#define bob_animations_169_ADDRESS 0x063430u
#define bob_animations_172_ADDRESS 0x063444u
#define bob_animations_173_ADDRESS 0x06345Eu
#define bob_animations_174_ADDRESS 0x063478u
#define bob_animations_175_ADDRESS 0x063492u
#define bob_animations_179_ADDRESS 0x0634ACu
#define bob_animations_180_ADDRESS 0x0634C6u
#define bob_animations_183_ADDRESS 0x0634E0u
#define bob_animations_184_ADDRESS 0x0634F4u
#define bob_animations_185_ADDRESS 0x063508u
#define bob_animations_186_ADDRESS 0x06351Cu
#define bob_animations_187_ADDRESS 0x06352Au
#define bob_animations_188_ADDRESS 0x063538u
#define bob_animations_189_ADDRESS 0x06354Cu
#define bob_animations_190_ADDRESS 0x063560u
#define bob_animations_191_ADDRESS 0x06357Au
#define bob_animations_192_ADDRESS 0x06359Au
#define bob_animations_193_ADDRESS 0x0635AEu
#define bob_animations_194_ADDRESS 0x0635C2u
#define bob_animations_195_ADDRESS 0x0635D6u
#define bob_animations_196_ADDRESS 0x0635F0u
#define bob_animations_197_ADDRESS 0x06360Au
#define bob_animations_198_ADDRESS 0x063618u
#define bob_animations_199_ADDRESS 0x063626u
#define bob_animations_200_ADDRESS 0x063634u
#define bob_animations_201_ADDRESS 0x063648u
#define bob_animations_202_ADDRESS 0x063650u
#define bob_animations_203_ADDRESS 0x06366Au
#define bob_animations_204_ADDRESS 0x063684u
#define bob_animations_205_ADDRESS 0x06369Eu
#define bob_animations_206_ADDRESS 0x0636B2u
#define bob_animations_207_ADDRESS 0x0636C6u
#define bob_animations_208_ADDRESS 0x0636DAu
#define bob_animations_209_ADDRESS 0x0636EEu
#define bob_animations_210_ADDRESS 0x063702u
#define bob_animations_211_ADDRESS 0x063716u
#define bob_animations_212_ADDRESS 0x06372Au
#define bob_animations_221_ADDRESS 0x06373Eu
#define bob_animations_222_ADDRESS 0x063752u
#define bob_animations_223_ADDRESS 0x063766u
#define bob_animations_224_ADDRESS 0x063774u
#define bob_animations_225_ADDRESS 0x063782u
#define bob_animations_226_ADDRESS 0x063790u
#define bob_animations_227_ADDRESS 0x06379Eu
#define bob_animations_228_ADDRESS 0x0637ACu
#define bob_animations_230_ADDRESS 0x0637BAu
#define bob_animations_231_ADDRESS 0x0637C8u
#define bob_animations_233_ADDRESS 0x0637D6u
#define bob_animations_234_ADDRESS 0x0637EAu
#define bob_animations_236_ADDRESS 0x0637FEu
#define bob_animations_237_ADDRESS 0x06380Cu
#define bob_animations_239_ADDRESS 0x06381Au
#define bob_animations_240_ADDRESS 0x06382Eu
#define bob_animations_241_ADDRESS 0x063842u
#define bob_animations_243_ADDRESS 0x063856u
#define bob_animations_244_ADDRESS 0x06386Au
#define bob_animations_245_ADDRESS 0x06387Eu
#define bob_animations_247_ADDRESS 0x063892u
#define bob_animations_248_ADDRESS 0x0638A6u
#define bob_animations_249_ADDRESS 0x0638BAu
#define bob_animations_251_ADDRESS 0x0638CEu
#define bob_animations_252_ADDRESS 0x0638DCu
#define bob_animations_254_ADDRESS 0x0638EAu
#define bob_animations_255_ADDRESS 0x0638F8u
#define bob_animations_257_ADDRESS 0x063906u
#define bob_animations_258_ADDRESS 0x063914u
#define bob_animations_260_ADDRESS 0x063922u
#define bob_animations_261_ADDRESS 0x063930u
#define bob_animations_263_ADDRESS 0x06393Eu
#define bob_animations_264_ADDRESS 0x06394Cu
#define bob_animations_266_ADDRESS 0x06395Au
#define bob_animations_267_ADDRESS 0x06396Eu
#define bob_animations_268_ADDRESS 0x063982u
#define bob_animations_270_ADDRESS 0x063996u
#define bob_animations_271_ADDRESS 0x0639AAu
#define bob_animations_272_ADDRESS 0x0639BEu
#define bob_animations_274_ADDRESS 0x0639D2u
#define bob_animations_275_ADDRESS 0x0639E6u
#define bob_animations_276_ADDRESS 0x0639FAu
#define bob_animations_278_ADDRESS 0x063A0Eu
#define bob_animations_279_ADDRESS 0x063A22u
#define bob_animations_280_ADDRESS 0x063A36u
#define bob_animations_282_ADDRESS 0x063A4Au
#define bob_animations_283_ADDRESS 0x063A5Eu
#define bob_animations_284_ADDRESS 0x063A72u
#define bob_animations_296_ADDRESS 0x063A86u
#define bob_animations_297_ADDRESS 0x063A94u
#define bob_animations_298_ADDRESS 0x063AA2u
#define bob_animations_299_ADDRESS 0x063AB6u
#define bob_animations_319_ADDRESS 0x063AC4u
#define bob_animations_320_ADDRESS 0x063AD2u
#define bob_animations_321_ADDRESS 0x063AE0u
#define bob_animations_323_ADDRESS 0x063AEEu
#define bob_animations_324_ADDRESS 0x063AFCu
#define bob_animations_325_ADDRESS 0x063B0Au
#define bob_animations_327_ADDRESS 0x063B18u
#define bob_animations_328_ADDRESS 0x063B26u
#define bob_animations_329_ADDRESS 0x063B34u
#define bob_animations_331_ADDRESS 0x063B42u
#define bob_animations_332_ADDRESS 0x063B50u
#define bob_animations_333_ADDRESS 0x063B5Eu
#define bob_animations_335_ADDRESS 0x063B6Cu
#define bob_animations_336_ADDRESS 0x063B7Au
#define bob_animations_337_ADDRESS 0x063B88u
#define bob_animations_340_ADDRESS 0x063B96u
#define bob_animations_341_ADDRESS 0x063B9Eu
#define bob_animations_342_ADDRESS 0x063BACu
#define bob_animations_343_ADDRESS 0x063BBAu
#define bob_animations_344_ADDRESS 0x063BC8u
#define bob_animations_345_ADDRESS 0x063BDCu
#define bob_animations_346_ADDRESS 0x063BF0u
#define bob_animations_350_ADDRESS 0x063C04u
#define bob_animations_352_ADDRESS 0x063C1Eu
#define bob_animations_353_ADDRESS 0x063C32u
#define bob_animations_354_ADDRESS 0x063C46u
#define bob_animations_355_ADDRESS 0x063C5Au
#define bob_animations_356_ADDRESS 0x063C6Eu
#define bob_animations_357_ADDRESS 0x063C82u
#define bob_animations_358_ADDRESS 0x063C96u
#define bob_animations_359_ADDRESS 0x063CAAu
#define bob_animations_360_ADDRESS 0x063CBEu
#define bob_animations_361_ADDRESS 0x063CD2u
#define bob_animations_362_ADDRESS 0x063CE6u
#define bob_animations_363_ADDRESS 0x063CFAu
#define bob_animations_364_ADDRESS 0x063D0Eu
#define bob_animations_365_ADDRESS 0x063D1Cu
#define bob_animations_366_ADDRESS 0x063D2Au
#define bob_animations_367_ADDRESS 0x063D38u
#define bob_animations_368_ADDRESS 0x063D46u
#define bob_animations_369_ADDRESS 0x063D54u
#define bob_animations_370_ADDRESS 0x063D62u
#define bob_animations_371_ADDRESS 0x063D70u
#define bob_animations_372_ADDRESS 0x063D84u
#define bob_animations_373_ADDRESS 0x063D98u
#define bob_animations_374_ADDRESS 0x063DB2u
#define bob_animations_376_ADDRESS 0x063DCCu
#define bob_animations_377_ADDRESS 0x063DE6u
#define bob_animations_378_ADDRESS 0x063E00u
#define bob_animations_380_ADDRESS 0x063E1Au
#define bob_animations_381_ADDRESS 0x063E2Eu
#define bob_animations_383_ADDRESS 0x063E42u
#define bob_animations_384_ADDRESS 0x063E50u
#define bob_animations_386_ADDRESS 0x063E5Eu
#define bob_animations_387_ADDRESS 0x063E72u
#define bob_animations_389_ADDRESS 0x063E86u
#define bob_animations_390_ADDRESS 0x063EA0u
#define bob_animations_391_ADDRESS 0x063EBAu
#define bob_animations_393_ADDRESS 0x063ED4u
#define bob_animations_394_ADDRESS 0x063EE2u
#define bob_animations_395_ADDRESS 0x063EF0u
#define bob_animations_396_ADDRESS 0x063EFEu
#define bob_animations_397_ADDRESS 0x063F0Cu
#define bob_animations_398_ADDRESS 0x063F26u
#define bob_animations_399_ADDRESS 0x063F3Au
#define bob_animations_400_ADDRESS 0x063F4Eu
#define bob_animations_401_ADDRESS 0x063F68u
#define bob_animations_402_ADDRESS 0x063F82u
#define cormano_animations_ADDRESS 0x063F9Cu
#define cormano_animations_0_ADDRESS 0x0645E8u
#define unused_sprite_data_0645fc_ADDRESS 0x0645FCu
#define cormano_animations_2_ADDRESS 0x064604u
#define cormano_animations_3_ADDRESS 0x064612u
#define cormano_animations_4_ADDRESS 0x064620u
#define cormano_animations_11_ADDRESS 0x06462Eu
#define cormano_animations_12_ADDRESS 0x064636u
#define cormano_animations_13_ADDRESS 0x06463Eu
#define cormano_animations_18_ADDRESS 0x064646u
#define cormano_animations_19_ADDRESS 0x06464Eu
#define cormano_animations_21_ADDRESS 0x064656u
#define cormano_animations_22_ADDRESS 0x06466Au
#define cormano_animations_23_ADDRESS 0x064684u
#define cormano_animations_24_ADDRESS 0x064692u
#define cormano_animations_25_ADDRESS 0x0646ACu
#define cormano_animations_26_ADDRESS 0x0646C0u
#define cormano_animations_27_ADDRESS 0x0646D4u
#define cormano_animations_28_ADDRESS 0x0646E2u
#define cormano_animations_29_ADDRESS 0x0646F6u
#define cormano_animations_30_ADDRESS 0x064704u
#define cormano_animations_31_ADDRESS 0x064712u
#define cormano_animations_32_ADDRESS 0x064726u
#define cormano_animations_33_ADDRESS 0x06473Au
#define cormano_animations_34_ADDRESS 0x064748u
#define cormano_animations_35_ADDRESS 0x06475Cu
#define cormano_animations_36_ADDRESS 0x064770u
#define cormano_animations_37_ADDRESS 0x064784u
#define cormano_animations_38_ADDRESS 0x064798u
#define cormano_animations_39_ADDRESS 0x0647ACu
#define cormano_animations_40_ADDRESS 0x0647C0u
#define cormano_animations_41_ADDRESS 0x0647C8u
#define cormano_animations_42_ADDRESS 0x0647D0u
#define cormano_animations_43_ADDRESS 0x0647EAu
#define cormano_animations_44_ADDRESS 0x0647F2u
#define cormano_animations_45_ADDRESS 0x064800u
#define cormano_animations_46_ADDRESS 0x06480Eu
#define cormano_animations_47_ADDRESS 0x064822u
#define cormano_animations_48_ADDRESS 0x06482Au
#define cormano_animations_49_ADDRESS 0x064844u
#define cormano_animations_50_ADDRESS 0x06484Cu
#define cormano_animations_51_ADDRESS 0x06485Au
#define cormano_animations_52_ADDRESS 0x06486Eu
#define cormano_animations_53_ADDRESS 0x064888u
#define cormano_animations_54_ADDRESS 0x0648A2u
#define cormano_animations_55_ADDRESS 0x0648B6u
#define cormano_animations_56_ADDRESS 0x0648D0u
#define cormano_animations_57_ADDRESS 0x0648E4u
#define cormano_animations_58_ADDRESS 0x0648ECu
#define cormano_animations_59_ADDRESS 0x0648F4u
#define cormano_animations_60_ADDRESS 0x064902u
#define cormano_animations_61_ADDRESS 0x06490Au
#define cormano_animations_62_ADDRESS 0x064918u
#define cormano_animations_63_ADDRESS 0x064920u
#define cormano_animations_64_ADDRESS 0x06492Eu
#define cormano_animations_65_ADDRESS 0x06493Cu
#define cormano_animations_66_ADDRESS 0x064950u
#define cormano_animations_67_ADDRESS 0x06495Eu
#define cormano_animations_68_ADDRESS 0x06496Cu
#define cormano_animations_71_ADDRESS 0x064974u
#define cormano_animations_72_ADDRESS 0x064982u
#define cormano_animations_73_ADDRESS 0x064990u
#define cormano_animations_74_ADDRESS 0x06499Eu
#define cormano_animations_75_ADDRESS 0x0649B2u
#define cormano_animations_76_ADDRESS 0x0649C0u
#define cormano_animations_77_ADDRESS 0x0649D4u
#define cormano_animations_78_ADDRESS 0x0649E8u
#define cormano_animations_79_ADDRESS 0x0649F6u
#define cormano_animations_80_ADDRESS 0x064A04u
#define cormano_animations_81_ADDRESS 0x064A12u
#define cormano_animations_102_ADDRESS 0x064A20u
#define cormano_animations_103_ADDRESS 0x064A34u
#define cormano_animations_104_ADDRESS 0x064A48u
#define cormano_animations_105_ADDRESS 0x064A50u
#define cormano_animations_106_ADDRESS 0x064A64u
#define cormano_animations_107_ADDRESS 0x064A78u
#define cormano_animations_108_ADDRESS 0x064A8Cu
#define cormano_animations_109_ADDRESS 0x064A9Au
#define cormano_animations_110_ADDRESS 0x064AA8u
#define cormano_animations_111_ADDRESS 0x064ABCu
#define cormano_animations_113_ADDRESS 0x064AD0u
#define cormano_animations_114_ADDRESS 0x064ADEu
#define cormano_animations_115_ADDRESS 0x064AF2u
#define cormano_animations_117_ADDRESS 0x064B06u
#define cormano_animations_118_ADDRESS 0x064B0Eu
#define cormano_animations_119_ADDRESS 0x064B1Cu
#define cormano_animations_120_ADDRESS 0x064B2Au
#define cormano_animations_121_ADDRESS 0x064B3Eu
#define cormano_animations_122_ADDRESS 0x064B4Cu
#define cormano_animations_123_ADDRESS 0x064B60u
#define cormano_animations_124_ADDRESS 0x064B74u
#define cormano_animations_125_ADDRESS 0x064B82u
#define cormano_animations_126_ADDRESS 0x064B96u
#define cormano_animations_127_ADDRESS 0x064BAAu
#define cormano_animations_128_ADDRESS 0x064BB8u
#define cormano_animations_129_ADDRESS 0x064BC6u
#define cormano_animations_130_ADDRESS 0x064BDAu
#define cormano_animations_131_ADDRESS 0x064BE8u
#define cormano_animations_132_ADDRESS 0x064BFCu
#define cormano_animations_133_ADDRESS 0x064C10u
#define cormano_animations_134_ADDRESS 0x064C24u
#define cormano_animations_135_ADDRESS 0x064C38u
#define cormano_animations_136_ADDRESS 0x064C4Cu
#define cormano_animations_137_ADDRESS 0x064C60u
#define cormano_animations_138_ADDRESS 0x064C74u
#define cormano_animations_139_ADDRESS 0x064C88u
#define cormano_animations_140_ADDRESS 0x064CA2u
#define cormano_animations_141_ADDRESS 0x064CB6u
#define cormano_animations_142_ADDRESS 0x064CCAu
#define cormano_animations_143_ADDRESS 0x064CDEu
#define cormano_animations_144_ADDRESS 0x064CF2u
#define cormano_animations_145_ADDRESS 0x064D06u
#define cormano_animations_146_ADDRESS 0x064D1Au
#define cormano_animations_147_ADDRESS 0x064D2Eu
#define cormano_animations_148_ADDRESS 0x064D42u
#define cormano_animations_149_ADDRESS 0x064D56u
#define cormano_animations_150_ADDRESS 0x064D64u
#define cormano_animations_151_ADDRESS 0x064D72u
#define cormano_animations_152_ADDRESS 0x064D80u
#define cormano_animations_153_ADDRESS 0x064D8Eu
#define cormano_animations_154_ADDRESS 0x064DA2u
#define cormano_animations_155_ADDRESS 0x064DBCu
#define cormano_animations_156_ADDRESS 0x064DD0u
#define cormano_animations_157_ADDRESS 0x064DE4u
#define cormano_animations_158_ADDRESS 0x064DF8u
#define cormano_animations_159_ADDRESS 0x064E0Cu
#define cormano_animations_160_ADDRESS 0x064E20u
#define cormano_animations_161_ADDRESS 0x064E34u
#define cormano_animations_162_ADDRESS 0x064E48u
#define cormano_animations_163_ADDRESS 0x064E5Cu
#define cormano_animations_164_ADDRESS 0x064E70u
#define cormano_animations_165_ADDRESS 0x064E84u
#define cormano_animations_166_ADDRESS 0x064E92u
#define cormano_animations_167_ADDRESS 0x064EA6u
#define cormano_animations_168_ADDRESS 0x064EBAu
#define cormano_animations_169_ADDRESS 0x064ECEu
#define cormano_animations_170_ADDRESS 0x064EE2u
#define cormano_animations_172_ADDRESS 0x064EF6u
#define cormano_animations_173_ADDRESS 0x064F10u
#define cormano_animations_174_ADDRESS 0x064F2Au
#define cormano_animations_175_ADDRESS 0x064F44u
#define cormano_animations_179_ADDRESS 0x064F5Eu
#define cormano_animations_180_ADDRESS 0x064F78u
#define cormano_animations_181_ADDRESS 0x064F92u
#define cormano_animations_182_ADDRESS 0x064FA6u
#define cormano_animations_183_ADDRESS 0x064FBAu
#define cormano_animations_184_ADDRESS 0x064FC2u
#define cormano_animations_185_ADDRESS 0x064FCAu
#define cormano_animations_186_ADDRESS 0x064FD2u
#define cormano_animations_187_ADDRESS 0x064FE0u
#define cormano_animations_188_ADDRESS 0x064FEEu
#define cormano_animations_189_ADDRESS 0x065002u
#define cormano_animations_190_ADDRESS 0x065016u
#define cormano_animations_191_ADDRESS 0x065030u
#define cormano_animations_192_ADDRESS 0x065050u
#define cormano_animations_193_ADDRESS 0x065064u
#define cormano_animations_194_ADDRESS 0x065078u
#define cormano_animations_195_ADDRESS 0x06508Cu
#define cormano_animations_196_ADDRESS 0x0650A6u
#define cormano_animations_197_ADDRESS 0x0650C0u
#define cormano_animations_198_ADDRESS 0x0650CEu
#define cormano_animations_199_ADDRESS 0x0650DCu
#define cormano_animations_200_ADDRESS 0x0650E4u
#define cormano_animations_201_ADDRESS 0x0650F8u
#define cormano_animations_202_ADDRESS 0x065106u
#define cormano_animations_203_ADDRESS 0x065120u
#define cormano_animations_204_ADDRESS 0x06513Au
#define cormano_animations_205_ADDRESS 0x065154u
#define cormano_animations_206_ADDRESS 0x065168u
#define cormano_animations_207_ADDRESS 0x06517Cu
#define cormano_animations_208_ADDRESS 0x065190u
#define cormano_animations_209_ADDRESS 0x0651A4u
#define cormano_animations_210_ADDRESS 0x0651B8u
#define cormano_animations_211_ADDRESS 0x0651CCu
#define cormano_animations_212_ADDRESS 0x0651E0u
#define cormano_animations_221_ADDRESS 0x0651F4u
#define cormano_animations_222_ADDRESS 0x065208u
#define cormano_animations_223_ADDRESS 0x06521Cu
#define cormano_animations_224_ADDRESS 0x06522Au
#define cormano_animations_225_ADDRESS 0x065238u
#define cormano_animations_226_ADDRESS 0x065246u
#define cormano_animations_227_ADDRESS 0x065254u
#define cormano_animations_228_ADDRESS 0x065262u
#define cormano_animations_230_ADDRESS 0x065270u
#define cormano_animations_231_ADDRESS 0x06527Eu
#define cormano_animations_233_ADDRESS 0x06528Cu
#define cormano_animations_234_ADDRESS 0x06529Au
#define cormano_animations_236_ADDRESS 0x0652A8u
#define cormano_animations_237_ADDRESS 0x0652BCu
#define cormano_animations_239_ADDRESS 0x0652D0u
#define cormano_animations_240_ADDRESS 0x0652E4u
#define cormano_animations_243_ADDRESS 0x0652F8u
#define cormano_animations_244_ADDRESS 0x06530Cu
#define cormano_animations_247_ADDRESS 0x065320u
#define cormano_animations_248_ADDRESS 0x065334u
#define cormano_animations_251_ADDRESS 0x065348u
#define cormano_animations_252_ADDRESS 0x065356u
#define cormano_animations_254_ADDRESS 0x065364u
#define cormano_animations_255_ADDRESS 0x065372u
#define cormano_animations_257_ADDRESS 0x065380u
#define cormano_animations_258_ADDRESS 0x06538Eu
#define cormano_animations_260_ADDRESS 0x06539Cu
#define cormano_animations_261_ADDRESS 0x0653AAu
#define cormano_animations_263_ADDRESS 0x0653B8u
#define cormano_animations_264_ADDRESS 0x0653C0u
#define cormano_animations_266_ADDRESS 0x0653C8u
#define cormano_animations_267_ADDRESS 0x0653DCu
#define cormano_animations_270_ADDRESS 0x0653F0u
#define cormano_animations_271_ADDRESS 0x065404u
#define cormano_animations_274_ADDRESS 0x065418u
#define cormano_animations_275_ADDRESS 0x06542Cu
#define cormano_animations_278_ADDRESS 0x065440u
#define cormano_animations_279_ADDRESS 0x065454u
#define cormano_animations_282_ADDRESS 0x065468u
#define cormano_animations_283_ADDRESS 0x065476u
#define cormano_animations_296_ADDRESS 0x065484u
#define cormano_animations_297_ADDRESS 0x065498u
#define cormano_animations_298_ADDRESS 0x0654ACu
#define cormano_animations_299_ADDRESS 0x0654C0u
#define cormano_animations_319_ADDRESS 0x0654CEu
#define cormano_animations_320_ADDRESS 0x0654DCu
#define cormano_animations_321_ADDRESS 0x0654EAu
#define cormano_animations_323_ADDRESS 0x0654F8u
#define cormano_animations_324_ADDRESS 0x065506u
#define cormano_animations_325_ADDRESS 0x065514u
#define cormano_animations_327_ADDRESS 0x065522u
#define cormano_animations_328_ADDRESS 0x065530u
#define cormano_animations_329_ADDRESS 0x06553Eu
#define cormano_animations_331_ADDRESS 0x06554Cu
#define cormano_animations_332_ADDRESS 0x06555Au
#define cormano_animations_333_ADDRESS 0x065568u
#define cormano_animations_335_ADDRESS 0x065576u
#define cormano_animations_336_ADDRESS 0x065584u
#define cormano_animations_337_ADDRESS 0x06558Cu
#define cormano_animations_340_ADDRESS 0x065594u
#define cormano_animations_341_ADDRESS 0x0655A2u
#define cormano_animations_342_ADDRESS 0x0655AAu
#define cormano_animations_343_ADDRESS 0x0655B2u
#define cormano_animations_344_ADDRESS 0x0655C0u
#define cormano_animations_345_ADDRESS 0x0655D4u
#define cormano_animations_346_ADDRESS 0x0655E8u
#define cormano_animations_347_ADDRESS 0x0655FCu
#define cormano_animations_350_ADDRESS 0x065610u
#define cormano_animations_352_ADDRESS 0x06562Au
#define cormano_animations_353_ADDRESS 0x06563Eu
#define cormano_animations_354_ADDRESS 0x065652u
#define cormano_animations_355_ADDRESS 0x065666u
#define cormano_animations_356_ADDRESS 0x06567Au
#define cormano_animations_357_ADDRESS 0x06568Eu
#define cormano_animations_358_ADDRESS 0x0656A2u
#define cormano_animations_359_ADDRESS 0x0656B6u
#define cormano_animations_360_ADDRESS 0x0656CAu
#define cormano_animations_361_ADDRESS 0x0656DEu
#define cormano_animations_362_ADDRESS 0x0656F2u
#define cormano_animations_363_ADDRESS 0x065706u
#define cormano_animations_364_ADDRESS 0x06571Au
#define cormano_animations_365_ADDRESS 0x06572Eu
#define cormano_animations_366_ADDRESS 0x065742u
#define cormano_animations_367_ADDRESS 0x065756u
#define cormano_animations_368_ADDRESS 0x06576Au
#define cormano_animations_369_ADDRESS 0x065778u
#define cormano_animations_370_ADDRESS 0x065786u
#define cormano_animations_371_ADDRESS 0x065794u
#define cormano_animations_372_ADDRESS 0x0657AEu
#define cormano_animations_373_ADDRESS 0x0657C8u
#define cormano_animations_374_ADDRESS 0x0657E2u
#define cormano_animations_376_ADDRESS 0x0657FCu
#define cormano_animations_377_ADDRESS 0x065816u
#define cormano_animations_380_ADDRESS 0x065830u
#define cormano_animations_381_ADDRESS 0x065844u
#define cormano_animations_383_ADDRESS 0x065858u
#define cormano_animations_384_ADDRESS 0x06586Cu
#define cormano_animations_386_ADDRESS 0x065880u
#define cormano_animations_387_ADDRESS 0x065894u
#define cormano_animations_389_ADDRESS 0x0658A8u
#define cormano_animations_390_ADDRESS 0x0658BCu
#define cormano_animations_393_ADDRESS 0x0658D0u
#define cormano_animations_394_ADDRESS 0x0658F0u
#define cormano_animations_395_ADDRESS 0x065910u
#define cormano_animations_396_ADDRESS 0x065930u
#define cormano_animations_397_ADDRESS 0x065950u
#define cormano_animations_398_ADDRESS 0x06596Au
#define cormano_animations_399_ADDRESS 0x06597Eu
#define cormano_animations_400_ADDRESS 0x065992u
#define cormano_animations_401_ADDRESS 0x0659ACu
#define cormano_animations_402_ADDRESS 0x0659C6u
#define steve_scripts_ADDRESS 0x0659E0u
#define steve_scripts_0_ADDRESS 0x065BB8u
#define steve_scripts_1_ADDRESS 0x065BD4u
#define steve_scripts_2_ADDRESS 0x065BF0u
#define steve_scripts_3_ADDRESS 0x065C04u
#define steve_scripts_4_ADDRESS 0x065C10u
#define steve_scripts_5_ADDRESS 0x065C1Cu
#define steve_scripts_6_ADDRESS 0x065C28u
#define steve_scripts_7_ADDRESS 0x065C34u
#define steve_scripts_8_ADDRESS 0x065C4Cu
#define steve_scripts_9_ADDRESS 0x065C58u
#define steve_scripts_10_ADDRESS 0x065C6Cu
#define steve_scripts_11_ADDRESS 0x065C80u
#define steve_scripts_12_ADDRESS 0x065C90u
#define steve_scripts_13_ADDRESS 0x065CA0u
#define steve_scripts_14_ADDRESS 0x065CB0u
#define steve_scripts_15_ADDRESS 0x065CC0u
#define steve_scripts_16_ADDRESS 0x065CD0u
#define steve_scripts_17_ADDRESS 0x065CE0u
#define steve_scripts_18_ADDRESS 0x065CECu
#define steve_scripts_19_ADDRESS 0x065D94u
#define steve_scripts_20_ADDRESS 0x065DA4u
#define steve_scripts_21_ADDRESS 0x065DB8u
#define steve_scripts_22_ADDRESS 0x065DCCu
#define steve_scripts_23_ADDRESS 0x065DE0u
#define steve_scripts_24_ADDRESS 0x065DF4u
#define steve_scripts_25_ADDRESS 0x065E08u
#define steve_scripts_26_ADDRESS 0x065E1Cu
#define steve_scripts_27_ADDRESS 0x065E28u
#define steve_scripts_28_ADDRESS 0x065ED0u
#define steve_scripts_29_ADDRESS 0x065EE0u
#define steve_scripts_30_ADDRESS 0x065EF4u
#define steve_scripts_31_ADDRESS 0x065F08u
#define steve_scripts_32_ADDRESS 0x065F14u
#define steve_scripts_33_ADDRESS 0x065F24u
#define steve_scripts_34_ADDRESS 0x065F58u
#define steve_scripts_35_ADDRESS 0x065F6Cu
#define steve_scripts_36_ADDRESS 0x065F80u
#define steve_scripts_37_ADDRESS 0x065F9Cu
#define steve_scripts_38_ADDRESS 0x065FB4u
#define steve_scripts_39_ADDRESS 0x065FD0u
#define steve_scripts_40_ADDRESS 0x065FECu
#define steve_scripts_41_ADDRESS 0x066028u
#define steve_scripts_42_ADDRESS 0x066034u
#define steve_scripts_43_ADDRESS 0x066040u
#define steve_scripts_44_ADDRESS 0x066050u
#define steve_scripts_45_ADDRESS 0x066068u
#define steve_scripts_46_ADDRESS 0x066080u
#define steve_scripts_47_ADDRESS 0x06608Cu
#define steve_scripts_48_ADDRESS 0x066098u
#define steve_scripts_49_ADDRESS 0x0660A4u
#define steve_scripts_50_ADDRESS 0x0660B0u
#define steve_scripts_51_ADDRESS 0x0660BCu
#define steve_scripts_52_ADDRESS 0x0660CCu
#define steve_scripts_53_ADDRESS 0x0660D8u
#define steve_scripts_54_ADDRESS 0x0660E8u
#define steve_scripts_55_ADDRESS 0x0660F8u
#define steve_scripts_56_ADDRESS 0x066108u
#define steve_scripts_57_ADDRESS 0x066118u
#define steve_scripts_58_ADDRESS 0x066128u
#define steve_scripts_59_ADDRESS 0x066150u
#define steve_scripts_60_ADDRESS 0x066160u
#define steve_scripts_61_ADDRESS 0x066168u
#define horse_rider_left_loop_script_ADDRESS 0x066188u
#define steve_scripts_63_ADDRESS 0x0661ACu
#define steve_scripts_64_ADDRESS 0x0661C0u
#define steve_scripts_65_ADDRESS 0x0661D4u
#define steve_scripts_66_ADDRESS 0x0661E8u
#define steve_scripts_67_ADDRESS 0x0661F8u
#define steve_scripts_68_ADDRESS 0x066208u
#define steve_scripts_69_ADDRESS 0x066218u
#define steve_scripts_70_ADDRESS 0x066228u
#define steve_scripts_71_ADDRESS 0x066238u
#define steve_scripts_72_ADDRESS 0x066248u
#define steve_scripts_73_ADDRESS 0x06625Cu
#define steve_scripts_74_ADDRESS 0x066270u
#define steve_scripts_75_ADDRESS 0x066294u
#define steve_scripts_76_ADDRESS 0x0662B8u
#define steve_scripts_77_ADDRESS 0x0662CCu
#define steve_scripts_78_ADDRESS 0x0662E0u
#define steve_scripts_79_ADDRESS 0x0662F4u
#define steve_scripts_80_ADDRESS 0x066308u
#define steve_scripts_81_ADDRESS 0x06631Cu
#define steve_scripts_82_ADDRESS 0x066340u
#define steve_scripts_83_ADDRESS 0x066364u
#define steve_scripts_84_ADDRESS 0x06636Cu
#define steve_scripts_85_ADDRESS 0x06637Cu
#define steve_scripts_86_ADDRESS 0x06638Cu
#define steve_scripts_87_ADDRESS 0x06639Cu
#define steve_scripts_88_ADDRESS 0x0663ACu
#define steve_scripts_89_ADDRESS 0x0663BCu
#define steve_scripts_90_ADDRESS 0x0663F4u
#define steve_scripts_91_ADDRESS 0x066434u
#define steve_scripts_92_ADDRESS 0x06644Cu
#define steve_scripts_93_ADDRESS 0x066460u
#define steve_scripts_95_ADDRESS 0x066478u
#define steve_scripts_96_ADDRESS 0x06648Cu
#define steve_scripts_97_ADDRESS 0x066494u
#define steve_scripts_98_ADDRESS 0x0664B0u
#define steve_scripts_99_ADDRESS 0x0664B8u
#define steve_scripts_100_ADDRESS 0x0664C0u
#define steve_scripts_101_ADDRESS 0x0664C8u
#define steve_scripts_102_ADDRESS 0x0664D0u
#define steve_scripts_103_ADDRESS 0x0664D8u
#define steve_scripts_104_ADDRESS 0x0664E0u
#define steve_scripts_105_ADDRESS 0x0664E8u
#define steve_scripts_106_ADDRESS 0x0664F0u
#define steve_scripts_107_ADDRESS 0x0664F8u
#define steve_scripts_108_ADDRESS 0x066508u
#define steve_scripts_109_ADDRESS 0x066518u
#define steve_scripts_110_ADDRESS 0x06652Cu
#define steve_scripts_111_ADDRESS 0x06653Cu
#define steve_scripts_112_ADDRESS 0x06654Cu
#define steve_scripts_113_ADDRESS 0x06655Cu
#define steve_scripts_114_ADDRESS 0x066570u
#define steve_scripts_115_ADDRESS 0x066584u
#define steve_scripts_116_ADDRESS 0x066598u
#define steve_scripts_117_ADDRESS 0x0665ACu
#define billy_scripts_ADDRESS 0x0665BCu
#define billy_scripts_18_ADDRESS 0x066794u
#define billy_scripts_20_ADDRESS 0x0667B4u
#define billy_scripts_21_ADDRESS 0x0667C4u
#define billy_scripts_22_ADDRESS 0x0667D4u
#define billy_scripts_23_ADDRESS 0x0667E4u
#define billy_scripts_24_ADDRESS 0x0667F4u
#define billy_scripts_25_ADDRESS 0x066804u
#define billy_scripts_27_ADDRESS 0x066814u
#define billy_scripts_40_ADDRESS 0x066848u
#define billy_scripts_44_ADDRESS 0x066860u
#define billy_scripts_53_ADDRESS 0x066880u
#define billy_scripts_54_ADDRESS 0x066890u
#define billy_scripts_55_ADDRESS 0x06689Cu
#define billy_scripts_56_ADDRESS 0x0668A8u
#define billy_scripts_57_ADDRESS 0x0668B4u
#define billy_scripts_63_ADDRESS 0x0668C0u
#define billy_scripts_64_ADDRESS 0x0668D0u
#define billy_scripts_65_ADDRESS 0x0668E0u
#define billy_scripts_66_ADDRESS 0x0668F0u
#define billy_scripts_67_ADDRESS 0x0668FCu
#define billy_scripts_68_ADDRESS 0x066908u
#define billy_scripts_69_ADDRESS 0x066914u
#define billy_scripts_70_ADDRESS 0x066920u
#define billy_scripts_71_ADDRESS 0x06692Cu
#define billy_scripts_76_ADDRESS 0x066938u
#define billy_scripts_77_ADDRESS 0x066948u
#define billy_scripts_78_ADDRESS 0x066958u
#define billy_scripts_79_ADDRESS 0x066968u
#define billy_scripts_80_ADDRESS 0x066978u
#define billy_scripts_84_ADDRESS 0x066988u
#define billy_scripts_85_ADDRESS 0x066994u
#define billy_scripts_86_ADDRESS 0x0669A0u
#define billy_scripts_87_ADDRESS 0x0669ACu
#define billy_scripts_88_ADDRESS 0x0669B8u
#define billy_scripts_90_ADDRESS 0x0669C4u
#define billy_scripts_109_ADDRESS 0x0669D8u
#define billy_scripts_110_ADDRESS 0x0669E8u
#define billy_scripts_111_ADDRESS 0x0669F4u
#define billy_scripts_113_ADDRESS 0x066A00u
#define billy_scripts_114_ADDRESS 0x066A10u
#define bob_scripts_ADDRESS 0x066A4Cu
#define bob_scripts_11_ADDRESS 0x066C24u
#define bob_scripts_12_ADDRESS 0x066C30u
#define bob_scripts_13_ADDRESS 0x066C3Cu
#define bob_scripts_14_ADDRESS 0x066C48u
#define bob_scripts_15_ADDRESS 0x066C54u
#define bob_scripts_16_ADDRESS 0x066C60u
#define bob_scripts_17_ADDRESS 0x066C6Cu
#define bob_scripts_18_ADDRESS 0x066C74u
#define bob_scripts_19_ADDRESS 0x066C84u
#define bob_scripts_20_ADDRESS 0x066C90u
#define bob_scripts_21_ADDRESS 0x066CA0u
#define bob_scripts_22_ADDRESS 0x066CB0u
#define bob_scripts_23_ADDRESS 0x066CC0u
#define bob_scripts_24_ADDRESS 0x066CD0u
#define bob_scripts_25_ADDRESS 0x066CE0u
#define bob_scripts_26_ADDRESS 0x066CF0u
#define bob_scripts_27_ADDRESS 0x066CF8u
#define bob_scripts_28_ADDRESS 0x066D14u
#define bob_scripts_37_ADDRESS 0x066D20u
#define bob_scripts_40_ADDRESS 0x066D3Cu
#define bob_scripts_44_ADDRESS 0x066D70u
#define bob_scripts_54_ADDRESS 0x066D78u
#define bob_scripts_55_ADDRESS 0x066D84u
#define bob_scripts_56_ADDRESS 0x066D90u
#define bob_scripts_57_ADDRESS 0x066D9Cu
#define bob_scripts_63_ADDRESS 0x066DA8u
#define bob_scripts_64_ADDRESS 0x066DB8u
#define bob_scripts_65_ADDRESS 0x066DC8u
#define bob_scripts_66_ADDRESS 0x066DD8u
#define bob_scripts_67_ADDRESS 0x066DE4u
#define bob_scripts_68_ADDRESS 0x066DF0u
#define bob_scripts_69_ADDRESS 0x066DFCu
#define bob_scripts_70_ADDRESS 0x066E08u
#define bob_scripts_71_ADDRESS 0x066E14u
#define bob_scripts_76_ADDRESS 0x066E20u
#define bob_scripts_77_ADDRESS 0x066E30u
#define bob_scripts_78_ADDRESS 0x066E40u
#define bob_scripts_79_ADDRESS 0x066E50u
#define bob_scripts_80_ADDRESS 0x066E60u
#define bob_scripts_84_ADDRESS 0x066E70u
#define bob_scripts_85_ADDRESS 0x066E7Cu
#define bob_scripts_86_ADDRESS 0x066E88u
#define bob_scripts_87_ADDRESS 0x066E94u
#define bob_scripts_88_ADDRESS 0x066EA0u
#define bob_scripts_90_ADDRESS 0x066EACu
#define bob_scripts_108_ADDRESS 0x066ED0u
#define bob_scripts_109_ADDRESS 0x066EDCu
#define bob_scripts_110_ADDRESS 0x066EECu
#define bob_scripts_111_ADDRESS 0x066EF8u
#define bob_scripts_112_ADDRESS 0x066F04u
#define bob_scripts_113_ADDRESS 0x066F10u
#define bob_scripts_114_ADDRESS 0x066F20u
#define cormano_scripts_ADDRESS 0x066F3Cu
#define cormano_scripts_18_ADDRESS 0x06711Cu
#define cormano_scripts_19_ADDRESS 0x067158u
#define cormano_scripts_20_ADDRESS 0x067174u
#define cormano_scripts_21_ADDRESS 0x067180u
#define cormano_scripts_22_ADDRESS 0x06718Cu
#define cormano_scripts_23_ADDRESS 0x067198u
#define cormano_scripts_24_ADDRESS 0x0671A4u
#define cormano_scripts_25_ADDRESS 0x0671B0u
#define cormano_scripts_27_ADDRESS 0x0671BCu
#define cormano_scripts_28_ADDRESS 0x0671F8u
#define cormano_scripts_37_ADDRESS 0x067214u
#define cormano_scripts_40_ADDRESS 0x067238u
#define cormano_scripts_44_ADDRESS 0x067250u
#define cormano_scripts_45_ADDRESS 0x067264u
#define cormano_scripts_63_ADDRESS 0x067290u
#define cormano_scripts_64_ADDRESS 0x06729Cu
#define cormano_scripts_65_ADDRESS 0x0672A8u
#define cormano_scripts_76_ADDRESS 0x0672B4u
#define cormano_scripts_77_ADDRESS 0x0672C0u
#define cormano_scripts_78_ADDRESS 0x0672CCu
#define cormano_scripts_79_ADDRESS 0x0672D8u
#define cormano_scripts_80_ADDRESS 0x0672E4u
#define cormano_scripts_90_ADDRESS 0x0672F0u
#define cormano_scripts_109_ADDRESS 0x06730Cu
#define cormano_scripts_113_ADDRESS 0x067318u
#define cormano_scripts_114_ADDRESS 0x067324u
#define cormano_scripts_118_ADDRESS 0x067340u
#define cormano_scripts_119_ADDRESS 0x067350u
#define player_projectile_stream_table_ADDRESS 0x067364u
#define player_shot_stream_table_ADDRESS 0x067384u
#define player_projectile_stream_table_0_ADDRESS 0x0673E4u
#define player_projectile_stream_table_1_ADDRESS 0x067402u
#define player_projectile_stream_table_2_ADDRESS 0x067420u
#define player_shot_stream_table_0_ADDRESS 0x06744Au
#define player_shot_stream_table_2_ADDRESS 0x067468u
#define horse_rider_scroll_sprite_stream_ADDRESS 0x067486u
#define sprite_stream_0674a8_ADDRESS 0x0674A8u
#define sprite_stream_0674da_ADDRESS 0x0674DAu
#define sprite_stream_0674fc_ADDRESS 0x0674FCu
#define player_projectile_type_two_stream_ADDRESS 0x067546u
#define player_explosion_stream_ADDRESS 0x067568u
#define player_explosion_stream_mid_loop_entry_ADDRESS 0x067598u
#define sprite_stream_0675ae_ADDRESS 0x0675AEu
#define sprite_stream_0675c8_ADDRESS 0x0675C8u
#define sprite_stream_0675d2_ADDRESS 0x0675D2u
#define sprite_stream_0675dc_ADDRESS 0x0675DCu
#define sprite_stream_0675e6_ADDRESS 0x0675E6u
#define player_shot_angle_sprite_streams_0_ref_2_ADDRESS 0x0675F0u
#define player_shot_angle_sprite_streams_1_ref_2_ADDRESS 0x067606u
#define player_shot_angle_sprite_streams_2_ref_2_ADDRESS 0x06761Cu
#define player_shot_angle_sprite_streams_3_ref_2_ADDRESS 0x067632u
#define player_shot_angle_sprite_streams_4_ref_2_ADDRESS 0x067648u
#define player_shot_angle_sprite_streams_alternate_0_ref_2_ADDRESS 0x06765Eu
#define player_shot_angle_sprite_streams_alternate_1_ref_2_ADDRESS 0x067674u
#define player_shot_angle_sprite_streams_alternate_2_ref_2_ADDRESS 0x06768Au
#define player_shot_angle_sprite_streams_alternate_3_ref_2_ADDRESS 0x0676A0u
#define player_shot_angle_sprite_streams_alternate_4_ref_2_ADDRESS 0x0676B6u
#define sprite_stream_0676cc_ADDRESS 0x0676CCu
#define scroll_sprite_terrain_stream_ADDRESS 0x067752u
#define scroll_sprite_default_stream_ADDRESS 0x067774u
#define player_horse_stream_ADDRESS 0x067796u
#define sprite_stream_0677a8_ADDRESS 0x0677A8u
#define sprite_stream_0677ca_ADDRESS 0x0677CAu
#define sprite_stream_0677e0_ADDRESS 0x0677E0u
#define sprite_stream_06781a_ADDRESS 0x06781Au
#define unused_sprite_data_067854_ADDRESS 0x067854u
#define player_projectile_slot_stream_ADDRESS 0x067878u
#define player_shot_looping_alternate_stream_ADDRESS 0x067892u
#define sprite_stream_0678a8_ADDRESS 0x0678A8u
#define sprite_stream_0678ce_ADDRESS 0x0678CEu
#define sprite_stream_0678d8_ADDRESS 0x0678D8u
#define sprite_stream_0678e2_ADDRESS 0x0678E2u
#define sprite_stream_0678ec_ADDRESS 0x0678ECu
#define sprite_stream_0678f6_ADDRESS 0x0678F6u
#define sprite_stream_067900_ADDRESS 0x067900u
#define sprite_stream_06790a_ADDRESS 0x06790Au
#define sprite_stream_067914_ADDRESS 0x067914u
#define sprite_stream_06791e_ADDRESS 0x06791Eu
#define sprite_stream_067928_ADDRESS 0x067928u
#define sprite_stream_067932_ADDRESS 0x067932u
#define sprite_stream_06793c_ADDRESS 0x06793Cu
#define sprite_stream_067946_ADDRESS 0x067946u
#define sprite_stream_067950_ADDRESS 0x067950u
#define sprite_stream_06795a_ADDRESS 0x06795Au
#define sprite_stream_067964_ADDRESS 0x067964u
#define area_words_06796e_ADDRESS 0x06796Eu
#define steve_ADDRESS 0x06798Eu
#define billy_ADDRESS 0x0679ACu
#define bob_ADDRESS 0x0679CAu
#define cormano_ADDRESS 0x0679E8u
#define player_offset_table_067aa6_ADDRESS 0x067AA6u
#define player_offsets_067ab6_ADDRESS 0x067AB6u
#define player_offsets_067b04_ADDRESS 0x067B04u
#define player_offsets_067b52_ADDRESS 0x067B52u
#define player_offsets_067ba0_ADDRESS 0x067BA0u
#define player_offset_table_067bee_ADDRESS 0x067BEEu
#define player_offsets_067bfe_ADDRESS 0x067BFEu
#define player_offsets_067c4c_ADDRESS 0x067C4Cu
#define player_offsets_067c9a_ADDRESS 0x067C9Au
#define player_offsets_067ce8_ADDRESS 0x067CE8u
#define player_offset_table_067d36_ADDRESS 0x067D36u
#define player_offsets_067d46_ADDRESS 0x067D46u
#define player_offsets_067d94_ADDRESS 0x067D94u
#define player_offsets_067de2_ADDRESS 0x067DE2u
#define player_offsets_067e30_ADDRESS 0x067E30u
#define player_offset_table_067e7e_ADDRESS 0x067E7Eu
#define player_offsets_067e8e_ADDRESS 0x067E8Eu
#define player_offsets_067edc_ADDRESS 0x067EDCu
#define player_offsets_067f2a_ADDRESS 0x067F2Au
#define player_offsets_067f78_ADDRESS 0x067F78u
#define player_offset_table_067fc6_ADDRESS 0x067FC6u
#define player_offsets_067fd6_ADDRESS 0x067FD6u
#define player_offsets_068006_ADDRESS 0x068006u
#define player_offsets_068036_ADDRESS 0x068036u
#define player_offsets_068066_ADDRESS 0x068066u
#define player_shot_offset_tables_ADDRESS 0x068096u
#define player_shot_offset_tables_0_ADDRESS 0x0680A6u
#define player_shot_offset_tables_1_ADDRESS 0x0680F4u
#define player_shot_offset_tables_2_ADDRESS 0x068142u
#define player_shot_offset_tables_3_ADDRESS 0x068190u
#define player_offset_table_0681de_ADDRESS 0x0681DEu
#define player_offsets_0681ee_ADDRESS 0x0681EEu
#define player_offsets_06821e_ADDRESS 0x06821Eu
#define player_offsets_06824e_ADDRESS 0x06824Eu
#define player_offsets_06827e_ADDRESS 0x06827Eu
#define unused_offset_pairs_0682ae_ADDRESS 0x0682AEu
#define child_script_0682ce_ADDRESS 0x0682CEu
#define player_entrance_positions_ADDRESS 0x0682DEu
#define player_entrance_positions_last_stage_ADDRESS 0x0682FEu
#define horse_rider_run_sprite_codes_ADDRESS 0x06837Eu
#define horse_rider_run_sprite_codes_other_character_ADDRESS 0x06838Au
#define area_records_0_animated_tiles_0_ADDRESS 0x068396u
#define area_records_0_animated_tiles_1_ADDRESS 0x068398u
#define area_records_1_animated_tiles_0_ADDRESS 0x06839Au
#define area_records_1_animated_tiles_1_ADDRESS 0x06839Cu
#define area_records_2_animated_tiles_0_ADDRESS 0x068446u
#define area_records_2_animated_tiles_1_ADDRESS 0x068448u
#define area_records_3_animated_tiles_0_ADDRESS 0x06844Au
#define area_records_3_animated_tiles_1_ADDRESS 0x06844Cu
#define area_records_4_animated_tiles_0_ADDRESS 0x06844Eu
#define area_records_4_animated_tiles_1_ADDRESS 0x0684E8u
#define area_records_5_animated_tiles_0_ADDRESS 0x0684EAu
#define area_records_5_animated_tiles_1_ADDRESS 0x0684FCu
#define area_records_6_animated_tiles_0_ADDRESS 0x0684FEu
#define area_records_6_animated_tiles_1_ADDRESS 0x068988u
#define area_records_7_animated_tiles_0_ADDRESS 0x06898Au
#define area_records_7_animated_tiles_1_ADDRESS 0x06898Cu
#define animated_tile_batches_ADDRESS 0x068996u
#define animated_tile_scripts_ADDRESS 0x068BE4u
#define area_records_ADDRESS 0x06917Au
#define area_records_0_ADDRESS 0x06919Au
#define area_records_1_ADDRESS 0x06920Cu
#define area_records_2_ADDRESS 0x06927Eu
#define area_records_3_ADDRESS 0x0692F0u
#define area_records_4_ADDRESS 0x069362u
#define area_records_5_ADDRESS 0x0693D4u
#define area_records_6_ADDRESS 0x069446u
#define area_records_7_ADDRESS 0x0694B8u
#define area_records_0_scroll_steps_0_ADDRESS 0x06952Au
#define area_records_0_scroll_steps_1_ADDRESS 0x06953Au
#define area_records_1_scroll_steps_0_ADDRESS 0x06954Au
#define area_records_1_scroll_steps_1_ADDRESS 0x0695AEu
#define area_records_2_scroll_steps_0_ADDRESS 0x0695DAu
#define area_records_2_scroll_steps_1_ADDRESS 0x0695EAu
#define area_records_3_scroll_steps_0_ADDRESS 0x0695FAu
#define area_records_3_scroll_steps_1_ADDRESS 0x0695FCu
#define area_records_4_scroll_steps_0_ADDRESS 0x0695FEu
#define area_records_4_scroll_steps_1_ADDRESS 0x06960Eu
#define area_records_5_scroll_steps_0_ADDRESS 0x069610u
#define area_records_5_scroll_steps_1_ADDRESS 0x06977Eu
#define area_records_6_scroll_steps_0_ADDRESS 0x06987Cu
#define area_records_6_scroll_steps_1_ADDRESS 0x06989Au
#define area_records_7_scroll_steps_0_ADDRESS 0x06989Cu
#define area_records_7_scroll_steps_1_ADDRESS 0x0699FCu
#define picture_script_069b32_ADDRESS 0x069B32u
#define picture_script_069b36_ADDRESS 0x069B36u
#define picture_header_069b4a_ADDRESS 0x069B4Au
#define picture_indexes_069b58_ADDRESS 0x069B58u
#define picture_header_069b68_ADDRESS 0x069B68u
#define picture_indexes_069b76_ADDRESS 0x069B76u
#define picture_header_069b86_ADDRESS 0x069B86u
#define picture_indexes_069b94_ADDRESS 0x069B94u
#define picture_header_069ba4_ADDRESS 0x069BA4u
#define picture_indexes_069bb2_ADDRESS 0x069BB2u
#define object_list_069bc2_ADDRESS 0x069BC2u
#define object_list_069d8c_ADDRESS 0x069D8Cu
#define object_list_069da6_ADDRESS 0x069DA6u
#define object_list_069dc0_ADDRESS 0x069DC0u
#define object_list_069dda_ADDRESS 0x069DDAu
#define object_list_069df4_ADDRESS 0x069DF4u
#define object_script_069dfe_ADDRESS 0x069DFEu
#define object_script_069e58_ADDRESS 0x069E58u
#define object_script_069e9e_ADDRESS 0x069E9Eu
#define object_script_069f14_ADDRESS 0x069F14u
#define object_script_069f52_ADDRESS 0x069F52u
#define object_script_069fcc_ADDRESS 0x069FCCu
#define object_script_06a022_ADDRESS 0x06A022u
#define object_script_06a080_ADDRESS 0x06A080u
#define object_script_06a12a_ADDRESS 0x06A12Au
#define object_script_06a1d4_ADDRESS 0x06A1D4u
#define object_script_06a27e_ADDRESS 0x06A27Eu
#define object_script_06a328_ADDRESS 0x06A328u
#define object_script_06a3d2_ADDRESS 0x06A3D2u
#define object_script_06a47c_ADDRESS 0x06A47Cu
#define object_script_06a526_ADDRESS 0x06A526u
#define object_script_06a5d0_ADDRESS 0x06A5D0u
#define object_script_06a67a_ADDRESS 0x06A67Au
#define object_script_06a724_ADDRESS 0x06A724u
#define object_script_06a7ce_ADDRESS 0x06A7CEu
#define object_script_06a878_ADDRESS 0x06A878u
#define object_script_06a922_ADDRESS 0x06A922u
#define object_script_06a9cc_ADDRESS 0x06A9CCu
#define object_script_06aa76_ADDRESS 0x06AA76u
#define object_script_06ab20_ADDRESS 0x06AB20u
#define object_script_06abca_ADDRESS 0x06ABCAu
#define object_script_06ac74_ADDRESS 0x06AC74u
#define object_script_06ac7a_ADDRESS 0x06AC7Au
#define object_script_06ac80_ADDRESS 0x06AC80u
#define object_script_06ac9e_ADDRESS 0x06AC9Eu
#define object_script_06acbc_ADDRESS 0x06ACBCu
#define object_script_06acda_ADDRESS 0x06ACDAu
#define object_script_06ace0_ADDRESS 0x06ACE0u
#define text_command_list_region_variant_ADDRESS 0x06AD26u
#define text_command_list_default_ADDRESS 0x06AD78u
#define object_frames_06afc0_ADDRESS 0x06AFC0u
#define object_script_06be30_ADDRESS 0x06BE30u
#define object_script_06beda_ADDRESS 0x06BEDAu
#define object_script_06bf84_ADDRESS 0x06BF84u
#define object_script_06c02e_ADDRESS 0x06C02Eu
#define object_script_06c0d8_ADDRESS 0x06C0D8u
#define object_script_06c182_ADDRESS 0x06C182u
#define object_script_06c22c_ADDRESS 0x06C22Cu
#define object_script_06c2d6_ADDRESS 0x06C2D6u
#define object_script_06c380_ADDRESS 0x06C380u
#define object_script_06c42a_ADDRESS 0x06C42Au
#define object_script_06c4d4_ADDRESS 0x06C4D4u
#define object_script_06c57e_ADDRESS 0x06C57Eu
#define object_script_06c628_ADDRESS 0x06C628u
#define object_script_06c6d2_ADDRESS 0x06C6D2u
#define object_script_06c77c_ADDRESS 0x06C77Cu
#define object_script_06c826_ADDRESS 0x06C826u
#define object_script_06c8d0_ADDRESS 0x06C8D0u
#define object_script_06c97a_ADDRESS 0x06C97Au
#define object_script_06ca24_ADDRESS 0x06CA24u
#define object_script_06cace_ADDRESS 0x06CACEu
#define object_script_06cb78_ADDRESS 0x06CB78u
#define object_script_06cc22_ADDRESS 0x06CC22u
#define object_script_06cccc_ADDRESS 0x06CCCCu
#define object_script_06cd76_ADDRESS 0x06CD76u
#define object_script_06ce20_ADDRESS 0x06CE20u
#define object_script_06ceca_ADDRESS 0x06CECAu
#define object_script_06cf14_ADDRESS 0x06CF14u
#define object_script_06cf5e_ADDRESS 0x06CF5Eu
#define object_script_06cfa8_ADDRESS 0x06CFA8u
#define palette_record_06cff2_ADDRESS 0x06CFF2u
#define palette_list_06d000_ADDRESS 0x06D000u
#define palette_list_06d020_ADDRESS 0x06D020u
#define palette_list_06d040_ADDRESS 0x06D040u
#define palettes_06d0c0_ADDRESS 0x06D0C0u
#define palettes_06d0e0_ADDRESS 0x06D0E0u
#define palettes_06d100_ADDRESS 0x06D100u
#define palettes_06d120_ADDRESS 0x06D120u
#define palettes_06d140_ADDRESS 0x06D140u
#define palettes_06d160_ADDRESS 0x06D160u
#define palettes_06d180_ADDRESS 0x06D180u
#define palettes_06d1a0_ADDRESS 0x06D1A0u
#define palettes_06d1c0_ADDRESS 0x06D1C0u
#define palettes_06d1e0_ADDRESS 0x06D1E0u
#define palettes_06d200_ADDRESS 0x06D200u
#define palettes_06d220_ADDRESS 0x06D220u
#define palettes_06d240_ADDRESS 0x06D240u
#define palettes_06d260_ADDRESS 0x06D260u
#define palettes_06d280_ADDRESS 0x06D280u
#define palettes_06d2a0_ADDRESS 0x06D2A0u
#define palettes_06d2c0_ADDRESS 0x06D2C0u
#define palettes_06d2e0_ADDRESS 0x06D2E0u
#define palettes_06d300_ADDRESS 0x06D300u
#define palettes_06d320_ADDRESS 0x06D320u
#define palettes_06d340_ADDRESS 0x06D340u
#define palettes_06d360_ADDRESS 0x06D360u
#define palettes_06d380_ADDRESS 0x06D380u
#define palettes_06d3a0_ADDRESS 0x06D3A0u
#define palettes_06d3c0_ADDRESS 0x06D3C0u
#define palettes_06d3e0_ADDRESS 0x06D3E0u
#define palettes_06d400_ADDRESS 0x06D400u
#define palettes_06d420_ADDRESS 0x06D420u
#define palettes_06d440_ADDRESS 0x06D440u
#define palettes_06d460_ADDRESS 0x06D460u
#define palettes_06d480_ADDRESS 0x06D480u
#define palettes_06d4a0_ADDRESS 0x06D4A0u
#define palettes_06d4c0_ADDRESS 0x06D4C0u
#define palettes_06d4e0_ADDRESS 0x06D4E0u
#define palettes_06d500_ADDRESS 0x06D500u
#define palettes_06d520_ADDRESS 0x06D520u
#define palettes_06d540_ADDRESS 0x06D540u
#define palettes_06d560_ADDRESS 0x06D560u
#define palettes_06d580_ADDRESS 0x06D580u
#define palettes_06d5a0_ADDRESS 0x06D5A0u
#define palettes_06d5c0_ADDRESS 0x06D5C0u
#define palettes_06d5e0_ADDRESS 0x06D5E0u
#define palettes_06d600_ADDRESS 0x06D600u
#define palettes_06d620_ADDRESS 0x06D620u
#define palettes_06d640_ADDRESS 0x06D640u
#define palettes_06d660_ADDRESS 0x06D660u
#define palettes_06d680_ADDRESS 0x06D680u
#define palettes_06d6a0_ADDRESS 0x06D6A0u
#define palette_record_06d70c_ADDRESS 0x06D70Cu
#define palette_record_06d712_ADDRESS 0x06D712u
#define palette_record_06d718_ADDRESS 0x06D718u
#define palette_record_06d71e_ADDRESS 0x06D71Eu
#define palette_record_06d724_ADDRESS 0x06D724u
#define palette_record_06d72a_ADDRESS 0x06D72Au
#define palette_record_06d730_ADDRESS 0x06D730u
#define palette_record_06d736_ADDRESS 0x06D736u
#define palette_record_06d73c_ADDRESS 0x06D73Cu
#define palette_record_06d742_ADDRESS 0x06D742u
#define palette_record_06d748_ADDRESS 0x06D748u
#define palette_record_06d74e_ADDRESS 0x06D74Eu
#define palette_record_06d754_ADDRESS 0x06D754u
#define palette_record_06d75a_ADDRESS 0x06D75Au
#define palette_record_06d760_ADDRESS 0x06D760u
#define palette_record_06d766_ADDRESS 0x06D766u
#define palette_record_06d76c_ADDRESS 0x06D76Cu
#define palette_record_06d772_ADDRESS 0x06D772u
#define palette_record_06d778_ADDRESS 0x06D778u
#define palette_record_06d77e_ADDRESS 0x06D77Eu
#define palette_record_06d784_ADDRESS 0x06D784u
#define palette_record_06d78a_ADDRESS 0x06D78Au
#define palette_record_06d790_ADDRESS 0x06D790u
#define palette_record_06d796_ADDRESS 0x06D796u
#define palette_record_06d79c_ADDRESS 0x06D79Cu
#define palette_record_06d7a2_ADDRESS 0x06D7A2u
#define palette_record_06d7a8_ADDRESS 0x06D7A8u
#define palette_record_06d7ae_ADDRESS 0x06D7AEu
#define palette_record_06d7b4_ADDRESS 0x06D7B4u
#define palette_record_06d7ba_ADDRESS 0x06D7BAu
#define palette_record_06d7c0_ADDRESS 0x06D7C0u
#define palette_record_06d7c6_ADDRESS 0x06D7C6u
#define palette_record_06d7cc_ADDRESS 0x06D7CCu
#define palette_record_06d7d2_ADDRESS 0x06D7D2u
#define palette_record_06d7d8_ADDRESS 0x06D7D8u
#define palette_record_06d7de_ADDRESS 0x06D7DEu
#define palette_record_06d7e4_ADDRESS 0x06D7E4u
#define palette_record_06d7ea_ADDRESS 0x06D7EAu
#define palette_record_06d7f0_ADDRESS 0x06D7F0u
#define palette_record_06d7f6_ADDRESS 0x06D7F6u
#define palette_record_06d7fc_ADDRESS 0x06D7FCu
#define palette_record_06d802_ADDRESS 0x06D802u
#define palette_record_06d808_ADDRESS 0x06D808u
#define palette_record_06d80e_ADDRESS 0x06D80Eu
#define palette_record_06d814_ADDRESS 0x06D814u
#define palette_record_06d81a_ADDRESS 0x06D81Au
#define palette_record_06d820_ADDRESS 0x06D820u
#define palette_record_06d826_ADDRESS 0x06D826u
#define palette_record_06d82c_ADDRESS 0x06D82Cu
#define fade_06d83a_ADDRESS 0x06D83Au
#define palettes_06d85c_ADDRESS 0x06D85Cu
#define palettes_06d87c_ADDRESS 0x06D87Cu
#define palettes_06d89c_ADDRESS 0x06D89Cu
#define palettes_06d8bc_ADDRESS 0x06D8BCu
#define palettes_06d8dc_ADDRESS 0x06D8DCu
#define palette_list_06d8fc_ADDRESS 0x06D8FCu
#define palette_list_06d91c_ADDRESS 0x06D91Cu
#define palette_list_06d93c_ADDRESS 0x06D93Cu
#define palette_list_06d9bc_ADDRESS 0x06D9BCu
#define palette_list_06da3c_ADDRESS 0x06DA3Cu
#define palettes_06da5c_ADDRESS 0x06DA5Cu
#define palettes_06da7c_ADDRESS 0x06DA7Cu
#define palettes_06da9c_ADDRESS 0x06DA9Cu
#define palettes_06dabc_ADDRESS 0x06DABCu
#define palettes_06dadc_ADDRESS 0x06DADCu
#define palettes_06dafc_ADDRESS 0x06DAFCu
#define palettes_06db1c_ADDRESS 0x06DB1Cu
#define palettes_06db3c_ADDRESS 0x06DB3Cu
#define palettes_06db5c_ADDRESS 0x06DB5Cu
#define palettes_06db7c_ADDRESS 0x06DB7Cu
#define palettes_06db9c_ADDRESS 0x06DB9Cu
#define palettes_06dbbc_ADDRESS 0x06DBBCu
#define palettes_06dbdc_ADDRESS 0x06DBDCu
#define palettes_06dbfc_ADDRESS 0x06DBFCu
#define palettes_06dc1c_ADDRESS 0x06DC1Cu
#define palettes_06dc3c_ADDRESS 0x06DC3Cu
#define palettes_06dc5c_ADDRESS 0x06DC5Cu
#define palettes_06dc7c_ADDRESS 0x06DC7Cu
#define palettes_06dc9c_ADDRESS 0x06DC9Cu
#define palettes_06dcbc_ADDRESS 0x06DCBCu
#define palettes_06dcdc_ADDRESS 0x06DCDCu
#define palettes_06dcfc_ADDRESS 0x06DCFCu
#define palettes_06dd1c_ADDRESS 0x06DD1Cu
#define palettes_06dd3c_ADDRESS 0x06DD3Cu
#define unused_palette_data_06dd5c_ADDRESS 0x06DD5Cu
#define palettes_06e05c_ADDRESS 0x06E05Cu
#define palettes_06e07c_ADDRESS 0x06E07Cu
#define palettes_06e09c_ADDRESS 0x06E09Cu
#define palettes_06e0bc_ADDRESS 0x06E0BCu
#define palettes_06e0dc_ADDRESS 0x06E0DCu
#define palettes_06e0fc_ADDRESS 0x06E0FCu
#define palettes_06e11c_ADDRESS 0x06E11Cu
#define palettes_06e13c_ADDRESS 0x06E13Cu
#define palette_list_06e15c_ADDRESS 0x06E15Cu
#define palettes_06e1dc_ADDRESS 0x06E1DCu
#define palettes_06e1fc_ADDRESS 0x06E1FCu
#define palette_list_06e21c_ADDRESS 0x06E21Cu
#define palettes_06e29c_ADDRESS 0x06E29Cu
#define palette_list_06e2bc_ADDRESS 0x06E2BCu
#define palette_list_06e2dc_ADDRESS 0x06E2DCu
#define palette_list_06e2fc_ADDRESS 0x06E2FCu
#define palette_list_06e31c_ADDRESS 0x06E31Cu
#define palette_list_06e33c_ADDRESS 0x06E33Cu
#define palette_list_06e35c_ADDRESS 0x06E35Cu
#define palette_list_06e37c_ADDRESS 0x06E37Cu
#define palette_list_06e39c_ADDRESS 0x06E39Cu
#define unused_palette_data_06e3bc_ADDRESS 0x06E3BCu
#define palettes_06e4bc_ADDRESS 0x06E4BCu
#define palettes_06e4dc_ADDRESS 0x06E4DCu
#define palettes_06e4fc_ADDRESS 0x06E4FCu
#define palettes_06e51c_ADDRESS 0x06E51Cu
#define palettes_06e53c_ADDRESS 0x06E53Cu
#define palettes_06e55c_ADDRESS 0x06E55Cu
#define palettes_06e57c_ADDRESS 0x06E57Cu
#define palettes_06e59c_ADDRESS 0x06E59Cu
#define palettes_06e5bc_ADDRESS 0x06E5BCu
#define palettes_06e5dc_ADDRESS 0x06E5DCu
#define palettes_06e5fc_ADDRESS 0x06E5FCu
#define palettes_06e61c_ADDRESS 0x06E61Cu
#define palettes_06e63c_ADDRESS 0x06E63Cu
#define palettes_06e65c_ADDRESS 0x06E65Cu
#define palettes_06e67c_ADDRESS 0x06E67Cu
#define palettes_06e69c_ADDRESS 0x06E69Cu
#define palettes_06e6bc_ADDRESS 0x06E6BCu
#define palettes_06e6dc_ADDRESS 0x06E6DCu
#define palettes_06e6fc_ADDRESS 0x06E6FCu
#define palettes_06e71c_ADDRESS 0x06E71Cu
#define palettes_06e73c_ADDRESS 0x06E73Cu
#define palettes_06e75c_ADDRESS 0x06E75Cu
#define palettes_06e77c_ADDRESS 0x06E77Cu
#define palettes_06e79c_ADDRESS 0x06E79Cu
#define palettes_06e7bc_ADDRESS 0x06E7BCu
#define palettes_06e7dc_ADDRESS 0x06E7DCu
#define palettes_06e7fc_ADDRESS 0x06E7FCu
#define palettes_06e81c_ADDRESS 0x06E81Cu
#define palettes_06e83c_ADDRESS 0x06E83Cu
#define palettes_06e85c_ADDRESS 0x06E85Cu
#define palettes_06e87c_ADDRESS 0x06E87Cu
#define palettes_06e89c_ADDRESS 0x06E89Cu
#define palettes_06e8bc_ADDRESS 0x06E8BCu
#define palettes_06e8dc_ADDRESS 0x06E8DCu
#define palettes_06e8fc_ADDRESS 0x06E8FCu
#define palettes_06e91c_ADDRESS 0x06E91Cu
#define palettes_06e93c_ADDRESS 0x06E93Cu
#define palettes_06e95c_ADDRESS 0x06E95Cu
#define palettes_06e97c_ADDRESS 0x06E97Cu
#define palettes_06e99c_ADDRESS 0x06E99Cu
#define palettes_06e9bc_ADDRESS 0x06E9BCu
#define palettes_06e9dc_ADDRESS 0x06E9DCu
#define palettes_06e9fc_ADDRESS 0x06E9FCu
#define palettes_06ea1c_ADDRESS 0x06EA1Cu
#define palettes_06ea3c_ADDRESS 0x06EA3Cu
#define palettes_06ea5c_ADDRESS 0x06EA5Cu
#define palettes_06ea7c_ADDRESS 0x06EA7Cu
#define palettes_06ea9c_ADDRESS 0x06EA9Cu
#define palettes_06eabc_ADDRESS 0x06EABCu
#define palettes_06eadc_ADDRESS 0x06EADCu
#define palettes_06eafc_ADDRESS 0x06EAFCu
#define palettes_06eb1c_ADDRESS 0x06EB1Cu
#define palettes_06eb3c_ADDRESS 0x06EB3Cu
#define palettes_06eb5c_ADDRESS 0x06EB5Cu
#define palettes_06eb7c_ADDRESS 0x06EB7Cu
#define palettes_06eb9c_ADDRESS 0x06EB9Cu
#define fade_06ebbc_ADDRESS 0x06EBBCu
#define palette_list_06ebe4_ADDRESS 0x06EBE4u
#define palette_list_06ec04_ADDRESS 0x06EC04u
#define palette_list_06ec24_ADDRESS 0x06EC24u
#define palettes_06eca4_ADDRESS 0x06ECA4u
#define palettes_06ecc4_ADDRESS 0x06ECC4u
#define palettes_06ece4_ADDRESS 0x06ECE4u
#define palettes_06ed04_ADDRESS 0x06ED04u
#define palettes_06ed24_ADDRESS 0x06ED24u
#define palettes_06ed44_ADDRESS 0x06ED44u
#define palettes_06ed64_ADDRESS 0x06ED64u
#define palettes_06ed84_ADDRESS 0x06ED84u
#define palettes_06eda4_ADDRESS 0x06EDA4u
#define palettes_06edc4_ADDRESS 0x06EDC4u
#define palettes_06ede4_ADDRESS 0x06EDE4u
#define palettes_06ee04_ADDRESS 0x06EE04u
#define palettes_06ee24_ADDRESS 0x06EE24u
#define palette_list_06ee44_ADDRESS 0x06EE44u
#define fade_06ee64_ADDRESS 0x06EE64u
#define fade_06ee7a_ADDRESS 0x06EE7Au
#define fade_06eea2_ADDRESS 0x06EEA2u
#define fade_06eeca_ADDRESS 0x06EECAu
#define palettes_06eee0_ADDRESS 0x06EEE0u
#define palettes_06ef00_ADDRESS 0x06EF00u
#define palettes_06ef20_ADDRESS 0x06EF20u
#define palettes_06ef40_ADDRESS 0x06EF40u
#define palettes_06ef60_ADDRESS 0x06EF60u
#define palettes_06ef80_ADDRESS 0x06EF80u
#define palettes_06efa0_ADDRESS 0x06EFA0u
#define palettes_06efc0_ADDRESS 0x06EFC0u
#define palettes_06efe0_ADDRESS 0x06EFE0u
#define palettes_06f000_ADDRESS 0x06F000u
#define palettes_06f020_ADDRESS 0x06F020u
#define palettes_06f040_ADDRESS 0x06F040u
#define palettes_06f060_ADDRESS 0x06F060u
#define palettes_06f080_ADDRESS 0x06F080u
#define palettes_06f0a0_ADDRESS 0x06F0A0u
#define palettes_06f0c0_ADDRESS 0x06F0C0u
#define palettes_06f0e0_ADDRESS 0x06F0E0u
#define palettes_06f100_ADDRESS 0x06F100u
#define palette_record_06f120_ADDRESS 0x06F120u
#define palette_list_06f126_ADDRESS 0x06F126u
#define fade_06f1a6_ADDRESS 0x06F1A6u
#define fade_06f1c2_ADDRESS 0x06F1C2u
#define palettes_06f1de_ADDRESS 0x06F1DEu
#define palettes_06f1fe_ADDRESS 0x06F1FEu
#define palettes_06f21e_ADDRESS 0x06F21Eu
#define palettes_06f23e_ADDRESS 0x06F23Eu
#define palettes_06f25e_ADDRESS 0x06F25Eu
#define fade_06f27e_ADDRESS 0x06F27Eu
#define fade_06f294_ADDRESS 0x06F294u
#define fade_06f2aa_ADDRESS 0x06F2AAu
#define palettes_06f2c0_ADDRESS 0x06F2C0u
#define palettes_06f2e0_ADDRESS 0x06F2E0u
#define palettes_06f300_ADDRESS 0x06F300u
#define palettes_06f320_ADDRESS 0x06F320u
#define palette_list_06f340_ADDRESS 0x06F340u
#define palette_list_06f360_ADDRESS 0x06F360u
#define palette_list_06f380_ADDRESS 0x06F380u
#define palette_list_06f3a0_ADDRESS 0x06F3A0u
#define palette_list_06f3c0_ADDRESS 0x06F3C0u
#define palette_list_06f440_ADDRESS 0x06F440u
#define palette_list_06f460_ADDRESS 0x06F460u
#define palette_list_06f480_ADDRESS 0x06F480u
#define palettes_06f500_ADDRESS 0x06F500u
#define palettes_06f520_ADDRESS 0x06F520u
#define palettes_06f540_ADDRESS 0x06F540u
#define palettes_06f560_ADDRESS 0x06F560u
#define palettes_06f580_ADDRESS 0x06F580u
#define palettes_06f5a0_ADDRESS 0x06F5A0u
#define palettes_06f5c0_ADDRESS 0x06F5C0u
#define palettes_06f5e0_ADDRESS 0x06F5E0u
#define palettes_06f600_ADDRESS 0x06F600u
#define palettes_06f620_ADDRESS 0x06F620u
#define palettes_06f640_ADDRESS 0x06F640u
#define palettes_06f660_ADDRESS 0x06F660u
#define palettes_06f680_ADDRESS 0x06F680u
#define palettes_06f6a0_ADDRESS 0x06F6A0u
#define palettes_06f6c0_ADDRESS 0x06F6C0u
#define palettes_06f6e0_ADDRESS 0x06F6E0u
#define palettes_06f700_ADDRESS 0x06F700u
#define palettes_06f720_ADDRESS 0x06F720u
#define palettes_06f740_ADDRESS 0x06F740u
#define palettes_06f760_ADDRESS 0x06F760u
#define palettes_06f780_ADDRESS 0x06F780u
#define palettes_06f7a0_ADDRESS 0x06F7A0u
#define palettes_06f7c0_ADDRESS 0x06F7C0u
#define palettes_06f7e0_ADDRESS 0x06F7E0u
#define palettes_06f800_ADDRESS 0x06F800u
#define palettes_06f820_ADDRESS 0x06F820u
#define palettes_06f840_ADDRESS 0x06F840u
#define palettes_06f860_ADDRESS 0x06F860u
#define palettes_06f880_ADDRESS 0x06F880u
#define palettes_06f8a0_ADDRESS 0x06F8A0u
#define palettes_06f8c0_ADDRESS 0x06F8C0u
#define palettes_06f8e0_ADDRESS 0x06F8E0u
#define palettes_06f900_ADDRESS 0x06F900u
#define palettes_06f920_ADDRESS 0x06F920u
#define palettes_06f940_ADDRESS 0x06F940u
#define palettes_06f960_ADDRESS 0x06F960u
#define palettes_06f980_ADDRESS 0x06F980u
#define palettes_06f9a0_ADDRESS 0x06F9A0u
#define palettes_06f9c0_ADDRESS 0x06F9C0u
#define palettes_06f9e0_ADDRESS 0x06F9E0u
#define palettes_06fa00_ADDRESS 0x06FA00u
#define palettes_06fa20_ADDRESS 0x06FA20u
#define palettes_06fa40_ADDRESS 0x06FA40u
#define palettes_06fa60_ADDRESS 0x06FA60u
#define palettes_06fa80_ADDRESS 0x06FA80u
#define palettes_06faa0_ADDRESS 0x06FAA0u
#define palettes_06fac0_ADDRESS 0x06FAC0u
#define palettes_06fae0_ADDRESS 0x06FAE0u
#define palettes_06fb00_ADDRESS 0x06FB00u
#define palettes_06fb20_ADDRESS 0x06FB20u
#define palettes_06fb40_ADDRESS 0x06FB40u
#define palettes_06fb60_ADDRESS 0x06FB60u
#define palettes_06fb80_ADDRESS 0x06FB80u
#define palettes_06fba0_ADDRESS 0x06FBA0u
#define palettes_06fbc0_ADDRESS 0x06FBC0u
#define object_list_06fbe0_ADDRESS 0x06FBE0u
#define object_script_06fbea_ADDRESS 0x06FBEAu
#define object_frames_06fc08_ADDRESS 0x06FC08u
#define fade_06fc48_ADDRESS 0x06FC48u
#define palettes_06fc58_ADDRESS 0x06FC58u
#define palettes_06fc78_ADDRESS 0x06FC78u
#define picture_script_06fc98_ADDRESS 0x06FC98u
#define picture_script_06fc9c_ADDRESS 0x06FC9Cu
#define picture_script_06fcb2_ADDRESS 0x06FCB2u
#define picture_script_06fcb6_ADDRESS 0x06FCB6u
#define picture_script_06fcbc_ADDRESS 0x06FCBCu
#define picture_script_06fcc0_ADDRESS 0x06FCC0u
#define picture_script_06fcce_ADDRESS 0x06FCCEu
#define picture_script_06fcd2_ADDRESS 0x06FCD2u
#define picture_script_06fcea_ADDRESS 0x06FCEAu
#define picture_script_06fcee_ADDRESS 0x06FCEEu
#define picture_script_06fcfc_ADDRESS 0x06FCFCu
#define picture_script_06fd00_ADDRESS 0x06FD00u
#define picture_script_06fd18_ADDRESS 0x06FD18u
#define picture_script_06fd1c_ADDRESS 0x06FD1Cu
#define picture_script_06fd4e_ADDRESS 0x06FD4Eu
#define picture_script_06fd52_ADDRESS 0x06FD52u
#define picture_script_06fd84_ADDRESS 0x06FD84u
#define picture_script_06fd88_ADDRESS 0x06FD88u
#define picture_header_06fd9e_ADDRESS 0x06FD9Eu
#define picture_indexes_06fdac_ADDRESS 0x06FDACu
#define picture_indexes_06fdae_ADDRESS 0x06FDAEu
#define picture_indexes_06fdb0_ADDRESS 0x06FDB0u
#define picture_indexes_06fdb2_ADDRESS 0x06FDB2u
#define picture_indexes_06fdb4_ADDRESS 0x06FDB4u
#define picture_header_06fdb6_ADDRESS 0x06FDB6u
#define picture_indexes_06fdc4_ADDRESS 0x06FDC4u
#define picture_indexes_06fdc9_ADDRESS 0x06FDC9u
#define picture_indexes_06fdce_ADDRESS 0x06FDCEu
#define picture_indexes_06fdd3_ADDRESS 0x06FDD3u
#define picture_indexes_06fdd8_ADDRESS 0x06FDD8u
#define picture_indexes_06fddd_ADDRESS 0x06FDDDu
#define picture_header_06fde2_ADDRESS 0x06FDE2u
#define picture_indexes_06fdf0_ADDRESS 0x06FDF0u
#define picture_indexes_06fdf5_ADDRESS 0x06FDF5u
#define picture_indexes_06fdfa_ADDRESS 0x06FDFAu
#define picture_indexes_06fdff_ADDRESS 0x06FDFFu
#define picture_indexes_06fe04_ADDRESS 0x06FE04u
#define picture_indexes_06fe09_ADDRESS 0x06FE09u
#define picture_header_06fe0e_ADDRESS 0x06FE0Eu
#define picture_indexes_06fe1c_ADDRESS 0x06FE1Cu
#define picture_indexes_06fe21_ADDRESS 0x06FE21u
#define picture_indexes_06fe26_ADDRESS 0x06FE26u
#define picture_indexes_06fe2b_ADDRESS 0x06FE2Bu
#define picture_indexes_06fe30_ADDRESS 0x06FE30u
#define picture_indexes_06fe35_ADDRESS 0x06FE35u
#define picture_header_06fe3a_ADDRESS 0x06FE3Au
#define picture_indexes_06fe48_ADDRESS 0x06FE48u
#define picture_indexes_06fe4d_ADDRESS 0x06FE4Du
#define picture_indexes_06fe52_ADDRESS 0x06FE52u
#define picture_indexes_06fe57_ADDRESS 0x06FE57u
#define picture_indexes_06fe5c_ADDRESS 0x06FE5Cu
#define picture_indexes_06fe61_ADDRESS 0x06FE61u
#define picture_header_06fe66_ADDRESS 0x06FE66u
#define picture_indexes_06fe74_ADDRESS 0x06FE74u
#define picture_indexes_06fe78_ADDRESS 0x06FE78u
#define picture_indexes_06fe7c_ADDRESS 0x06FE7Cu
#define picture_indexes_06fe80_ADDRESS 0x06FE80u
#define picture_indexes_06fe84_ADDRESS 0x06FE84u
#define picture_indexes_06fe88_ADDRESS 0x06FE88u
#define picture_header_06fe8c_ADDRESS 0x06FE8Cu
#define picture_indexes_06fe9a_ADDRESS 0x06FE9Au
#define picture_indexes_06fea1_ADDRESS 0x06FEA1u
#define picture_indexes_06fea8_ADDRESS 0x06FEA8u
#define picture_indexes_06feaf_ADDRESS 0x06FEAFu
#define picture_indexes_06feb6_ADDRESS 0x06FEB6u
#define picture_indexes_06febd_ADDRESS 0x06FEBDu
#define picture_header_06fec4_ADDRESS 0x06FEC4u
#define picture_indexes_06fed2_ADDRESS 0x06FED2u
#define picture_indexes_06fedc_ADDRESS 0x06FEDCu
#define picture_indexes_06fee6_ADDRESS 0x06FEE6u
#define picture_indexes_06fef0_ADDRESS 0x06FEF0u
#define picture_indexes_06fefa_ADDRESS 0x06FEFAu
#define picture_indexes_06ff04_ADDRESS 0x06FF04u
#define picture_header_06ff0e_ADDRESS 0x06FF0Eu
#define picture_indexes_06ff1c_ADDRESS 0x06FF1Cu
#define picture_indexes_06ff26_ADDRESS 0x06FF26u
#define picture_indexes_06ff30_ADDRESS 0x06FF30u
#define picture_indexes_06ff3a_ADDRESS 0x06FF3Au
#define picture_indexes_06ff44_ADDRESS 0x06FF44u
#define picture_indexes_06ff4e_ADDRESS 0x06FF4Eu
#define picture_header_06ff58_ADDRESS 0x06FF58u
#define picture_indexes_06ff66_ADDRESS 0x06FF66u
#define picture_indexes_06ff6d_ADDRESS 0x06FF6Du
#define picture_indexes_06ff74_ADDRESS 0x06FF74u
#define picture_indexes_06ff7b_ADDRESS 0x06FF7Bu
#define picture_indexes_06ff82_ADDRESS 0x06FF82u
#define picture_indexes_06ff89_ADDRESS 0x06FF89u
#define picture_header_06ff90_ADDRESS 0x06FF90u
#define picture_indexes_06ff9e_ADDRESS 0x06FF9Eu
#define picture_indexes_06ffa6_ADDRESS 0x06FFA6u
#define picture_indexes_06ffae_ADDRESS 0x06FFAEu
#define picture_indexes_06ffb6_ADDRESS 0x06FFB6u
#define picture_header_06ffbe_ADDRESS 0x06FFBEu
#define picture_indexes_06ffcc_ADDRESS 0x06FFCCu
#define picture_indexes_06ffd3_ADDRESS 0x06FFD3u
#define picture_indexes_06ffda_ADDRESS 0x06FFDAu
#define picture_indexes_06ffe1_ADDRESS 0x06FFE1u
#define picture_header_06ffe8_ADDRESS 0x06FFE8u
#define picture_indexes_06fff6_ADDRESS 0x06FFF6u
#define picture_indexes_06fffd_ADDRESS 0x06FFFDu
#define picture_indexes_070004_ADDRESS 0x070004u
#define picture_indexes_07000b_ADDRESS 0x07000Bu
#define picture_header_070012_ADDRESS 0x070012u
#define picture_indexes_070020_ADDRESS 0x070020u
#define picture_indexes_070027_ADDRESS 0x070027u
#define picture_indexes_07002e_ADDRESS 0x07002Eu
#define picture_indexes_070035_ADDRESS 0x070035u
#define picture_indexes_07003c_ADDRESS 0x07003Cu
#define picture_indexes_070043_ADDRESS 0x070043u
#define picture_header_07004a_ADDRESS 0x07004Au
#define picture_indexes_070058_ADDRESS 0x070058u
#define picture_indexes_070062_ADDRESS 0x070062u
#define picture_indexes_07006c_ADDRESS 0x07006Cu
#define picture_indexes_070076_ADDRESS 0x070076u
#define picture_indexes_070080_ADDRESS 0x070080u
#define picture_indexes_07008a_ADDRESS 0x07008Au
#define picture_header_070094_ADDRESS 0x070094u
#define picture_indexes_0700a2_ADDRESS 0x0700A2u
#define picture_indexes_0700ac_ADDRESS 0x0700ACu
#define picture_indexes_0700b6_ADDRESS 0x0700B6u
#define picture_indexes_0700c0_ADDRESS 0x0700C0u
#define picture_indexes_0700ca_ADDRESS 0x0700CAu
#define picture_indexes_0700d4_ADDRESS 0x0700D4u
#define picture_header_0700de_ADDRESS 0x0700DEu
#define picture_indexes_0700ec_ADDRESS 0x0700ECu
#define picture_indexes_0700f3_ADDRESS 0x0700F3u
#define picture_indexes_0700fa_ADDRESS 0x0700FAu
#define picture_indexes_070101_ADDRESS 0x070101u
#define picture_indexes_070108_ADDRESS 0x070108u
#define picture_indexes_07010f_ADDRESS 0x07010Fu
#define picture_header_070116_ADDRESS 0x070116u
#define picture_indexes_070124_ADDRESS 0x070124u
#define picture_indexes_07012e_ADDRESS 0x07012Eu
#define picture_indexes_070138_ADDRESS 0x070138u
#define picture_indexes_070142_ADDRESS 0x070142u
#define picture_indexes_07014c_ADDRESS 0x07014Cu
#define picture_indexes_070156_ADDRESS 0x070156u
#define picture_header_070160_ADDRESS 0x070160u
#define picture_indexes_07016e_ADDRESS 0x07016Eu
#define picture_indexes_070177_ADDRESS 0x070177u
#define picture_indexes_070180_ADDRESS 0x070180u
#define picture_indexes_070189_ADDRESS 0x070189u
#define picture_header_070192_ADDRESS 0x070192u
#define picture_indexes_0701a0_ADDRESS 0x0701A0u
#define picture_indexes_0701a9_ADDRESS 0x0701A9u
#define picture_indexes_0701b2_ADDRESS 0x0701B2u
#define picture_indexes_0701bb_ADDRESS 0x0701BBu
#define picture_header_0701c4_ADDRESS 0x0701C4u
#define picture_indexes_0701d2_ADDRESS 0x0701D2u
#define picture_indexes_0701d9_ADDRESS 0x0701D9u
#define picture_indexes_0701e0_ADDRESS 0x0701E0u
#define picture_indexes_0701e7_ADDRESS 0x0701E7u
#define picture_header_0701ee_ADDRESS 0x0701EEu
#define picture_indexes_0701fc_ADDRESS 0x0701FCu
#define picture_indexes_070204_ADDRESS 0x070204u
#define picture_indexes_07020c_ADDRESS 0x07020Cu
#define picture_indexes_070214_ADDRESS 0x070214u
#define picture_header_07021c_ADDRESS 0x07021Cu
#define picture_indexes_07022a_ADDRESS 0x07022Au
#define picture_indexes_070232_ADDRESS 0x070232u
#define picture_indexes_07023a_ADDRESS 0x07023Au
#define picture_indexes_070242_ADDRESS 0x070242u
#define picture_header_07024a_ADDRESS 0x07024Au
#define picture_indexes_070258_ADDRESS 0x070258u
#define picture_indexes_07025d_ADDRESS 0x07025Du
#define picture_indexes_070262_ADDRESS 0x070262u
#define picture_indexes_070267_ADDRESS 0x070267u
#define picture_header_07026c_ADDRESS 0x07026Cu
#define picture_indexes_07027a_ADDRESS 0x07027Au
#define picture_indexes_070284_ADDRESS 0x070284u
#define picture_indexes_07028e_ADDRESS 0x07028Eu
#define picture_indexes_070298_ADDRESS 0x070298u
#define picture_indexes_0702a2_ADDRESS 0x0702A2u
#define picture_header_0702ac_ADDRESS 0x0702ACu
#define picture_indexes_0702ba_ADDRESS 0x0702BAu
#define picture_indexes_0702bd_ADDRESS 0x0702BDu
#define picture_indexes_0702c0_ADDRESS 0x0702C0u
#define unused_picture_data_0702c3_ADDRESS 0x0702C3u
#define picture_header_0702c4_ADDRESS 0x0702C4u
#define picture_indexes_0702d2_ADDRESS 0x0702D2u
#define picture_indexes_0702dc_ADDRESS 0x0702DCu
#define picture_indexes_0702e6_ADDRESS 0x0702E6u
#define picture_indexes_0702f0_ADDRESS 0x0702F0u
#define picture_indexes_0702fa_ADDRESS 0x0702FAu
#define picture_header_070304_ADDRESS 0x070304u
#define picture_indexes_070312_ADDRESS 0x070312u
#define picture_indexes_07031c_ADDRESS 0x07031Cu
#define picture_indexes_070326_ADDRESS 0x070326u
#define picture_indexes_070330_ADDRESS 0x070330u
#define picture_indexes_07033a_ADDRESS 0x07033Au
#define picture_indexes_070344_ADDRESS 0x070344u
#define picture_header_07034e_ADDRESS 0x07034Eu
#define picture_indexes_07035c_ADDRESS 0x07035Cu
#define unused_picture_data_07035f_ADDRESS 0x07035Fu
#define picture_header_070360_ADDRESS 0x070360u
#define picture_indexes_07036e_ADDRESS 0x07036Eu
#define unused_picture_data_070371_ADDRESS 0x070371u
#define picture_header_070372_ADDRESS 0x070372u
#define picture_indexes_070380_ADDRESS 0x070380u
#define picture_indexes_070383_ADDRESS 0x070383u
#define picture_indexes_070386_ADDRESS 0x070386u
#define unused_picture_data_070389_ADDRESS 0x070389u
#define picture_header_07038a_ADDRESS 0x07038Au
#define picture_indexes_070398_ADDRESS 0x070398u
#define picture_indexes_07039b_ADDRESS 0x07039Bu
#define scroll_list_07039e_ADDRESS 0x07039Eu
#define picture_header_0703a2_ADDRESS 0x0703A2u
#define scroll_list_0703b6_ADDRESS 0x0703B6u
#define picture_header_0703ba_ADDRESS 0x0703BAu
#define scroll_list_0703ce_ADDRESS 0x0703CEu
#define picture_header_0703d2_ADDRESS 0x0703D2u
#define scroll_list_0703e6_ADDRESS 0x0703E6u
#define scroll_list_0703ea_ADDRESS 0x0703EAu
#define picture_header_0703ee_ADDRESS 0x0703EEu
#define scroll_list_070402_ADDRESS 0x070402u
#define picture_header_070406_ADDRESS 0x070406u
#define scroll_list_07041a_ADDRESS 0x07041Au
#define picture_header_07041e_ADDRESS 0x07041Eu
#define scroll_list_070432_ADDRESS 0x070432u
#define boss_intro_layer_a_scroll_list_ADDRESS 0x070436u
#define picture_header_07043a_ADDRESS 0x07043Au
#define scroll_list_07044e_ADDRESS 0x07044Eu
#define picture_header_070452_ADDRESS 0x070452u
#define scroll_list_070466_ADDRESS 0x070466u
#define picture_header_07046a_ADDRESS 0x07046Au
#define scroll_list_07047e_ADDRESS 0x07047Eu
#define picture_header_070482_ADDRESS 0x070482u
#define scroll_list_070496_ADDRESS 0x070496u
#define picture_header_07049a_ADDRESS 0x07049Au
#define scroll_list_0704ae_ADDRESS 0x0704AEu
#define picture_header_0704b2_ADDRESS 0x0704B2u
#define scroll_list_0704c6_ADDRESS 0x0704C6u
#define picture_header_0704ca_ADDRESS 0x0704CAu
#define scroll_list_0704de_ADDRESS 0x0704DEu
#define picture_header_0704e2_ADDRESS 0x0704E2u
#define scroll_list_0704f6_ADDRESS 0x0704F6u
#define picture_header_0704fa_ADDRESS 0x0704FAu
#define scroll_list_07050e_ADDRESS 0x07050Eu
#define picture_header_070512_ADDRESS 0x070512u
#define scroll_list_070526_ADDRESS 0x070526u
#define picture_header_07052a_ADDRESS 0x07052Au
#define scroll_list_07053e_ADDRESS 0x07053Eu
#define picture_header_070542_ADDRESS 0x070542u
#define scroll_list_070556_ADDRESS 0x070556u
#define picture_header_07055a_ADDRESS 0x07055Au
#define scroll_list_07056e_ADDRESS 0x07056Eu
#define picture_header_070572_ADDRESS 0x070572u
#define scroll_list_070586_ADDRESS 0x070586u
#define picture_header_07058a_ADDRESS 0x07058Au
#define scroll_list_07059e_ADDRESS 0x07059Eu
#define picture_header_0705a2_ADDRESS 0x0705A2u
#define scroll_list_0705b6_ADDRESS 0x0705B6u
#define picture_header_0705ba_ADDRESS 0x0705BAu
#define scroll_list_0705ce_ADDRESS 0x0705CEu
#define picture_header_0705d2_ADDRESS 0x0705D2u
#define scroll_list_0705e6_ADDRESS 0x0705E6u
#define picture_header_0705ea_ADDRESS 0x0705EAu
#define scroll_list_0705fe_ADDRESS 0x0705FEu
#define picture_header_070602_ADDRESS 0x070602u
#define scroll_list_070616_ADDRESS 0x070616u
#define picture_header_07061a_ADDRESS 0x07061Au
#define scroll_list_07062e_ADDRESS 0x07062Eu
#define picture_header_070632_ADDRESS 0x070632u
#define scroll_list_070646_ADDRESS 0x070646u
#define picture_header_07064a_ADDRESS 0x07064Au
#define scroll_list_07065e_ADDRESS 0x07065Eu
#define picture_header_070662_ADDRESS 0x070662u
#define scroll_list_070676_ADDRESS 0x070676u
#define picture_header_07067a_ADDRESS 0x07067Au
#define scroll_list_07068e_ADDRESS 0x07068Eu
#define picture_header_070692_ADDRESS 0x070692u
#define scroll_list_0706a6_ADDRESS 0x0706A6u
#define picture_header_0706aa_ADDRESS 0x0706AAu
#define scroll_list_0706be_ADDRESS 0x0706BEu
#define picture_header_0706c2_ADDRESS 0x0706C2u
#define scroll_list_0706d6_ADDRESS 0x0706D6u
#define picture_header_0706da_ADDRESS 0x0706DAu
#define scroll_list_0706ee_ADDRESS 0x0706EEu
#define picture_header_0706f2_ADDRESS 0x0706F2u
#define scroll_list_070706_ADDRESS 0x070706u
#define picture_header_07070a_ADDRESS 0x07070Au
#define scroll_list_07071e_ADDRESS 0x07071Eu
#define picture_header_070722_ADDRESS 0x070722u
#define scroll_list_070736_ADDRESS 0x070736u
#define picture_header_07073a_ADDRESS 0x07073Au
#define scroll_list_07074e_ADDRESS 0x07074Eu
#define picture_header_070752_ADDRESS 0x070752u
#define scroll_list_070766_ADDRESS 0x070766u
#define picture_header_07076a_ADDRESS 0x07076Au
#define scroll_list_07077e_ADDRESS 0x07077Eu
#define picture_header_070782_ADDRESS 0x070782u
#define scroll_list_070796_ADDRESS 0x070796u
#define picture_header_07079a_ADDRESS 0x07079Au
#define scroll_list_0707ae_ADDRESS 0x0707AEu
#define picture_header_0707b2_ADDRESS 0x0707B2u
#define scroll_list_0707c6_ADDRESS 0x0707C6u
#define picture_indexes_0707ca_ADDRESS 0x0707CAu
#define scroll_list_0707da_ADDRESS 0x0707DAu
#define picture_header_0707de_ADDRESS 0x0707DEu
#define scroll_list_0707f2_ADDRESS 0x0707F2u
#define picture_header_0707f6_ADDRESS 0x0707F6u
#define scroll_list_07080a_ADDRESS 0x07080Au
#define picture_header_07080e_ADDRESS 0x07080Eu
#define scroll_list_070822_ADDRESS 0x070822u
#define picture_header_070826_ADDRESS 0x070826u
#define scroll_list_07083a_ADDRESS 0x07083Au
#define picture_header_07083e_ADDRESS 0x07083Eu
#define scroll_list_070852_ADDRESS 0x070852u
#define picture_header_070856_ADDRESS 0x070856u
#define scroll_list_07086a_ADDRESS 0x07086Au
#define object_frames_07086e_ADDRESS 0x07086Eu
#define object_list_070bde_ADDRESS 0x070BDEu
#define object_list_070bf0_ADDRESS 0x070BF0u
#define object_list_070c12_ADDRESS 0x070C12u
#define object_list_070c3c_ADDRESS 0x070C3Cu
#define object_list_070c4e_ADDRESS 0x070C4Eu
#define object_list_070cc0_ADDRESS 0x070CC0u
#define object_list_070ce2_ADDRESS 0x070CE2u
#define object_script_070d44_ADDRESS 0x070D44u
#define object_script_070d4a_ADDRESS 0x070D4Au
#define object_script_070d50_ADDRESS 0x070D50u
#define object_script_070d56_ADDRESS 0x070D56u
#define object_script_070d5c_ADDRESS 0x070D5Cu
#define object_script_070d62_ADDRESS 0x070D62u
#define object_script_070d68_ADDRESS 0x070D68u
#define object_script_070d6e_ADDRESS 0x070D6Eu
#define object_script_070d74_ADDRESS 0x070D74u
#define object_script_070d84_ADDRESS 0x070D84u
#define object_script_070d8e_ADDRESS 0x070D8Eu
#define object_script_070da0_ADDRESS 0x070DA0u
#define object_script_070db2_ADDRESS 0x070DB2u
#define object_script_070dc4_ADDRESS 0x070DC4u
#define object_script_070dd6_ADDRESS 0x070DD6u
#define object_script_070de8_ADDRESS 0x070DE8u
#define object_script_070dfa_ADDRESS 0x070DFAu
#define object_script_070e0c_ADDRESS 0x070E0Cu
#define object_script_070e28_ADDRESS 0x070E28u
#define object_script_070e42_ADDRESS 0x070E42u
#define object_script_070e5c_ADDRESS 0x070E5Cu
#define object_script_070e76_ADDRESS 0x070E76u
#define object_script_070e9c_ADDRESS 0x070E9Cu
#define object_script_070ec2_ADDRESS 0x070EC2u
#define object_script_070ee2_ADDRESS 0x070EE2u
#define object_script_070f00_ADDRESS 0x070F00u
#define object_script_070f1e_ADDRESS 0x070F1Eu
#define object_script_070f64_ADDRESS 0x070F64u
#define object_script_070f7c_ADDRESS 0x070F7Cu
#define object_script_070f92_ADDRESS 0x070F92u
#define object_script_070fac_ADDRESS 0x070FACu
#define object_script_070fca_ADDRESS 0x070FCAu
#define object_script_070fdc_ADDRESS 0x070FDCu
#define steve_name_text_ADDRESS 0x071072u
#define unused_text_data_07107d_ADDRESS 0x07107Du
#define billy_name_text_ADDRESS 0x07107Eu
#define unused_text_data_071089_ADDRESS 0x071089u
#define bob_name_text_ADDRESS 0x07108Au
#define unused_text_data_071093_ADDRESS 0x071093u
#define cormano_name_text_ADDRESS 0x071094u
#define fill_0710a1_ADDRESS 0x0710A1u
#define picture_script_0710a2_ADDRESS 0x0710A2u
#define picture_script_0710a6_ADDRESS 0x0710A6u
#define picture_header_07114c_ADDRESS 0x07114Cu
#define picture_indexes_07115a_ADDRESS 0x07115Au
#define picture_indexes_071164_ADDRESS 0x071164u
#define picture_indexes_07116e_ADDRESS 0x07116Eu
#define picture_indexes_071178_ADDRESS 0x071178u
#define picture_indexes_071182_ADDRESS 0x071182u
#define picture_indexes_07118c_ADDRESS 0x07118Cu
#define picture_indexes_071196_ADDRESS 0x071196u
#define picture_header_0711a0_ADDRESS 0x0711A0u
#define picture_indexes_0711ae_ADDRESS 0x0711AEu
#define picture_indexes_0711b8_ADDRESS 0x0711B8u
#define picture_indexes_0711c2_ADDRESS 0x0711C2u
#define picture_indexes_0711cc_ADDRESS 0x0711CCu
#define picture_indexes_0711d6_ADDRESS 0x0711D6u
#define picture_indexes_0711e0_ADDRESS 0x0711E0u
#define picture_indexes_0711ea_ADDRESS 0x0711EAu
#define picture_header_0711f4_ADDRESS 0x0711F4u
#define picture_indexes_071202_ADDRESS 0x071202u
#define picture_indexes_07120c_ADDRESS 0x07120Cu
#define picture_indexes_071216_ADDRESS 0x071216u
#define picture_indexes_071220_ADDRESS 0x071220u
#define picture_indexes_07122a_ADDRESS 0x07122Au
#define picture_indexes_071234_ADDRESS 0x071234u
#define picture_indexes_07123e_ADDRESS 0x07123Eu
#define picture_header_071248_ADDRESS 0x071248u
#define picture_indexes_071256_ADDRESS 0x071256u
#define picture_indexes_071260_ADDRESS 0x071260u
#define picture_indexes_07126a_ADDRESS 0x07126Au
#define picture_indexes_071274_ADDRESS 0x071274u
#define picture_indexes_07127e_ADDRESS 0x07127Eu
#define picture_indexes_071288_ADDRESS 0x071288u
#define picture_indexes_071292_ADDRESS 0x071292u
#define picture_header_07129c_ADDRESS 0x07129Cu
#define picture_indexes_0712aa_ADDRESS 0x0712AAu
#define picture_indexes_0712b4_ADDRESS 0x0712B4u
#define picture_indexes_0712be_ADDRESS 0x0712BEu
#define picture_indexes_0712c8_ADDRESS 0x0712C8u
#define picture_indexes_0712d2_ADDRESS 0x0712D2u
#define picture_indexes_0712dc_ADDRESS 0x0712DCu
#define picture_indexes_0712e6_ADDRESS 0x0712E6u
#define picture_header_0712f0_ADDRESS 0x0712F0u
#define picture_indexes_0712fe_ADDRESS 0x0712FEu
#define picture_indexes_071308_ADDRESS 0x071308u
#define picture_indexes_071312_ADDRESS 0x071312u
#define picture_indexes_07131c_ADDRESS 0x07131Cu
#define picture_indexes_071326_ADDRESS 0x071326u
#define picture_indexes_071330_ADDRESS 0x071330u
#define picture_indexes_07133a_ADDRESS 0x07133Au
#define picture_header_071344_ADDRESS 0x071344u
#define picture_indexes_071352_ADDRESS 0x071352u
#define picture_indexes_07135c_ADDRESS 0x07135Cu
#define picture_indexes_071366_ADDRESS 0x071366u
#define picture_indexes_071370_ADDRESS 0x071370u
#define picture_indexes_07137a_ADDRESS 0x07137Au
#define picture_indexes_071384_ADDRESS 0x071384u
#define picture_indexes_07138e_ADDRESS 0x07138Eu
#define picture_header_071398_ADDRESS 0x071398u
#define picture_indexes_0713a6_ADDRESS 0x0713A6u
#define picture_indexes_0713b0_ADDRESS 0x0713B0u
#define picture_indexes_0713ba_ADDRESS 0x0713BAu
#define picture_indexes_0713c4_ADDRESS 0x0713C4u
#define picture_indexes_0713ce_ADDRESS 0x0713CEu
#define picture_indexes_0713d8_ADDRESS 0x0713D8u
#define picture_indexes_0713e2_ADDRESS 0x0713E2u
#define picture_header_0713ec_ADDRESS 0x0713ECu
#define picture_indexes_0713fa_ADDRESS 0x0713FAu
#define picture_indexes_071404_ADDRESS 0x071404u
#define picture_indexes_07140e_ADDRESS 0x07140Eu
#define picture_indexes_071418_ADDRESS 0x071418u
#define picture_indexes_071422_ADDRESS 0x071422u
#define picture_indexes_07142c_ADDRESS 0x07142Cu
#define picture_indexes_071436_ADDRESS 0x071436u
#define picture_header_071440_ADDRESS 0x071440u
#define picture_indexes_07144e_ADDRESS 0x07144Eu
#define picture_indexes_071458_ADDRESS 0x071458u
#define picture_indexes_071462_ADDRESS 0x071462u
#define picture_indexes_07146c_ADDRESS 0x07146Cu
#define picture_indexes_071476_ADDRESS 0x071476u
#define picture_indexes_071480_ADDRESS 0x071480u
#define picture_indexes_07148a_ADDRESS 0x07148Au
#define picture_header_071494_ADDRESS 0x071494u
#define picture_indexes_0714a2_ADDRESS 0x0714A2u
#define picture_indexes_0714ac_ADDRESS 0x0714ACu
#define picture_indexes_0714b6_ADDRESS 0x0714B6u
#define picture_indexes_0714c0_ADDRESS 0x0714C0u
#define picture_indexes_0714ca_ADDRESS 0x0714CAu
#define picture_indexes_0714d4_ADDRESS 0x0714D4u
#define picture_indexes_0714de_ADDRESS 0x0714DEu
#define picture_header_0714e8_ADDRESS 0x0714E8u
#define picture_indexes_0714f6_ADDRESS 0x0714F6u
#define picture_indexes_071500_ADDRESS 0x071500u
#define picture_indexes_07150a_ADDRESS 0x07150Au
#define picture_indexes_071514_ADDRESS 0x071514u
#define picture_indexes_07151e_ADDRESS 0x07151Eu
#define picture_indexes_071528_ADDRESS 0x071528u
#define picture_indexes_071532_ADDRESS 0x071532u
#define picture_header_07153c_ADDRESS 0x07153Cu
#define picture_indexes_07154a_ADDRESS 0x07154Au
#define picture_indexes_071554_ADDRESS 0x071554u
#define picture_indexes_07155e_ADDRESS 0x07155Eu
#define picture_indexes_071568_ADDRESS 0x071568u
#define picture_indexes_071572_ADDRESS 0x071572u
#define picture_indexes_07157c_ADDRESS 0x07157Cu
#define picture_indexes_071586_ADDRESS 0x071586u
#define picture_header_071590_ADDRESS 0x071590u
#define picture_indexes_07159e_ADDRESS 0x07159Eu
#define picture_indexes_0715a8_ADDRESS 0x0715A8u
#define picture_indexes_0715b2_ADDRESS 0x0715B2u
#define picture_indexes_0715bc_ADDRESS 0x0715BCu
#define picture_indexes_0715c6_ADDRESS 0x0715C6u
#define picture_indexes_0715d0_ADDRESS 0x0715D0u
#define picture_indexes_0715da_ADDRESS 0x0715DAu
#define picture_header_0715e4_ADDRESS 0x0715E4u
#define picture_indexes_0715f2_ADDRESS 0x0715F2u
#define picture_indexes_0715fc_ADDRESS 0x0715FCu
#define picture_indexes_071606_ADDRESS 0x071606u
#define picture_indexes_071610_ADDRESS 0x071610u
#define picture_indexes_07161a_ADDRESS 0x07161Au
#define picture_indexes_071624_ADDRESS 0x071624u
#define picture_indexes_07162e_ADDRESS 0x07162Eu
#define picture_header_071638_ADDRESS 0x071638u
#define picture_indexes_071646_ADDRESS 0x071646u
#define picture_indexes_071650_ADDRESS 0x071650u
#define picture_indexes_07165a_ADDRESS 0x07165Au
#define picture_indexes_071664_ADDRESS 0x071664u
#define picture_indexes_07166e_ADDRESS 0x07166Eu
#define picture_indexes_071678_ADDRESS 0x071678u
#define picture_indexes_071682_ADDRESS 0x071682u
#define picture_header_07168c_ADDRESS 0x07168Cu
#define picture_indexes_07169a_ADDRESS 0x07169Au
#define picture_indexes_0716a4_ADDRESS 0x0716A4u
#define picture_indexes_0716ae_ADDRESS 0x0716AEu
#define picture_indexes_0716b8_ADDRESS 0x0716B8u
#define picture_indexes_0716c2_ADDRESS 0x0716C2u
#define picture_indexes_0716cc_ADDRESS 0x0716CCu
#define picture_indexes_0716d6_ADDRESS 0x0716D6u
#define picture_header_0716e0_ADDRESS 0x0716E0u
#define picture_indexes_0716ee_ADDRESS 0x0716EEu
#define picture_indexes_0716f8_ADDRESS 0x0716F8u
#define picture_indexes_071702_ADDRESS 0x071702u
#define picture_indexes_07170c_ADDRESS 0x07170Cu
#define picture_indexes_071716_ADDRESS 0x071716u
#define picture_indexes_071720_ADDRESS 0x071720u
#define picture_indexes_07172a_ADDRESS 0x07172Au
#define picture_header_071734_ADDRESS 0x071734u
#define picture_indexes_071742_ADDRESS 0x071742u
#define picture_indexes_07174c_ADDRESS 0x07174Cu
#define picture_indexes_071756_ADDRESS 0x071756u
#define picture_indexes_071760_ADDRESS 0x071760u
#define picture_indexes_07176a_ADDRESS 0x07176Au
#define picture_indexes_071774_ADDRESS 0x071774u
#define picture_indexes_07177e_ADDRESS 0x07177Eu
#define picture_header_071788_ADDRESS 0x071788u
#define picture_indexes_071796_ADDRESS 0x071796u
#define picture_indexes_0717a0_ADDRESS 0x0717A0u
#define picture_indexes_0717aa_ADDRESS 0x0717AAu
#define picture_indexes_0717b4_ADDRESS 0x0717B4u
#define picture_indexes_0717be_ADDRESS 0x0717BEu
#define picture_indexes_0717c8_ADDRESS 0x0717C8u
#define picture_indexes_0717d2_ADDRESS 0x0717D2u
#define picture_header_0717dc_ADDRESS 0x0717DCu
#define picture_indexes_0717ea_ADDRESS 0x0717EAu
#define picture_indexes_0717f4_ADDRESS 0x0717F4u
#define picture_indexes_0717fe_ADDRESS 0x0717FEu
#define picture_indexes_071808_ADDRESS 0x071808u
#define picture_indexes_071812_ADDRESS 0x071812u
#define picture_indexes_07181c_ADDRESS 0x07181Cu
#define picture_indexes_071826_ADDRESS 0x071826u
#define picture_header_071830_ADDRESS 0x071830u
#define picture_indexes_07183e_ADDRESS 0x07183Eu
#define picture_indexes_071848_ADDRESS 0x071848u
#define picture_indexes_071852_ADDRESS 0x071852u
#define picture_indexes_07185c_ADDRESS 0x07185Cu
#define picture_indexes_071866_ADDRESS 0x071866u
#define picture_indexes_071870_ADDRESS 0x071870u
#define picture_indexes_07187a_ADDRESS 0x07187Au
#define picture_header_071884_ADDRESS 0x071884u
#define picture_indexes_071892_ADDRESS 0x071892u
#define picture_indexes_07189c_ADDRESS 0x07189Cu
#define picture_indexes_0718a6_ADDRESS 0x0718A6u
#define picture_indexes_0718b0_ADDRESS 0x0718B0u
#define picture_indexes_0718ba_ADDRESS 0x0718BAu
#define picture_indexes_0718c4_ADDRESS 0x0718C4u
#define picture_indexes_0718ce_ADDRESS 0x0718CEu
#define picture_header_0718d8_ADDRESS 0x0718D8u
#define picture_indexes_0718e6_ADDRESS 0x0718E6u
#define picture_indexes_0718f0_ADDRESS 0x0718F0u
#define picture_indexes_0718fa_ADDRESS 0x0718FAu
#define picture_indexes_071904_ADDRESS 0x071904u
#define picture_indexes_07190e_ADDRESS 0x07190Eu
#define picture_indexes_071918_ADDRESS 0x071918u
#define picture_indexes_071922_ADDRESS 0x071922u
#define picture_header_07192c_ADDRESS 0x07192Cu
#define picture_indexes_07193a_ADDRESS 0x07193Au
#define picture_indexes_071944_ADDRESS 0x071944u
#define picture_indexes_07194e_ADDRESS 0x07194Eu
#define picture_indexes_071958_ADDRESS 0x071958u
#define picture_indexes_071962_ADDRESS 0x071962u
#define picture_indexes_07196c_ADDRESS 0x07196Cu
#define picture_indexes_071976_ADDRESS 0x071976u
#define picture_header_071980_ADDRESS 0x071980u
#define picture_indexes_07198e_ADDRESS 0x07198Eu
#define picture_indexes_071998_ADDRESS 0x071998u
#define picture_indexes_0719a2_ADDRESS 0x0719A2u
#define picture_indexes_0719ac_ADDRESS 0x0719ACu
#define picture_indexes_0719b6_ADDRESS 0x0719B6u
#define picture_indexes_0719c0_ADDRESS 0x0719C0u
#define picture_indexes_0719ca_ADDRESS 0x0719CAu
#define picture_header_0719d4_ADDRESS 0x0719D4u
#define picture_indexes_0719e2_ADDRESS 0x0719E2u
#define picture_indexes_0719ec_ADDRESS 0x0719ECu
#define picture_indexes_0719f6_ADDRESS 0x0719F6u
#define picture_indexes_071a00_ADDRESS 0x071A00u
#define picture_indexes_071a0a_ADDRESS 0x071A0Au
#define picture_indexes_071a14_ADDRESS 0x071A14u
#define picture_indexes_071a1e_ADDRESS 0x071A1Eu
#define picture_header_071a28_ADDRESS 0x071A28u
#define picture_indexes_071a36_ADDRESS 0x071A36u
#define picture_indexes_071a40_ADDRESS 0x071A40u
#define picture_indexes_071a4a_ADDRESS 0x071A4Au
#define picture_indexes_071a54_ADDRESS 0x071A54u
#define picture_indexes_071a5e_ADDRESS 0x071A5Eu
#define picture_indexes_071a68_ADDRESS 0x071A68u
#define picture_indexes_071a72_ADDRESS 0x071A72u
#define picture_header_071a7c_ADDRESS 0x071A7Cu
#define picture_indexes_071a8a_ADDRESS 0x071A8Au
#define picture_indexes_071a94_ADDRESS 0x071A94u
#define picture_indexes_071a9e_ADDRESS 0x071A9Eu
#define picture_indexes_071aa8_ADDRESS 0x071AA8u
#define picture_indexes_071ab2_ADDRESS 0x071AB2u
#define picture_indexes_071abc_ADDRESS 0x071ABCu
#define picture_indexes_071ac6_ADDRESS 0x071AC6u
#define picture_header_071ad0_ADDRESS 0x071AD0u
#define picture_indexes_071ade_ADDRESS 0x071ADEu
#define picture_indexes_071ae8_ADDRESS 0x071AE8u
#define picture_indexes_071af2_ADDRESS 0x071AF2u
#define picture_indexes_071afc_ADDRESS 0x071AFCu
#define picture_indexes_071b06_ADDRESS 0x071B06u
#define picture_indexes_071b10_ADDRESS 0x071B10u
#define picture_indexes_071b1a_ADDRESS 0x071B1Au
#define picture_header_071b24_ADDRESS 0x071B24u
#define picture_indexes_071b32_ADDRESS 0x071B32u
#define picture_indexes_071b3c_ADDRESS 0x071B3Cu
#define picture_indexes_071b46_ADDRESS 0x071B46u
#define picture_indexes_071b50_ADDRESS 0x071B50u
#define picture_indexes_071b5a_ADDRESS 0x071B5Au
#define picture_indexes_071b64_ADDRESS 0x071B64u
#define picture_indexes_071b6e_ADDRESS 0x071B6Eu
#define picture_header_071b78_ADDRESS 0x071B78u
#define picture_indexes_071b86_ADDRESS 0x071B86u
#define picture_indexes_071b90_ADDRESS 0x071B90u
#define picture_indexes_071b9a_ADDRESS 0x071B9Au
#define picture_indexes_071ba4_ADDRESS 0x071BA4u
#define picture_indexes_071bae_ADDRESS 0x071BAEu
#define picture_indexes_071bb8_ADDRESS 0x071BB8u
#define picture_indexes_071bc2_ADDRESS 0x071BC2u
#define picture_header_071bcc_ADDRESS 0x071BCCu
#define picture_indexes_071bda_ADDRESS 0x071BDAu
#define picture_indexes_071be4_ADDRESS 0x071BE4u
#define picture_indexes_071bee_ADDRESS 0x071BEEu
#define picture_indexes_071bf8_ADDRESS 0x071BF8u
#define picture_indexes_071c02_ADDRESS 0x071C02u
#define picture_indexes_071c0c_ADDRESS 0x071C0Cu
#define picture_indexes_071c16_ADDRESS 0x071C16u
#define fill_071c20_ADDRESS 0x071C20u
#define area_records_0_metatiles_0_ADDRESS 0x080000u
#define area_records_0_metatiles_1_ADDRESS 0x0825A0u
#define area_records_1_metatiles_0_ADDRESS 0x083320u
#define area_records_2_metatiles_0_ADDRESS 0x0855A0u
#define unused_metatile_data_087580_ADDRESS 0x087580u
#define area_records_2_metatiles_1_ADDRESS 0x0875C0u
#define area_records_3_metatiles_0_ADDRESS 0x087F00u
#define area_records_3_metatiles_1_ADDRESS 0x0885E0u
#define area_records_4_metatiles_0_ADDRESS 0x088A80u
#define unused_metatile_data_08c9c0_ADDRESS 0x08C9C0u
#define area_records_5_metatiles_1_ADDRESS 0x08CB20u
#define area_records_6_metatiles_0_ADDRESS 0x08CEA0u
#define area_records_6_metatiles_1_ADDRESS 0x08DB80u
#define area_records_7_metatiles_0_ADDRESS 0x08E2A0u
#define area_records_7_metatiles_1_ADDRESS 0x0919C0u
#define area_records_0_map_0_ADDRESS 0x0926A0u
#define area_records_0_map_1_ADDRESS 0x092CA0u
#define area_records_1_chunks_0_ADDRESS 0x092FA0u
#define area_records_1_data_0_ADDRESS 0x09308Eu
#define area_records_1_map_1_ADDRESS 0x09358Eu
#define area_records_2_map_0_ADDRESS 0x09374Eu
#define area_records_2_map_1_ADDRESS 0x093DCEu
#define area_records_3_map_0_ADDRESS 0x09410Eu
#define area_records_3_map_1_ADDRESS 0x09420Eu
#define area_records_4_map_0_ADDRESS 0x09428Eu
#define area_records_4_map_1_ADDRESS 0x09490Eu
#define area_records_5_map_0_ADDRESS 0x0949CEu
#define area_records_5_map_1_ADDRESS 0x095FCEu
#define area_records_6_chunks_0_ADDRESS 0x09614Eu
#define area_records_6_chunks_1_ADDRESS 0x0961A2u
#define area_records_6_data_0_ADDRESS 0x0961F6u
#define area_records_6_data_1_ADDRESS 0x0965F6u
#define area_records_7_map_0_ADDRESS 0x0967F6u
#define area_records_7_map_1_ADDRESS 0x097CF6u
#define picture_indexes_098776_ADDRESS 0x098776u
#define picture_indexes_098777_ADDRESS 0x098777u
#define picture_indexes_098778_ADDRESS 0x098778u
#define protection_records_3_indexes_ADDRESS 0x098779u
#define picture_indexes_098789_ADDRESS 0x098789u
#define picture_indexes_09878a_ADDRESS 0x09878Au
#define picture_indexes_09878b_ADDRESS 0x09878Bu
#define picture_indexes_09878c_ADDRESS 0x09878Cu
#define picture_indexes_09879c_ADDRESS 0x09879Cu
#define picture_indexes_09879d_ADDRESS 0x09879Du
#define picture_indexes_09879e_ADDRESS 0x09879Eu
#define picture_indexes_09879f_ADDRESS 0x09879Fu
#define picture_indexes_0987af_ADDRESS 0x0987AFu
#define picture_indexes_0987b0_ADDRESS 0x0987B0u
#define picture_indexes_0987b1_ADDRESS 0x0987B1u
#define picture_indexes_0987b2_ADDRESS 0x0987B2u
#define picture_indexes_0987c2_ADDRESS 0x0987C2u
#define picture_indexes_0987c3_ADDRESS 0x0987C3u
#define picture_indexes_0987c4_ADDRESS 0x0987C4u
#define picture_indexes_0987c5_ADDRESS 0x0987C5u
#define picture_indexes_0987d5_ADDRESS 0x0987D5u
#define picture_indexes_0987d6_ADDRESS 0x0987D6u
#define picture_indexes_0987d7_ADDRESS 0x0987D7u
#define picture_indexes_0987d8_ADDRESS 0x0987D8u
#define picture_indexes_0987e8_ADDRESS 0x0987E8u
#define picture_indexes_0987e9_ADDRESS 0x0987E9u
#define picture_indexes_0987ea_ADDRESS 0x0987EAu
#define protection_records_4_indexes_ADDRESS 0x0987EBu
#define picture_indexes_0987fb_ADDRESS 0x0987FBu
#define picture_indexes_0987fc_ADDRESS 0x0987FCu
#define picture_indexes_0987fd_ADDRESS 0x0987FDu
#define picture_indexes_0987fe_ADDRESS 0x0987FEu
#define picture_indexes_09880e_ADDRESS 0x09880Eu
#define picture_indexes_09880f_ADDRESS 0x09880Fu
#define picture_indexes_098810_ADDRESS 0x098810u
#define picture_indexes_098811_ADDRESS 0x098811u
#define picture_indexes_098821_ADDRESS 0x098821u
#define picture_indexes_098822_ADDRESS 0x098822u
#define picture_indexes_098823_ADDRESS 0x098823u
#define picture_indexes_098824_ADDRESS 0x098824u
#define picture_indexes_098834_ADDRESS 0x098834u
#define picture_indexes_098835_ADDRESS 0x098835u
#define picture_indexes_098836_ADDRESS 0x098836u
#define picture_indexes_098837_ADDRESS 0x098837u
#define picture_indexes_098847_ADDRESS 0x098847u
#define picture_indexes_098848_ADDRESS 0x098848u
#define picture_indexes_098849_ADDRESS 0x098849u
#define picture_indexes_09884a_ADDRESS 0x09884Au
#define protection_records_9_ADDRESS 0x09885Au
#define unused_picture_data_098c49_ADDRESS 0x098C49u
#define protection_records_34_indexes_ADDRESS 0x098C4Au
#define picture_indexes_098c5a_ADDRESS 0x098C5Au
#define picture_indexes_098c6a_ADDRESS 0x098C6Au
#define picture_indexes_098c7a_ADDRESS 0x098C7Au
#define picture_indexes_098c8a_ADDRESS 0x098C8Au
#define protection_records_88_indexes_ADDRESS 0x098C9Au
#define picture_indexes_098caa_ADDRESS 0x098CAAu
#define picture_indexes_098cba_ADDRESS 0x098CBAu
#define picture_indexes_098cca_ADDRESS 0x098CCAu
#define picture_indexes_098cda_ADDRESS 0x098CDAu
#define picture_indexes_098cea_ADDRESS 0x098CEAu
#define picture_indexes_098cfa_ADDRESS 0x098CFAu
#define unused_picture_data_098d0a_ADDRESS 0x098D0Au
#define picture_indexes_098d10_ADDRESS 0x098D10u
#define unused_picture_data_098d1a_ADDRESS 0x098D1Au
#define picture_indexes_098d20_ADDRESS 0x098D20u
#define protection_records_16_ADDRESS 0x098D2Au
#define unused_picture_data_0992a4_ADDRESS 0x0992A4u
#define protection_records_22_ADDRESS 0x0992A8u
#define unused_picture_data_099706_ADDRESS 0x099706u
#define protection_records_39_ADDRESS 0x099708u
#define unused_picture_data_099b28_ADDRESS 0x099B28u
#define protection_records_40_ADDRESS 0x099B2Au
#define unused_picture_data_099eb9_ADDRESS 0x099EB9u
#define protection_records_64_ADDRESS 0x099EBAu
#define unused_picture_data_09a309_ADDRESS 0x09A309u
#define protection_records_70_ADDRESS 0x09A30Au
#define unused_picture_data_09a796_ADDRESS 0x09A796u
#define protection_records_81_ADDRESS 0x09A798u
#define unused_picture_data_09a98a_ADDRESS 0x09A98Au
#define protection_records_82_ADDRESS 0x09A98Eu
#define unused_picture_data_09ad99_ADDRESS 0x09AD99u
#define picture_indexes_09ad9a_ADDRESS 0x09AD9Au
#define picture_indexes_09ad9b_ADDRESS 0x09AD9Bu
#define picture_indexes_09ad9c_ADDRESS 0x09AD9Cu
#define picture_indexes_09ad9d_ADDRESS 0x09AD9Du
#define picture_indexes_09ad9e_ADDRESS 0x09AD9Eu
#define picture_indexes_09ad9f_ADDRESS 0x09AD9Fu
#define picture_indexes_09ada0_ADDRESS 0x09ADA0u
#define picture_indexes_09ada1_ADDRESS 0x09ADA1u
#define picture_indexes_09ada2_ADDRESS 0x09ADA2u
#define picture_indexes_09ada3_ADDRESS 0x09ADA3u
#define picture_indexes_09ada4_ADDRESS 0x09ADA4u
#define picture_indexes_09ada5_ADDRESS 0x09ADA5u
#define picture_indexes_09ada6_ADDRESS 0x09ADA6u
#define picture_indexes_09ada7_ADDRESS 0x09ADA7u
#define picture_indexes_09ada8_ADDRESS 0x09ADA8u
#define picture_indexes_09ada9_ADDRESS 0x09ADA9u
#define picture_indexes_09adaa_ADDRESS 0x09ADAAu
#define picture_indexes_09adab_ADDRESS 0x09ADABu
#define picture_indexes_09adac_ADDRESS 0x09ADACu
#define picture_indexes_09adad_ADDRESS 0x09ADADu
#define unused_picture_data_09adae_ADDRESS 0x09ADAEu
#define picture_indexes_09adcc_ADDRESS 0x09ADCCu
#define picture_indexes_09adcd_ADDRESS 0x09ADCDu
#define picture_indexes_09adce_ADDRESS 0x09ADCEu
#define picture_indexes_09adcf_ADDRESS 0x09ADCFu
#define picture_indexes_09add0_ADDRESS 0x09ADD0u
#define picture_indexes_09add1_ADDRESS 0x09ADD1u
#define picture_indexes_09add2_ADDRESS 0x09ADD2u
#define picture_indexes_09add3_ADDRESS 0x09ADD3u
#define picture_indexes_09add4_ADDRESS 0x09ADD4u
#define picture_indexes_09add5_ADDRESS 0x09ADD5u
#define picture_indexes_09add6_ADDRESS 0x09ADD6u
#define picture_indexes_09add7_ADDRESS 0x09ADD7u
#define picture_indexes_09add8_ADDRESS 0x09ADD8u
#define picture_indexes_09add9_ADDRESS 0x09ADD9u
#define picture_indexes_09adda_ADDRESS 0x09ADDAu
#define picture_indexes_09addb_ADDRESS 0x09ADDBu
#define picture_indexes_09addc_ADDRESS 0x09ADDCu
#define picture_indexes_09addd_ADDRESS 0x09ADDDu
#define picture_indexes_09adde_ADDRESS 0x09ADDEu
#define picture_indexes_09addf_ADDRESS 0x09ADDFu
#define picture_indexes_09ade0_ADDRESS 0x09ADE0u
#define picture_indexes_09ade1_ADDRESS 0x09ADE1u
#define picture_indexes_09ade2_ADDRESS 0x09ADE2u
#define picture_indexes_09ade3_ADDRESS 0x09ADE3u
#define picture_indexes_09ade4_ADDRESS 0x09ADE4u
#define picture_indexes_09ade5_ADDRESS 0x09ADE5u
#define picture_indexes_09ade6_ADDRESS 0x09ADE6u
#define picture_indexes_09ade7_ADDRESS 0x09ADE7u
#define picture_indexes_09ade8_ADDRESS 0x09ADE8u
#define picture_indexes_09ade9_ADDRESS 0x09ADE9u
#define picture_indexes_09adea_ADDRESS 0x09ADEAu
#define picture_indexes_09adeb_ADDRESS 0x09ADEBu
#define picture_indexes_09adec_ADDRESS 0x09ADECu
#define picture_indexes_09aded_ADDRESS 0x09ADEDu
#define unused_picture_data_09adee_ADDRESS 0x09ADEEu
#define picture_indexes_09adfe_ADDRESS 0x09ADFEu
#define picture_indexes_09adff_ADDRESS 0x09ADFFu
#define picture_indexes_09ae00_ADDRESS 0x09AE00u
#define picture_indexes_09ae01_ADDRESS 0x09AE01u
#define picture_indexes_09ae02_ADDRESS 0x09AE02u
#define picture_indexes_09ae03_ADDRESS 0x09AE03u
#define picture_indexes_09ae04_ADDRESS 0x09AE04u
#define picture_indexes_09ae05_ADDRESS 0x09AE05u
#define picture_indexes_09ae06_ADDRESS 0x09AE06u
#define picture_indexes_09ae07_ADDRESS 0x09AE07u
#define picture_indexes_09ae08_ADDRESS 0x09AE08u
#define picture_indexes_09ae09_ADDRESS 0x09AE09u
#define picture_indexes_09ae0a_ADDRESS 0x09AE0Au
#define picture_indexes_09ae0b_ADDRESS 0x09AE0Bu
#define picture_indexes_09ae0c_ADDRESS 0x09AE0Cu
#define picture_indexes_09ae0d_ADDRESS 0x09AE0Du
#define picture_indexes_09ae0e_ADDRESS 0x09AE0Eu
#define picture_indexes_09ae0f_ADDRESS 0x09AE0Fu
#define picture_indexes_09ae10_ADDRESS 0x09AE10u
#define picture_indexes_09ae11_ADDRESS 0x09AE11u
#define picture_indexes_09ae12_ADDRESS 0x09AE12u
#define picture_indexes_09ae13_ADDRESS 0x09AE13u
#define picture_indexes_09ae14_ADDRESS 0x09AE14u
#define picture_indexes_09ae15_ADDRESS 0x09AE15u
#define picture_indexes_09ae16_ADDRESS 0x09AE16u
#define picture_indexes_09ae17_ADDRESS 0x09AE17u
#define picture_indexes_09ae18_ADDRESS 0x09AE18u
#define picture_indexes_09ae19_ADDRESS 0x09AE19u
#define picture_indexes_09ae1a_ADDRESS 0x09AE1Au
#define picture_indexes_09ae1b_ADDRESS 0x09AE1Bu
#define picture_indexes_09ae1c_ADDRESS 0x09AE1Cu
#define picture_indexes_09ae1d_ADDRESS 0x09AE1Du
#define picture_indexes_09ae1e_ADDRESS 0x09AE1Eu
#define picture_indexes_09ae1f_ADDRESS 0x09AE1Fu
#define picture_indexes_09ae20_ADDRESS 0x09AE20u
#define picture_indexes_09ae21_ADDRESS 0x09AE21u
#define picture_indexes_09ae22_ADDRESS 0x09AE22u
#define protection_records_87_indexes_ADDRESS 0x09AE23u
#define picture_indexes_09ae30_ADDRESS 0x09AE30u
#define picture_indexes_09ae31_ADDRESS 0x09AE31u
#define picture_indexes_09ae32_ADDRESS 0x09AE32u
#define picture_indexes_09ae33_ADDRESS 0x09AE33u
#define picture_indexes_09ae34_ADDRESS 0x09AE34u
#define picture_indexes_09ae35_ADDRESS 0x09AE35u
#define picture_indexes_09ae36_ADDRESS 0x09AE36u
#define picture_indexes_09ae37_ADDRESS 0x09AE37u
#define picture_indexes_09ae38_ADDRESS 0x09AE38u
#define picture_indexes_09ae39_ADDRESS 0x09AE39u
#define picture_indexes_09ae3a_ADDRESS 0x09AE3Au
#define picture_indexes_09ae3b_ADDRESS 0x09AE3Bu
#define picture_indexes_09ae3c_ADDRESS 0x09AE3Cu
#define picture_indexes_09ae3d_ADDRESS 0x09AE3Du
#define picture_indexes_09ae3e_ADDRESS 0x09AE3Eu
#define picture_indexes_09ae3f_ADDRESS 0x09AE3Fu
#define picture_indexes_09ae40_ADDRESS 0x09AE40u
#define picture_indexes_09ae41_ADDRESS 0x09AE41u
#define picture_indexes_09ae42_ADDRESS 0x09AE42u
#define picture_indexes_09ae43_ADDRESS 0x09AE43u
#define picture_indexes_09ae44_ADDRESS 0x09AE44u
#define picture_indexes_09ae45_ADDRESS 0x09AE45u
#define picture_indexes_09ae46_ADDRESS 0x09AE46u
#define picture_indexes_09ae47_ADDRESS 0x09AE47u
#define picture_indexes_09ae48_ADDRESS 0x09AE48u
#define picture_indexes_09ae49_ADDRESS 0x09AE49u
#define picture_indexes_09ae4a_ADDRESS 0x09AE4Au
#define picture_indexes_09ae4b_ADDRESS 0x09AE4Bu
#define picture_indexes_09ae4c_ADDRESS 0x09AE4Cu
#define picture_indexes_09ae4d_ADDRESS 0x09AE4Du
#define picture_indexes_09ae4e_ADDRESS 0x09AE4Eu
#define picture_indexes_09ae4f_ADDRESS 0x09AE4Fu
#define picture_indexes_09ae50_ADDRESS 0x09AE50u
#define picture_indexes_09ae51_ADDRESS 0x09AE51u
#define picture_indexes_09ae52_ADDRESS 0x09AE52u
#define picture_indexes_09ae53_ADDRESS 0x09AE53u
#define picture_indexes_09ae54_ADDRESS 0x09AE54u
#define picture_indexes_09ae55_ADDRESS 0x09AE55u
#define picture_indexes_09ae62_ADDRESS 0x09AE62u
#define picture_indexes_09ae63_ADDRESS 0x09AE63u
#define picture_indexes_09ae64_ADDRESS 0x09AE64u
#define picture_indexes_09ae65_ADDRESS 0x09AE65u
#define picture_indexes_09ae66_ADDRESS 0x09AE66u
#define picture_indexes_09ae67_ADDRESS 0x09AE67u
#define picture_indexes_09ae68_ADDRESS 0x09AE68u
#define picture_indexes_09ae69_ADDRESS 0x09AE69u
#define picture_indexes_09ae6a_ADDRESS 0x09AE6Au
#define picture_indexes_09ae6b_ADDRESS 0x09AE6Bu
#define picture_indexes_09ae6c_ADDRESS 0x09AE6Cu
#define picture_indexes_09ae6d_ADDRESS 0x09AE6Du
#define picture_indexes_09ae6e_ADDRESS 0x09AE6Eu
#define picture_indexes_09ae6f_ADDRESS 0x09AE6Fu
#define picture_indexes_09ae70_ADDRESS 0x09AE70u
#define picture_indexes_09ae71_ADDRESS 0x09AE71u
#define picture_indexes_09ae72_ADDRESS 0x09AE72u
#define picture_indexes_09ae73_ADDRESS 0x09AE73u
#define picture_indexes_09ae74_ADDRESS 0x09AE74u
#define picture_indexes_09ae75_ADDRESS 0x09AE75u
#define picture_indexes_09ae76_ADDRESS 0x09AE76u
#define picture_indexes_09ae77_ADDRESS 0x09AE77u
#define picture_indexes_09ae78_ADDRESS 0x09AE78u
#define picture_indexes_09ae79_ADDRESS 0x09AE79u
#define picture_indexes_09ae7a_ADDRESS 0x09AE7Au
#define picture_indexes_09ae7b_ADDRESS 0x09AE7Bu
#define picture_indexes_09ae7c_ADDRESS 0x09AE7Cu
#define picture_indexes_09ae7d_ADDRESS 0x09AE7Du
#define picture_indexes_09ae7e_ADDRESS 0x09AE7Eu
#define picture_indexes_09ae7f_ADDRESS 0x09AE7Fu
#define picture_indexes_09ae80_ADDRESS 0x09AE80u
#define picture_indexes_09ae81_ADDRESS 0x09AE81u
#define picture_indexes_09ae82_ADDRESS 0x09AE82u
#define picture_indexes_09ae83_ADDRESS 0x09AE83u
#define picture_indexes_09ae84_ADDRESS 0x09AE84u
#define picture_indexes_09ae85_ADDRESS 0x09AE85u
#define picture_indexes_09ae86_ADDRESS 0x09AE86u
#define picture_indexes_09ae87_ADDRESS 0x09AE87u
#define picture_indexes_09ae94_ADDRESS 0x09AE94u
#define picture_indexes_09ae95_ADDRESS 0x09AE95u
#define picture_indexes_09ae96_ADDRESS 0x09AE96u
#define picture_indexes_09ae97_ADDRESS 0x09AE97u
#define picture_indexes_09ae98_ADDRESS 0x09AE98u
#define picture_indexes_09ae99_ADDRESS 0x09AE99u
#define picture_indexes_09ae9a_ADDRESS 0x09AE9Au
#define picture_indexes_09ae9b_ADDRESS 0x09AE9Bu
#define picture_indexes_09ae9c_ADDRESS 0x09AE9Cu
#define picture_indexes_09ae9d_ADDRESS 0x09AE9Du
#define picture_indexes_09ae9e_ADDRESS 0x09AE9Eu
#define picture_indexes_09ae9f_ADDRESS 0x09AE9Fu
#define picture_indexes_09aea0_ADDRESS 0x09AEA0u
#define picture_indexes_09aea1_ADDRESS 0x09AEA1u
#define picture_indexes_09aea2_ADDRESS 0x09AEA2u
#define picture_indexes_09aea3_ADDRESS 0x09AEA3u
#define picture_indexes_09aea4_ADDRESS 0x09AEA4u
#define picture_indexes_09aea5_ADDRESS 0x09AEA5u
#define picture_indexes_09aea6_ADDRESS 0x09AEA6u
#define picture_indexes_09aea7_ADDRESS 0x09AEA7u
#define picture_indexes_09aea8_ADDRESS 0x09AEA8u
#define picture_indexes_09aea9_ADDRESS 0x09AEA9u
#define picture_indexes_09aeaa_ADDRESS 0x09AEAAu
#define picture_indexes_09aeab_ADDRESS 0x09AEABu
#define picture_indexes_09aeac_ADDRESS 0x09AEACu
#define picture_indexes_09aead_ADDRESS 0x09AEADu
#define picture_indexes_09aeae_ADDRESS 0x09AEAEu
#define picture_indexes_09aeaf_ADDRESS 0x09AEAFu
#define picture_indexes_09aeb0_ADDRESS 0x09AEB0u
#define picture_indexes_09aeb1_ADDRESS 0x09AEB1u
#define picture_indexes_09aeb2_ADDRESS 0x09AEB2u
#define picture_indexes_09aeb3_ADDRESS 0x09AEB3u
#define picture_indexes_09aeb4_ADDRESS 0x09AEB4u
#define picture_indexes_09aeb5_ADDRESS 0x09AEB5u
#define picture_indexes_09aeb6_ADDRESS 0x09AEB6u
#define picture_indexes_09aeb7_ADDRESS 0x09AEB7u
#define picture_indexes_09aeb8_ADDRESS 0x09AEB8u
#define picture_indexes_09aeb9_ADDRESS 0x09AEB9u
#define picture_indexes_09aec6_ADDRESS 0x09AEC6u
#define picture_indexes_09aec7_ADDRESS 0x09AEC7u
#define picture_indexes_09aec8_ADDRESS 0x09AEC8u
#define picture_indexes_09aec9_ADDRESS 0x09AEC9u
#define picture_indexes_09aeca_ADDRESS 0x09AECAu
#define picture_indexes_09aecb_ADDRESS 0x09AECBu
#define picture_indexes_09aecc_ADDRESS 0x09AECCu
#define picture_indexes_09aecd_ADDRESS 0x09AECDu
#define picture_indexes_09aece_ADDRESS 0x09AECEu
#define picture_indexes_09aecf_ADDRESS 0x09AECFu
#define picture_indexes_09aed0_ADDRESS 0x09AED0u
#define picture_indexes_09aed1_ADDRESS 0x09AED1u
#define picture_indexes_09aed2_ADDRESS 0x09AED2u
#define picture_indexes_09aed3_ADDRESS 0x09AED3u
#define picture_indexes_09aed4_ADDRESS 0x09AED4u
#define picture_indexes_09aed5_ADDRESS 0x09AED5u
#define picture_indexes_09aed6_ADDRESS 0x09AED6u
#define picture_indexes_09aed7_ADDRESS 0x09AED7u
#define picture_indexes_09aed8_ADDRESS 0x09AED8u
#define picture_indexes_09aed9_ADDRESS 0x09AED9u
#define picture_indexes_09aeda_ADDRESS 0x09AEDAu
#define picture_indexes_09aedb_ADDRESS 0x09AEDBu
#define picture_indexes_09aedc_ADDRESS 0x09AEDCu
#define picture_indexes_09aedd_ADDRESS 0x09AEDDu
#define picture_indexes_09aede_ADDRESS 0x09AEDEu
#define picture_indexes_09aedf_ADDRESS 0x09AEDFu
#define picture_indexes_09aee0_ADDRESS 0x09AEE0u
#define picture_indexes_09aee1_ADDRESS 0x09AEE1u
#define picture_indexes_09aee2_ADDRESS 0x09AEE2u
#define picture_indexes_09aee3_ADDRESS 0x09AEE3u
#define picture_indexes_09aee4_ADDRESS 0x09AEE4u
#define picture_indexes_09aee5_ADDRESS 0x09AEE5u
#define picture_indexes_09aee6_ADDRESS 0x09AEE6u
#define picture_indexes_09aee7_ADDRESS 0x09AEE7u
#define picture_indexes_09aee8_ADDRESS 0x09AEE8u
#define picture_indexes_09aee9_ADDRESS 0x09AEE9u
#define picture_indexes_09aeea_ADDRESS 0x09AEEAu
#define picture_indexes_09aeeb_ADDRESS 0x09AEEBu
#define unused_picture_data_09aef8_ADDRESS 0x09AEF8u
#define picture_indexes_09af0c_ADDRESS 0x09AF0Cu
#define picture_indexes_09af0d_ADDRESS 0x09AF0Du
#define picture_indexes_09af0e_ADDRESS 0x09AF0Eu
#define picture_indexes_09af0f_ADDRESS 0x09AF0Fu
#define picture_indexes_09af10_ADDRESS 0x09AF10u
#define picture_indexes_09af11_ADDRESS 0x09AF11u
#define picture_indexes_09af12_ADDRESS 0x09AF12u
#define picture_indexes_09af13_ADDRESS 0x09AF13u
#define picture_indexes_09af14_ADDRESS 0x09AF14u
#define picture_indexes_09af15_ADDRESS 0x09AF15u
#define picture_indexes_09af16_ADDRESS 0x09AF16u
#define picture_indexes_09af17_ADDRESS 0x09AF17u
#define picture_indexes_09af18_ADDRESS 0x09AF18u
#define picture_indexes_09af19_ADDRESS 0x09AF19u
#define picture_indexes_09af1a_ADDRESS 0x09AF1Au
#define picture_indexes_09af1b_ADDRESS 0x09AF1Bu
#define picture_indexes_09af1c_ADDRESS 0x09AF1Cu
#define picture_indexes_09af1d_ADDRESS 0x09AF1Du
#define unused_picture_data_09af2a_ADDRESS 0x09AF2Au
#define picture_indexes_09af4c_ADDRESS 0x09AF4Cu
#define picture_indexes_09af4d_ADDRESS 0x09AF4Du
#define picture_indexes_09af4e_ADDRESS 0x09AF4Eu
#define picture_indexes_09af4f_ADDRESS 0x09AF4Fu
#define protection_records_76_ADDRESS 0x09AF5Cu
#define unused_picture_data_09b30f_ADDRESS 0x09B30Fu
#define protection_records_3_tiles_ADDRESS 0x09B310u
#define unused_picture_data_09bdf0_ADDRESS 0x09BDF0u
#define protection_records_10_tiles_ADDRESS 0x09BE70u
#define protection_records_87_tiles_ADDRESS 0x09C210u
#define tiles_09d910_ADDRESS 0x09D910u
#define tiles_09df70_ADDRESS 0x09DF70u
#define tiles_09e7b0_ADDRESS 0x09E7B0u
#define tiles_09f5d0_ADDRESS 0x09F5D0u
#define tiles_0a02d0_ADDRESS 0x0A02D0u
#define tiles_0a10d0_ADDRESS 0x0A10D0u
#define tiles_0a1e30_ADDRESS 0x0A1E30u
#define tiles_0a2970_ADDRESS 0x0A2970u
#define protection_records_93_ADDRESS 0x0A3170u
#define unused_picture_data_0a3704_ADDRESS 0x0A3704u
#define protection_records_99_ADDRESS 0x0A3706u
#define unused_picture_data_0a3b78_ADDRESS 0x0A3B78u
#define protection_records_100_ADDRESS 0x0A3B7Au
#define unused_picture_data_0a4122_ADDRESS 0x0A4122u
#define protection_records_105_ADDRESS 0x0A4124u
#define unused_picture_data_0a4343_ADDRESS 0x0A4343u
#define protection_records_106_ADDRESS 0x0A4344u
#define unused_picture_data_0a4568_ADDRESS 0x0A4568u
#define protection_maps_1_ADDRESS 0x0A456Au
#define unused_picture_data_0a465d_ADDRESS 0x0A465Du
#define protection_maps_2_ADDRESS 0x0A465Eu
#define unused_picture_data_0a4740_ADDRESS 0x0A4740u
#define protection_maps_0_ADDRESS 0x0A4742u
#define unused_picture_data_0a4884_ADDRESS 0x0A4884u
#define protection_maps_5_ADDRESS 0x0A4886u
#define unused_picture_data_0a493e_ADDRESS 0x0A493Eu
#define protection_maps_3_ADDRESS 0x0A4940u
#define unused_picture_data_0a4abc_ADDRESS 0x0A4ABCu
#define protection_maps_8_ADDRESS 0x0A4ABEu
#define unused_picture_data_0a4baf_ADDRESS 0x0A4BAFu
#define protection_maps_6_ADDRESS 0x0A4BB0u
#define unused_picture_data_0a4cb6_ADDRESS 0x0A4CB6u
#define protection_maps_11_ADDRESS 0x0A4CB8u
#define unused_picture_data_0a4dbc_ADDRESS 0x0A4DBCu
#define protection_maps_9_ADDRESS 0x0A4DBEu
#define unused_picture_data_0a4ef4_ADDRESS 0x0A4EF4u
#define protection_maps_13_ADDRESS 0x0A4EF6u
#define unused_picture_data_0a5121_ADDRESS 0x0A5121u
#define protection_maps_14_ADDRESS 0x0A5124u
#define unused_picture_data_0a54d4_ADDRESS 0x0A54D4u
#define protection_maps_12_ADDRESS 0x0A54D6u
#define unused_picture_data_0a56a3_ADDRESS 0x0A56A3u
#define tile_map_0a56a4_ADDRESS 0x0A56A4u
#define unused_picture_data_0a59ee_ADDRESS 0x0A59EEu
#define tile_map_0a59f0_ADDRESS 0x0A59F0u
#define unused_picture_data_0a5f7e_ADDRESS 0x0A5F7Eu
#define tile_map_0a5f80_ADDRESS 0x0A5F80u
#define unused_picture_data_0a60d8_ADDRESS 0x0A60D8u
#define tile_map_0a60da_ADDRESS 0x0A60DAu
#define unused_picture_data_0a6100_ADDRESS 0x0A6100u
#define protection_map_records_0_ADDRESS 0x0A6102u
#define unused_picture_data_0a6696_ADDRESS 0x0A6696u
#define protection_map_records_2_ADDRESS 0x0A6698u
#define unused_picture_data_0a687c_ADDRESS 0x0A687Cu
#define picture_row_tile_words_ADDRESS 0x0A6880u
#define tiles_0a6d60_ADDRESS 0x0A6D60u
#define unused_picture_data_0a88a0_ADDRESS 0x0A88A0u
#define protection_records_111_ADDRESS 0x0A8900u
#define unused_picture_data_0a8a42_ADDRESS 0x0A8A42u
#define protection_records_112_ADDRESS 0x0A8A44u
#define unused_picture_data_0a8cf4_ADDRESS 0x0A8CF4u
#define fill_0a8cf6_ADDRESS 0x0A8CF6u

/* numbers the code uses, by name (symbols.txt constant lines) */
#define RAMP_FIRST_LONG 0x10203u
#define PUSH_SPEED_X_CEILING 0x18000u
#define SPRITE_CHECK_TOP_WORD 0x7FFFFu

/* the game's structures in work RAM */
#pragma pack(push, 1)
struct object
{
	int16_t y_acceleration;
	int16_t y_speed;
	int16_t x_acceleration;
	int16_t x_speed;
	uint16_t speed;
	union
	{
		uint16_t action_time;
		uint8_t sub_step;
		struct
		{
			uint8_t pad_0A[0x1];
			uint8_t action_time_byte;
		};
	};
	uint8_t step;
	uint8_t wait;
	union
	{
		int16_t scroll_speed;
		uint8_t script_position;
		struct
		{
			uint8_t pad_0E[0x1];
			uint8_t controls;
		};
	};
	uint8_t hit;
	uint8_t attack;
	union
	{
		uint16_t frame_number;
		uint8_t entry_timer;
		struct
		{
			uint8_t pad_12[0x1];
			uint8_t colour_override;
		};
	};
	int16_t box_offset_y;
	union
	{
		uint32_t record_pointer;
		int16_t box_offset_x;
		struct
		{
			uint8_t pad_16[0x2];
			uint16_t box_height;
		};
	};
	uint16_t box_width;
	union
	{
		uint32_t rest_y_fixed;
		uint16_t start_health;
		struct
		{
			uint8_t pad_1C[0x2];
			union
			{
				uint16_t rest_y;
				uint8_t combat_detail;
				struct
				{
					uint8_t pad_1E[0x1];
					uint8_t combat;
				};
			};
		};
	};
	union
	{
		uint32_t target;
		int16_t base_offset_y;
		struct
		{
			uint8_t pad_20[0x2];
			int16_t base_offset_x;
		};
	};
	int16_t sprite_offset_y;
	int16_t sprite_offset_x;
	union
	{
		uint32_t y_fixed;
		uint16_t y_fraction;
		struct
		{
			uint8_t pad_28[0x2];
			uint16_t y;
		};
	};
	union
	{
		uint32_t x_fixed;
		uint16_t x_fraction;
		struct
		{
			uint8_t pad_2C[0x2];
			uint16_t x;
		};
	};
	uint32_t animations;
	uint32_t table;
	uint32_t source;
	uint32_t link;
	union
	{
		uint32_t saved_y_fixed;
		uint16_t box_y;
		struct
		{
			uint8_t pad_40[0x2];
			uint16_t box_x;
		};
	};
	union
	{
		uint32_t saved_x_fixed;
		uint8_t extra_blocks;
		struct
		{
			uint8_t pad_44[0x1];
			uint8_t wave_delay;
			uint8_t script_flags;
			uint8_t colour_priority;
		};
	};
	uint16_t terrain_flags;
	union
	{
		uint16_t delay;
		uint8_t counter;
		struct
		{
			uint8_t pad_4A[0x1];
			uint8_t delay_byte;
		};
	};
	union
	{
		uint16_t countdown;
		struct
		{
			uint8_t pad_4C[0x1];
			uint8_t countdown_byte;
		};
	};
	union
	{
		uint16_t scroll_offset;
		uint8_t state;
		struct
		{
			uint8_t pad_4E[0x1];
			uint8_t timer;
		};
	};
	union
	{
		uint16_t tile_position;
		uint8_t colour_hold;
		struct
		{
			uint8_t pad_50[0x1];
			uint8_t angle_offset;
		};
	};
	union
	{
		uint16_t goal_position;
		uint8_t start_ride_state;
		struct
		{
			uint8_t pad_52[0x1];
			uint8_t ride_state;
		};
	};
	union
	{
		uint32_t data_cursor;
		uint8_t mirrored;
		struct
		{
			uint8_t pad_54[0x1];
			uint8_t action;
			uint8_t turn_speed;
			uint8_t aim_angle;
		};
	};
	union
	{
		uint32_t group_table;
		uint8_t target_angle;
		struct
		{
			uint8_t pad_58[0x1];
			uint8_t angle;
			uint8_t direction;
			uint8_t directions;
		};
	};
	union
	{
		uint32_t input_pointer;
		uint8_t move_flags;
		uint16_t status;
		struct
		{
			uint8_t pad_5C[0x2];
			uint8_t parts;
			uint8_t kind;
		};
	};
	uint32_t frame;
	uint8_t script_end;
	uint8_t part_animation;
	union
	{
		uint16_t sprite_attributes;
		uint8_t colour;
		struct
		{
			uint8_t pad_66[0x1];
			uint8_t sprite_mirror;
		};
	};
	uint8_t frame_time;
	uint8_t animation_flags;
	uint16_t sprite_zoom_x;
	uint8_t animation;
	uint8_t mode;
	uint16_t sprite_zoom_y;
	uint8_t scale;
	uint8_t saved_colour;
	uint16_t sprite_x;
	uint16_t health;
	uint16_t sprite_y;
	uint8_t frame_extra;
	uint8_t draw_order;
	uint16_t sprite_code;
	uint8_t contact_mask;
	uint8_t flags;
	union
	{
		uint16_t sprite_control;
		uint8_t sprite_priority;
		struct
		{
			uint8_t pad_7E[0x1];
			uint8_t sprite_flags;
		};
	};
};

struct wave_slot
{
	uint8_t pad_00[0x8];
	uint16_t wave_number;
	union
	{
		uint32_t distance;
		struct
		{
			uint8_t pad_0A[0x2];
			uint16_t blocked;
		};
	};
	uint8_t pad_0E[0x1];
	uint8_t trigger_flags;
	uint32_t data_pointer;
	union
	{
		uint32_t y_fixed;
		struct
		{
			uint8_t pad_14[0x2];
			uint16_t y;
		};
	};
	union
	{
		uint32_t x_fixed;
		struct
		{
			uint8_t pad_18[0x2];
			uint16_t x;
		};
	};
	uint8_t countdown;
	uint8_t spawns_left;
	uint8_t spawn_flags;
	uint8_t flags;
};

struct colour_cycle
{
	uint32_t colour_pointer;
	uint32_t step_pointer;
	uint8_t delay;
	uint8_t flags;
};

struct high_score
{
	uint32_t score;
	uint32_t initials;
};

struct initials_entry
{
	uint8_t repeat_frames;
	uint8_t third_letter;
	uint8_t second_letter;
	uint8_t first_letter;
	uint8_t cursor;
};

struct animated_tile_slot
{
	uint32_t script_pointer;
	uint16_t tile_position;
	uint16_t y;
	uint16_t x;
	uint8_t delay;
	uint8_t layer;
};

struct tile_slot
{
	uint8_t pad_00[0x6];
	uint32_t tile_pointer;
	uint32_t step_pointer;
	uint8_t countdown;
	uint8_t flags;
};

struct stage_record
{
	uint32_t b_palette_base;
	uint32_t a_palette_base;
	uint32_t b_tile_base;
	uint32_t a_tile_base;
	uint32_t b_animated_tile_list;
	uint32_t a_animated_tile_list;
	uint8_t b_wrap_four;
	uint8_t b_wrap_three;
	uint8_t b_wrap_two;
	uint8_t b_wrap_one;
	uint8_t a_wrap_four;
	uint8_t a_wrap_three;
	uint8_t a_wrap_two;
	uint8_t a_wrap_one;
	uint8_t tile_bank_b;
	uint8_t tile_bank_a;
	uint8_t priority_b;
	uint8_t priority_a;
	uint16_t b_progress;
	uint16_t a_progress;
	uint32_t b_rate_y;
	uint32_t b_rate_x;
	uint32_t a_rate_y;
	uint32_t a_rate_x;
	uint16_t b_y;
	uint16_t b_x;
	uint16_t a_y;
	uint16_t a_x;
	uint32_t b_block_table;
	uint32_t a_block_table;
	uint32_t spare_pointer_four;
	uint32_t spare_pointer_three;
	uint32_t spare_pointer_two;
	uint32_t spare_pointer_one;
	uint32_t b_map;
	uint32_t a_map;
	uint32_t b_camera_keys;
	uint32_t a_camera_keys;
	uint16_t camera_end;
	uint8_t scroll_directions;
	uint8_t b_map_rows;
	uint16_t b_tile_setting;
	uint16_t a_tile_setting;
	uint8_t a_map_rows;
	uint8_t control_flags;
};

struct wave_record
{
	int8_t y_offset;
	int8_t x_offset;
	union
	{
		uint32_t jump;
		uint16_t status;
		struct
		{
			uint8_t pad_02[0x2];
			uint8_t kind;
			uint8_t slot;
		};
	};
	uint8_t delay;
	uint8_t flags;
};

struct spawn_trigger
{
	union
	{
		uint16_t wave;
		uint8_t conditions;
	};
	uint16_t position;
};

struct tile_layer_record
{
	uint32_t command_stream;
	uint16_t stride;
	uint8_t columns;
	uint8_t rows;
	uint32_t source;
	uint32_t tile_ram_limit;
	uint32_t tile_ram_start;
	uint32_t threshold;
};

struct tile_layer_list
{
	uint32_t next_record;
};

struct layer_speed
{
	union
	{
		int32_t speed;
		struct
		{
			uint8_t pad_00[0x2];
			int16_t direction;
		};
	};
};

struct part_data_record
{
	uint8_t extra_flags;
	uint8_t attack;
	uint16_t health;
	uint16_t rest_y;
	uint16_t flags_and_contact;
};

struct wave_sprite_spawner
{
	uint32_t sprite_table;
	uint32_t offsets_by_direction;
	uint32_t speed_by_difficulty;
	uint32_t y_by_difficulty;
	uint8_t pad_10[0x8];
};

struct sprite_cell_record
{
	int8_t offset_y;
	int8_t offset_x;
	uint16_t sprite_attributes;
	uint16_t sprite_code;
	uint8_t scale;
	uint8_t sprite_flags;
};

struct scroll_layer_entry
{
	uint32_t map_data_place;
	uint32_t page_end;
	uint32_t page_start;
	uint32_t base_y_place;
	uint32_t x_position_place;
};

struct settings_screen_line
{
	uint32_t draw_routine;
	uint16_t setting_index;
	uint32_t value_place;
};

struct protection_record
{
	uint32_t scene_setup;
	uint32_t second_map;
	uint32_t first_map;
	uint8_t tile_bank_second;
	uint8_t tile_bank_first;
	uint8_t layer_b_priority;
	uint8_t layer_a_priority;
	uint16_t layer_b_y_start;
	uint16_t layer_a_y_start;
	uint16_t layer_b_x_start;
	uint16_t layer_a_x_start;
};

struct protection_scene_routine
{
	uint32_t routine;
};

struct protection_map_set
{
	uint32_t layer_b_map;
	uint32_t layer_a_map;
	uint32_t text_layer_map;
};

struct protection_bank_map
{
	uint32_t map;
	uint8_t tile_bank_second;
	uint8_t tile_bank_first;
};

struct protection_bank_map_pointer
{
	uint32_t map;
};

struct animated_tile_batch
{
	uint16_t blocks_less_one;
};

struct animated_tile_block
{
	uint16_t script_offset;
	uint16_t y_offset;
	uint16_t x_offset;
};

struct direction_step
{
	uint8_t angle_shift;
	uint8_t half_step;
};

struct unit_vector
{
	int16_t y_unit;
	int16_t x_unit;
};

struct spawn_delay_pair
{
	uint8_t repeat_delay;
	uint8_t first_delay;
};

struct aim_spawn_offset
{
	int8_t y_offset;
	int8_t x_offset;
};

struct spawn_part_record
{
	uint32_t spawn_parts;
	uint32_t spawn_points;
	uint32_t spawn_min_offsets;
	uint32_t spawn_speeds;
	uint32_t spawn_counts;
	uint32_t spawn_delays;
};

struct boss_dialog_line
{
	uint8_t pad_00[0x9];
	uint16_t sound;
	uint8_t time;
};

struct position_offset_pair
{
	int16_t y_offset;
	int16_t x_offset;
};

struct mount_point_offset
{
	int8_t y_offset;
	int8_t x_offset;
};

struct player_angle_pose
{
	uint16_t sprite;
	uint16_t flags;
};

struct horse_rider_facing_record
{
	uint8_t direction;
	uint8_t health_bits;
	uint8_t animation_angle;
	uint8_t angle;
};

struct player_script_step
{
	uint16_t control;
	uint16_t action;
};

struct frame_velocity
{
	int16_t y_step;
	int16_t x_speed;
};

struct player_entrance_position
{
	uint16_t aim_y;
	uint16_t aim_x;
	int16_t start_y;
	uint16_t start_x;
};

struct angle_sprite_stream
{
	uint32_t stream;
	uint16_t sprite_flags;
};

struct player_shot_part_pose
{
	int16_t second_y_offset;
	int16_t second_x_offset;
	int16_t y_offset;
	int16_t x_offset;
	uint8_t second_sprite_flags;
	uint8_t sprite_flags;
};

struct player_shot_part_nudge
{
	int16_t y_offset;
	int16_t x_offset;
};

struct player_shot_part_spread
{
	int16_t y;
	int16_t x;
};

struct player_record
{
	uint8_t pad_00[0x2D];
	uint8_t exit_step;
	uint8_t exit_state;
	uint8_t pad_2F[0x5];
	uint8_t continue_timer;
	uint8_t extends;
	uint32_t score;
	uint32_t next_extend;
	uint8_t pad_3E[0x1];
	uint8_t lives;
};

struct player_character
{
	uint8_t character;
};

struct controls_byte
{
	uint8_t buttons;
};

struct player_damage
{
	uint16_t damage;
};

struct player_share
{
	union
	{
		uint16_t scaled;
		uint8_t fraction;
		struct
		{
			uint8_t pad_00[0x1];
			uint8_t percent;
		};
	};
};

struct coin_slot
{
	uint8_t later_credits;
	uint8_t later_coins;
	uint8_t first_credits;
	uint8_t first_coins;
	uint8_t count;
};

struct coin_counter
{
	uint8_t timer;
	uint8_t pulses;
	uint8_t on;
};

struct coin_credit
{
	uint8_t pad_00[0x1];
	uint8_t credits;
};

struct window_box
{
	int16_t y_max;
	int16_t y_min;
	uint16_t x_max;
	uint16_t x_min;
};

struct scroll_layer_record
{
	uint32_t tile_base_place;
	uint32_t strip_buffer;
	uint32_t row_list_place;
	uint32_t row_count_place;
	uint32_t data_place;
	uint8_t pad_14[0x4];
	uint32_t fill_routine;
	uint32_t draw_routine;
	uint32_t locate_routine;
	uint32_t update_routine;
	uint32_t step_place;
	uint32_t previous_position_place;
	uint32_t position_place;
	uint32_t speed_place;
};

struct layer_position
{
	union
	{
		uint32_t position;
		struct
		{
			uint8_t pad_00[0x2];
			uint16_t pixels;
		};
	};
};

struct layer_step
{
	uint8_t step;
};

struct colour_cycle_step
{
	union
	{
		uint32_t next_steps;
		struct
		{
			uint8_t pad_00[0x2];
			uint16_t colour;
		};
	};
	uint8_t delay;
	uint8_t flags;
};

struct script_flag_byte
{
	uint8_t flags;
};

struct initials_letter
{
	uint8_t letter;
};

struct group_count
{
	uint8_t count;
};

struct player_spawn_counter
{
	uint8_t count;
};

struct job_queue_entry
{
	uint16_t job;
};

struct player_spawn_record
{
	uint8_t script_end;
	uint16_t status;
	uint8_t facing;
	uint8_t flags;
	uint8_t pad_05[0xF];
	uint8_t counter;
};

struct text_record
{
	uint8_t pad_00[0x2];
	uint32_t text_data;
};

struct object_position
{
	uint16_t y;
	uint16_t x;
};

struct text_command_record
{
	uint16_t display_time;
	uint32_t text_data;
};

struct boss_score_place
{
	uint16_t digit_style;
	uint32_t vram_base;
	uint16_t y;
	uint16_t x;
};

struct bonus_hit_counter
{
	uint8_t hits;
};

struct rider_probe_offsets
{
	uint16_t tile_data;
	uint16_t second_x;
	uint16_t y;
	uint16_t x;
};

struct test_poke
{
	uint32_t address;
	uint16_t value;
};

struct colour_cycle_list
{
	uint16_t count;
};

#pragma pack(pop)

_Static_assert(sizeof(struct object) == 0x80, "struct object has the size of the board's memory");
_Static_assert(sizeof(struct wave_slot) == 0x20, "struct wave_slot has the size of the game's blocks");
_Static_assert(sizeof(struct colour_cycle) == 0xA, "struct colour_cycle has the size of the game's blocks");
_Static_assert(sizeof(struct high_score) == 0x8, "struct high_score has the size of the game's blocks");
_Static_assert(sizeof(struct initials_entry) == 0x5, "struct initials_entry has the size of the game's blocks");
_Static_assert(sizeof(struct animated_tile_slot) == 0xC, "struct animated_tile_slot has the size of the game's blocks");
_Static_assert(sizeof(struct tile_slot) == 0x10, "struct tile_slot has the size of the game's blocks");
_Static_assert(sizeof(struct stage_record) == 0x72, "struct stage_record has the size of the program ROM's records");
_Static_assert(sizeof(struct wave_record) == 0x8, "struct wave_record has the size of the program ROM's records");
_Static_assert(sizeof(struct spawn_trigger) == 0x4, "struct spawn_trigger has the size of the program ROM's records");
_Static_assert(sizeof(struct tile_layer_record) == 0x18, "struct tile_layer_record has the size of the program ROM's records");
_Static_assert(sizeof(struct tile_layer_list) == 0x4, "struct tile_layer_list has the size of the game's blocks");
_Static_assert(sizeof(struct layer_speed) == 0x4, "struct layer_speed has the size of the game's blocks");
_Static_assert(sizeof(struct part_data_record) == 0x8, "struct part_data_record has the size of the program ROM's records");
_Static_assert(sizeof(struct wave_sprite_spawner) == 0x18, "struct wave_sprite_spawner has the size of the program ROM's records");
_Static_assert(sizeof(struct sprite_cell_record) == 0x8, "struct sprite_cell_record has the size of the program ROM's records");
_Static_assert(sizeof(struct scroll_layer_entry) == 0x14, "struct scroll_layer_entry has the size of the program ROM's records");
_Static_assert(sizeof(struct settings_screen_line) == 0xA, "struct settings_screen_line has the size of the program ROM's records");
_Static_assert(sizeof(struct protection_record) == 0x18, "struct protection_record has the size of the program ROM's records");
_Static_assert(sizeof(struct protection_scene_routine) == 0x4, "struct protection_scene_routine has the size of the program ROM's records");
_Static_assert(sizeof(struct protection_map_set) == 0xC, "struct protection_map_set has the size of the program ROM's records");
_Static_assert(sizeof(struct protection_bank_map) == 0x6, "struct protection_bank_map has the size of the program ROM's records");
_Static_assert(sizeof(struct protection_bank_map_pointer) == 0x4, "struct protection_bank_map_pointer has the size of the program ROM's records");
_Static_assert(sizeof(struct animated_tile_batch) == 0x2, "struct animated_tile_batch has the size of the program ROM's records");
_Static_assert(sizeof(struct animated_tile_block) == 0x6, "struct animated_tile_block has the size of the program ROM's records");
_Static_assert(sizeof(struct direction_step) == 0x2, "struct direction_step has the size of the program ROM's records");
_Static_assert(sizeof(struct unit_vector) == 0x4, "struct unit_vector has the size of the program ROM's records");
_Static_assert(sizeof(struct spawn_delay_pair) == 0x2, "struct spawn_delay_pair has the size of the program ROM's records");
_Static_assert(sizeof(struct aim_spawn_offset) == 0x2, "struct aim_spawn_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct spawn_part_record) == 0x18, "struct spawn_part_record has the size of the program ROM's records");
_Static_assert(sizeof(struct boss_dialog_line) == 0xC, "struct boss_dialog_line has the size of the program ROM's records");
_Static_assert(sizeof(struct position_offset_pair) == 0x4, "struct position_offset_pair has the size of the program ROM's records");
_Static_assert(sizeof(struct mount_point_offset) == 0x2, "struct mount_point_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct player_angle_pose) == 0x4, "struct player_angle_pose has the size of the program ROM's records");
_Static_assert(sizeof(struct horse_rider_facing_record) == 0x4, "struct horse_rider_facing_record has the size of the program ROM's records");
_Static_assert(sizeof(struct player_script_step) == 0x4, "struct player_script_step has the size of the program ROM's records");
_Static_assert(sizeof(struct frame_velocity) == 0x4, "struct frame_velocity has the size of the program ROM's records");
_Static_assert(sizeof(struct player_entrance_position) == 0x8, "struct player_entrance_position has the size of the program ROM's records");
_Static_assert(sizeof(struct angle_sprite_stream) == 0x6, "struct angle_sprite_stream has the size of the program ROM's records");
_Static_assert(sizeof(struct player_shot_part_pose) == 0xA, "struct player_shot_part_pose has the size of the program ROM's records");
_Static_assert(sizeof(struct player_shot_part_nudge) == 0x4, "struct player_shot_part_nudge has the size of the program ROM's records");
_Static_assert(sizeof(struct player_shot_part_spread) == 0x4, "struct player_shot_part_spread has the size of the program ROM's records");
_Static_assert(sizeof(struct player_record) == 0x40, "struct player_record has the size of the game's blocks");
_Static_assert(sizeof(struct player_character) == 0x1, "struct player_character has the size of the game's blocks");
_Static_assert(sizeof(struct controls_byte) == 0x1, "struct controls_byte has the size of the game's blocks");
_Static_assert(sizeof(struct player_damage) == 0x2, "struct player_damage has the size of the game's blocks");
_Static_assert(sizeof(struct player_share) == 0x2, "struct player_share has the size of the game's blocks");
_Static_assert(sizeof(struct coin_slot) == 0x5, "struct coin_slot has the size of the game's blocks");
_Static_assert(sizeof(struct coin_counter) == 0x3, "struct coin_counter has the size of the game's blocks");
_Static_assert(sizeof(struct coin_credit) == 0x2, "struct coin_credit has the size of the game's blocks");
_Static_assert(sizeof(struct window_box) == 0x8, "struct window_box has the size of the program ROM's records");
_Static_assert(sizeof(struct scroll_layer_record) == 0x38, "struct scroll_layer_record has the size of the program ROM's records");
_Static_assert(sizeof(struct layer_position) == 0x4, "struct layer_position has the size of the game's blocks");
_Static_assert(sizeof(struct layer_step) == 0x1, "struct layer_step has the size of the game's blocks");
_Static_assert(sizeof(struct colour_cycle_step) == 0x6, "struct colour_cycle_step has the size of the program ROM's records");
_Static_assert(sizeof(struct script_flag_byte) == 0x1, "struct script_flag_byte has the size of the game's blocks");
_Static_assert(sizeof(struct initials_letter) == 0x1, "struct initials_letter has the size of the game's blocks");
_Static_assert(sizeof(struct group_count) == 0x1, "struct group_count has the size of the game's blocks");
_Static_assert(sizeof(struct player_spawn_counter) == 0x1, "struct player_spawn_counter has the size of the board's memory");
_Static_assert(sizeof(struct job_queue_entry) == 0x2, "struct job_queue_entry has the size of the game's blocks");
_Static_assert(sizeof(struct player_spawn_record) == 0x15, "struct player_spawn_record has the size of the game's blocks");
_Static_assert(sizeof(struct text_record) == 0x6, "struct text_record has the size of the program ROM's records");
_Static_assert(sizeof(struct object_position) == 0x4, "struct object_position has the size of the program ROM's records");
_Static_assert(sizeof(struct text_command_record) == 0x6, "struct text_command_record has the size of the program ROM's records");
_Static_assert(sizeof(struct boss_score_place) == 0xA, "struct boss_score_place has the size of the program ROM's records");
_Static_assert(sizeof(struct bonus_hit_counter) == 0x1, "struct bonus_hit_counter has the size of the game's blocks");
_Static_assert(sizeof(struct rider_probe_offsets) == 0x8, "struct rider_probe_offsets has the size of the program ROM's records");
_Static_assert(sizeof(struct test_poke) == 0x6, "struct test_poke has the size of the program ROM's records");
_Static_assert(sizeof(struct colour_cycle_list) == 0x2, "struct colour_cycle_list has the size of the program ROM's records");

#define OBJECT(address) ((struct object *)board((address), sizeof(struct object)))
#define WAVE_SLOT(address) ((struct wave_slot *)ram((address), sizeof(struct wave_slot)))
#define COLOUR_CYCLE(address) ((struct colour_cycle *)ram((address), sizeof(struct colour_cycle)))
#define HIGH_SCORE(address) ((struct high_score *)ram((address), sizeof(struct high_score)))
#define INITIALS_ENTRY(address) ((struct initials_entry *)ram((address), sizeof(struct initials_entry)))
#define ANIMATED_TILE_SLOT(address) ((struct animated_tile_slot *)ram((address), sizeof(struct animated_tile_slot)))
#define TILE_SLOT(address) ((struct tile_slot *)ram((address), sizeof(struct tile_slot)))
#define STAGE_RECORD(address) ((const struct stage_record *)data_record((address), sizeof(struct stage_record)))
#define WAVE_RECORD(address) ((const struct wave_record *)data_record((address), sizeof(struct wave_record)))
#define SPAWN_TRIGGER(address) ((const struct spawn_trigger *)data_record((address), sizeof(struct spawn_trigger)))
#define LEVEL_SCRIPT_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define LEVEL_SCRIPT_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define LEVEL_SCRIPT_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define PART_COUNT(address) (*(const uint8_t *)data_record((address), 1))
#define PART_COUNT_16(address) (*(const uint16_t *)data_record((address), 2))
#define PART_COUNT_32(address) (*(const uint32_t *)data_record((address), 4))
#define TILE_LAYER_RECORD(address) ((const struct tile_layer_record *)data_record((address), sizeof(struct tile_layer_record)))
#define TILE_LAYER_LIST(address) ((struct tile_layer_list *)ram((address), sizeof(struct tile_layer_list)))
#define LAYER_SPEED(address) ((struct layer_speed *)ram((address), sizeof(struct layer_speed)))
#define PART_DATA_RECORD(address) ((const struct part_data_record *)data_record((address), sizeof(struct part_data_record)))
#define WAVE_DIFFICULTY_WORDS(address) (*(const uint16_t *)data_record((address), 2))
#define WAVE_DIFFICULTY_WORDS_8(address) (*(const uint8_t *)data_record((address), 1))
#define WAVE_DIFFICULTY_WORDS_32(address) (*(const uint32_t *)data_record((address), 4))
#define WAVE_SPAWN_OFFSETS(address) (*(const int8_t *)data_record((address), 1))
#define WAVE_SPAWN_OFFSETS_16(address) (*(const uint16_t *)data_record((address), 2))
#define WAVE_SPAWN_OFFSETS_32(address) (*(const uint32_t *)data_record((address), 4))
#define WAVE_SPRITE_SPAWNER(address) ((const struct wave_sprite_spawner *)data_record((address), sizeof(struct wave_sprite_spawner)))
#define BOSS_HEALTH_BY_PLAYERS(address) (*(const uint16_t *)data_record((address), 2))
#define BOSS_HEALTH_BY_PLAYERS_8(address) (*(const uint8_t *)data_record((address), 1))
#define BOSS_HEALTH_BY_PLAYERS_32(address) (*(const uint32_t *)data_record((address), 4))
#define STAGE_OBJECT_WORDS(address) (*(const uint16_t *)data_record((address), 2))
#define STAGE_OBJECT_WORDS_8(address) (*(const uint8_t *)data_record((address), 1))
#define STAGE_OBJECT_WORDS_32(address) (*(const uint32_t *)data_record((address), 4))
#define SPRITE_CELL_RECORD(address) ((const struct sprite_cell_record *)data_record((address), sizeof(struct sprite_cell_record)))
#define PALETTE_COLOUR_WORD(address) (*(const uint16_t *)data_record((address), 2))
#define PALETTE_COLOUR_WORD_8(address) (*(const uint8_t *)data_record((address), 1))
#define PALETTE_COLOUR_WORD_32(address) (*(const uint32_t *)data_record((address), 4))
#define BCD_POWER_DIGIT(address) (*(const uint8_t *)data_record((address), 1))
#define BCD_POWER_DIGIT_16(address) (*(const uint16_t *)data_record((address), 2))
#define BCD_POWER_DIGIT_32(address) (*(const uint32_t *)data_record((address), 4))
#define BIG_DIGIT_PATTERN_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define BIG_DIGIT_PATTERN_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define BIG_DIGIT_PATTERN_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define SCROLL_LAYER_ENTRY(address) ((const struct scroll_layer_entry *)data_record((address), sizeof(struct scroll_layer_entry)))
#define EXPECTED_GRAPHICS_SUM(address) (*(const uint16_t *)data_record((address), 2))
#define EXPECTED_GRAPHICS_SUM_8(address) (*(const uint8_t *)data_record((address), 1))
#define EXPECTED_GRAPHICS_SUM_32(address) (*(const uint32_t *)data_record((address), 4))
#define DEFAULT_EEPROM_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define DEFAULT_EEPROM_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define DEFAULT_EEPROM_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define SETTINGS_SCREEN_LINE(address) ((const struct settings_screen_line *)data_record((address), sizeof(struct settings_screen_line)))
#define SETTINGS_SCREEN_LINE_POINTER(address) (*(const uint32_t *)data_record((address), 4))
#define SETTINGS_SCREEN_LINE_POINTER_8(address) (*(const uint8_t *)data_record((address), 1))
#define SETTINGS_SCREEN_LINE_POINTER_16(address) (*(const uint16_t *)data_record((address), 2))
#define PROTECTION_RECORD(address) ((const struct protection_record *)data_record((address), sizeof(struct protection_record)))
#define PROTECTION_SCENE_ROUTINE(address) ((const struct protection_scene_routine *)data_record((address), sizeof(struct protection_scene_routine)))
#define PROTECTION_MAP_SET(address) ((const struct protection_map_set *)data_record((address), sizeof(struct protection_map_set)))
#define PROTECTION_BANK_MAP(address) ((const struct protection_bank_map *)data_record((address), sizeof(struct protection_bank_map)))
#define PROTECTION_BANK_MAP_POINTER(address) ((const struct protection_bank_map_pointer *)data_record((address), sizeof(struct protection_bank_map_pointer)))
#define ANIMATED_TILE_BATCH(address) ((const struct animated_tile_batch *)data_record((address), sizeof(struct animated_tile_batch)))
#define ANIMATED_TILE_BLOCK(address) ((const struct animated_tile_block *)data_record((address), sizeof(struct animated_tile_block)))
#define TILE_MAP_WORD_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define TILE_MAP_WORD_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define TILE_MAP_WORD_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define ANIMATION_POINTERS(address) (*(const uint32_t *)data_record((address), 4))
#define ANIMATION_POINTERS_8(address) (*(const uint8_t *)data_record((address), 1))
#define ANIMATION_POINTERS_16(address) (*(const uint16_t *)data_record((address), 2))
#define DIRECTION_STEP(address) ((const struct direction_step *)data_record((address), sizeof(struct direction_step)))
#define UNIT_VECTOR(address) ((const struct unit_vector *)data_record((address), sizeof(struct unit_vector)))
#define SPAWN_DELAY_PAIR(address) ((const struct spawn_delay_pair *)data_record((address), sizeof(struct spawn_delay_pair)))
#define SPAWN_COUNTS_BY_RANK(address) (*(const uint8_t *)data_record((address), 1))
#define SPAWN_COUNTS_BY_RANK_16(address) (*(const uint16_t *)data_record((address), 2))
#define SPAWN_COUNTS_BY_RANK_32(address) (*(const uint32_t *)data_record((address), 4))
#define SPAWN_SPEEDS_BY_RANK(address) (*(const uint16_t *)data_record((address), 2))
#define SPAWN_SPEEDS_BY_RANK_8(address) (*(const uint8_t *)data_record((address), 1))
#define SPAWN_SPEEDS_BY_RANK_32(address) (*(const uint32_t *)data_record((address), 4))
#define SPAWN_MIN_OFFSETS_BY_RANK(address) (*(const uint16_t *)data_record((address), 2))
#define SPAWN_MIN_OFFSETS_BY_RANK_8(address) (*(const uint8_t *)data_record((address), 1))
#define SPAWN_MIN_OFFSETS_BY_RANK_32(address) (*(const uint32_t *)data_record((address), 4))
#define AIM_SPAWN_OFFSET(address) ((const struct aim_spawn_offset *)data_record((address), sizeof(struct aim_spawn_offset)))
#define SPAWN_PART_RECORD(address) ((const struct spawn_part_record *)data_record((address), sizeof(struct spawn_part_record)))
#define BOSS_DIALOG_LINE(address) ((const struct boss_dialog_line *)data_record((address), sizeof(struct boss_dialog_line)))
#define POSITION_OFFSET_PAIR(address) ((const struct position_offset_pair *)data_record((address), sizeof(struct position_offset_pair)))
#define MOUNT_POINT_OFFSET(address) ((const struct mount_point_offset *)data_record((address), sizeof(struct mount_point_offset)))
#define PLAYER_ANGLE_POSE(address) ((const struct player_angle_pose *)data_record((address), sizeof(struct player_angle_pose)))
#define HORSE_RIDER_ACTION_HANDLERS(address) (*(const uint32_t *)data_record((address), 4))
#define HORSE_RIDER_ACTION_HANDLERS_8(address) (*(const uint8_t *)data_record((address), 1))
#define HORSE_RIDER_ACTION_HANDLERS_16(address) (*(const uint16_t *)data_record((address), 2))
#define HORSE_RIDER_FACING_RECORD(address) ((const struct horse_rider_facing_record *)data_record((address), sizeof(struct horse_rider_facing_record)))
#define PLAYER_SCRIPT_STEP(address) ((const struct player_script_step *)data_record((address), sizeof(struct player_script_step)))
#define PLAYER_SCRIPT_STEP_WORDS(address) (*(const uint16_t *)data_record((address), 2))
#define PLAYER_SCRIPT_STEP_WORDS_8(address) (*(const uint8_t *)data_record((address), 1))
#define PLAYER_SCRIPT_STEP_WORDS_32(address) (*(const uint32_t *)data_record((address), 4))
#define PLAYER_CHARACTER_SCRIPT_STARTS(address) (*(const uint32_t *)data_record((address), 4))
#define PLAYER_CHARACTER_SCRIPT_STARTS_8(address) (*(const uint8_t *)data_record((address), 1))
#define PLAYER_CHARACTER_SCRIPT_STARTS_16(address) (*(const uint16_t *)data_record((address), 2))
#define FRAME_VELOCITY(address) ((const struct frame_velocity *)data_record((address), sizeof(struct frame_velocity)))
#define PLAYER_ENTRANCE_POSITION(address) ((const struct player_entrance_position *)data_record((address), sizeof(struct player_entrance_position)))
#define RUN_SPRITE_CODES(address) (*(const uint16_t *)data_record((address), 2))
#define RUN_SPRITE_CODES_8(address) (*(const uint8_t *)data_record((address), 1))
#define RUN_SPRITE_CODES_32(address) (*(const uint32_t *)data_record((address), 4))
#define ANGLE_SPRITE_STREAM(address) ((const struct angle_sprite_stream *)data_record((address), sizeof(struct angle_sprite_stream)))
#define PLAYER_SHOT_PART_POSE(address) ((const struct player_shot_part_pose *)data_record((address), sizeof(struct player_shot_part_pose)))
#define PLAYER_SHOT_PART_NUDGE(address) ((const struct player_shot_part_nudge *)data_record((address), sizeof(struct player_shot_part_nudge)))
#define PLAYER_SHOT_PART_SPREAD(address) ((const struct player_shot_part_spread *)data_record((address), sizeof(struct player_shot_part_spread)))
#define PLAYER_RECORD(address) ((struct player_record *)ram((address), sizeof(struct player_record)))
#define PLAYER_CHARACTER(address) ((struct player_character *)ram((address), sizeof(struct player_character)))
#define CONTROLS_BYTE(address) ((struct controls_byte *)ram((address), sizeof(struct controls_byte)))
#define PLAYER_DAMAGE(address) ((struct player_damage *)ram((address), sizeof(struct player_damage)))
#define PLAYER_SHARE(address) ((struct player_share *)ram((address), sizeof(struct player_share)))
#define COIN_SLOT(address) ((struct coin_slot *)ram((address), sizeof(struct coin_slot)))
#define COIN_COUNTER(address) ((struct coin_counter *)ram((address), sizeof(struct coin_counter)))
#define COIN_CREDIT(address) ((struct coin_credit *)ram((address), sizeof(struct coin_credit)))
#define WINDOW_BOX(address) ((const struct window_box *)data_record((address), sizeof(struct window_box)))
#define SCROLL_LAYER_RECORD(address) ((const struct scroll_layer_record *)data_record((address), sizeof(struct scroll_layer_record)))
#define LAYER_POSITION(address) ((struct layer_position *)ram((address), sizeof(struct layer_position)))
#define LAYER_STEP(address) ((struct layer_step *)ram((address), sizeof(struct layer_step)))
#define COLOUR_CYCLE_STEP(address) ((const struct colour_cycle_step *)data_record((address), sizeof(struct colour_cycle_step)))
#define SCRIPT_FLAG_BYTE(address) ((struct script_flag_byte *)ram((address), sizeof(struct script_flag_byte)))
#define INITIALS_LETTER(address) ((struct initials_letter *)ram((address), sizeof(struct initials_letter)))
#define GROUP_COUNT(address) ((struct group_count *)ram((address), sizeof(struct group_count)))
#define PLAYER_SPAWN_COUNTER(address) ((struct player_spawn_counter *)board((address), sizeof(struct player_spawn_counter)))
#define JOB_QUEUE_ENTRY(address) ((struct job_queue_entry *)ram((address), sizeof(struct job_queue_entry)))
#define PLAYER_SPAWN_RECORD(address) ((struct player_spawn_record *)ram((address), sizeof(struct player_spawn_record)))
#define TEXT_RECORD(address) ((const struct text_record *)data_record((address), sizeof(struct text_record)))
#define HORSE_X_BY_KIND(address) (*(const uint16_t *)data_record((address), 2))
#define HORSE_X_BY_KIND_8(address) (*(const uint8_t *)data_record((address), 1))
#define HORSE_X_BY_KIND_32(address) (*(const uint32_t *)data_record((address), 4))
#define HORSE_Y_BY_KIND(address) (*(const uint16_t *)data_record((address), 2))
#define HORSE_Y_BY_KIND_8(address) (*(const uint8_t *)data_record((address), 1))
#define HORSE_Y_BY_KIND_32(address) (*(const uint32_t *)data_record((address), 4))
#define HORSE_GOAL_BY_KIND(address) (*(const uint16_t *)data_record((address), 2))
#define HORSE_GOAL_BY_KIND_8(address) (*(const uint8_t *)data_record((address), 1))
#define HORSE_GOAL_BY_KIND_32(address) (*(const uint32_t *)data_record((address), 4))
#define OBJECT_POSITION(address) ((const struct object_position *)data_record((address), sizeof(struct object_position)))
#define RANK_STEP_BY_STAGE(address) (*(const uint8_t *)data_record((address), 1))
#define RANK_STEP_BY_STAGE_16(address) (*(const uint16_t *)data_record((address), 2))
#define RANK_STEP_BY_STAGE_32(address) (*(const uint32_t *)data_record((address), 4))
#define TEXT_COMMAND_RECORD(address) ((const struct text_command_record *)data_record((address), sizeof(struct text_command_record)))
#define BOSS_OBJECT_POINTER(address) (*(uint32_t *)ram((address), 4))
#define BOSS_OBJECT_POINTER_8(address) (*(uint8_t *)ram((address), 1))
#define BOSS_OBJECT_POINTER_16(address) (*(uint16_t *)ram((address), 2))
#define BOSS_SCORE_PLACE(address) ((const struct boss_score_place *)data_record((address), sizeof(struct boss_score_place)))
#define BONUS_HIT_COUNTER(address) ((struct bonus_hit_counter *)ram((address), sizeof(struct bonus_hit_counter)))
#define RIDER_PROBE_OFFSETS(address) ((const struct rider_probe_offsets *)data_record((address), sizeof(struct rider_probe_offsets)))
#define TEST_POKE(address) ((const struct test_poke *)data_record((address), sizeof(struct test_poke)))
#define COLOUR_CYCLE_LIST(address) ((const struct colour_cycle_list *)data_record((address), sizeof(struct colour_cycle_list)))
#define COLOUR_CYCLE_ENTRY(address) (*(const uint32_t *)data_record((address), 4))
#define COLOUR_CYCLE_ENTRY_8(address) (*(const uint8_t *)data_record((address), 1))
#define COLOUR_CYCLE_ENTRY_16(address) (*(const uint16_t *)data_record((address), 2))
#define SCROLL_CLEAR_LONG(address) (*(uint32_t *)ram((address), 4))
#define SCROLL_CLEAR_LONG_8(address) (*(uint8_t *)ram((address), 1))
#define SCROLL_CLEAR_LONG_16(address) (*(uint16_t *)ram((address), 2))
#define SCRIPT_ARGUMENT_WORD(address) (*(const uint16_t *)data_record((address), 2))
#define SCRIPT_ARGUMENT_WORD_8(address) (*(const uint8_t *)data_record((address), 1))
#define SCRIPT_ARGUMENT_WORD_32(address) (*(const uint32_t *)data_record((address), 4))
#define METATILE_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define METATILE_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define METATILE_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))
#define GLYPH_BYTE(address) (*(const uint8_t *)data_record((address), 1))
#define GLYPH_BYTE_16(address) (*(const uint16_t *)data_record((address), 2))
#define GLYPH_BYTE_32(address) (*(const uint32_t *)data_record((address), 4))

/* the program ROM's tables of records, by name: name[i].field */
#define player_phase_angle_poses_ADDRESS 0x053E22u
extern const void *player_phase_angle_poses_data;
#define player_phase_angle_poses ((const struct player_angle_pose *)(player_phase_angle_poses_data))
#define player_first_group_angle_poses_ADDRESS 0x0546F8u
extern const void *player_first_group_angle_poses_data;
#define player_first_group_angle_poses ((const struct player_angle_pose *)(player_first_group_angle_poses_data))
#define player_shot_part_poses_ADDRESS 0x058F9Au
extern const void *player_shot_part_poses_data;
#define player_shot_part_poses ((const struct player_shot_part_pose *)(player_shot_part_poses_data))
#define player_shot_part_nudges_ADDRESS 0x058FEAu
extern const void *player_shot_part_nudges_data;
#define player_shot_part_nudges ((const struct player_shot_part_nudge *)(player_shot_part_nudges_data))
#define player_shot_part_spreads_ADDRESS 0x05900Au
extern const void *player_shot_part_spreads_data;
#define player_shot_part_spreads ((const struct player_shot_part_spread *)(player_shot_part_spreads_data))
#define OBJECT_ADDRESS(n) (0x180000u + (n) * 0x80u)    /* the 128 of them, from 0 */
#define TILE_SLOT_ADDRESS(n) (0x105300u + (n) * 0x10u)    /* the 80 of them, from 0 */
#define PLAYER_RECORD_ADDRESS(n) (0x104200u + (n) * 0x40u)    /* the 4 of them, from 0 */
#define PLAYER_CHARACTER_ADDRESS(n) (0x1041A4u + (n) * 0x1u)    /* the 4 of them, from 0 */
#define CONTROLS_BYTE_ADDRESS(n) (0x104058u + (n) * 0x1u)    /* the 8 of them, from 0 */
#define PLAYER_DAMAGE_ADDRESS(n) (0x10585Au + (n) * 0x2u)    /* the 4 of them, from 0 */
#define PLAYER_SHARE_ADDRESS(n) (0x105862u + (n) * 0x2u)    /* the 5 of them, from 0 */
#define COIN_SLOT_ADDRESS(n) (0x104020u + (n) * 0x5u)    /* the 4 of them, from 0 */
#define COIN_COUNTER_ADDRESS(n) (0x104034u + (n) * 0x3u)    /* the 2 of them, from 0 */
#define COIN_CREDIT_ADDRESS(n) (0x104044u + (n) * 0x2u)    /* the 4 of them, from 0 */
#define JOB_QUEUE_ENTRY_ADDRESS(n) (0x104540u + (n) * 0x2u)    /* the 224 of them, from 0 */

#endif
