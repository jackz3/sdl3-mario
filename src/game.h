#ifndef __GAME_H__
#define __GAME_H__

#include "util.h"
#include "common.h"

#define GAME_SCREEN_W 256 
#define GAME_SCREEN_H  224
#define GAME_SCROLL_DX   2
#define GAME_SCROLL_DY   2

#define GAME_DIR_RIGHT 1
#define GAME_DIR_LEFT  2
#define GAME_DIR_UP    4
#define GAME_DIR_DOWN  8

extern int tilemap_origin_x, tilemap_origin_y;

void game_init();
void game_run(int start_level_num);
uint16_t game_get_random_number(uint16_t mod);
void game_prepare_level(int level);
void game_init_level();
void game_init_mario();
void game_run_cycle();
void game_init_player_state();
void game_update_mario_anim();
void game2_update_mario_anim1();
void game2_update_mario_anim2();
void game_adjust_player_position();
// void game_play_sound();
void game_draw_object(object_state_t *os);
void game_draw_mario();
uint8_t game_set_decor_tile_flags4_3_2_0(uint8_t b, int offset);
void game_set_decor_tile_flag0(uint8_t b, int offset);
void inp_copy_state();
void game_set_next_mario_anim_frame();
void game_set_animation(const char* anim_name);
void game_os_set_animation(object_state_t *os, const char* anim_name);
void game_init_level_start_screen();
void game_execute_logic_op();
void game_update_anim_helper();
void game_change_decor_tile_map_quad(const object_state_t *os);
void game_update_score();
void game_adjust_tilemap();
void game_handle_level_change();
void game_handle_projectiles_collisions();
void game_execute_colliding_op();
void game_set_object_to_initial_pos(object_state_t *os);
// extern void game_execute_action_op();
anim_data_t *game_logic_op_helper1(object_state_t *os);
void game_logic_op(object_state_t *os);
void game_collides_op(object_state_t *os);
Animation* game_get_animation(const SpriteSheetConfig* sheet, const char* name);
void game_set_animation(const char* anim_name);
void game_os_set_animation(object_state_t *os, const char* anim_name);
void game_handle_game_over();
anim_data_t *game_init_object_from_anim3(object_state_t *os, anim_data_t *ad);
void game_execute_colliding_op_helper1();
void game_execute_colliding_op_helper2();

#endif /* __GAME_H__ */
