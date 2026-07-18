#include <SDL3/SDL.h>
#ifndef __EMSCRIPTEN__
#include <SDL3_mixer/SDL_mixer.h>
#endif
#include "globals.h"
#include "systemstub.h"
#include <stdio.h>

#define OSB_COPPER  0
#define OSB_TILES   1
#define OSB_SPRITES 2

#define DEFAULT_SCALER 3

#define TILES_SURFACE_W 512
#define TILES_SURFACE_H 256

#define MAX_SPRITES 128

#define SOUND_SAMPLE_RATE 22050
#define SOUND_BUFFER_SIZE 2048

#define MAX_TILES 1792
#define TARGET_FRAME_TIME (1000 / 60)

typedef struct {
	const uint8_t *data;
	uint16_t texture_idx;
	int num;
	int x, y;
	int flags;
	uint8_t hdir_flags;
	const Animation *anim;
} sprite_t;

int sys_exit_flag;

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *screen_texture;
#ifndef __EMSCRIPTEN__
static MIX_Mixer *mixer = NULL;
static MIX_Track *track = NULL;
static MIX_Audio *audio = NULL;
#endif
int tilemap_origin_x, tilemap_origin_y;
static int key_mask;
// static uint8_t *tiles_buffer;
static int tilemap_w, tilemap_h;
static int screen_w, screen_h;
static uint8_t screen_tilemap_w, screen_tilemap_h;
// static int scaler_num;
static bool fullscreen_flag;
// static int pause_flag;
static Uint64 last_frame_time_stamp;
static char window_title[64];
static sprite_t sprite_list[MAX_SPRITES];
static sprite_t *sprite_list_tail;

static void destroy_video_resources() {
	if (screen_texture) {
		SDL_DestroyTexture(screen_texture);
		screen_texture = NULL;
	}
	if (renderer) {
		SDL_DestroyRenderer(renderer);
		renderer = NULL;
	}
	if (window) {
		SDL_DestroyWindow(window);
		window = NULL;
	}
}

static void setup_screen_surface(bool fullscreen, int scaler) {
	SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;
	int factor;
	fullscreen_flag = fullscreen;
	// scaler_num = scaler;
	factor = scaler;
	if (fullscreen_flag) {
		flags |= SDL_WINDOW_FULLSCREEN;
	}
	destroy_video_resources();
	window = SDL_CreateWindow(window_title, screen_w * factor, screen_h * factor, flags);
	if (!window) {
		print_error("Unable to create window: %s", SDL_GetError());
	}
	renderer = SDL_CreateRenderer(window, 0);
	if (!renderer) {
		print_error("Unable to create renderer: %s", SDL_GetError());
	}
	SDL_SetRenderVSync(renderer, 1);
	if (!SDL_SetRenderLogicalPresentation(renderer, screen_w, screen_h, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE)) {
		print_warning("Unable to set logical presentation: %s", SDL_GetError());
	}
	screen_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, screen_w, screen_h);
	if (!screen_texture) {
		print_error("Unable to create screen texture: %s", SDL_GetError());
	}
	if (!SDL_SetTextureScaleMode(screen_texture, SDL_SCALEMODE_NEAREST)) {
		print_warning("Unable to set texture scale mode: %s", SDL_GetError());
	}
}

#ifdef __EMSCRIPTEN__
static void setup_audio_device() {
}
#else
static void setup_audio_device() {
	if (!MIX_Init()) {
        print_error("Couldn't init SDL_mixer library: %s", SDL_GetError());
		return;
    }
	mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
    if (!mixer) {
        print_error("Couldn't create mixer on default device: %s", SDL_GetError());
        return;
    }
}
#endif

void sys_init(int w, int h, const char *title) {
	int i;
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		print_error("Unable to initialize SDL video: %s", SDL_GetError());
	}
	key_mask = 0;
	sys_exit_flag = 0;
	assert(w < TILES_SURFACE_W && h < TILES_SURFACE_H);
	screen_w = w;
	screen_h = h;
	screen_tilemap_w = w / TILE_W;
	screen_tilemap_h = h / TILE_H;
	strncpy(window_title, title, sizeof(window_title) - 1);
	window_title[sizeof(window_title) - 1] = '\0';
	fullscreen_flag = false;
	setup_screen_surface(fullscreen_flag, DEFAULT_SCALER);
	setup_audio_device();
	last_frame_time_stamp = SDL_GetTicks();
	paused = 0;
	time_scale = 1;
}

void sys_destroy() {
	#ifndef __EMSCRIPTEN__
	MIX_Quit();
	#endif
	destroy_video_resources();
	// SDL_Quit();
}

static void draw_sprite(const SDL_Texture *texture, const FrameInfo* frame, int x, int y, uint8_t hdir_flags) {
	SDL_FRect src_rect = { frame->x, frame->y, frame->w, frame->h };
	SDL_FRect dst_rect = { x, y, frame->w, frame->h };
	if (dst_rect.x + dst_rect.w >= 0 && dst_rect.x < screen_w && dst_rect.y + dst_rect.h >= 0 && dst_rect.y < screen_h) {
		SDL_FlipMode flip_mode = (hdir_flags & 1) ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL;
		SDL_RenderTextureRotated(renderer, texture, &src_rect, &dst_rect, 0, NULL, flip_mode);
	}
}

static void display_sprite_list() {
	sprite_t *spr = sprite_list;
	while (spr->flags != 0xFFFF) {
		FrameInfo* frame_info = spr->anim->frames_table[spr->num];
		if (frame_info) {
			draw_sprite((spritesheets[spr->texture_idx])->texture, frame_info, spr->x, spr->y, spr->hdir_flags);
		}
		++spr;
	}
}

static void draw_tilelayer(const TileLayer *layer, int x, int y) {
	int tile_id = layer->data[y * tilemap->width + x];
	if (tile_id == 0) return;
	for (int i = 0; i < 5; ++i) {
		Tileset *ts = tilesets_table[i];
		if (!ts)	break;
		int tile_id_in_ts = tile_id - ts->firstgid;
		int tileset_columns = ts->imagewidth / TILE_W;
		if (tile_id_in_ts >= 0 && tile_id_in_ts < ts->tilecount) {
			SDL_FRect src_rect = { (tile_id_in_ts % tileset_columns) * TILE_W, (tile_id_in_ts / tileset_columns) * TILE_H, TILE_W, TILE_H };
			SDL_FRect dst_rect = { (x - decor_state.tile_map_offs_x) * TILE_W + decor_state.scroll_dx, y * TILE_H, TILE_W, TILE_H };
			if (dst_rect.x < 256 && dst_rect.y < 224) {
				print_debug(1, "Drawing tile %d at (%d, %d)", tile_id, (int)dst_rect.x, (int)dst_rect.y);
			}
			SDL_RenderTexture(renderer, ts->texture, &src_rect, &dst_rect);
			break;
		}
	}
}

static void render_tilemap() {
	// SDL_Log("Updating screen from surface with tilemap origin (%d, %d)", tilemap_origin_x, decor_state.tile_map_offs_x);
	int y, x, w;
	// Uint32 *dst = framebuffer;
	// SDL_Log("Updating screen with tilemap offset (%d, %d) ", decor_state.tile_map_offs_x, decor_state.scroll_dx);
	w = decor_state.tile_map_offs_x + screen_tilemap_w + 1;
	for (y = 0; y < screen_tilemap_h; ++y) {
		for (x = decor_state.tile_map_offs_x; x < w; ++x) {
			draw_tilelayer(middle_layer, x, y);
		}
	}
	// if (!SDL_UpdateTexture(screen_texture, 0, framebuffer, screen_w * (int)sizeof(Uint32))) {
	// 	print_warning("Unable to update screen texture: %s", SDL_GetError());
	// 	return;
	// }
	// SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	// SDL_RenderClear(renderer);
	// if (!SDL_RenderTexture(renderer, screen_texture, 0, 0)) {
	// 	print_warning("Unable to render texture: %s", SDL_GetError());
	// 	return;
	// }
}

void sys_update_screen() {
	// case SSM_BITMAP:
	// 	update_screen_from_surface(offscreen_buffers_table[OSB_COPPER].ptr);
	// draw_background();
	SDL_SetRenderDrawColor(renderer, 146, 144, 255, 255);
	SDL_RenderClear(renderer);
	render_tilemap();
	display_sprite_list();
	SDL_RenderPresent(renderer);
}

void sys_load_texture(SpriteSheetConfig* spritesheet_config) {
	char buf[256];
	sprintf(buf, "%s/%s", "./res", spritesheet_config->image);
	SDL_Surface *surface = SDL_LoadPNG(buf);
	spritesheet_config->texture = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_DestroySurface(surface);
	if (!spritesheet_config->texture) {
		print_error("Unable to create Mario items spritesheet texture: %s", SDL_GetError());
	}
	SDL_SetTextureScaleMode(spritesheet_config->texture, SDL_SCALEMODE_NEAREST);
}

void sys_set_tile_data() {
	for (int i = 0; i < TILESET_TABLE_SIZE; ++i) {
		Tileset *ts = tilesets_table[i];
		if (!ts)	break;
		ts->texture = spritesheets[1]->texture;
	}

}

static void redraw_tilemap(const uint8_t *tilemap, int x, int y) {
	int i, j;
	// uint8_t *dst = offscreen_buffers_table[OSB_TILES].ptr;
	for (j = 0; j < TILES_SURFACE_H / 16; ++j) {
		// uint8_t *p = dst;
		for (i = 0; i < TILES_SURFACE_W / 16; ++i) {
			uint8_t tile = tilemap[(x + i) * tilemap_h + (y + j)];
			// draw_tile(p, TILES_SURFACE_W, tilemap_lut[tile]);
			// p += 16;
		}
		// dst += TILES_SURFACE_W * 16;
	}
}

void sys_set_tilemap_data(int w, int h) {
	tilemap_origin_x = 0;
	tilemap_origin_y = 0;
	tilemap_w = w;
	tilemap_h = h;
}

void sys_set_tilemap_origin(int x, int y) {
	// prev_tilemap_origin_x = tilemap_origin_x;
	// prev_tilemap_origin_y = tilemap_origin_y;
	tilemap_origin_x = x;
	tilemap_origin_y = 0;
	// redraw_tilemap(tilemap_data, x >> 4, y >> 4);
}

// void sys_get_sprite_dim(const uint8_t *data, int num, int *w, int *h) {
// }

void sys_clear_sprite_list() {
	sprite_list_tail = sprite_list;
	sprite_list_tail->flags = 0xFFFF;
}

void sys_add_to_sprite_list(const uint16_t texture_idx,const Animation* anim, int num, int x, int y, int flags, uint8_t hdir_flags) {
	if (sprite_list_tail < sprite_list + MAX_SPRITES - 1) {
		sprite_list_tail->texture_idx = texture_idx;
		sprite_list_tail->anim = anim;
		// sprite_list_tail->data = data;
		sprite_list_tail->num = num;
		sprite_list_tail->x = x;
		sprite_list_tail->y = y;
		sprite_list_tail->flags = flags;
		sprite_list_tail->hdir_flags = hdir_flags;
		++sprite_list_tail;
		sprite_list_tail->flags = 0xFFFF;

	} else {
		print_warning("sys_add_to_sprite_list() sprite_list overflow");
	}
}

static void handle_key(SDL_Keycode key, int pressed) {
	switch (key) {
	case SDLK_LEFT:
		if (pressed) {
			key_mask |= SKM_LEFT;
		} else {
			key_mask &= ~SKM_LEFT;
		}
		break;
	case SDLK_RIGHT:
		if (pressed) {
			key_mask |= SKM_RIGHT;
		} else {
			key_mask &= ~SKM_RIGHT;
		}
		break;
	case SDLK_UP:
		if (pressed) {
			key_mask |= SKM_UP;
		} else {
			key_mask &= ~SKM_UP;
		}
		break;
	case SDLK_DOWN:
		if (pressed) {
			key_mask |= SKM_DOWN;
		} else {
			key_mask &= ~SKM_DOWN;
		}
		break;
	case SDLK_Z:
		if (pressed) {
			key_mask |= SKM_JUMP;
		} else {
			key_mask &= ~SKM_JUMP;
		}
		break;
	case SDLK_X:
		if (pressed) {
			key_mask |= SKM_ACTION;
		} else {
			key_mask &= ~SKM_ACTION;
		}
		break;
	case SDLK_F1:
		if (pressed) {
			key_mask |= SKM_F1;
		} else {
			key_mask &= ~SKM_F1;
		}
		break;
	case SDLK_F2:
		if (pressed) {
			key_mask |= SKM_F2;
		} else {
			key_mask &= ~SKM_F2;
		}
		break;
	case SDLK_F3:
		if (pressed) {
			key_mask |= SKM_F3;
		} else {
			key_mask &= ~SKM_F3;
		}
		break;
	case SDLK_RETURN:
		if (pressed) {
			key_mask |= SKM_START;
			paused = !paused;
		} else {
			key_mask &= ~SKM_START;
		}
		break;
	default:
		break;
	}
}

 void sys_process_events(SDL_Event* ev) {
	// while (sys_exit_flag == 0) {
		// while (SDL_PollEvent(&ev)) {
			switch (ev->type) {
			// case SDL_EVENT_QUIT:
			// 	sys_exit_flag = 1;
			// 	break;
			case SDL_EVENT_WINDOW_FOCUS_LOST:
				paused = 1;
				break;
			case SDL_EVENT_WINDOW_FOCUS_GAINED:
				paused = 0;
				break;
			case SDL_EVENT_KEY_UP:
				print_debug(DBG_SYSTEM, "SDL_KEYUP %d", ev->key.key);
				handle_key(ev->key.key, 0);
				break;
			case SDL_EVENT_KEY_DOWN:
				print_debug(DBG_SYSTEM, "SDL_KEYDOWN %d", ev->key.key);
				if (ev->key.mod & SDL_KMOD_ALT) {
					switch (ev->key.key) {
					case SDLK_RETURN:
						fullscreen_flag = !fullscreen_flag;
						SDL_SetWindowFullscreen(window, fullscreen_flag);
						break;
					default:
						break;
					}
					break;
				}
				handle_key(ev->key.key, 1);
				break;
			default:
				break;
			}
		// }
		// if (!paused && SDL_GetTicks() - last_frame_time_stamp >= 2000 / 60) {
		// 	last_frame_time_stamp = SDL_GetTicks();
		// 	break;
		// }
		// SDL_Delay(10);
	// }
}

static void sys_set_window_title(const char *title) {
	if (window) {
		SDL_SetWindowTitle(window, title);
	}
}

static void sys_display_fps(uint64_t fps) {
	char title[64];
	snprintf(title, sizeof(title), "%s - FPS: %llu", window_title, fps);
	sys_set_window_title(title);
}

void sys_delay() {
    uint64_t now = SDL_GetTicks();
    // uint64_t work_time = now - last_frame_tick;
    // if (work_time < TARGET_FRAME_TIME) {
    //     SDL_Delay(TARGET_FRAME_TIME - (uint32_t)work_time);
    // }
    // uint64_t frame_end = SDL_GetTicks();
    
    fps++;
    if (now > last_fps_tick + 1000) {
        last_fps_tick = now;
        sys_display_fps(fps);
        fps = 0;
    }
}

int sys_wait_for_keys(int timeout, int mask) {
	Uint64 timestamp_end = SDL_GetTicks() + timeout;
	do {
		// sys_process_events();
		if ((key_mask & mask) != 0 || sys_exit_flag != 0) {
			break;
		}
		SDL_Delay(20);
	} while (SDL_GetTicks() < timestamp_end);
	return key_mask;
}

int *sys_get_key_mask() {
	return &key_mask;
}

#ifdef __EMSCRIPTEN__
void sys_play_sfx(const char* filename) {
	(void)filename;
}

void sys_play_module(const char* filename, int loop) {
	(void)filename;
}

void sys_stop_module() {
}
#else
static void sys_load_ogg(const char* filename) {
	char* path = NULL;
	SDL_asprintf(&path, "%s../res/audio/%s.ogg", SDL_GetBasePath(), filename);
	audio = MIX_LoadAudio(mixer, path, false);
	if (!audio) {
		SDL_Log("Couldn't load %s: %s", path, SDL_GetError());
		SDL_free(path);
		SDL_Quit();
	}
	SDL_free(path);
}
void sys_play_sfx(const char* filename) {
	sys_load_ogg(filename);
	MIX_Track *track = MIX_CreateTrack(mixer);
	if (!track) {
		SDL_Log("Couldn't create a mixer track: %s", SDL_GetError());
	}
	MIX_SetTrackAudio(track, audio);
	MIX_PlayTrack(track, 0);
}

void sys_play_module(const char* filename, int loop) {
	sys_load_ogg(filename);
	track = MIX_CreateTrack(mixer);
    if (!track) {
        SDL_Log("Couldn't create a mixer track: %s", SDL_GetError());
    }
    MIX_SetTrackAudio(track, audio);
	SDL_PropertiesID options = SDL_CreateProperties();
	SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, loop);
	MIX_PlayTrack(track, options);
	SDL_DestroyProperties(options);
}

void sys_stop_module() {
	if (track) {
		MIX_StopTrack(track, 0);
		MIX_DestroyTrack(track);
		track = NULL;
	}
	if (audio) {
		audio = NULL;
	}
}
#endif

void sys_print_string(const char *str) {
	fputs(str, stdout);
}
