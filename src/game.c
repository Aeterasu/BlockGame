#include "game.h"
#include "color.h"
#include "input.h"
#include "log.h"
#include "rng.h"

#include "blockgame_inputs.h"

#include <stdio.h>

#define TILE_SIZE 12.0f

#define ROTATE_CCW 0
#define ROTATE_CW 1

static const PicoColor tile_color_list[] = {PICO_RED, PICO_BLUE, PICO_GREEN};
static const uint8_t tile_color_list_size = 3u;

static float board_offset_x = 0.0f;
static float board_offset_y = 0.0f;

static const float move_interval = 0.35f;
static const float quickmove_interval = 0.05f;
static const float horizontal_quickmove_hold_threshold = 0.45f;

static Vec2i drop_offsets[] = {(Vec2i){0, 0}, (Vec2i){1, 0}, (Vec2i){0, 1}, (Vec2i){1, 1}};
static const Vec2i drop_spawn_pos = {4, -2};

static bool game_blob_fits_at(GameState* const game_state, Vec2i const pos);

static DrawableItem2D make_tile_drawable(const Vec2f position, const Color tint)
{
	return video_make_drawable_item_2d_tinted(position, vec2f_make(TILE_SIZE, TILE_SIZE),
											  rect2f_make(12.0f, 12.0f, 125.0f, 0.0f), tint);
}

void game_generate_new_drop_blob(GameState* const game_state)
{
	const size_t color1 = gameplay_random_uint8() * tile_color_list_size / 256;
	size_t color2 = color1;

	do
	{
		color2 = gameplay_random_uint8() * tile_color_list_size / 256;
	} while (color2 == color1);

	const uint8_t arrangement = gameplay_random_uint8() & 0x0Fu;

	for (size_t i = 0; i < 4; i++)
	{
		game_state->currently_dropping_blob[i].variant = TILE_COLOR;
		game_state->currently_dropping_blob[i].color = tile_color_list[((arrangement >> i) & 1u) ? color2 : color1];
	}
}

void game_clear_board(GameState* const game_state)
{
	for (size_t x = 0; x < BOARD_SIZE_X; x++)
	{
		for (size_t y = 0; y < BOARD_SIZE_Y; y++)
		{
			game_state->board[x][y].variant = TILE_EMPTY;
		}
	}
}

void game_init(GameState* const game_state)
{
	GameGraphics* graphics = &game_state->graphics;

	board_offset_x = (DEFAULT_WINDOW_WIDTH - (BOARD_SIZE_X * TILE_SIZE)) * 0.5f;
	board_offset_y = (DEFAULT_WINDOW_HEIGHT - (BOARD_SIZE_Y * TILE_SIZE)) * 0.5f;
	board_offset_x += 6.0f;

	for (uint32_t x = 0; x < BOARD_SIZE_X; x++)
	{
		for (uint32_t y = 0; y < BOARD_SIZE_Y; y++)
		{
			graphics->tiles[x][y] = make_tile_drawable(
				vec2f_make(board_offset_x + x * TILE_SIZE, board_offset_y + y * TILE_SIZE), COLOR_WHITE);
			game_state->board[x][y].variant = TILE_EMPTY;
		}
	}

	game_generate_new_drop_blob(game_state);
	game_state->is_game_over = false;

	for (size_t i = 0; i < 4; i++)
	{
		graphics->currently_dropping_blob[i] = make_tile_drawable(vec2f_make(0.0f, 0.0f), COLOR_WHITE);
	}

	game_state->drop_pos = drop_spawn_pos;
	game_state->move_timer = 1.0f;
	game_state->horizontal_move_timer = 0.0f;
	game_state->horizontal_move_dir = 0;

	graphics->board = video_make_drawable_item_2d(vec2f_make(480.0f * 0.5f, 270.0f * 0.5f), vec2f_make(124.0f, 232.0f),
												  rect2f_make(124.0f, 232.0f, 0.0f, 0.0f));
}

void game_reset(GameState* const game_state)
{
	game_generate_new_drop_blob(game_state);
	game_state->is_game_over = false;

	game_state->drop_pos = drop_spawn_pos;
	game_state->move_timer = 1.0f;
	game_state->horizontal_move_timer = 0.0f;
	game_state->horizontal_move_dir = 0;

	game_clear_board(game_state);
}

static void game_move_drop_pos(GameState* const game_state, Vec2i new_pos)
{
	if (new_pos.x < 0)
	{
		new_pos.x = 0;
	}
	else if (new_pos.x > BOARD_SIZE_X - 2)
	{
		new_pos.x = BOARD_SIZE_X - 2;
	}

	if (game_blob_fits_at(game_state, new_pos))
	{
		game_state->drop_pos = new_pos;
	}
}

static void game_rotate_current_blob(GameState* const game_state, const bool clockwise)
{
	Tile rotated[4];

	if (clockwise)
	{
		rotated[0] = game_state->currently_dropping_blob[2];
		rotated[1] = game_state->currently_dropping_blob[0];
		rotated[2] = game_state->currently_dropping_blob[3];
		rotated[3] = game_state->currently_dropping_blob[1];
	}
	else
	{
		rotated[0] = game_state->currently_dropping_blob[1];
		rotated[1] = game_state->currently_dropping_blob[3];
		rotated[2] = game_state->currently_dropping_blob[0];
		rotated[3] = game_state->currently_dropping_blob[2];
	}

	for (size_t i = 0; i < 4; i++)
	{
		game_state->currently_dropping_blob[i] = rotated[i];
	}
}

void game_fixed_tick(GameState* const game_state, const double delta)
{
	if (input_is_just_pressed(ACTION_PLAYER_RESTART))
	{
		game_reset(game_state);
	}

	if (game_state->is_game_over)
	{
		return;
	}

	if (input_is_just_pressed(ACTION_PLAYER_ROTATE_CW))
	{
		game_rotate_current_blob(game_state, ROTATE_CW);
	}
	else if (input_is_just_pressed(ACTION_PLAYER_ROTATE_CCW))
	{
		game_rotate_current_blob(game_state, ROTATE_CCW);
	}

	int8_t horizontal_dir = 0;

	if (input_is_down(ACTION_PLAYER_LEFT))
	{
		horizontal_dir = -1;
	}
	else if (input_is_down(ACTION_PLAYER_RIGHT))
	{
		horizontal_dir = 1;
	}

	bool should_move_horizontally = false;

	if (horizontal_dir == 0)
	{
		game_state->horizontal_move_dir = 0;
		game_state->horizontal_move_timer = 0.0f;
	}
	else if (horizontal_dir != game_state->horizontal_move_dir)
	{
		game_state->horizontal_move_dir = horizontal_dir;
		game_state->horizontal_move_timer = horizontal_quickmove_hold_threshold;
		should_move_horizontally = true;
	}
	else
	{
		game_state->horizontal_move_timer -= (float)delta;

		if (game_state->horizontal_move_timer < 0.0f)
		{
			game_state->horizontal_move_timer = quickmove_interval;
			should_move_horizontally = true;
		}
	}

	if (should_move_horizontally)
	{
		game_move_drop_pos(game_state, (Vec2i){game_state->drop_pos.x + horizontal_dir, game_state->drop_pos.y});
	}

	if (input_is_just_pressed(ACTION_PLAYER_UP) || input_is_just_pressed(ACTION_PLAYER_HARD_DROP))
	{
		Vec2i next_pos = vec2i_add(game_state->drop_pos, (Vec2i){0, 1});

		while (game_blob_fits_at(game_state, next_pos))
		{
			game_state->drop_pos = next_pos;
			next_pos = vec2i_add(next_pos, (Vec2i){0, 1});
		}

		game_execute_step(game_state);
		game_state->move_timer = move_interval;
		return; // surely after a hard drop the current tick should stop whatever business they have?
	}

	game_state->move_timer -= delta;

	if (game_state->move_timer < 0.0f)
	{
		game_execute_step(game_state);
		game_state->move_timer = input_is_down(ACTION_PLAYER_DOWN) ? quickmove_interval : move_interval;
	}
}

bool game_is_there_tile_at_pos(GameState* const game_state, Vec2i const pos)
{
	if (pos.x < 0 || pos.x >= BOARD_SIZE_X || pos.y < 0 || pos.y >= BOARD_SIZE_Y)
	{
		LOG_WARNING("Game: attempted to access an out-of-bounds position. X: %i, Y: %i", pos.x, pos.y);
		return false;
	}
	else
	{
		return game_state->board[pos.x][pos.y].variant != TILE_EMPTY;
	}
}

static bool game_blob_fits_at(GameState* const game_state, Vec2i const pos)
{
	for (size_t i = 0; i < 4; i++)
	{
		Vec2i blob_tile_pos = vec2i_add(pos, drop_offsets[i]);

		if (blob_tile_pos.x < 0 || blob_tile_pos.x >= BOARD_SIZE_X)
		{
			return false;
		}

		if (blob_tile_pos.y >= BOARD_SIZE_Y)
		{
			return false;
		}

		if (blob_tile_pos.y >= 0 && game_state->board[blob_tile_pos.x][blob_tile_pos.y].variant != TILE_EMPTY)
		{
			return false;
		}
	}

	return true;
}

static void game_lock_current_blob(GameState* const game_state)
{
	for (size_t i = 0; i < 4; i++)
	{
		Vec2i blob_tile_pos = vec2i_add(game_state->drop_pos, drop_offsets[i]);

		if (blob_tile_pos.x >= 0 && blob_tile_pos.x < BOARD_SIZE_X && blob_tile_pos.y >= 0 &&
			blob_tile_pos.y < BOARD_SIZE_Y)
		{
			game_state->board[blob_tile_pos.x][blob_tile_pos.y] = game_state->currently_dropping_blob[i];
		}
	}
}

static bool game_apply_gravity(GameState* const game_state)
{
	bool moved = false;

	for (int32_t x = 0; x < BOARD_SIZE_X; x++)
	{
		int32_t write_y = BOARD_SIZE_Y - 1;

		for (int32_t y = BOARD_SIZE_Y - 1; y >= 0; y--)
		{
			if (game_state->board[x][y].variant == TILE_EMPTY)
			{
				continue;
			}

			if (y != write_y)
			{
				game_state->board[x][write_y] = game_state->board[x][y];
				game_state->board[x][y].variant = TILE_EMPTY;
				moved = true;
			}

			write_y--;
		}
	}

	return moved;
}

static bool game_clear_spanning_groups(GameState* const game_state)
{
	bool visited[BOARD_SIZE_X][BOARD_SIZE_Y] = {false};
	Vec2i stack[BOARD_SIZE_X * BOARD_SIZE_Y];
	Vec2i component[BOARD_SIZE_X * BOARD_SIZE_Y];
	bool cleared = false;

	for (int32_t x = 0; x < BOARD_SIZE_X; x++)
	{
		for (int32_t y = 0; y < BOARD_SIZE_Y; y++)
		{
			if (visited[x][y] || game_state->board[x][y].variant != TILE_COLOR)
			{
				continue;
			}

			PicoColor color = game_state->board[x][y].color;
			int32_t stack_size = 0;
			int32_t component_size = 0;
			int32_t min_x = x;
			int32_t max_x = x;

			stack[stack_size++] = (Vec2i){x, y};
			visited[x][y] = true;

			while (stack_size > 0)
			{
				Vec2i current_pos = stack[--stack_size];
				component[component_size++] = current_pos;

				if (current_pos.x < min_x)
				{
					min_x = current_pos.x;
				}

				if (current_pos.x > max_x)
				{
					max_x = current_pos.x;
				}

				Vec2i neighbors[4] = {
					(Vec2i){current_pos.x - 1, current_pos.y},
					(Vec2i){current_pos.x + 1, current_pos.y},
					(Vec2i){current_pos.x, current_pos.y - 1},
					(Vec2i){current_pos.x, current_pos.y + 1},
				};

				for (size_t neighbor_index = 0; neighbor_index < 4; neighbor_index++)
				{
					Vec2i neighbor_pos = neighbors[neighbor_index];

					if (neighbor_pos.x < 0 || neighbor_pos.x >= BOARD_SIZE_X || neighbor_pos.y < 0 ||
						neighbor_pos.y >= BOARD_SIZE_Y)
					{
						continue;
					}

					if (visited[neighbor_pos.x][neighbor_pos.y])
					{
						continue;
					}

					Tile* neighbor_tile = &game_state->board[neighbor_pos.x][neighbor_pos.y];

					if (neighbor_tile->variant != TILE_COLOR || neighbor_tile->color != color)
					{
						continue;
					}

					visited[neighbor_pos.x][neighbor_pos.y] = true;
					stack[stack_size++] = neighbor_pos;
				}
			}

			if (min_x == 0 && max_x == BOARD_SIZE_X - 1)
			{
				for (int32_t component_index = 0; component_index < component_size; component_index++)
				{
					game_state->board[component[component_index].x][component[component_index].y].variant = TILE_EMPTY;
				}

				cleared = true;
			}
		}
	}

	return cleared;
}

void game_execute_step(GameState* const game_state)
{
	if (game_state->is_game_over)
	{
		return;
	}

	Vec2i new_pos = vec2i_add(game_state->drop_pos, (Vec2i){0, 1});

	if (game_blob_fits_at(game_state, new_pos))
	{
		game_state->drop_pos = new_pos;
		return;
	}

	game_lock_current_blob(game_state);

	for (;;)
	{
		bool cleared = game_clear_spanning_groups(game_state);
		bool moved = game_apply_gravity(game_state);

		if (!cleared && !moved)
		{
			break;
		}
	}

	Vec2i first_step_pos = vec2i_add(drop_spawn_pos, (Vec2i){0, 1});

	if (!game_blob_fits_at(game_state, first_step_pos))
	{
		game_state->is_game_over = true;
		LOG_INFO("GAME: rekt");
		return;
	}

	game_generate_new_drop_blob(game_state);
	game_state->drop_pos = drop_spawn_pos;
}

void game_visual_tick(GameState* const game_state, const double delta)
{
	video_draw_item(game_state->graphics.board);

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

	if (!game_state->is_game_over)
	{
		for (size_t i = 0; i < 4; i++)
		{
			DrawableItem2D* item = &game_state->graphics.currently_dropping_blob[i];
			item->tint = pico_color(game_state->currently_dropping_blob[i].color);
			item->transform.position =
				(Vec2f){board_offset_x + game_state->drop_pos.x * TILE_SIZE + (float)drop_offsets[i].x * TILE_SIZE,
						board_offset_y + game_state->drop_pos.y * TILE_SIZE + (float)drop_offsets[i].y * TILE_SIZE};
			video_draw_item(*item);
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
