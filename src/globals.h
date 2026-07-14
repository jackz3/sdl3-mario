#ifndef __GLOBALS_H__
#define __GLOBALS_H__

#include <stdint.h>
#include "util.h"
#include "common.h"

#ifdef VARDECL
#define VARDEF
#else
#define VARDEF extern
#endif

#define TILE_W 8
#define TILE_H 8
#define SPRITE_MARIO 0
#define SPRITE_BLOCKS 1
#define SPRITE_ENEMIES 2

#define GRAVITY      1
#define BOUNCE_RATIO 0.82f
#define MIN_BOUNCE_V 2.0f

#define OBJECTS_SIZE 453
#define TILESET_TABLE_SIZE 2

VARDEF player_state_t player_state;
VARDEF int new_level_flag;
VARDEF int quit_level_flag;
VARDEF uint16_t random_seed;
VARDEF int current_level;
VARDEF game_state_t game_state;
VARDEF decor_state_t decor_state;
VARDEF int player_pos_x, player_pos_y;
VARDEF int cycle_counter;
VARDEF int bonus_count;
VARDEF int cycle_score;
VARDEF const uint16_t *mario_move_offsets_ptr;
VARDEF int restart_level_flag;
VARDEF int cur_anim_data_count;
VARDEF int update_mario_anim_flag;
VARDEF int16_t mario_cur_pos_x1, mario_cur_pos_y, mario_cur_pos_x2;
VARDEF int execute_action_op_flag;
VARDEF int update_decor_counter;
VARDEF int throw_apple_var;
VARDEF int bounding_box_x1, bounding_box_x2, bounding_box_y1, bounding_box_y2;
VARDEF object_state_t objects_table[OBJECTS_SIZE];
VARDEF object_state_t *objects_table_ptr1;
VARDEF object_state_t *objects_table_ptr2;
VARDEF object_state_t *objects_table_ptr3;
VARDEF object_state_t *objects_table_ptr4;
VARDEF object_state_t *objects_table_ptr5;
VARDEF object_state_t *objects_table_ptr6;
VARDEF object_state_t *objects_table_ptr7;
VARDEF object_state_t *objects_table_ptr8;
VARDEF object_state_t *objects_table_ptr9;
VARDEF int _screen_tile_origin_x, _screen_tile_origin_y;
VARDEF int _screen_tile_map_offs_x, _screen_tile_map_offs_y;
VARDEF int _screen_cdg_tile_map_start_x, _screen_cdg_tile_map_start_y;
VARDEF int paused;
VARDEF int time_scale;
VARDEF uint64_t last_frame_tick;
VARDEF uint64_t delta_time;
VARDEF uint64_t last_fps_tick;
VARDEF uint64_t fps;;
/* input.c */
VARDEF uint8_t inp_direction_mask;
VARDEF uint8_t inp_fire_button;

/* resource.c */
VARDEF Tileset* tilesets_table[TILESET_TABLE_SIZE];
VARDEF Tilemap* tilemap;
VARDEF TileLayer* middle_layer;

VARDEF SpriteSheetConfig* spritesheets[3];
VARDEF ObjLayer* obj_layer;
VARDEF AudioConfig* audio_config;


/* staticres.c */
VARDEF anim_data_t anim_data0[23];
extern const uint16_t mario_move_offsets_table__v1[58];

#endif /* __GAME_H__ */