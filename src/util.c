#include "systemstub.h"
#include "util.h"

int util_debug_mask = 1;

void string_lower(char *p) {
	for (; *p; ++p) {
		if (*p >= 'A' && *p <= 'Z') {
			*p += 'a' - 'A';
		}
	}
}

void string_upper(char *p) {
	for (; *p; ++p) {
		if (*p >= 'a' && *p <= 'z') {
			*p += 'A' - 'a';
		}
	}
}

void print_debug(int debug_channel, const char *msg, ...) {
	if (util_debug_mask & debug_channel) {
		va_list va;
		va_start(va, msg);
		SDL_LogMessageV(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_DEBUG, msg, va);
		va_end(va);
	}
}

void print_warning(const char *msg, ...) {
	va_list va;
	va_start(va, msg);
	SDL_LogMessageV(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_WARN, msg, va);
	va_end(va);
	// sys_print_string("WARNING: ");
	// sys_print_string(buf);
	// sys_print_string("\n");
}

void print_error(const char *msg, ...) {
	va_list va;
	va_start(va, msg);
	SDL_LogMessageV(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_ERROR, msg, va);
	va_end(va);
    SDL_Quit();
	exit(-1);
}
