#include <stdbool.h>
#include <stdint.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include <SDL3/SDL_main.h>

#include "engine_time.h"
#include "input.h"
#include "log.h"
#include "rng.h"
#include "video.h"

#ifndef GAME_NAME
#define GAME_NAME "Game"
#endif

#define GAMEPLAY_TARGET_FPS 60.0
#define GAMEPLAY_DELTA_TIME (1.0 / GAMEPLAY_TARGET_FPS)

#define VISUAL_DT_DISCARD_THRESHOLD 0.25

#include "game.h"

typedef enum
{
	GAME,
	TITLE,
	RANKING,
	OPTIONS,
} MainStateVariant;

static bool is_running = true;

static double accumulator = 0.0;
static double previous_time = 0.0;

int64_t fixed_tick_count = 0;
int64_t visual_tick_count = 0;

MainStateVariant main_state = GAME;

GameState game_state;

static void teardown(void)
{
	LOG_INFO("ENGINE TEARDOWN...");
	video_deinit();
	input_teardown();
}

static void gameplay_tick(double delta)
{
	fixed_tick_count++;
	input_tick();
	game_fixed_tick(&game_state, delta);
}

static void visual_tick(double delta)
{
	visual_tick_count++;
	video_clear_frame();

	game_visual_tick(&game_state, delta);

	video_render_frame();
}

static bool main_update_event(const SDL_Event* event)
{
	if (!event)
	{
		return true;
	}

	if (event->type == SDL_EVENT_QUIT)
	{
#ifdef __EMSCRIPTEN__
		emscripten_cancel_main_loop();
#endif
		return false;
	}
	// else, handle other types of events in the future...

	return true;
}

static void main_iterate(void)
{
	double current_time = get_engine_time_seconds();
	double frame_time = current_time - previous_time;

	if (frame_time < 0.0)
	{
		frame_time = 0.0;
	}

	previous_time = current_time;

	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		is_running = is_running && main_update_event(&event);
		input_update_event(&event);
		video_update_event(&event);
	}

	if (frame_time > VISUAL_DT_DISCARD_THRESHOLD)
	{
		frame_time = VISUAL_DT_DISCARD_THRESHOLD;
	}

	accumulator += frame_time;

	if (accumulator >= GAMEPLAY_DELTA_TIME)
	{
		gameplay_tick(GAMEPLAY_DELTA_TIME);
		// todo: check this in practice, should we not actually discard the accumulator?
		accumulator = 0.0;
	}

	visual_tick(frame_time);
}

int main(int argc, char* argv[])
{
	LOG_INFO("LAUNCHING %s...", GAME_NAME);

	video_init();
	video_upload_texture_atlas("asset/texture/texture_1.png");
	video_configure();

	input_init("asset/input");

	rng_set_seed((uint8_t)SDL_GetTicks());

	video_set_clear_color(get_pico_white());

	previous_time = get_engine_time_seconds();

	game_init(&game_state);

#ifdef __EMSCRIPTEN__
	emscripten_set_main_loop(main_iterate, 0, 1);
#else
	while (is_running)
	{
		main_iterate();
	}

#endif
	teardown();

	return 0;
}
