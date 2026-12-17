#include <SDL3/SDL.h>
#include <stdint.h>

extern int64_t fixed_tick_count;
extern int64_t visual_tick_count;

static inline double get_engine_time_seconds(void)
{
	return (double)(SDL_GetTicksNS() / 1e9);
}

static inline uint64_t get_engine_time_fixed_ticks(void)
{
	return fixed_tick_count;
}

static inline uint64_t get_engine_time_visual_ticks(void)
{
	return visual_tick_count;
}
