#include "sound.h"
#include "fileio.h"
#include "systemstub.h"

// static int sfx_file_slot;
// static const uint8_t *sfx_file_data;
// static int mod_file_slot;
// static int ins_file_slot;
// static const uint8_t *ins_file_data;

void snd_init() {
	// sfx_file_slot = -1;
	// sfx_file_data = 0;
	// mod_file_slot = -1;
	// ins_file_slot = -1;
	// ins_file_data = 0;
}

void snd_stop() {
	sys_stop_module();
	// if (sfx_file_slot >= 0) {
	// 	fio_close(sfx_file_slot);
	// 	sfx_file_slot = -1;
	// }
	// if (mod_file_slot >= 0) {
	// 	fio_close(mod_file_slot);
	// 	mod_file_slot = -1;
	// }
	// if (ins_file_slot >= 0) {
	// 	fio_close(ins_file_slot);
	// 	ins_file_slot = -1;
	// }
}

void snd_play_song(const char* filename) {
	sys_stop_module();
	sys_play_module(filename, -1);
}

void snd_play_sfx(const char* sfx) {
	sys_play_sfx(sfx);
}
