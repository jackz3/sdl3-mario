#define VARDECL
#include "game.h"
#include "fileio.h"
#include "globals.h"
#include "input.h"
#include "resource.h"
#include "sound.h"
#include "systemstub.h"

static void game_translate_object_table(object_state_t *os, int num, int16_t dx, int16_t dy) {
	int i;
	for (i = 0; i < num && (os->displayed & 0x80) == 0; ++i) {
		if (os->displayed) {
			os->pos_x += dx;
			os->pos_y += dy;
		}
		++os;
	}
}

static void game_translate_object_tables(int16_t dx, int16_t dy) {
	game_translate_object_table(obj_layer->objects, obj_layer->count, dx, dy);
	// 	game_translate_object_table(objects_table_ptr1, 410, dx, dy);
	game_translate_object_table(objects_table_ptr2, 7, dx, dy);
	game_translate_object_table(objects_table_ptr6, 2, dx, dy);
	// game_translate_object_table(objects_table_ptr7, 1, dx, dy);
}

static void game_adjust_objects_position() {
	int _cx, _bx, _ax = 0;

	if (player_state.dead_flag) goto adjust_dy;

	/* X coord */
	if (player_state.pos_x >= 90) {
		if (decor_state.tile_map_offs_x >= decor_state.tile_map_end_offs_x) {
			SDL_Log("game_adjust_objects_position: decor_state.tile_map_offs_x=%d >= decor_state.tile_map_end_offs_x=%d", decor_state.tile_map_offs_x, decor_state.tile_map_end_offs_x);
			goto adjust_dx; }
		_cx = decor_state.tile_map_offs_x;// + _screen_cdg_tile_map_h;
		_ax = GAME_SCROLL_DX;
		if (_cx >= tilemap->width && GAME_SCROLL_DX > decor_state.scroll_dx) {
			_ax = decor_state.scroll_dx;
		}
		game_translate_object_tables(-_ax, 0);
		player_state.pos_x -= _ax;
		decor_state.scroll_dx -= _ax;
		if (decor_state.scroll_dx < -8) {
			// decor_state.tile_map_offs_x += _screen_cdg_tile_map_h;
			int scroll_dx = -decor_state.scroll_dx;
			decor_state.tile_map_offs_x += scroll_dx >> 3;
			decor_state.scroll_dx = -(scroll_dx & 7);
		}
	}
adjust_dx:
	// decor_state.scroll_dx &= 7;
	_ax = _bx = decor_state.scroll_dx;
	player_state.pos_dx_2 = -_bx;
	_ax = 0;

adjust_dy:
	// _bx = _ax = decor_state.scroll_dy;
	// player_state.pos_dy_2 = -_bx;

	decor_state.offs_x = player_state.pos_dx_2;
	// decor_state.tile_block_x = decor_state.tile_map_offs_x;
	// decor_state.tile_block_y = decor_state.tile_map_offs_y;
}

void game_init()
{
	memset(&game_state, 0, sizeof(game_state));
	memset(&decor_state, 0, sizeof(decor_state));
	memset(&player_state, 0, sizeof(player_state));
		// res_init_static_data();
		// game_state.starshield_object_state = &objects_table[417];
		objects_table_ptr1 = &objects_table[0];
		objects_table_ptr2 = &objects_table[410]; /* bullets */
		// objects_table_ptr3 = &objects_table[437]; /* bomb */
		objects_table_ptr4 = &objects_table[438];
		// objects_table_ptr5 = &objects_table[446]; //blue ball, red ball
		objects_table_ptr6 = &objects_table[448]; /* apples */
		// objects_table_ptr7 = &objects_table[452]; // wood, spring
		objects_table_ptr8 = &objects_table[421]; /* bonuses */
		objects_table_ptr9 = &objects_table[426];/* bonuses */

	restart_level_flag = 0;
	quit_level_flag = 0;
	throw_apple_var = 0;
	bounding_box_x1 = bounding_box_x2 = bounding_box_y1 = bounding_box_y2 = 0;
	random_seed = (uint16_t)time(0);
}

void game_prepare_level(int level) {
	print_debug(DBG_GAME, "game_prepare_level(%d)", level);
	current_level = level;
	game_state.score = 0;
	game_init_player_state();
	res_load_level_data(current_level);
	
	sys_set_tilemap_data(tilemap->width, tilemap->height);
	game_init_level();
	game_init_mario();
	snd_play_song(audio_config->bgm);
	inp_start_level(current_level);
}

void game_init_player_state() {
	memset(&player_state, 0, sizeof(player_state_t));
		player_state.dim_w = 18;
		player_state.dim_h = 32;
		player_state.pos_dx_1 = 10;
		player_state.pos_dy_1 = 31;

	player_state.hdir_flags = 1;
	player_state.vdir_flags = 0;
	player_state.pos_x = -16;
	player_state.pos_y = -16;
	player_state.lifes_count = 3;
	cur_anim_data_count = 2; //max count of bullets
	mario_move_offsets_ptr = &mario_move_offsets_table__v1[40];
}

void game_init_level() {
	print_debug(DBG_GAME, "game_init_level() level=%d", current_level);
	new_level_flag = 0;
	// player_state.keys_count = 0;
		player_pos_x = 48;
		player_pos_y = 160;
		_screen_tile_origin_x = _screen_cdg_tile_map_start_x;
		_screen_tile_origin_y = _screen_cdg_tile_map_start_y;

	player_state.tilemap_offset = 0;
	player_state.next_tilemap_offset = 0;
	// player_state.has_spring = 0;
		mario_move_offsets_ptr = &mario_move_offsets_table__v1[40];

	quit_level_flag = 0;
	game_state.boss_fight_counter = 0;
	// game_init_level_helper();
	memset(objects_table, 0, sizeof(objects_table));
	// game_init_objects_from_positref(res_posit_ref, 0);
	game_init_level_start_screen();
	cycle_score = 0;
	update_mario_anim_flag = 1;
}

void game_set_animation(const char* anim_name) {
	Animation* anim = game_get_animation(spritesheets[0], anim_name);
	if (anim) {
		player_state.anim_ptr = anim;
		player_state.anim_current_index = 0;
		player_state.anim_cur_frame_time = anim->frames_table[0]->time;
	}
}

void game_os_set_animation(object_state_t *os, const char* anim_name) {
	Animation* anim = game_get_animation(spritesheets[0], anim_name);
	if (anim) {
		os->anim_ptr = anim;
		os->anim_current_index = 0;
		os->anim_cur_frame_time = anim->frames_table[0]->time;
	}
}

void game_init_mario() {
	player_state.pos_x = player_pos_x;
	player_state.pos_y = player_pos_y;
	player_state.unk1 = 0;
	player_state.hdir_flags = 1;
	player_state.vdir_flags = 0;
	// player_state.anim_frames_count = 0;
	// player_state.throwing_apple_counter = 0;
	// player_state.increment_life_bar = 1;
	player_state.dead_flag = 0;
	// player_state.energy = 0;
	player_state.colliding = 0;
	player_state.action_code = 0;
	game_set_animation("big_stand");

	execute_action_op_flag = 0;
}

static void game_setup_object_near_player(object_state_t *os, const char* anim_name) {
	os->distance_pos_x = (player_state.hdir_flags & 1) ? 1 : -1;
	os->distance_pos_y = 1;
	game_os_set_animation(os, anim_name);
	// os->move_data_ptr = ad->move_data_ptr;
	// os->anim_data1_ptr = ad;
	os->displayed = 1;
	os->life = 7;
	os->pos_x = player_state.pos_x + player_state.dim_w -8; // + player_state.anim_frame_ptr->pos_x;
	os->pos_y = player_state.pos_y + 4; // + player_state.anim_frame_ptr->pos_y;
}

static void game_throw_apple() {
	if (update_mario_anim_flag) {
	if (player_state.fire_button_counter) {
		--player_state.fire_button_counter;
		return;
	}
	if (inp_fire_button == 0) {
		throw_apple_var = 1;
		return;
	}
	if (throw_apple_var) {
		int i;
		object_state_t *os = objects_table_ptr6;
		throw_apple_var = 0;
		for (i = 0; i < cur_anim_data_count; ++i) {
			if (os->displayed == 0 && (player_state.hdir_flags & 0x30) == 0) {
				player_state.fire_button_counter = 5;
				game_setup_object_near_player(os, "fireball");
				snd_play_sfx("fireball");
				break;
			}
			++os;
		}
	}
	}
}

static void game_handle_objects6() {
	int i;
	object_state_t *os = objects_table_ptr6;
	/* draw apples */
	for (i = 0; i < cur_anim_data_count; ++i) {
		if (os->displayed) {
			os->distance_pos_y += GRAVITY;
			os->pos_y += os->distance_pos_y - decor_state.delta_y;
			os->pos_x += os->distance_pos_x - decor_state.delta_x;
			if (os->pos_x >= -8 && os->pos_x <= GAME_SCREEN_W && os->pos_y >= -8 && os->pos_y <= GAME_SCREEN_H) {
				game_draw_object(os);
			} else {
				os->displayed = 0;
			}
		}
		++os;
	}
}


static void game_update_life_bar() {
	if (player_state.lifes_count > 0) {
		return;
	}
	if (player_state.pos_y >= GAME_SCREEN_H) {
			player_state.pos_y = 161;
	} else {
		if (update_mario_anim_flag == 0) {
			return;
		}
		if (player_state.colliding == 0) {
			return;
		}
	}
	--player_state.colliding;
	if (player_state.dead_flag) {
		return;
	}
	--player_state.lifes_count;
	if (player_state.lifes_count == 0) {
		quit_level_flag = 1;
	}
		// cur_anim_data_ptr = &anim_data0[0];
		// cur_anim_data_count = 3;
	// player_state.tilemap_offset = player_state.next_tilemap_offset - 2;
	game_adjust_player_position();
	player_state.dead_flag = 1;
	print_debug(DBG_GAME, "game_update_life_bar() dead_flag");
	update_mario_anim_flag = 0;
	// player_state.move_offsets_data_ptr = mario_move_offsets_table5;
	// snd_play_sfx(SND_SAMPLE_8);
}


static void game_handle_objects2() {
	int i;
	object_state_t *os = objects_table_ptr2;
	for (i = 0; i < 7; ++i, ++os) {
		if (os->displayed) {
			anim_data_t *ad = os->anim_data1_ptr;
			if (ad->cycles != 0 && --os->anim_data_cycles == 0) {
				if (ad->anim_data1_ptr == 0) {
					os->displayed = 0;
					continue;
				}
				ad = ad->anim_data1_ptr;
				os->anim_data1_ptr = ad;
				os->anim_data_cycles = ad->cycles;
				os->unk26 = ad->unk4;
			}
			if (os->unk26 & 0x10) {
				if (ad->move_data_ptr != 0) {
					if (os->move_data_ptr[0] == 0x88) {
						os->move_data_ptr = ad->move_data_ptr;
					}
					os->pos_x += (int8_t)os->move_data_ptr[0];
					os->pos_y += (int8_t)os->move_data_ptr[1];
					os->move_data_ptr += 2;
				} else {
					os->pos_x += ad->distance_dx;
					os->pos_y += ad->distance_dy;
				}
			} else {
				int j, count = 4;
				int16_t delta = os->anim_data3_ptr_;
				for (j = 0; j < count; ++j) {
					os->anim_data4_seg_ += os->map_pos_y;
					os->anim_data4_ptr_ += os->map_pos_x;
					if (delta < os->anim_data4_ptr_) {
						os->anim_data4_ptr_ -= delta;
						os->pos_x += os->distance_pos_x;
					}
					if (delta < os->anim_data4_seg_) {
						os->anim_data4_seg_ -= delta;
						os->pos_y += os->distance_pos_y;
					}
				}
			}
			os->pos_x -= decor_state.delta_x;
			if (os->pos_x >= -8 && os->pos_x <= GAME_SCREEN_W) {
				os->pos_y -= decor_state.delta_y;
				if (os->pos_y >= -8 && os->pos_y <= GAME_SCREEN_H) {
					game_draw_object(os);
					continue;
				}
			}
			os->displayed = 0;
		}
	}
}

void game_run_cycle() {
	cycle_counter++;
	cycle_counter &= 1;
	inp_copy_state();
	game_adjust_objects_position();
	game_update_mario_anim();
	// game_play_sound();
	game_throw_apple();
	game_adjust_tilemap();
	game_execute_logic_op();
	game_handle_objects2();
	game_handle_objects6(); //bullet
	// game_execute_action_op();
	game_handle_projectiles_collisions();
	game_execute_colliding_op();
	game_update_score();
	game_update_life_bar();
	game_handle_level_change();
	game_draw_mario();
	// sys_add_to_sprite_list(res_lifebar_spr, player_state.energy * 36 >> 6, 4, 4, SSF_VISIBLE, 3);
}

void game_draw_mario() {
	int x, y;
	Animation *anim = player_state.anim_ptr;
	x = player_state.pos_x;
	y = player_state.pos_y;
	sys_add_to_sprite_list(SPRITE_MARIO, anim, player_state.anim_current_index, x, y, SSF_VISIBLE, player_state.hdir_flags);
}

Animation* game_get_animation(const SpriteSheetConfig* sheet, const char* name) {
    for (int i = 0; i < sheet->animations_count; i++) {
        if (strcmp(sheet->animations[i].anim_name, name) == 0) {
            return &(sheet->animations[i]);
        }
    }
    return NULL;
}

static void game_reset_objects8() {
	int i;
	object_state_t *os = objects_table_ptr8;
	player_state.fire_button_counter = 0;
	bonus_count = 0;
	execute_action_op_flag = 0;
	for (i = 0; i < 32; ++i) {
		os->displayed = 0;
		os->life = 0;
		os->distance_pos_x = 0;
		os->move_data_ptr = 0;
		os->anim_data_cycles = 0;
		os->unk3 = 0;
		os->distance_pos_y = 0;
		os->transparent_flag = 0;
		++os;
	}
}

static void game_set_tile_offsets() {
	static const uint8_t game_state_unk16__v1[8] = { 149, 129, 149, 129, 0, 0, 165, 166 };
	const uint8_t *p;
	int i, j, tile_num;

	for (i = 0; i < 256; ++i) {
		// _screen_cdg_offsets[i] = i;
	}
		tile_num = 240;
		p = game_state_unk16__v1;
	for (i = 0; i < 4; ++i) {
		tile_anim_t *ta = &game_state.tile_anims_table[i];
		ta->tile_num = tile_num;
		ta->anim = 0;
		for (j = 0; j < 4; ++j) {
			ta->tiles_table[j] = tile_num;
			++tile_num;
		}
	}

}

static void game_update_cur_objects_ptr() {
	int x1, x2;
	object_state_t *os;
	x1 = tilemap_origin_x - 24;
	x2 = tilemap_origin_x + GAME_SCREEN_W + 24;

	for (size_t i =0; i < obj_layer->count; ++i) {
		os = &obj_layer->objects[i];
		// if (os->map_pos_x > x2) {
		// 	break;
		// }
		os->displayed = 1;
		if (os->map_pos_x >= x1 && os->map_pos_x <= x2) {
			if (os->anim_ptr != NULL) {
			os->displayed = 2;
			os->pos_x = os->map_pos_x - tilemap_origin_x;
			os->pos_y = os->map_pos_y;
			// os->anim_data1_ptr = _si;
			// os->anim_data3_ptr = _si;
			// os->anim_data4_ptr = _si->anim_data2_ptr;
			// os->distance_pos_x = _si->distance_dx;
			// os->distance_pos_y = _si->distance_dy;
			// os->move_data_ptr = _si->move_data_ptr;
			os->anim_cur_frame_time = os->anim_ptr->frames_table[0]->time;
			// os->unk3 = _si->unk3;
			// os->life = _si->lifes;
			// os->unk26 = _si->unk4;
			// os->unk27 = _si->unk5;
			// os->transparent_flag = 0;
			}
		}
	}
}

static void game_init_level_helper2() {
		update_mario_anim_flag = 0;
		memset(&decor_state, 0, sizeof(decor_state));
		decor_state.tile_map_offs_x = _screen_tile_origin_x;
		_screen_tile_map_offs_x = _screen_tile_origin_x; // / _screen_cdg_tile_map_h;
		decor_state.tile_map_offs_y = _screen_tile_origin_y;
		_screen_tile_map_offs_y = _screen_tile_origin_y;
		decor_state.tile_map_end_offs_x = tilemap->width - (GAME_SCREEN_W / tilemap->tilewidth);
		decor_state.tile_map_end_offs_y = 0;
		// decor_state.tile_block_x = decor_state.tile_map_offs_x;
		// decor_state.tile_block_y = decor_state.tile_map_offs_y;
		// game_set_tile_offsets();
		game_update_cur_objects_ptr();
		game_reset_objects8();
}

static void game_move_object(object_state_t *os) {
	int dy, dx;
	os->distance_pos_x = 0;
	os->distance_pos_y = 0;

	dy = player_state.pos_y + 4 - os->pos_y;
	os->map_pos_y = (dy < 0) ? -dy : dy;

	dx = player_state.pos_x - os->pos_x;
	os->map_pos_x = (dx < 0) ? -dx : dx;

	os->anim_data3_ptr_ = (os->map_pos_x > os->map_pos_y) ? os->map_pos_x : os->map_pos_y;
	if (dx != 0) {
		if (dx < 0) {
			--os->distance_pos_x;
		} else {
			++os->distance_pos_x;
		}
	}
	if (dy != 0) {
		if (dy < 0) {
			--os->distance_pos_y;
		} else {
			++os->distance_pos_y;
		}
	}
	os->anim_data4_ptr_ = 0;
	os->anim_data4_seg_ = 0;
}

void game_init_level_start_screen() {
	game_init_level_helper2();
	if (player_state.dead_flag) {
		game_init_mario();
	}
	player_state.pos_x = player_pos_x;// - _screen_tile_map_offs_x_shl4;
	player_state.pos_y = player_pos_y;// - _screen_tile_map_offs_y_shl4;
	player_state.pos_dx_2 = 0;
	player_state.pos_dy_2 = 0;
	player_state.hdir_flags &= 1;
	sys_clear_sprite_list();
	for (int i = 0; i < 2; ++i) {
		game_adjust_tilemap();
		game_execute_logic_op();
	}
	++update_mario_anim_flag;
}

void game_adjust_tilemap() {
	// _screen_tile_map_offs_y_shl4 = 0; // (decor_state.tile_map_offs_y << 4) - decor_state.scroll_dy;
	// _screen_tile_map_offs_x_shl4 = - decor_state.scroll_dx;
	sys_set_tilemap_origin(-decor_state.scroll_dx, 0);
}

uint8_t game_set_decor_tile_flags4_3_2_0(uint8_t b, int offset) {
	uint8_t m;
	// int ref_offset = res_decor_cdg[offset] * 8;
	// if (res_decor_ref[ref_offset + 4] & 0xFF) {
	// 	++player_state.decor_ref_flag4;
	// }
	// if (res_decor_ref[ref_offset + 3] & 0xFF) {
	// 	++player_state.decor_ref_flag3;
	// }
	// if (res_decor_ref[ref_offset + 2] & 0xFF) {
	// 	player_state.decor_ref_flag2 = 1;
	// 	res_decor_cdg[offset] = res_decor_ref[ref_offset + 2];
	// }
	// m = res_decor_ref[ref_offset];
	int tile_id = middle_layer->data[offset];
	if (tile_id == 0) {
		return 0;
	}
	for (int i = 0; i < TILESET_TABLE_SIZE; ++i) {
		Tileset *ts = tilesets_table[i];
		if (!ts)	break;
		int tile_id_in_ts = tile_id - ts->firstgid;
		if (tile_id_in_ts >= 0 && tile_id_in_ts < ts->tilecount) {
			m = ts->tiles[tile_id_in_ts];
			// SDL_Log("tile_id=%d tile_id_in_ts=%d m=%d", tile_id, tile_id_in_ts, m);
			break;
		}
	}
	if (b & m) {
		player_state.decor_ref_flag0 |= b;
	}
	return m;
}

void game_set_next_mario_anim_frame() {
	Animation* anim = player_state.anim_ptr;
	if (anim && anim->frames_count > 0) {
		player_state.anim_cur_frame_time -= delta_time;
		if (player_state.anim_cur_frame_time <= 0) {
			if (player_state.anim_current_index + 1 < anim->frames_count) {
				player_state.anim_current_index++;
				player_state.anim_cur_frame_time += anim->frames_table[player_state.anim_current_index]->time;
			} else if (anim->loop) {
				player_state.anim_current_index = 0;
				player_state.anim_cur_frame_time += anim->frames_table[0]->time;
			}
		}
	}
}

void game_set_decor_tile_flag0(uint8_t b, int offset) {
	// if (!middle_layer || offset < 0 || offset >= (tilemap->width * tilemap->height)) {
    //     return; // 索引越界，直接返回
    // }
	uint8_t m;
	int tile_id = middle_layer->data[offset];
	if (tile_id == 0) {
		return;
	}
	for (int i = 0; i < TILESET_TABLE_SIZE; ++i) {
		Tileset *ts = tilesets_table[i];
		if (!ts)	break;
		int tile_id_in_ts = tile_id - ts->firstgid;
		if (tile_id_in_ts >= 0 && tile_id_in_ts < ts->tilecount) {
			m = ts->tiles[tile_id_in_ts];
			// SDL_Log("flag0 tile_id=%d tile_id_in_ts=%d m=%d", tile_id, tile_id_in_ts, m);
			break;
		}
	}
	if (b & m) {
		player_state.decor_ref_flag0 |= b;
	}
}

void game_update_mario_anim() {
	player_state.decor_ref_flag2 = 0;
	player_state.decor_ref_flag0 = 0;
	decor_state.scroll_inc = 0;
	if (update_mario_anim_flag) {
		if (inp_direction_mask & GAME_DIR_UP) {
			if (player_state.vdir_flags == 3) {
				player_state.vdir_flags = 0;
			}
		} else {
			player_state.vdir_flags |= 1;
		}
		game_update_anim_helper();
		if (player_state.hdir_flags & 8) {
			game_set_next_mario_anim_frame();
			if (player_state.anim_current_index == 0) {
			// if (player_state.anim_cur_frame_time <= 0) {
				player_state.hdir_flags &= ~8;
			}
		}
		if (player_state.decor_ref_flag2) {
			// if (snd_sample_priority_table[0] >= _snd_current_sfx_priority) {
			// 	_snd_current_sfx_priority = snd_sample_priority_table[0];
			// 	_snd_current_sfx_num = 0;
			// }
		}
	} else if (player_state.dead_flag) {
		print_debug(DBG_GAME, "game_update_mario_anim() player_state.dead_flag player_state.pos_y=%d", player_state.pos_y);
		if (player_state.pos_y >= 161) {
			if (quit_level_flag) {
				quit_level_flag = 2;
			} else {
				restart_level_flag = 1;
			}
		} else {
			uint16_t dx = player_state.move_offsets_data_ptr[0];
			uint16_t dy = player_state.move_offsets_data_ptr[1];
			if (dx == 0x8888) {
				player_state.pos_y = 161;
			} else {
				player_state.move_offsets_data_ptr += 2;
				player_state.pos_x += (int16_t)dx;
				player_state.pos_y += (int16_t)dy;
			}
		}
	} else if (player_state.action_code) {
		if (player_state.action_code == 1) {
			game_set_animation("big_walk"); // Placeholder
			player_state.action_code = 2;
		}
		if (player_state.action_code < 3) {
			// Placeholder for action_op3_flag logic
			// if (player_state.anim_ptr && ...)
		}
		// game_set_next_mario_anim_frame();
	}
}

void game_draw_object(object_state_t *os) {
	// if (ad->anim_h != 0) {
	// 	const uint8_t *spr = res_level_spr;
	// 		if ((ad->sprite_flags & 0xF000) == 0x9000) {
	// 			spr = res_monster_spr;
	// 		}
	// 		if (os->transparent_flag) {
	// 			os->transparent_flag = 0;
	// 			sys_add_to_sprite_list(spr, ad->sprite_num, os->pos_x, os->pos_y, SSF_HITMODE, 0);
	// 		} else {
	// 			sys_add_to_sprite_list(spr, ad->sprite_num, os->pos_x, os->pos_y, SSF_VISIBLE, 0);
	// 		}
	// }
	if (os->anim_ptr) {
		FrameInfo* fi = os->anim_ptr->frames_table[os->anim_current_index];
		// SDL_Log("game_draw_object anim_current_index=%d w=%d h=%d x=%d y=%d", os->anim_current_index, fi->w, fi->h, os->pos_x, os->pos_y);
		sys_add_to_sprite_list(os->texture_idx, os->anim_ptr, os->anim_current_index, os->pos_x, os->pos_y, SSF_VISIBLE, 0);
	}
}

static void game_execute_logic_op_helper2(object_state_t *_di) {
		int i;
		anim_data_t *_bx;// = ad->anim_data4_ptr;
		anim_data_t *_bp;// = ad;
		object_state_t *os = objects_table_ptr2;
		for (i = 0; i < 7; ++i) {
			if (os->displayed == 0) {
				_di->unk3 = _bp->unk3;
				os->anim_data1_ptr = _bx;
				os->pos_x = _di->pos_x + _bp->dx2;
				os->pos_y = _di->pos_y + _bp->dy2;
				os->displayed = _bx->unk0;
				os->life = _bx->lifes;
				os->distance_pos_x = _bx->distance_dx;
				os->distance_pos_y = _bx->distance_dy;
				os->move_data_ptr = _bx->move_data_ptr;
				os->anim_data_cycles = _bx->cycles;
				os->unk3 = _bx->unk3;
				os->unk26 = _bx->unk4;
				os->unk27 = _bx->unk5;
				// game_play_anim_data_sfx(_bx);
				if ((_bx->unk4 & 0x10) == 0) {
					game_move_object(os);
				}
				return;
			}
			++os;
		}
}

void game_execute_logic_op() {
	int x1, x2;
	object_state_t *os;
	x1 = decor_state.tile_map_offs_x * TILE_W + decor_state.scroll_dx - 24;
	x2 = decor_state.tile_map_offs_x * TILE_W + decor_state.scroll_dx + GAME_SCREEN_W + 24;
	for (int i = 0; i < obj_layer->count; ++i) {
		os = &obj_layer->objects[i];
		if (os->displayed == 0) {
			continue;
		}
		if (os->displayed == 1) {
			if (os->map_pos_x < x1 || os->map_pos_x > x2) {
				continue;
			}
		}
		if (os->displayed == 2){
			if (os->pos_x < -24 || os->pos_x > GAME_SCREEN_W + 24) {
				os->displayed = 0;
				continue;
			}
		}
		if (os->displayed == 1 && os->anim_ptr != NULL) {
			os->anim_ptr->bbox_x1 = 0;
			os->anim_ptr->bbox_x2 = 16;
			os->anim_ptr->bbox_y1 = 10;
			os->anim_ptr->bbox_y2 = 28;
			os->displayed = 2;
			os->pos_x = os->map_pos_x - decor_state.tile_map_offs_x * TILE_W + decor_state.scroll_dx;
			os->pos_y = os->map_pos_y;
			os->anim_cur_frame_time = os->anim_ptr->frames_table[0]->time;
			// os->distance_pos_x = _si->distance_dx;
			// os->distance_pos_y = _si->distance_dy;
			// os->move_data_ptr = _si->move_data_ptr;
			// os->unk3 = _si->unk3;
			os->life = 1;
			os->unk26 = 2; // _si->unk4;
			// os->transparent_flag = 0;
		}
				game_logic_op(os);
				if (os->displayed == 0) {
					os->displayed = (os->visible != 0) ? 1 : 0;
				} else {
					// if (ad->unk3 != 0 && --os->unk3 <= 0) {
					// 	os->unk3 = 1;
						if ((os->unk26 & 0x20) || (os->pos_x <= GAME_SCREEN_W && os->pos_x >= 0)) {
							//碎屑 game_execute_logic_op_helper2(os);
						}
						if (os->pos_x >= -24 && os->pos_x <= GAME_SCREEN_W + 24) {
							game_draw_object(os);
						} else {
							// os->displayed = 1;
						}
					// }
				}
	}
}

void game_set_object_to_initial_pos(object_state_t *os) {
	int x, y;
	// if (ad->move_data_ptr) {
	// 	if (os->move_data_ptr[0] == 0x88) {
	// 		os->move_data_ptr = ad->move_data_ptr;
	// 	}
	// 	x = (int8_t)os->move_data_ptr[0];
	// 	y = (int8_t)os->move_data_ptr[1];
	// 	os->move_data_ptr += 2;
	// } else {
		x = -os->distance_pos_x;
		y = os->distance_pos_y;
	// }
	// SDL_Log("game_set_object_to_initial_pos vx=%d x=%d y=%d", x, os->pos_x, os->pos_y);
	os->pos_x += x;// - decor_state.delta_x;
	os->pos_y += y - decor_state.delta_y;
}

anim_data_t *game_logic_op_helper1(object_state_t *os) {
	// if (ad->cycles != 0 && --os->anim_data_cycles == 0) {
	// 	anim_data_t *_si = ad->anim_data1_ptr;
	// 	if (_si == (anim_data_t *)0xFFFFFFFF) {
	// 		_si = os->anim_data3_ptr;
	// 	}
	// 	if (_si == 0) {
	// 		os->displayed = 0;
	// 		return ad;
	// 	}
	// 	ad = _si;
	// 	os->anim_data1_ptr = ad;
	// 	os->distance_pos_x = ad->distance_dx;
	// 	os->distance_pos_y = ad->distance_dy;
	// 	os->anim_data_cycles = ad->cycles;
	// }
	if (os->anim_ptr) {
		FrameInfo* fi = os->anim_ptr->frames_table[os->anim_current_index];
		os->anim_cur_frame_time -= delta_time;
		if (fi && os->anim_cur_frame_time <= 0) {
			if (os->anim_ptr->loop) {
				os->anim_current_index = (os->anim_current_index + 1) % os->anim_ptr->frames_count;
				os->anim_cur_frame_time += fi->time;
			} else {
				if (os->anim_current_index < os->anim_ptr->frames_count - 1) {
					os->anim_current_index++;
					os->anim_cur_frame_time += fi->time;
				} else {
					os->displayed = 0;
				}
			}
		}
	}
	game_set_object_to_initial_pos(os);
	// return ad;
}

uint16_t game_get_random_number(uint16_t mod) {
	uint16_t r1 = random_seed;
	uint16_t r2 = r1;
	assert(mod != 0);
	r1 <<= 1;
	r1 += r2;
	r1 <<= 1;
	r1 += r2 * 3;
	r1 <<= 2;
	r1 += r2;
	r1 <<= 2;
	r1 += r2;
	r1 <<= 2;
	r1 += r2;
	r1 <<= 1;
	r1 += r2;
	r1 <<= 2;
	r1 += r2;
	r1 <<= 2;
	r1 += r2;
	random_seed = r1 + 1;
	return random_seed % mod;
}

void game_execute_colliding_op() {
	if (!player_state.dead_flag) {
		object_state_t *os;
		player_state.colliding_flag = 0;
		bounding_box_y1 = player_state.pos_y;// + af->delta_y;
		bounding_box_y2 = player_state.pos_y + player_state.dim_h;
		bounding_box_x1 = player_state.pos_x + 2;
		bounding_box_x2 = player_state.pos_x + 14;
		game_execute_colliding_op_helper1();
		game_execute_colliding_op_helper2();
		for (size_t i = 0; i < obj_layer->count; ++i) {
			os = &obj_layer->objects[i];
			if (os->displayed == 2) {
				if (os->unk26 & 2) {
					Animation *anim = os->anim_ptr;
					// SDL_Log("game_execute_colliding_op() checking collision with object %p pos_x=%d pos_y=%d anim=%p bbox_x1=%d bbox_x2=%d bbox_y1=%d bbox_y2=%d", os, os->pos_x, os->pos_y, anim, anim->bbox_x1, anim->bbox_x2, anim->bbox_y1, anim->bbox_y2);
					if (os->pos_y + anim->bbox_y2 >= bounding_box_y1 && os->pos_y + anim->bbox_y1 <= bounding_box_y2) {
						if (os->pos_x + anim->bbox_x2 >= bounding_box_x1 && os->pos_x + anim->bbox_x1 <= bounding_box_x2) {
							SDL_Log("game_execute_colliding_op() collision detected with object %p", os);
							game_collides_op(os);
						}
					}
				}
			}
		}
				if (player_state.colliding_flag != 0) {
					player_state.unk1 = 2;
					player_state.hdir_flags &= ~4;
					player_state.move_offsets_data_ptr = mario_move_offsets_ptr + 3;
				}
	}
}

/* bullets collision */
void game_execute_colliding_op_helper1() {
	int i;
	object_state_t *os = objects_table_ptr2;
	update_decor_counter = 7;
	for (i = 0; i < 7; ++i, ++os) {
		if (os->displayed) {
			anim_data_t *ad = os->anim_data1_ptr;
			if (ad->unk4 & 1) {
				if (os->pos_y + ad->bounding_box_y2 < bounding_box_y1 || os->pos_y + ad->bounding_box_y1 > bounding_box_y2) {
					continue;
				}
				if (os->pos_x + ad->bounding_box_x2 < bounding_box_x1 || os->pos_x + ad->bounding_box_x1 > bounding_box_x2) {
					continue;
				}
				player_state.colliding = 1;
				if (ad->anim_data3_ptr != 0) {
					game_init_object_from_anim3(os, ad);
				} else {
					os->displayed = 0;
				}
				break;
			}
		}
	}
}

/* bonus collision */
void game_execute_colliding_op_helper2() {
	if (bonus_count != 0) {
		int i;
		object_state_t *os = objects_table_ptr8;
		for (i = 0; i < 16; ++i, ++os) {
			if (os->displayed) {
				if (os->unk26 & 2) {
					anim_data_t *ad = os->anim_data1_ptr;
					if (os->pos_y + ad->bounding_box_y2 < bounding_box_y1 || os->pos_y + ad->bounding_box_y1 > bounding_box_y2) {
						continue;
					}
					if (os->pos_x + ad->bounding_box_x2 < bounding_box_x1 || os->pos_x + ad->bounding_box_x1 > bounding_box_x2) {
						continue;
					}
					if (ad->colliding_opcode != 14) {
							os->transparent_flag ^= 2;
						player_state.colliding = 1;
					} else {
						cycle_score += ad->score;
						if (ad->anim_data3_ptr != 0) {
							// game_play_anim_data_sfx(game_init_object_from_anim3(os, ad));
						} else {
							os->displayed = 0;
						}
					}
					break;
				}
			}
		}
	}
}

anim_data_t *game_init_object_from_anim3(object_state_t *os, anim_data_t *ad) {
	anim_data_t *next = ad->anim_data3_ptr;
	os->pos_x += ad->dx;
	os->pos_y += ad->dy;
	os->anim_data_cycles = next->cycles;
	os->unk3 = ad->unk3;
	os->unk26 = next->unk4;
	os->unk27 = next->unk5;
	os->life = next->lifes;
	os->distance_pos_x = next->distance_dx;
	os->move_data_ptr = next->move_data_ptr;
	os->anim_data4_ptr = next->anim_data2_ptr;
	os->distance_pos_y = next->distance_dy;
	os->anim_data1_ptr = next;
	os->anim_data3_ptr = next;
	return next;
}

int game_projectile_collides(object_state_t *os) {
	int i;
	// anim_data_t *ad;
	Animation *anim = os->anim_ptr;
	object_state_t *_si;
	if ((os->unk26 & 1) == 0) return 1;
	// ad = os->anim_data1_ptr;
	if (os->pos_y >= GAME_SCREEN_H || os->pos_y + anim->bbox_y2 < 0) return 1;
	if (os->pos_x >= GAME_SCREEN_W || os->pos_x + anim->bbox_x2 < 0) return 1;
	bounding_box_x1 = os->pos_x + anim->bbox_x1;
	bounding_box_x2 = os->pos_x + anim->bbox_x2;
	bounding_box_y1 = os->pos_y + anim->bbox_y1;
	bounding_box_y2 = os->pos_y + anim->bbox_y2;
	update_decor_counter = 7;
	_si = objects_table_ptr6;
	for (i = 0; i < cur_anim_data_count; ++i, ++_si) {
		if (_si->displayed == 0) {
			--update_decor_counter;
			if (update_decor_counter == 0) {
				return 0;
			}
		} else {
			int _bp = _si->pos_x;
			int _dx = _si->pos_y;
			Animation *ad2 = _si->anim_ptr;
			if (_dx + ad2->bbox_y1 > bounding_box_y2 || _dx + ad2->bbox_y2 < bounding_box_y1) {
				continue;
			}
			if (_bp + ad2->bbox_x1 > bounding_box_x2 || _bp + ad2->bbox_x2 < bounding_box_x1) {
				continue;
			}
			_si->displayed = 0;
			if (os->life == 0) {
				return 0;
			}
			// if (ad->colliding_opcode == 17) {
			// 	game_handle_projectiles_collisions_helper3(os, ad);
			// }
			os->transparent_flag ^= 1;
			--os->life;
			print_debug(DBG_GAME, "life counter = %d", os->life);
			if (os->life > 0) {
				return 0;
			}
			// if (anim->colliding_opcode != 17) {
			// 	unk_ref_index = 0;
			// }
			cycle_score += os->score;
			if (os->anim_data3_ptr == 0) {
				os->displayed = (os->visible != 0) ? 1 : 0;
				return 0;
			} else {
				if (os->visible == 0) {
					os->anim_data2_ptr = 0;
				}
				os->transparent_flag = 0;
				// game_play_anim_data_sfx(game_init_object_from_anim3(os, ad));
			}
		}
	}
	return 1;
}

static uint8_t game_get_decor_tile_ref(int x, int y) {
	int offs = (x >> 3) + decor_state.tile_map_offs_x + (y >> 3) * tilemap->width;
	uint32_t tile_id = middle_layer->data[offs];
	if (tile_id == 0) {
		return 0;
	}
	for (int i = 0; i < TILESET_TABLE_SIZE; ++i) {
		Tileset *ts = tilesets_table[i];
		if (!ts)	break;
		int tile_id_in_ts = tile_id - ts->firstgid;
		if (tile_id_in_ts >= 0 && tile_id_in_ts < ts->tilecount) {
			return ts->tiles[tile_id_in_ts];
		}
	}
	return 0;
}

static void game_update_decor_helper(object_state_t *os) {
	if (os->life <= 0) {
		os->displayed = 0;
		--update_decor_counter;
	} else {
		int pos_dx, pos_dy;
		SpriteSheetConfig *ss = spritesheets[os->texture_idx];
		FrameInfo *frames = ss->frames;
		Animation *anim = os->anim_ptr;
		mario_cur_pos_y = (anim->frames_table[os->anim_current_index]->h >> 1) + os->pos_y + decor_state.offs_y;
		mario_cur_pos_x1  = (anim->frames_table[os->anim_current_index]->w >> 1) + os->pos_x + decor_state.offs_x;
		// anim_data_t *ad = os->anim_data1_ptr;
		// mario_cur_pos_y = (ad->anim_h >> 1) + os->pos_y + decor_state.offs_y;
		// mario_cur_pos_x1  = (ad->anim_w >> 1) + os->pos_x + decor_state.offs_x;
			pos_dx = 0;
			pos_dy = 0;
		if (os->distance_pos_y >= 0) {
			if (os->distance_pos_x >= 0) {
				if (game_get_decor_tile_ref(mario_cur_pos_x1 + pos_dx, mario_cur_pos_y + pos_dy) & 0x11) {
					if (game_get_decor_tile_ref(mario_cur_pos_x1 + 6 + pos_dx, mario_cur_pos_y - 5 - pos_dy) & 0x11) {
						if (game_get_decor_tile_ref(mario_cur_pos_x1 - 6 - pos_dx, mario_cur_pos_y + 5 + pos_dy) & 0x11) {
							os->distance_pos_y = -os->distance_pos_y * 1.2f;
						}
						os->distance_pos_x = -os->distance_pos_x * 2;
						--os->life;
					} else {
						os->distance_pos_y = -os->distance_pos_y * 1.2f;
						os->distance_pos_x = os->distance_pos_x * 2;
						--os->life;
					}
				}
			} else {
				if (game_get_decor_tile_ref(mario_cur_pos_x1 - pos_dx, mario_cur_pos_y + pos_dy) & 0x11) {
					if (game_get_decor_tile_ref(mario_cur_pos_x1 - 6 - pos_dx, mario_cur_pos_y - 5 - pos_dy) & 0x11) {
						if (game_get_decor_tile_ref(mario_cur_pos_x1 + 6 + pos_dx, mario_cur_pos_y + 5 + pos_dy) & 0x11) {
							os->distance_pos_y = -os->distance_pos_y * 1.2f;
						}
						os->distance_pos_x = -os->distance_pos_x * 2;
						--os->life;
					} else {
						os->distance_pos_x = -os->distance_pos_x * 2;
						--os->life;
					}
				}
			}
		} else {
			if (os->distance_pos_x >= 0) {
				if (game_get_decor_tile_ref(mario_cur_pos_x1 + pos_dx, mario_cur_pos_y - pos_dy) & 0x11) {
					if (game_get_decor_tile_ref(mario_cur_pos_x1 + 6 + pos_dx, mario_cur_pos_y + 5 + pos_dy) & 0x11) {
						if (game_get_decor_tile_ref(mario_cur_pos_x1 - 6 - pos_dx, mario_cur_pos_y - 5 - pos_dy) & 0x11) {
							os->distance_pos_y = -os->distance_pos_y * 1.2f;
						}
						os->distance_pos_x = -os->distance_pos_x * 2;
						--os->life;
					} else {
						os->distance_pos_y = -os->distance_pos_y * 1.2f;
						os->distance_pos_x = -os->distance_pos_x * 2;
						--os->life;
					}

				}
			} else {
				if (game_get_decor_tile_ref(mario_cur_pos_x1 - pos_dx, mario_cur_pos_y - pos_dy) & 0x11) {
					if (game_get_decor_tile_ref(mario_cur_pos_x1 - 6 - pos_dx, mario_cur_pos_y + 5 + pos_dy) & 0x11) {
						if (game_get_decor_tile_ref(mario_cur_pos_x1 + 6 + pos_dx, mario_cur_pos_y - 5 - pos_dy) & 0x11) {
							os->distance_pos_y = -os->distance_pos_y * 1.2f;
						}
						os->distance_pos_x = -os->distance_pos_x * 2;
						--os->life;
					} else {
						os->distance_pos_y = -os->distance_pos_y * 1.2f;
						--os->life;
					}
				}
			}
		}
	}
}

static void game_update_decor() {
	int i;
	object_state_t *os = objects_table_ptr6;
	for (i = 0; i < cur_anim_data_count; ++i) {
		if (os->displayed) {
			game_update_decor_helper(os);
		} else {
			--update_decor_counter;
		}
		++os;
	}
}

void game_handle_projectiles_collisions() {
	object_state_t *os;
	update_decor_counter = 7;
	game_update_decor();
	// game_handle_projectiles_collisions_helper2(objects_table_ptr6, 1, 4);
	// game_handle_projectiles_collisions_helper1(objects_table_ptr7);
	if (update_decor_counter == 0) {
		return;
	}
	for(size_t i = 0; i < obj_layer->count; ++i) {
		os = &obj_layer->objects[i];
		if (os->displayed == 2) {
			if (!game_projectile_collides(os)) {
				break;
			}
		}
	}
}

void game_handle_level_change() {
	if (restart_level_flag) {
		print_debug(DBG_GAME, "game_handle_level_change() restart_level_flag=%d", restart_level_flag);
		restart_level_flag = 0;
		game_init_level_start_screen();
	}
}

void game_update_score() {
	if (cycle_score != 0) {
		game_state.extra_life_score += cycle_score;
		if (game_state.extra_life_score > 200000) {
			if (player_state.lifes_count < 9) {
				++player_state.lifes_count;
			}
			game_state.extra_life_score -= 200000;
			// snd_play_sfx(SND_SAMPLE_15);
		}
		game_state.score += cycle_score;
		if (game_state.score > 9999999) {
			game_state.score = 9999999;
		}
	}
	cycle_score = 0;
}

void game_adjust_player_position() {
	int x, y, x_max, y_max;
		x_max = 20000 - (GAME_SCREEN_W / 16) * 50; /* 19000 */
		y_max = 50 - 10;
		x = player_state.tilemap_offset / 50;
		y = player_state.tilemap_offset % 50;
		player_pos_x = x * 16;
		player_pos_y = y * 16 + 3;
		y -= 8;
		x = x * 50 - 500;
	if (y < 0) {
		y = 0;
	} else if (y > y_max) {
		y = y_max;
	}
	if (x < 0) {
		x = 0;
	} else if (x > x_max) {
		x = x_max;
	}
	_screen_tile_origin_x = x;
	_screen_tile_origin_y = y;
	print_debug(DBG_GAME, "game_adjust_player_position() offs=%d origin=%d,%d", player_state.tilemap_offset, _screen_tile_origin_x, _screen_tile_origin_y);
}

void game_handle_game_over() {
	int i;
	player_state.tilemap_offset = player_state.next_tilemap_offset - 2;
	game_adjust_player_position();
	player_state.pos_x = -30;
	game_draw_mario();
	// for (i = 0; i < 2; ++i) {
	// 	anim_data_t *ad = &res_ref_ref[123 + i];
	// 	object_state_t *os = &objects_table_ptr8[i];
	// 	os->pos_x = (GAME_SCREEN_W - 64) / 2;
	// 	os->pos_y = (i == 0) ? 48 : 100;
	// 	os->anim_data1_ptr = ad;
	// 	os->anim_data3_ptr = ad;
	// 	os->anim_data4_ptr = ad->anim_data2_ptr;
	// 	os->distance_pos_x = ad->distance_dx;
	// 	os->distance_pos_y = ad->distance_dy;
	// 	os->move_data_ptr = ad->move_data_ptr;
	// 	os->displayed = ad->unk0;
	// 	os->life = ad->lifes;
	// 	os->anim_data_cycles = ad->cycles;
	// 	os->unk3 = ad->unk3;
	// 	++os->displayed;
	// 	os->unk26 = ad->unk4;
	// 	os->unk27 = ad->unk5;
	// 	os->transparent_flag = 0;
	// }
	while (1) {
		sys_update_screen();
		sys_clear_sprite_list();
		++objects_table_ptr8[0].life;
		if (objects_table_ptr8[0].life > 2) {
			break;
		}
		game_adjust_tilemap();
		game_execute_logic_op();
		// game_draw_bonuses();
	}
	// snd_play_song(SND_MUS_SONGDEAD);
	// sys_wait_for_keys(8000, SKM_ACTION);
}