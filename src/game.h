#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "pico.h"
#include "video.h"

#define BOARD_SIZE_X 10
#define BOARD_SIZE_Y 20

typedef enum
{
	TILE_EMPTY,
	TILE_COLOR,
	TILE_DESTROY,
	TILE_BUCKET,
	TILE_RAINBOW,
	TILE_NOISE,
} TileVariant;

typedef struct
{
	TileVariant variant;
	PicoColor color;
} Tile;

typedef struct
{
	uint64_t score;
} Scoring;

typedef struct
{
	DrawableItem2D tiles[BOARD_SIZE_X][BOARD_SIZE_Y];
	DrawableItem2D currently_dropping_blob[4];

	DrawableItem2D board;

} GameGraphics;

typedef struct
{
	Tile board[BOARD_SIZE_X][BOARD_SIZE_Y];
	Tile currently_dropping_blob[4];
	Vec2i drop_pos;
	bool is_game_over;
	Scoring scoring;

	float move_timer;
	float horizontal_move_timer;
	int8_t horizontal_move_dir;

	GameGraphics graphics;
} GameState;

void game_init(GameState* game_state);
void game_fixed_tick(GameState* game_state, double delta);
void game_visual_tick(GameState* game_state, double delta);

void game_execute_step(GameState* game_state);

void game_fill_random_board(GameState* game_state);
