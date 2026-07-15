#ifndef __COMMON_H__
#define __COMMON_H__

#include <stdint.h>
#include <SDL3/SDL.h>

typedef struct {
	char bgm[64];
} AudioConfig;

typedef struct {
    int x;
    int y;
    int w;
    int h;
    int time;
	char frame_name[32];
} FrameInfo;

typedef struct {
    char anim_name[32]; 
    bool loop;
    int frames_count;
    FrameInfo** frames_table;
	uint8_t logic_op_code;
	uint8_t colliding_opcode;
	int bbox_x1;
	int bbox_x2;
	int bbox_y1;
	int bbox_y2;
	uint16_t score;
} Animation;

typedef struct {
    char image[64];
	SDL_Texture *texture;
    FrameInfo* frames;
    int all_frames_count;
    Animation* animations;
    int animations_count;
} SpriteSheetConfig;

typedef struct {
    int firstgid;
    int tilecount;
    int imagewidth;
    int imageheight;
	char image[64];
	SDL_Texture *texture;
	uint8_t tiles[];
} Tileset;

typedef struct {
	uint32_t* data;
	char name[64];
} TileLayer;

typedef struct {
	int width;
	int height;
	int tilewidth;
	int tileheight;
} Tilemap;

typedef struct anim_data_t {
	int8_t unk0;
	int16_t lifes;
	int8_t cycles;
	int8_t unk3;
	uint8_t unk4;
	uint8_t unk5;
	uint8_t unk6;
	uint8_t init_sprite_num;
	uint8_t colliding_opcode;
	uint8_t logic_opcode;
	int8_t sound_num;
	uint8_t rnd;
	uint16_t sprite_num;
	uint16_t sprite_flags;
	uint16_t default_sprite_num;
	uint16_t default_sprite_flags;
	uint16_t anim_w;
	uint16_t anim_h;
	uint16_t score;
	int16_t bounding_box_x1;
	int16_t bounding_box_x2;
	int16_t bounding_box_y1;
	int16_t bounding_box_y2;
	const uint8_t *move_data_ptr;
	uint16_t distance_dx;
	uint16_t distance_dy;
	struct anim_data_t *anim_data1_ptr;
	struct anim_data_t *anim_data2_ptr;
	struct anim_data_t *anim_data3_ptr;
	uint16_t dx;
	uint16_t dy;
	struct anim_data_t *anim_data4_ptr;
	int16_t dx2; /* map_pos_dx */
	int16_t dy2; /* map_pos_dy */
} anim_data_t;

typedef struct object_state_t {
	uint8_t displayed;
	int16_t life;
	int8_t anim_data_cycles;
	int8_t unk3;
	int16_t map_pos_x; /* init_map_pos_x  */
	int16_t map_pos_y; /* init_map_pos_y  */
	anim_data_t *anim_data1_ptr;
	anim_data_t *anim_data2_ptr;
	anim_data_t *anim_data3_ptr;
	anim_data_t *anim_data4_ptr;
	const uint8_t *move_data_ptr;
	int16_t distance_pos_x;
	int16_t distance_pos_y;
	int16_t pos_x;
	int16_t pos_y;
	uint16_t ref_ref_index;
	uint8_t unk26;
	uint8_t unk27;
	uint8_t transparent_flag;
	uint8_t unk29;
	uint8_t tile_num;
	uint8_t visible;
	int16_t anim_data3_ptr_; /* not in the original */
	int16_t anim_data4_ptr_; /* not in the original */
	int16_t anim_data4_seg_; /* not in the original */
	uint8_t texture_idx;
	Animation* anim_ptr;
	uint16_t anim_current_index;
	int64_t anim_cur_frame_time;
	uint8_t unk6;
	int score;
} object_state_t;

typedef struct {
	size_t count;
	uint16_t current_idx;
	object_state_t objects[];
} ObjLayer;

typedef struct anim_frame_t {
	uint8_t frames_count;
	uint8_t action_op3_flag;
	int16_t frame_w;
	int16_t frame_h;
	int16_t _null1;
	int16_t _null2;
	int16_t frame_w2;
	int16_t delta_y;
	int16_t frame_h2;
	int16_t sprite_num;
	int16_t _null3;
	struct anim_frame_t *next_anim_frame;
	int16_t _null4;
	int16_t pos_dx;
	int16_t pos_dy;
	int16_t pos_x;
	int16_t pos_y;
} anim_frame_t;

typedef struct {
	int16_t delta_x;
	int16_t delta_y;
	int16_t tile_map_offs_x;
	int16_t tile_map_offs_y;
	int16_t tile_map_end_offs_x;
	int16_t tile_map_end_offs_y;
	int16_t scroll_dx;
	int16_t scroll_dy;
	int16_t offs_x;
	int16_t offs_y;
	int16_t scroll_inc;
} decor_state_t;

typedef struct {
	uint8_t tile_num;
	uint8_t anim;
	uint8_t tiles_table[4];
} tile_anim_t;

typedef struct {
	int score;
	int extra_life_score;
	uint8_t boss_fight_counter;
	tile_anim_t tile_anims_table[4];
} game_state_t;

typedef struct {
	uint8_t unk0;
	uint8_t unk1; /* mode 2:jumping */
	uint8_t hdir_flags; /* 0:left 1:right, 0x10:climb */
	uint8_t vdir_flags;
	int16_t pos_x;
	int16_t pos_y;
	int16_t dim_w;
	int16_t dim_h;
	int16_t pos_dx_1;
	int16_t pos_dy_1;
	int16_t pos_dx_2;
	int16_t pos_dy_2;
	const uint16_t *move_offsets_data_ptr;
	uint16_t anim_frames_count;
	uint8_t fire_button_counter;
	// uint8_t throwing_ball_counter;
	uint8_t decor_ref_flag0;
	uint8_t increment_life_bar;
	uint8_t lifes_count;
	uint8_t decor_ref_flag4;
	uint8_t decor_ref_flag3;
	uint8_t dead_flag;
	uint8_t decor_ref_flag2;
	uint8_t has_blue_ball;
	int8_t throwing_apple_counter;
	uint8_t energy;
	uint8_t colliding;
	uint8_t action_code;
	int16_t shield_duration;
	int16_t tile_blinking_duration;
	int16_t tilemap_offset;
	uint16_t next_tilemap_offset;
	uint8_t colliding_flag;
	Animation* anim_ptr;
	uint16_t anim_current_index;
	int64_t anim_cur_frame_time;
} player_state_t;

typedef void (*action_op_pf)();

typedef void (*update_mario_anim_helper_pf)();

typedef void (*colliding_op_pf)(object_state_t *os);

typedef void (*logic_op_pf)(object_state_t *os);

#endif /* __COMMON_H__ */
