#pragma once

#include <SDL3/SDL.h>

#include <stdbool.h>
#include <stdint.h>

typedef enum
{
	INPUT_KEYBOARD,
	INPUT_MOUSE,
	INPUT_GAMEPAD_BUTTON,
	INPUT_GAMEPAD_AXIS,
} InputType;

// i hate SDL types with burning passion
typedef Uint8 MouseButton;

typedef struct
{
	InputType type;

	union
	{
		SDL_Scancode key;
		MouseButton mouse_button;
		SDL_GamepadButton gamepad_button;
		SDL_GamepadAxis gamepad_axis;
	} code;
} InputBinding;

typedef struct
{
	char* name;
	InputBinding* bindings;
	size_t binding_count;

	float axis;

	bool is_down;
	bool is_pressed;
	bool is_released;
} InputAction;

void input_update_event(const SDL_Event* event);

void input_init(const char* filepath);
void input_tick(void);
void input_teardown(void);

bool input_is_down(const char* action);
bool input_is_just_pressed(const char* action);
bool input_is_just_released(const char* action);

float input_get_axis(const char* action);
