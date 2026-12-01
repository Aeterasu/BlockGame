#include "game.h"
#include "color.h"
#include "log.h"
#include "rng.h"

#include <stdio.h>

#define TILE_SIZE 10.0f

static const PicoColor tile_color_list[] = {PICO_RED, PICO_BLUE, PICO_GREEN};
static const uint8_t tile_color_list_size = 3u;

static float move_timer = 1.0f;

void game_init(GameState* const game_state)
{
	GameGraphics* graphics = &game_state->graphics;

	float board_offset_x = (DEFAULT_WINDOW_WIDTH - (BOARD_SIZE_X * TILE_SIZE)) * 0.5f;
	float board_offset_y = (DEFAULT_WINDOW_HEIGHT - (BOARD_SIZE_Y * TILE_SIZE)) * 0.5f;

	for (uint32_t x = 0; x < BOARD_SIZE_X; x++)
	{
		for (uint32_t y = 0; y < BOARD_SIZE_Y; y++)
		{
			DrawableItem2D* item = &graphics->tiles[x][y];
			item->transform = (Transform2D){
				.position = (Vec2f){board_offset_x + x * TILE_SIZE, board_offset_y + y * TILE_SIZE},
				.scale = (Vec2f){TILE_SIZE, TILE_SIZE},
				.rotation = 0.0f,
			};
			item->texture_atlas_rect = (Rect2f){(Vec2f){18.0f, 18.0f}, (Vec2f){0.0f, 0.0f}};

			game_state->board[x][y].variant = TILE_EMPTY;
		}
	}
}

void game_fixed_tick(GameState* const game_state, const double delta)
{
	move_timer -= delta;

	if (move_timer < 0.0f)
	{
		move_timer = 0.5f;
	}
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
