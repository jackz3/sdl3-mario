#include "game.h"
#include "globals.h"
#include "sound.h"
#include "input.h"
#include "fileio.h"
#include "systemstub.h"
#define SDL_MAIN_USE_CALLBACKS
#include "SDL3/SDL_main.h"


SDL_AppResult SDL_AppInit(void** appState, int argc, char* argv[])
{
    input_recording_state_e rec_state = IRS_NONE;
    // SDL_Log("SDL_AppInit called with %d arguments", argc);
    fio_init("./res");
    snd_init();
	sys_init(GAME_SCREEN_W, GAME_SCREEN_H, "Super Mario Bros");
	inp_init(rec_state);
	game_init();

    int level_num = 1;
    game_prepare_level(level_num);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appState, SDL_AppResult result)
{
	snd_stop();
	sys_destroy();
    SDL_Quit();
}


SDL_AppResult SDL_AppEvent(void* appState, SDL_Event* event)
{
    if (event->type == SDL_EVENT_QUIT) {
        sys_exit_flag = 1;
        return SDL_APP_SUCCESS;
    }
    sys_process_events(event);
    return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppIterate(void* appState)
{
    uint64_t current_tick = SDL_GetTicks();
    delta_time = current_tick - last_frame_tick;
    last_frame_tick = current_tick;
    if (delta_time > 50) {
        delta_time = 50; 
    }

    if (paused) {
        return SDL_APP_CONTINUE;
    }
	game_run_cycle();
    if (quit_level_flag >= 2) {
        inp_end_level();
        game_handle_game_over();
        return SDL_APP_CONTINUE;
    } else if (new_level_flag){
        inp_end_level();
        if (current_level < 3) {
            ++current_level;
            game_prepare_level(current_level);
            return SDL_APP_CONTINUE;
        } else {
            //play_ending();
            return SDL_APP_SUCCESS;
        }
    }
    sys_update_screen();
    sys_clear_sprite_list();
    sys_delay();
    return SDL_APP_CONTINUE;
}
