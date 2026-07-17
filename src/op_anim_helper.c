#include "game.h"
#include "globals.h"
#include "input.h"

static void game_update_mario_anim_helper0() {
	int16_t _bx, _cx, _dx;
	int16_t _bp = 0;

	if (player_state.unk1 == 2) { /* jumping */
		_bp = player_state.move_offsets_data_ptr[0];
		if (_bp < 0) goto loc_119D5;
		if (_bp == 0x7777) {
			_bp = 5;
		} else {
			player_state.hdir_flags |= 4;
			player_state.move_offsets_data_ptr++;
		}
	}
	decor_state.scroll_inc = _bp;
	mario_cur_pos_x1 = player_state.pos_x;
	_cx = (player_state.pos_x + 2 + player_state.pos_dx_2) >> 3;
	_cx += decor_state.tile_map_offs_x;
	player_state.pos_y += _bp;
	_dx = player_state.pos_y + player_state.pos_dy_2;
	if (_dx > 0 && (_dx + player_state.dim_h) < 240) {
		mario_cur_pos_x2 = _dx + player_state.dim_h;
		_dx = (mario_cur_pos_x2 >> 3) * tilemap->width;
		_cx += _dx;
		player_state.decor_ref_flag0 &= ~1;
		player_state.decor_ref_flag3 = 0;
		player_state.decor_ref_flag4 = 0;
		game_set_decor_tile_flags4_3_2_0(1, _cx);
		game_set_decor_tile_flag0(4, _cx);
		_cx = (mario_cur_pos_x1 + player_state.pos_dx_1 + player_state.pos_dx_2) >> 3;
		_cx += decor_state.tile_map_offs_x + _dx;
		game_set_decor_tile_flag0(8, _cx);
		if (game_set_decor_tile_flags4_3_2_0(1, _cx) & 0x40) {
			player_state.next_tilemap_offset = _cx;
		}
		if (player_state.decor_ref_flag4 == 2) {
			player_state.colliding = 1;
		}
		if (player_state.decor_ref_flag3 == 2) {
			goto loc_1194B;
		}
		if ((player_state.decor_ref_flag0 & 1) == 0) {
			if (player_state.decor_ref_flag3 == 1) {
				goto loc_11959;
			} else {
				goto loc_1191B;
			}
		}
		if ((player_state.decor_ref_flag0 & 0xC) == 0) {
			mario_cur_pos_x2 &= 0xF;
			if (mario_cur_pos_x2 > mario_cur_pos_y) {
				goto loc_1191B;
			}
		}
		_bx = (player_state.pos_y + player_state.pos_dy_2 + player_state.dim_h) & ~0x7;
		_bx -= player_state.dim_h;
		_bx -= player_state.pos_dy_2;
		player_state.pos_y = _bx;
		goto loc_11959;
}
loc_1191B:
	player_state.hdir_flags &= 0x8D;
	if (player_state.hdir_flags & 8) {
		return;
	}
	/* falling */
	// game_set_animation("big_jump");
	if (player_state.unk1 != 2) {
		player_state.unk1 = 2;
		player_state.move_offsets_data_ptr = &mario_move_offsets_table__v1[50];
		player_state.hdir_flags |= 4;
	}
	return;

loc_1194B:
	if ((inp_direction_mask & 0xC) && (player_state.hdir_flags & 0x30)) {
		goto loc_119C8;
	}

loc_11959:
	player_state.unk1 = 1;
	player_state.hdir_flags &= 0xFB;
	if (player_state.hdir_flags & 1) {
		if (inp_direction_mask & GAME_DIR_DOWN) {
			if ((player_state.hdir_flags & 0x40) == 0) {
				game_set_animation("big_crouch");
				player_state.hdir_flags |= 0x40;
			}
		} else {
			if (inp_direction_mask & GAME_DIR_RIGHT) {
				goto loc_119C8;
			}
			player_state.hdir_flags &= 0xBF;
			game_set_animation("big_stand");
		}
	} else {
		if (inp_direction_mask & GAME_DIR_DOWN) {
			if ((player_state.hdir_flags & 0x40) == 0) {
				game_set_animation("big_crouch");
				player_state.hdir_flags |= 0x40;
			}
		} else {
			if (inp_direction_mask & GAME_DIR_LEFT) {
				goto loc_119C8;
			}
			player_state.hdir_flags &= 0xBF;
			game_set_animation("big_stand");
		}
	}

	game_set_next_mario_anim_frame();
	player_state.hdir_flags &= 0xC1;

loc_119C8:
	player_state.vdir_flags |= 2;
	player_state.unk1 = 0;
	player_state.hdir_flags &= 0xFB;
	return;

loc_119D5:
	player_state.move_offsets_data_ptr++;
	decor_state.scroll_inc = _bp;
	player_state.hdir_flags &= 0xFB;
	mario_cur_pos_x1 = player_state.pos_x;
	_cx = (player_state.pos_x + 4 + player_state.pos_dx_2) >> 3;
	_cx += decor_state.tile_map_offs_x;
	player_state.pos_y += _bp;

	_dx = player_state.pos_y + 2 + player_state.pos_dy_2;
	if (_dx <= 0) goto loc_11A5C;
	if (_dx > 210) goto loc_11A5C;
	_dx = (_dx >> 3) * tilemap->width;
	_cx += _dx;
	player_state.decor_ref_flag0 &= ~2;
	game_set_decor_tile_flags4_3_2_0(2, _cx);
	_cx = (mario_cur_pos_x1 + player_state.pos_dx_1 + player_state.pos_dx_2) >> 3;
	_cx += decor_state.tile_map_offs_x + _dx;
	game_set_decor_tile_flags4_3_2_0(2, _cx);
	if (player_state.decor_ref_flag0 & 2) {
loc_11A5C:
		player_state.hdir_flags |= 4;
		player_state.move_offsets_data_ptr = &mario_move_offsets_table__v1[50];
	}
	player_state.hdir_flags &= 0x8D;
	if (player_state.hdir_flags & 8) {
		return;
	}
	/* jumping */
	if (player_state.hdir_flags & 1) {
		game_set_animation("big_jump");
	}
}

static void game_update_mario_anim_helper1() {
	int16_t _cx, _dx;
	_cx = player_state.pos_x + player_state.dim_w + player_state.pos_dx_2;
	_cx = (_cx >> 3) + decor_state.tile_map_offs_x;
	mario_cur_pos_x1 = _cx;
	_dx = player_state.pos_y + player_state.pos_dy_1 + player_state.pos_dy_2;
	if (_dx <= GAME_SCREEN_H) {
		_dx = (_dx >> 3) * tilemap->width;
		_cx += _dx;
		// SDL_Log("anim_helper1() pos_dx_2=%d pos_x1=%d _dx=%d _cx=%d", player_state.pos_dx_2, mario_cur_pos_x1, _dx, _cx);
		player_state.decor_ref_flag0 &= ~4;
		game_set_decor_tile_flags4_3_2_0(4, _cx);
		if ((player_state.decor_ref_flag0 & 4) == 0) {
			_cx = mario_cur_pos_x1;
			_dx = player_state.pos_y + 12 + player_state.pos_dy_2;
			_dx = (_dx >> 3) * tilemap->width;// + decor_state.tile_map_offs_y;
			_cx += _dx;
			game_set_decor_tile_flags4_3_2_0(4, _cx);
			if ((player_state.decor_ref_flag0 & 4) == 0 && player_state.pos_x < GAME_SCREEN_W - 8) {
				player_state.pos_x += GAME_SCROLL_DX;
			}
		}
		if ((player_state.hdir_flags & 1) == 0) {
			if (player_state.hdir_flags <= 7) {
				game_set_animation("big_walk");
				player_state.hdir_flags |= 9;
				player_state.hdir_flags &= 0xBD;
			}
		} else {
			if ((player_state.hdir_flags & 0xC) == 0) {
				if (player_state.hdir_flags <= 0xF || (inp_direction_mask & 0xC) == 0) {
					if ((player_state.hdir_flags & 2) == 0) {
						game_set_animation("big_walk");
						player_state.hdir_flags |= 2;
						player_state.hdir_flags &= 0x8F;
					}
					game_set_next_mario_anim_frame();
				}
			}
		}
	}
	game_update_mario_anim_helper0();
}

static void game_update_mario_anim_helper2() {
	int16_t _cx, _dx;
	_cx = (player_state.pos_x + player_state.pos_dx_2) >> 3;
	_cx += decor_state.tile_map_offs_x;
	mario_cur_pos_x1 = _cx;
	_dx = player_state.pos_y + player_state.pos_dy_1 + player_state.pos_dy_2;
	if (_dx <= GAME_SCREEN_H) {
		_dx = (_dx >> 3) * tilemap->width;
		_cx += _dx;
		player_state.decor_ref_flag0 &= ~8;
		game_set_decor_tile_flags4_3_2_0(8, _cx);
		if ((player_state.decor_ref_flag0 & 8) == 0) {
			_cx = mario_cur_pos_x1;
			_dx = player_state.pos_y + 12 + player_state.pos_dy_2;
			_dx = (_dx >> 3) * tilemap->width;
			_cx += _dx;
			game_set_decor_tile_flags4_3_2_0(8, _cx);
			if ((player_state.decor_ref_flag0 & 8) == 0 && player_state.pos_x > 0) {
				player_state.pos_x -= GAME_SCROLL_DX;
			}
		}
		if (player_state.hdir_flags & 1) {
			if (player_state.hdir_flags <= 7) {
				player_state.hdir_flags |= 8;
				player_state.hdir_flags &= 0xBC;
				game_set_animation("big_walk");
			}
		} else {
			if ((player_state.hdir_flags & 0x8C) == 0) {
				if (player_state.hdir_flags <= 0xF || (inp_direction_mask & 0xC) == 0) {
					if ((player_state.hdir_flags & 2) == 0) {
						game_set_animation("big_walk");
						player_state.hdir_flags |= 2;
						player_state.hdir_flags &= 0x8F;
					}
					game_set_next_mario_anim_frame();
				}
			}
		}
	}
	game_update_mario_anim_helper0();
}

static void game_update_mario_anim_helper7() {
	int16_t _cx, _dx;

	mario_cur_pos_x1 = player_state.pos_x;
	_cx = (player_state.pos_x + 4 + player_state.pos_dx_2) >> 4;
	_cx = _cx * 50 + decor_state.tile_map_offs_x;

	_dx = player_state.pos_y + player_state.dim_h + player_state.pos_dy_2;
	if (_dx > GAME_SCREEN_H) return;

	_dx = (_dx >> 4) + decor_state.tile_map_offs_y;
	_cx += _dx;

	player_state.decor_ref_flag0 = 0;
	player_state.decor_ref_flag3 = 0;
	game_set_decor_tile_flags4_3_2_0(1, _cx);
	_cx = (mario_cur_pos_x1 + player_state.pos_dx_1 + player_state.pos_dx_2) >> 4;
	_cx = _cx * 50 + decor_state.tile_map_offs_x + _dx;
	game_set_decor_tile_flags4_3_2_0(1, _cx);
	if (player_state.decor_ref_flag0 & 1) {
		player_state.hdir_flags &= ~0x30;
		return;
	}
	if (player_state.decor_ref_flag3 != 2) {
		if (player_state.decor_ref_flag3 == 0) {
			player_state.hdir_flags &= ~0x30;
		}
		return;
	}
	if (player_state.pos_y <= 161) {
		player_state.pos_y += GAME_SCROLL_DY;
	}
	if ((player_state.hdir_flags & 0x20) == 0) {
		game_set_animation("big_climb");
		player_state.hdir_flags |= 0x20;
		player_state.hdir_flags &= 0xA1;
		player_state.unk1 = 0;
	}
	game_set_next_mario_anim_frame();
}

static void game_update_mario_anim_helper8() {
	int16_t _cx, _dx;
	mario_cur_pos_x1 = player_state.pos_x;
	_cx = (player_state.pos_x + 4 + player_state.pos_dx_2) >> 3;
	_cx += decor_state.tile_map_offs_x;
	mario_cur_pos_y = _cx;
	_dx = player_state.pos_y + player_state.pos_dy_1 + player_state.pos_dy_2;
	if (_dx > 0 && _dx <= GAME_SCREEN_H) {
		_dx = (_dx >> 3) * tilemap->width;
		_cx += _dx;
		player_state.decor_ref_flag0 = 0;
		player_state.decor_ref_flag3 = 0;
		game_set_decor_tile_flags4_3_2_0(2, _cx);
		_cx = (mario_cur_pos_x1 + player_state.pos_dx_1 + player_state.pos_dx_2) >> 3;
		_cx += decor_state.tile_map_offs_x + _dx;
		game_set_decor_tile_flags4_3_2_0(2, _cx);
		if (player_state.decor_ref_flag0 & 2) {
			player_state.hdir_flags &= ~0x30;
			return;
		}
		if (player_state.decor_ref_flag3 != 2) {
			if (player_state.decor_ref_flag3 == 0) {
				goto loc_1159B;
			}
			player_state.hdir_flags &= ~0x30;
			return;
		}
		if (player_state.pos_y > 0) {
			_cx = mario_cur_pos_y;
			_dx = (player_state.pos_y + 4 + player_state.pos_dy_2) >> 3;
			_dx = _dx * tilemap->width;
			_cx += _dx;
			game_set_decor_tile_flags4_3_2_0(2, _cx);
			if (player_state.decor_ref_flag0 & 2) {
				player_state.hdir_flags &= ~0x30;
				return;
			}
			player_state.pos_y -= GAME_SCROLL_DY;
		}
		if ((player_state.hdir_flags & 0x10) == 0) {
			game_set_animation("big_climb");
			player_state.hdir_flags |= 0x10;
			player_state.hdir_flags &= 0x91;
		}
		game_set_next_mario_anim_frame();
		return;
	}
loc_1159B:
	player_state.hdir_flags &= ~0x30;
	if (player_state.vdir_flags == 0 && player_state.unk1 == 0) {
		player_state.unk1 = 2;
		player_state.move_offsets_data_ptr = mario_move_offsets_ptr;
	}
}

static void game_update_mario_anim_helper3() {
	game_update_mario_anim_helper8();
	game_update_mario_anim_helper0();
}

static void game_update_mario_anim_helper4() {
	game_update_mario_anim_helper8();
	game_update_mario_anim_helper1();
}

static void game_update_mario_anim_helper5() {
	game_update_mario_anim_helper8();
	game_update_mario_anim_helper2();
}

static void game_update_mario_anim_helper6() {
	game_update_mario_anim_helper7();
	game_update_mario_anim_helper0();
}


static update_mario_anim_helper_pf update_mario_anim_helper_table[] = {
	/* 0x00 */
	game_update_mario_anim_helper0,
	game_update_mario_anim_helper1, /* GAME_DIR_RIGHT */
	game_update_mario_anim_helper2, /* GAME_DIR_LEFT */
	0, /* GAME_DIR_RIGHT | GAME_DIR_LEFT */
  	/* 0x04 */
 	game_update_mario_anim_helper3, /* GAME_DIR_UP */
 	game_update_mario_anim_helper4, /* GAME_DIR_UP | GAME_DIR_RIGHT */
 	game_update_mario_anim_helper5, /* GAME_DIR_UP | GAME_DIR_LEFT */
 	0, /* GAME_DIR_UP | GAME_DIR_LEFT | GAME_DIR_RIGHT */
  	/* 0x08 */
 	game_update_mario_anim_helper6, /* GAME_DIR_DOWN */
 	game_update_mario_anim_helper6, /* GAME_DIR_DOWN | GAME_DIR_RIGHT */
 	game_update_mario_anim_helper6  /* GAME_DIR_DOWN | GAME_DIR_LEFT */
};

void game_update_anim_helper() {
		assert(inp_direction_mask < ARRAYSIZE(update_mario_anim_helper_table) && inp_direction_mask != 3 && inp_direction_mask != 7);
		// SDL_Log("game_update_anim_helper: inp_direction_mask = %d", inp_direction_mask);
		(*update_mario_anim_helper_table[inp_direction_mask])();
}
