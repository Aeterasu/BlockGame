#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <glad/gles2.h>

#include "color.h"
#include "vector.h"

#define DEFAULT_WINDOW_WIDTH 480u
#define DEFAULT_WINDOW_HEIGHT 270u

typedef struct
{
	Transform2D transform;
	Rect2f texture_atlas_rect;
	Color tint;
} DrawableItem2D;

void video_init(void);
void video_deinit(void);

void video_configure(void);

void video_update_event(const SDL_Event* event);

void video_resize_viewport(void);

void video_clear_frame(void);
void video_render_frame(void);

GLuint video_compile_shader(const char* path, const GLenum type);
GLuint video_load_shader_program(const char* vertex_path, const char* fragment_path);

void video_upload_texture_atlas(const char* path);

DrawableItem2D video_make_drawable_item_2d(Vec2f position, Vec2f scale);

// this will probably have some sort of atlas handle argument later
void video_draw_sprite(const DrawableItem2D* item);

void video_set_shader(GLuint shader_handle);
void video_draw_item(const DrawableItem2D* item);

void video_set_clear_color(Color color);
