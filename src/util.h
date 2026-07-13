#ifndef __UTIL_H__
#define __UTIL_H__

#include <assert.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <SDL3/SDL.h>

#define GCC_PACK __attribute__((packed))
#define GCC_EXT
#define GCC_INT_CALL
#define GCC_ALIGN(x) __attribute__ ((__aligned__ (x)))
#define GCC_INLINE __inline__

#define DBG_GAME       (1 << 0)
#define DBG_FILEIO     (1 << 1)
#define DBG_RESOURCE   (1 << 2)
#define DBG_SOUND      (1 << 3)
#define DBG_SYSTEM     (1 << 4)
#define DBG_MODPLAYER  (1 << 5)
#define DBG_INPUT      (1 << 6)

#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))
#define ABS(a) (((a)<0)?(-(a)):(a))
#define ARRAYSIZE(a) (sizeof(a)/sizeof(a[0]))

extern int util_debug_mask;

extern void string_lower(char *p);
extern void string_upper(char *p);
extern void print_debug(int debug_channel, const char *msg, ...);
extern void print_warning(const char *msg, ...);
extern void print_error(const char *msg, ...);

#endif /* __UTIL_H__ */
