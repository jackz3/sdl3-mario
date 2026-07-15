#ifndef __SYSTEMSTUB_H__
#define __SYSTEMSTUB_H__

#include "util.h"
#include "common.h"
#include "game.h"

#define SKM_UP        (1 <<  0)
#define SKM_DOWN      (1 <<  1)
#define SKM_RIGHT     (1 <<  2)
#define SKM_LEFT      (1 <<  3)
#define SKM_ACTION    (1 <<  4)
#define SKM_START     (1 <<  5)
#define SKM_PAUSE     (1 <<  6)
#define SKM_JUMP      (1 <<  7)
#define SKM_F1        (1 <<  8)
#define SKM_F2        (1 <<  9)
#define SKM_F3        (1 << 10)

#define SSF_VISIBLE  0x0000
#define SSF_HITMODE  0x8000
#define SSF_INVALID  0xFFFF

extern int sys_exit_flag;

extern void sys_init(int w, int h, const char *title);
extern void sys_destroy();

extern void sys_update_screen();

void sys_load_texture(SpriteSheetConfig* spritesheet_config);
extern void sys_set_tile_data();
extern void sys_set_tilemap_data(int w, int h);
extern void sys_set_tilemap_origin(int x, int y);

extern void sys_get_sprite_dim(const uint8_t *data, int num, int *w, int *h);
extern void sys_clear_sprite_list();
extern void sys_add_to_sprite_list(uint16_t texture_idx, const Animation* anim, int num, int x, int y, int flags, uint8_t hdir_flags);

void sys_process_events(SDL_Event* ev);
int sys_wait_for_keys(int timeout, int mask);
int *sys_get_key_mask();

void sys_play_sfx(const char* filename);
void sys_play_module(const char* filename, int loop);
void sys_stop_module();

void sys_print_string(const char *str);
void sys_delay();
#endif /* __SYSTEMSTUB_H__ */