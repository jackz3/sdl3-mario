#include "fileio.h"
#include "game.h"
#include "globals.h"
#include "resource.h"
#include "systemstub.h"
#include "cJSON.h"

#define MAX_RES_SLOTS 11

static int res_slot_count;
static int res_slot_table[MAX_RES_SLOTS];
static int level_data_loaded = 0;

static const uint8_t *fetch_level_data(const char *filename) {
	int slot_tmp;

	slot_tmp = fio_open(filename, FIO_READ, 1);
	assert(res_slot_count < MAX_RES_SLOTS);
	res_slot_table[res_slot_count] = slot_tmp;
	++res_slot_count;
	return fio_fetch(slot_tmp);
}

static FrameInfo* get_frameInfo(FrameInfo *frames, int frames_count, const char *name) {
	for (int i = 0; i < frames_count; ++i) {
		if (strcmp(frames[i].frame_name, name) == 0) {
			return &frames[i];
		}
	}
	print_error("Frame not found: %s", name);
	return NULL;
}

static void read_sprites(SpriteSheetConfig** spritesheet_config, const char *filename)
{
    const uint8_t *res_spr = fetch_level_data(filename);
	cJSON *mario_json = cJSON_Parse((const char *)res_spr);
    if (!mario_json)
    {
        print_error("Failed to parse Mario sprites JSON: %s", cJSON_GetErrorPtr());
    }
    cJSON *image_json = cJSON_GetObjectItemCaseSensitive(mario_json, "image");
    cJSON *frames_json = cJSON_GetObjectItemCaseSensitive(mario_json, "frames");
    cJSON *animations_json = cJSON_GetObjectItemCaseSensitive(mario_json, "animations");
    if (!cJSON_IsString(image_json) || !cJSON_IsObject(frames_json) || !cJSON_IsObject(animations_json))
    {
        print_error("Invalid Mario sprites JSON: missing required fields or has invalid field types");
    }

    int capacity = 100;
    FrameInfo *frames_table = malloc(capacity * sizeof(FrameInfo));
    int all_frames_count = 0;
    cJSON *frame_json = NULL;
    cJSON_ArrayForEach(frame_json, frames_json)
    {
		if (all_frames_count >= capacity)
		{
			capacity *= 2;
			frames_table = realloc(frames_table, capacity * sizeof(FrameInfo));
		}
        if (!cJSON_IsObject(frame_json))
        {
            print_error("Invalid Mario sprites JSON: frames array contains non-object item");
        }
        const char *frame_name = frame_json->string;
        cJSON *frame_data_json = cJSON_GetObjectItemCaseSensitive(frame_json, "w");
        cJSON *frame_h_json = cJSON_GetObjectItemCaseSensitive(frame_json, "h");
        cJSON *frame_x_json = cJSON_GetObjectItemCaseSensitive(frame_json, "x");
        cJSON *frame_y_json = cJSON_GetObjectItemCaseSensitive(frame_json, "y");
        cJSON *frame_offx_json = cJSON_GetObjectItemCaseSensitive(frame_json, "time");
        if (!cJSON_IsNumber(frame_data_json) || !cJSON_IsNumber(frame_h_json) || !cJSON_IsNumber(frame_x_json) || !cJSON_IsNumber(frame_y_json) || !cJSON_IsNumber(frame_offx_json))
        {
            print_error("Invalid Mario sprites JSON: frame '%s' missing required fields or has invalid field types", frame_name);
        }
        FrameInfo *frame = frames_table + all_frames_count;
        strncpy(frame->frame_name, frame_name, sizeof(frame->frame_name) - 1);
        frame->w = frame_data_json->valueint;
        frame->h = frame_h_json->valueint;
        frame->x = frame_x_json->valueint;
        frame->y = frame_y_json->valueint;
        frame->time = frame_offx_json->valueint;
        ++all_frames_count;
    }
    FrameInfo *frames_table_tmp = realloc(frames_table, all_frames_count * sizeof(FrameInfo));
    if (!frames_table_tmp)
    {
        print_error("Failed to allocate memory for Mario frames table");
    }
    frames_table = frames_table_tmp;
    cJSON *animation_json = NULL;
    capacity = 20;
    Animation *animations_table = malloc(capacity * sizeof(Animation));
    int animations_count = 0;
    cJSON_ArrayForEach(animation_json, animations_json)
    {
		if (animations_count >= capacity)
		{
			capacity *= 2;
			animations_table = realloc(animations_table, capacity * sizeof(Animation));
		}
        if (!cJSON_IsObject(animation_json))
        {
            print_error("Invalid Mario sprites JSON: animations object contains non-object item");
        }
        const char *animation_name = animation_json->string;
        cJSON *frames_array_json = cJSON_GetObjectItemCaseSensitive(animation_json, "frames");
        cJSON *loop_json = cJSON_GetObjectItemCaseSensitive(animation_json, "loop");
        if (!cJSON_IsArray(frames_array_json) || !cJSON_IsBool(loop_json))
        {
            print_error("Invalid Mario sprites JSON: animation '%s' missing required fields or has invalid field types", animation_name);
        }
        Animation *animation = animations_table + animations_count;
        strncpy(animation->anim_name, animation_name, sizeof(animation->anim_name) - 1);
		animation->logic_op_code = 1;
		animation->colliding_opcode = 0;
        animation->frames_count = cJSON_GetArraySize(frames_array_json);
        animation->loop = cJSON_IsTrue(loop_json);
		animation->frames_table = malloc(animation->frames_count * sizeof(animation->frames_table[0]));
        for (int i = 0; i < animation->frames_count; ++i)
        {
            cJSON *frame_name_json = cJSON_GetArrayItem(frames_array_json, i);
            if (!cJSON_IsString(frame_name_json))
            {
                print_error("Invalid Mario sprites JSON: animation '%s' frames array contains non-string item", animation_name);
            }
            const char *frame_name = frame_name_json->valuestring;
			animation->frames_table[i] = get_frameInfo(frames_table, all_frames_count, frame_name);
        }
        ++animations_count;
    }
    Animation *animations_table_tmp = realloc(animations_table, animations_count * sizeof(Animation));
    if (!animations_table_tmp)
    {
        print_error("Failed to allocate memory for Mario animations table");
    }
    animations_table = animations_table_tmp;
	if (*spritesheet_config == NULL) {
		*spritesheet_config = malloc(sizeof(SpriteSheetConfig));
	}
    strncpy((*spritesheet_config)->image, image_json->valuestring, sizeof((*spritesheet_config)->image) - 1);
    (*spritesheet_config)->image[sizeof((*spritesheet_config)->image) - 1] = '\0';
    (*spritesheet_config)->frames = frames_table;
    (*spritesheet_config)->all_frames_count = all_frames_count;
    (*spritesheet_config)->animations = animations_table;
    (*spritesheet_config)->animations_count = animations_count;
    cJSON_Delete(mario_json);
    sys_load_texture(*spritesheet_config);
}

static void parse_object_layer(cJSON *layer_json) {
	cJSON *objects_json = cJSON_GetObjectItem(layer_json, "objects");
	if (!cJSON_IsArray(objects_json)) {
		print_error("Invalid level JSON: object layer missing or invalid 'objects' array");
	}
	int object_count = cJSON_GetArraySize(objects_json);
	obj_layer = malloc(sizeof(ObjLayer) + object_count * sizeof(object_state_t));
	obj_layer->count = object_count;
	obj_layer->current_idx = 0;
	for (int i = 0; i < object_count; ++i) {
		cJSON *object_json = cJSON_GetArrayItem(objects_json, i);
		cJSON *name_json = cJSON_GetObjectItem(object_json, "name");
		cJSON *x_json = cJSON_GetObjectItem(object_json, "x");
		cJSON *y_json = cJSON_GetObjectItem(object_json, "y");
		cJSON *type_json = cJSON_GetObjectItem(object_json, "type");
		if (!cJSON_IsString(name_json) || !cJSON_IsNumber(x_json) || !cJSON_IsNumber(y_json) || !cJSON_IsString(type_json)) {
			print_error("Invalid level JSON: object at index %d missing required fields or has invalid field types", i);
		}
		const char *object_name = name_json->valuestring;
		int x = x_json->valueint;
		int y = y_json->valueint;
		// obj_layer->objects[i].name = strdup(object_name);
		obj_layer->objects[i].map_pos_x = x;
		obj_layer->objects[i].map_pos_y = y;
		obj_layer->objects[i].displayed = 0;
		obj_layer->objects[i].distance_pos_x = 1;
		obj_layer->objects[i].distance_pos_y = 0;
		obj_layer->objects[i].unk6 = 0;
		obj_layer->objects[i].unk26 = 2;
		obj_layer->objects[i].texture_idx = SPRITE_ENEMIES;
		obj_layer->objects[i].anim_ptr = game_get_animation(spritesheets[SPRITE_ENEMIES], object_name);
		obj_layer->objects[i].anim_current_index = 0;
	}
}

void res_load_level_data(int level) {
	char filename[64];

	print_debug(DBG_RESOURCE, "res_load_level_data(%d)", level);

	res_unload_level_data();

	/* sprites */
	read_sprites(&spritesheets[0], "mario_and_items.json");
	read_sprites(&spritesheets[1], "blocks.json");
	read_sprites(&spritesheets[2], "enemies.json");

	/* tiles */
	sprintf(filename, "level%s.json", "1");
	const uint8_t *res_decor_blk = fetch_level_data(filename);
	cJSON *map_json = cJSON_Parse((const char *)res_decor_blk);
	if (!map_json) {
		print_error("Failed to parse level JSON: %s", cJSON_GetErrorPtr());
	}
	cJSON *width_json = cJSON_GetObjectItem(map_json, "width");
	cJSON *height_json = cJSON_GetObjectItem(map_json, "height");
	cJSON *tilewidth_json = cJSON_GetObjectItem(map_json, "tilewidth");
	cJSON *tileheight_json = cJSON_GetObjectItem(map_json, "tileheight");
	if (!cJSON_IsNumber(width_json) || !cJSON_IsNumber(height_json) || !cJSON_IsNumber(tilewidth_json) || !cJSON_IsNumber(tileheight_json)) {
		print_error("Invalid level JSON: missing or invalid map dimensions");
	}
	tilemap = malloc(sizeof(Tilemap));
	tilemap->width = width_json->valueint;
	tilemap->height = height_json->valueint;
	tilemap->tilewidth = tilewidth_json->valueint;
	tilemap->tileheight = tileheight_json->valueint;

	cJSON *layers_json = cJSON_GetObjectItem(map_json, "layers");
	if (!layers_json || !cJSON_IsArray(layers_json)) {
		print_error("Invalid level JSON: missing or invalid 'layers' array");
	}
	int layer_count = cJSON_GetArraySize(layers_json);
	for (int i = 0; i < layer_count; ++i) {
		cJSON *layer_json = cJSON_GetArrayItem(layers_json, i);
		cJSON *type_json = cJSON_GetObjectItem(layer_json, "type");
		if (strcmp(type_json->valuestring, "objectgroup") == 0) {
			parse_object_layer(layer_json);
			continue;
		}
		cJSON *name_json = cJSON_GetObjectItem(layer_json, "name");
		cJSON *data_json = cJSON_GetObjectItem(layer_json, "data");
		if (!cJSON_IsString(name_json) || !cJSON_IsArray(data_json) || !cJSON_IsString(type_json)) {
			print_error("Invalid level JSON: layer missing required fields or has invalid field types");
		}
		const char *layer_name = name_json->valuestring;
		if (strcmp(layer_name, "middle") != 0) {
			continue;
		}
		int data_count = cJSON_GetArraySize(data_json);
		int64_t data_item;
		uint8_t flag;
		TileLayer *layer = malloc(sizeof(TileLayer));
		layer->data = malloc(data_count * sizeof(layer->data[0]));
		for (int j = 0; j < data_count; ++j) {
			cJSON *tile_json = cJSON_GetArrayItem(data_json, j);
			if (!cJSON_IsNumber(tile_json)) {
				print_error("Invalid level JSON: layer '%s' data array contains non-number item", layer_name);
			}
			data_item = (int64_t) cJSON_GetNumberValue(tile_json);
			flag = data_item >> 28;
			layer->data[j] = data_item & 0x0FFFFFFF;
			if (flag) {
				SDL_Log("Tile with flag %d at index %d id is %d", flag, j, layer->data[j]);
			}
		}
		if (strcmp(layer_name, "middle") == 0) {
			middle_layer = layer;
		}
	}

	cJSON *tilesets_json = cJSON_GetObjectItem(map_json, "tilesets");
	if (!tilesets_json || !cJSON_IsArray(tilesets_json)) {
		print_error("Invalid level JSON: missing or invalid 'tilesets' array");
	}
	int tileset_count = cJSON_GetArraySize(tilesets_json);
	for (int i = 0; i < tileset_count; ++i) {
		cJSON *tileset_json = cJSON_GetArrayItem(tilesets_json, i);
		cJSON *image_json = cJSON_GetObjectItem(tileset_json, "image");
		cJSON *firstgid_json = cJSON_GetObjectItem(tileset_json, "firstgid");
		cJSON *tilecount_json = cJSON_GetObjectItem(tileset_json, "tilecount");
		cJSON *imagewidth_json = cJSON_GetObjectItem(tileset_json, "imagewidth");
		cJSON *imageheight_json = cJSON_GetObjectItem(tileset_json, "imageheight");
		cJSON *tiles_json = cJSON_GetObjectItem(tileset_json, "tiles");
		if (!cJSON_IsString(image_json) || !cJSON_IsNumber(firstgid_json) || !cJSON_IsNumber(tilecount_json) || !cJSON_IsNumber(imagewidth_json) || !cJSON_IsNumber(imageheight_json) || !cJSON_IsArray(tiles_json)) {
			print_error("Invalid level JSON: tileset missing required fields or has invalid field types");
		}
		const char *tileset_image = image_json->valuestring;
		const int count = tilecount_json->valueint;
		Tileset *ts = calloc(1, sizeof(Tileset) + count * sizeof(uint8_t));
		strncpy(ts->image, tileset_image, sizeof(ts->image) - 1);
		ts->image[sizeof(ts->image) - 1] = '\0';
		ts->firstgid = firstgid_json->valueint;
		ts->tilecount = count;
		ts->imagewidth = imagewidth_json->valueint;
		ts->imageheight = imageheight_json->valueint;

		cJSON *tile_json = NULL;
		cJSON_ArrayForEach(tile_json, tiles_json) {
			cJSON *id_json = cJSON_GetObjectItemCaseSensitive(tile_json, "id");
			cJSON *type_json = cJSON_GetObjectItemCaseSensitive(tile_json, "type");
			if (!cJSON_IsNumber(id_json)) {
				print_error("Invalid level JSON: tileset '%s' has tile with missing or invalid 'id' field", tileset_image);
			}
			int id = id_json->valueint;
			if (id < 0 || id >= count) {
				print_error("Invalid level JSON: tileset '%s' has tile with out-of-range id %d", tileset_image, id);
			}
			if (cJSON_IsString(type_json) && strcmp(type_json->valuestring, "collider") == 0) {
				ts->tiles[id] = 15;
			}
		}
		tilesets_table[i] = ts;
	}
	cJSON_Delete(map_json);
	sys_set_tile_data();

	const uint8_t *res_blk = fetch_level_data("audio.json");
	map_json = cJSON_Parse((const char *)res_blk);
	if (!map_json) {
		print_error("Failed to parse audio JSON: %s", cJSON_GetErrorPtr());
	}
	cJSON *bgm_json = cJSON_GetObjectItem(map_json, "bgm");
	if (!cJSON_IsString(bgm_json)) {
		print_error("Invalid audio JSON: missing or invalid 'bgm' field");
	}
	if (!audio_config) {
		audio_config = calloc(1, sizeof(AudioConfig));
	}
	SDL_strlcpy(audio_config->bgm, bgm_json->valuestring, sizeof(audio_config->bgm));
	cJSON_Delete(map_json);

	/* tile map (will be modified, make a copy) */
	// sprintf(filename, "DECOR%s.CDG", suffixes_table[level]);
	// slot_tmp = fio_open(filename, FIO_READ, 1);
	// file_data = fio_fetch(slot_tmp);
	// memcpy(res_decor_cdg, file_data, fio_size(slot_tmp));
	// fio_close(slot_tmp);
#if 0 /* debug, jump to the boss place directly */
	_screen_cdg_tile_map_start_x = 18400;
	_screen_cdg_tile_map_start_y = 40;
#else
	_screen_cdg_tile_map_start_x = 0;
	_screen_cdg_tile_map_start_y = 0;
#endif

	level_data_loaded = 1;
}

void res_unload_level_data() {
	print_debug(DBG_RESOURCE, "res_unload_level_data()");

	if (level_data_loaded) {
		int i;
		for (i = 0; i < res_slot_count; ++i) {
			fio_close(res_slot_table[i]);
		}
		memset(res_slot_table, 0, sizeof(res_slot_table));
		res_slot_count = 0;
		if (audio_config) {
			free(audio_config);
			audio_config = NULL;
		}
		level_data_loaded = 0;
	}
}

void res_init_static_data() {
	int i;
	anim_data_t *ad;
	static const uint16_t death_anim_data[] = { 82, 8, 9, 5, 84, 9, 9, 7, 30, 16, 16, 6 };

	memset(anim_data0, 0, sizeof(anim_data0));

	/* death anim data */
	for (i = 0; i < 3; ++i) {
		ad = &anim_data0[i];
		ad->unk0 = 1;
		ad->unk4 = 1;
		ad->init_sprite_num = death_anim_data[i * 4];
		if (i != 0) {
			ad->logic_opcode = 1;
		}
		ad->bounding_box_x2 = ad->anim_w = death_anim_data[i * 4 + 1];
		ad->bounding_box_y2 = ad->anim_h = death_anim_data[i * 4 + 2];
		if (i == 2) {
			ad->bounding_box_x1 = 1;
			ad->bounding_box_y1 = 1;
			ad->bounding_box_x2 = 15;
			ad->bounding_box_y2 = 15;
		}
		// ad->move_data_ptr = &move_delta_table2[0];
		ad->distance_dx = ad->anim_h = death_anim_data[i * 4 + 3];
	}
}
