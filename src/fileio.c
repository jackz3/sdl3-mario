#include "fileio.h"

#define MAX_FILEIO_SLOTS 30

typedef struct {
	const char *filename;
	int size;
} pc_datafile_t;

typedef struct {
	int used;
	FILE *fp;
	int pos;
	int size;
	uint8_t *data;
	fio_open_mode_e mode;
	const pc_datafile_t *pc_df;
} fileio_slot_t;

static const char *data_directory;
static fileio_slot_t fileio_slots_table[MAX_FILEIO_SLOTS];

static int find_free_slot() {
	int i, slot = -1;
	for (i = 0; i < MAX_FILEIO_SLOTS; ++i) {
		if (!fileio_slots_table[i].used) {
			slot = i;
			break;
		}
	}
	return slot;
}

void fio_init(const char *data_path) {
	data_directory = data_path;
	memset(fileio_slots_table, 0, sizeof(fileio_slots_table));
}

static FILE *fio_open_no_case(const char *filename, fio_open_mode_e mode) {
	static const char *modes_table[] = { "rb", "wb" };
	char *p;
	char buf[512];

	sprintf(buf, "%s/%s", data_directory, filename);
	p = buf + strlen(data_directory) + 1;
	// string_upper(p);
	return fopen(buf, modes_table[mode]);
}

int fio_open(const char *filename, fio_open_mode_e mode, int error_flag) {
	int slot = find_free_slot();
	if (slot < 0) {
		print_error("Unable to find free slot for '%s'", filename);
	} else {
		fileio_slot_t *file_slot = &fileio_slots_table[slot];
		memset(file_slot, 0, sizeof(fileio_slot_t));
		file_slot->fp = fio_open_no_case(filename, mode);
		if (!file_slot->fp) {
			if (error_flag) {
				print_error("Unable to open file '%s'", filename);
			}
			print_warning("Unable to open file '%s'", filename);
			slot = -1;
		} else {
			file_slot->mode = mode;
			fseek(file_slot->fp, 0, SEEK_END);
			file_slot->size = ftell(file_slot->fp);
			fseek(file_slot->fp, 0, SEEK_SET);
			file_slot->used = 1;
		}
	}
	return slot;
}

void fio_close(int slot) {
	if (slot >= 0) {
		fileio_slot_t *file_slot = &fileio_slots_table[slot];
		assert(file_slot->used);
		free(file_slot->data);
		fclose(file_slot->fp);
		memset(file_slot, 0, sizeof(fileio_slot_t));
	}
}

int fio_size(int slot) {
	int size = 0;
	if (slot >= 0) {
		fileio_slot_t *file_slot = &fileio_slots_table[slot];
		assert(file_slot->used);
		size = file_slot->size;
	}
	return size;
}

const uint8_t *fio_fetch(int slot) {
	uint8_t *data = 0;
	if (slot >= 0) {
		fileio_slot_t *file_slot = &fileio_slots_table[slot];
		assert(file_slot->used && file_slot->mode == FIO_READ);
		if (!file_slot->data) {
			file_slot->data = (uint8_t *)malloc(file_slot->size);
			if (!file_slot->data) {
				print_error("Unable to allocate %d bytes", file_slot->size);
			} else {
				const pc_datafile_t *df = file_slot->pc_df;
				int cur_pos = ftell(file_slot->fp);
				fseek(file_slot->fp, 0, SEEK_SET);
				fread(file_slot->data, 1, file_slot->size, file_slot->fp);
				fseek(file_slot->fp, cur_pos, SEEK_SET);
				if (df) {
					uint8_t *dst = (uint8_t *)malloc(df->size);
					if (!dst) {
						print_error("Unable to allocate %d bytes", df->size);
						free(file_slot->data);
						file_slot->data = 0;
					} else {
						// int decoded_size = sqx_decode(file_slot->data + 2, dst);
						// if (decoded_size != df->size) {
						// 	print_error("Failed to decode file_slot %d", slot);
						// 	free(dst);
						// 	dst = 0;
						// }
						free(file_slot->data);
						file_slot->data = dst;
					}
				}
			}
		}
		data = file_slot->data;
	}
	return data;
}

void fio_write(int slot, const uint8_t *data, int len) {
	if (slot >= 0) {
		fileio_slot_t *file_slot = &fileio_slots_table[slot];
		assert(file_slot->used && file_slot->mode == FIO_WRITE);
		fwrite(data, len, 1, file_slot->fp);
	}
}

int fio_exists(const char *filename) {
	FILE *fp = fio_open_no_case(filename, FIO_READ);
	if (fp) {
		fclose(fp);
		return 1;
	}
	return 0;
}
