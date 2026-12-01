#include "game.h"
#include "color.h"
#include "log.h"
#include "rng.h"

#include <stdio.h>

#define TILE_SIZE 10.0f

static const PicoColor tile_color_list[] = {PICO_RED, PICO_BLUE, PICO_GREEN};
static const uint8_t tile_color_list_size = 3u;

static float board_offset_x = 0.0f;
static float board_offset_y = 0.0f;

static float move_timer = 1.0f;

static void set_drawable_item_tile_config(DrawableItem2D* item)
{
	item->transform = (Transform2D){
		.position = (Vec2f){0.0f, 0.0f},
		.scale = (Vec2f){TILE_SIZE, TILE_SIZE},
		.rotation = 0.0f,
	};
	item->texture_atlas_rect = (Rect2f){(Vec2f){18.0f, 18.0f}, (Vec2f){0.0f, 0.0f}};
}

void game_init(GameState* const game_state)
{
	GameGraphics* graphics = &game_state->graphics;

	board_offset_x = (DEFAULT_WINDOW_WIDTH - (BOARD_SIZE_X * TILE_SIZE)) * 0.5f;
	board_offset_y = (DEFAULT_WINDOW_HEIGHT - (BOARD_SIZE_Y * TILE_SIZE)) * 0.5f;

	for (uint32_t x = 0; x < BOARD_SIZE_X; x++)
	{
		for (uint32_t y = 0; y < BOARD_SIZE_Y; y++)
		{
			DrawableItem2D* item = &graphics->tiles[x][y];
			set_drawable_item_tile_config(item);
			item->transform.position = (Vec2f){board_offset_x + x * TILE_SIZE, board_offset_y + y * TILE_SIZE};
			game_state->board[x][y].variant = TILE_EMPTY;
		}
	}

	for (size_t i = 0; i < 4; i++)
	{
		game_state->currently_dropping_blob[i].variant = TILE_COLOR;
		game_state->currently_dropping_blob[i].color =
			tile_color_list[gameplay_random_uint8() * tile_color_list_size / 255];
		DrawableItem2D* item = &graphics->currently_dropping_blob[i];
		set_drawable_item_tile_config(item);
	}

	game_state->drop_pos = (Vec2i){0, -2};
}
void game_fixed_tick(GameState* const game_state, const double delta)
{
	move_timer -= delta;

	if (move_timer < 0.0f)
	{
		game_execute_step(game_state);
		move_timer = 0.5f;
	}
}

void game_execute_step(GameState* const game_state)
{
	game_state->drop_pos = vec2i_add(game_state->drop_pos, (Vec2i){0, 1});
	log_info("x: %i, y: %i", game_state->drop_pos.x, game_state->drop_pos.y);
}

void game_visual_tick(GameState* const game_state, const double delta)
{
	for (uint32_t x = 0; x < BOARD_SIZE_X; x++)
	{
		for (uint32_t y = 0; y < BOARD_SIZE_Y; y++)
		{
			TileVariant tile = game_state->board[x][y].variant;
			if (tile != TILE_EMPTY)
			{
				DrawableItem2D* item = &game_state->graphics.tiles[x][y];
				item->tint = pico_color(game_state->board[x][y].color);
				video_draw_item(*item);
			}
		}
	}

	Vec2i offsets[] = {(Vec2i){0, 0}, (Vec2i){1, 0}, (Vec2i){0, 1}, (Vec2i){1, 1}};

	for (size_t i = 0; i < 4; i++)
	{
		DrawableItem2D* item = &game_state->graphics.currently_dropping_blob[i];
		item->tint = pico_color(game_state->currently_dropping_blob[i].color);
		item->transform.position =
			(Vec2f){board_offset_x + game_state->drop_pos.x * TILE_SIZE + (float)offsets[i].x * TILE_SIZE,
					board_offset_y + game_state->drop_pos.y * TILE_SIZE + (float)offsets[i].y * TILE_SIZE};
		video_draw_item(*item);
	}
}

void game_fill_random_board(GameState* game_state)
{
	for (uint32_t x = 0; x < BOARD_SIZE_X; x++)
	{
		for (uint32_t y = 0; y < BOARD_SIZE_Y; y++)
		{
			int r = gameplay_random_uint8() * tile_color_list_size / 256;
			game_state->board[x][y].variant = TILE_COLOR;
			game_state->board[x][y].color = tile_color_list[r];
		}
	}
}
