#include "input.h"
#include "file.h"
#include "log.h"

#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

static InputAction* actions = NULL;
static int action_count = 0;

static SDL_Gamepad* gamepad;

#define AXIS_DEADZONE 0.15f

static char* trim_whitespaces(char* str)
{
	while (isspace((unsigned char)*str))
	{
		str++;
	}

	char* end = str + strlen(str);

	while (end > str && isspace((unsigned char)end[-1]))
	{
		*--end = '\0';
	}

	return str;
}

static char* copy_string(const char* str)
{
	size_t size = strlen(str) + 1;
	char* copy = malloc(size);

	if (copy)
	{
		memcpy(copy, str, size);
	}

	return copy;
}

static bool parse_binding(char* name, InputBinding* binding)
{
	if (strncmp(name, "KEY_", 4) == 0)
	{
		char key_name[64];
		size_t length = strlen(name + 4);

		if (length >= sizeof(key_name))
		{
			return false;
		}

		strcpy(key_name, name + 4);

		// convert the text from our config into SDL-readable bollocks
		// KEY_LEFT_SHIT becomes Left Shit
		for (size_t i = 0; i < length; i++)
		{
			if (key_name[i] == '_')
			{
				key_name[i] = ' ';
			}
		}

		SDL_Scancode key = SDL_GetScancodeFromName(key_name);

		if (key == SDL_SCANCODE_UNKNOWN)
		{
			return false;
		}

		binding->type = INPUT_KEYBOARD;
		binding->code.key = key;
		return true;
	}
	else if (strncmp(name, "MOUSE_", 6) == 0)
	{
		const char* button = name + 6;

		if (strcmp(button, "LEFT") == 0)
		{
			binding->code.mouse_button = SDL_BUTTON_LEFT;
		}
		else if (strcmp(button, "RIGHT") == 0)
		{
			binding->code.mouse_button = SDL_BUTTON_RIGHT;
		}
		else if (strcmp(button, "MIDDLE") == 0)
		{
			binding->code.mouse_button = SDL_BUTTON_MIDDLE;
		}
		else if (strcmp(button, "X1") == 0)
		{
			binding->code.mouse_button = SDL_BUTTON_X1;
		}
		else if (strcmp(button, "X2") == 0)
		{
			binding->code.mouse_button = SDL_BUTTON_X2;
		}
		else
		{
			return false;
		}

		binding->type = INPUT_MOUSE;
		return true;
	}
	else if (strncmp(name, "GAMEPAD_", 8) == 0)
	{
		const char* control = name + 8;

		if (strcmp(control, "SOUTH") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_SOUTH;
		}
		else if (strcmp(control, "EAST") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_EAST;
		}
		else if (strcmp(control, "WEST") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_WEST;
		}
		else if (strcmp(control, "NORTH") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_NORTH;
		}
		else if (strcmp(control, "BACK") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_BACK;
		}
		else if (strcmp(control, "START") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_START;
		}
		else if (strcmp(control, "GUIDE") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_GUIDE;
		}
		else if (strcmp(control, "LEFT_SHOULDER") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_LEFT_SHOULDER;
		}
		else if (strcmp(control, "RIGHT_SHOULDER") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER;
		}
		else if (strcmp(control, "LEFT_STICK") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_LEFT_STICK;
		}
		else if (strcmp(control, "RIGHT_STICK") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_RIGHT_STICK;
		}
		else if (strcmp(control, "DPAD_UP") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_DPAD_UP;
		}
		else if (strcmp(control, "DPAD_DOWN") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_DPAD_DOWN;
		}
		else if (strcmp(control, "DPAD_LEFT") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_DPAD_LEFT;
		}
		else if (strcmp(control, "DPAD_RIGHT") == 0)
		{
			binding->code.gamepad_button = SDL_GAMEPAD_BUTTON_DPAD_RIGHT;
		}
		else if (strcmp(control, "LEFT_X") == 0)
		{
			binding->type = INPUT_GAMEPAD_AXIS;
			binding->code.gamepad_axis = SDL_GAMEPAD_AXIS_LEFTX;
			return true;
		}
		else if (strcmp(control, "LEFT_Y") == 0)
		{
			binding->type = INPUT_GAMEPAD_AXIS;
			binding->code.gamepad_axis = SDL_GAMEPAD_AXIS_LEFTY;
			return true;
		}
		else if (strcmp(control, "RIGHT_X") == 0)
		{
			binding->type = INPUT_GAMEPAD_AXIS;
			binding->code.gamepad_axis = SDL_GAMEPAD_AXIS_RIGHTX;
			return true;
		}
		else if (strcmp(control, "RIGHT_Y") == 0)
		{
			binding->type = INPUT_GAMEPAD_AXIS;
			binding->code.gamepad_axis = SDL_GAMEPAD_AXIS_RIGHTY;
			return true;
		}
		else if (strcmp(control, "LEFT_TRIGGER") == 0)
		{
			binding->type = INPUT_GAMEPAD_AXIS;
			binding->code.gamepad_axis = SDL_GAMEPAD_AXIS_LEFT_TRIGGER;
			return true;
		}
		else if (strcmp(control, "RIGHT_TRIGGER") == 0)
		{
			binding->type = INPUT_GAMEPAD_AXIS;
			binding->code.gamepad_axis = SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
			return true;
		}
		else
		{
			return false;
		}

		binding->type = INPUT_GAMEPAD_BUTTON;
		return true;
	}

	return false;
}

static void free_action(InputAction* action)
{
	free(action->name);
	free(action->bindings);
}

static bool add_action(char* name, char* values)
{
	// kill duplicates
	for (int i = 0; i < action_count; i++)
	{
		if (strcmp(actions[i].name, name) == 0)
		{
			LOG_ERROR("Stumbled onto a duplicate action: '%s'.", name);
			return false;
		}
	}

	InputAction action = {0};

	action.name = copy_string(name);

	if (!action.name)
	{
		LOG_ERROR("Failed to allocate memory for action '%s'.", name);
		return false;
	}

	char* token = values;

	while (token)
	{
		char* next = strchr(token, ',');

		if (next)
		{
			*next++ = '\0';
		}

		token = trim_whitespaces(token);

		InputBinding binding;

		if (!parse_binding(token, &binding))
		{
			LOG_ERROR("Invalid binding '%s' for action '%s'.", token, name);
			free_action(&action);
			return false;
		}

		InputBinding* bindings = realloc(action.bindings, sizeof(InputBinding) * (action.binding_count + 1));

		if (!bindings)
		{
			LOG_ERROR("Failed to allocate bindings for action '%s'.", name);
			free_action(&action);
			return false;
		}

		action.bindings = bindings;
		action.bindings[action.binding_count++] = binding;

		token = next;
	}

	if (action.binding_count == 0)
	{
		LOG_ERROR("Action '%s' has no bindings.", name);
		free_action(&action);
		return false;
	}

	InputAction* new_actions = realloc(actions, sizeof(InputAction) * (action_count + 1));

	if (!new_actions)
	{
		LOG_ERROR("Failed to allocate action registry.");
		free_action(&action);
		return false;
	}

	actions = new_actions;
	actions[action_count++] = action;

	return true;
}

static InputAction* find_action(const char* name)
{
	for (size_t i = 0; i < action_count; i++)
	{
		if (strcmp(actions[i].name, name) == 0)
		{
			return &actions[i];
		}
	}

	return NULL;
}

static bool parse_action_line(char* line, int line_number)
{
	char* separator = strchr(line, '=');

	if (!separator)
	{
		LOG_ERROR("Input config, line %d. Missing '=' separator.", line_number);
		return false;
	}

	*separator = '\0';

	char* name = trim_whitespaces(line);
	char* values = trim_whitespaces(separator + 1);

	if (!*name)
	{
		LOG_ERROR("Input config, line %d. Missing input action name.", line_number);
		return false;
	}

	if (!*values)
	{
		LOG_ERROR("Input config, line %d. Missing bindings for action '%s'.", line_number, name);
		return false;
	}

	if (!add_action(name, values))
	{
		LOG_ERROR("Input config, line %d. Failed to register action '%s'.", line_number, name);
		return false;
	}

	return true;
}

void input_init(const char* filepath)
{
	if (!actions)
	{
		LOG_INFO("INITIALIZING INPUTS, ATTEMPTING TO READ INPUT CONFIG FILE...");
	}
	else
	{
		input_teardown();
		// clang-format off
		LOG_WARNING("Re-initializing the input system. There isn't a good reason to do this, are you sure this is correct?");
		// clang format on
	}
	
	if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD))
	{
		LOG_ERROR("Failed to initialize SDL gamepad: %s", SDL_GetError());
	}

	char* file_contents = read_file(filepath);

	if (!file_contents)
	{
		LOG_ERROR("Failed to load input config file: %s", filepath);
		return;
	}

	char* line = file_contents;
	int line_number = 0;
	bool success = true;

	while (line)
	{
		line_number++;

		char* next = strchr(line, '\n');

		if (next)
		{
			*next++ = '\0';
		}

		line = trim_whitespaces(line);

		if (*line && *line != '#')
		{
			if (!parse_action_line(line, line_number))
			{
				success = false;
				break;
			}
		}

		line = next;
	}

	free(file_contents);

	if (!success)
	{
		LOG_ERROR("Failed to parse input config file: %s", filepath);
		input_teardown();
		return;
	}

	LOG_INFO("SUCCESSFULLY LOADED %d INPUT ACTIONS.", action_count);
}

void input_teardown(void)
{
	if (gamepad)
	{
		SDL_CloseGamepad(gamepad);
		gamepad = NULL;
	}

	SDL_QuitSubSystem(SDL_INIT_GAMEPAD);

	for (size_t i = 0; i < action_count; i++)
	{
		free(actions[i].name);
		free(actions[i].bindings);
	}

	free(actions);

	actions = NULL;
	action_count = 0;
}

void input_update_event(const SDL_Event* event)
{
	if (!event)
	{
		return;
	}

	if (event->type == SDL_EVENT_GAMEPAD_ADDED)
	{
		if (!gamepad)
		{
			gamepad = SDL_OpenGamepad(event->gdevice.which);
		}
	}
	else if (event->type == SDL_EVENT_GAMEPAD_REMOVED)
	{
		if (gamepad && SDL_GetGamepadID(gamepad) == event->gdevice.which)
		{
			SDL_CloseGamepad(gamepad);
			gamepad = NULL;
		}
	}
}

static float get_axis_value(SDL_GamepadAxis axis)
{
	if (!gamepad)
	{
		return 0.0f;
	}

	Sint16 value = SDL_GetGamepadAxis(gamepad, axis);

	if (axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)
	{
		if (value <= 0)
		{
			return 0.0f;
		}

		return (float)value / 32767.0f;
	}

	if (value < 0)
	{
		return (float)value / 32768.0f;
	}

	return (float)value / 32767.0f;
}

static float get_axis_value_deadzone(SDL_GamepadAxis axis)
{
	float value = get_axis_value(axis);

	if (value > -AXIS_DEADZONE && value < AXIS_DEADZONE)
	{
		return 0.0f;
	}

	return value;
}

static bool is_binding_down(const InputBinding* binding, const bool* keyboard, Uint32 mouse)
{
	switch (binding->type)
	{
		case INPUT_KEYBOARD:
			return keyboard && keyboard[binding->code.key];
		case INPUT_MOUSE:
			return (mouse & SDL_BUTTON_MASK(binding->code.mouse_button)) != 0;
		case INPUT_GAMEPAD_BUTTON:
			return gamepad && SDL_GetGamepadButton(gamepad, binding->code.gamepad_button);
		case INPUT_GAMEPAD_AXIS:
			return get_axis_value_deadzone(binding->code.gamepad_axis) != 0.0f;
	}

	return false;
}

void input_tick(void)
{
	const bool* keyboard = SDL_GetKeyboardState(NULL);
	Uint32 mouse = SDL_GetMouseState(NULL, NULL);

	for (size_t i = 0; i < action_count; i++)
	{
		InputAction* action = &actions[i];

		bool was_down = action->is_down;
		bool is_down = false;
		float axis = 0.0f;

		for (size_t j = 0; j < action->binding_count; j++)
		{
			InputBinding* binding = &action->bindings[j];
			bool binding_down = is_binding_down(binding, keyboard, mouse);

			if (binding_down)
			{
				is_down = true;
			}

			if (binding->type == INPUT_GAMEPAD_AXIS)
			{
				float binding_axis = get_axis_value_deadzone(binding->code.gamepad_axis);

				if (fabsf(binding_axis) > fabsf(axis))
				{
					axis = binding_axis;
				}
			}
			else if (binding_down && fabsf(axis) < 1.0f)
			{
				axis = 1.0f;
			}
		}

		action->is_down = is_down;
		action->is_pressed = is_down && !was_down;
		action->is_released = !is_down && was_down;
		action->axis = axis;
	}
}

bool input_is_down(const char* name)
{
	InputAction* action = find_action(name);
	return action && action->is_down;
}

bool input_is_just_pressed(const char* name)
{
	InputAction* action = find_action(name);
	return action && action->is_pressed;
}

bool input_is_just_released(const char* name)
{
	InputAction* action = find_action(name);
	return action && action->is_released;
}

float input_get_axis(const char* name)
{
	InputAction* action = find_action(name);
	return action ? action->axis : 0.0f;
}
