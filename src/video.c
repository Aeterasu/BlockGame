#include "video.h"
#include "color.h"
#include "file.h"
#include "log.h"
#include "vector.h"

static SDL_Window* window = NULL;
static SDL_GLContext gl_context = NULL;

// clang-format off
static GLfloat quad_vertices[] = 
{
	// position, uv data
	// x, y, z, u, v
	-0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
	0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
	0.5f, 0.5f, 0.0f, 1.0f, 1.0f,
	-0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
};

static GLuint quad_indices[] =
{
	0, 1, 2,
	2, 3, 0
};

static const GLuint PER_VERTEX_DATA_COUNT = 5;
// clang-format on

static GLuint vao = 0;
static GLuint vbo = 0;
static GLuint ebo = 0;

static GLuint texture_atlas_sampler_id = 0;
static GLfloat atlas_width = 0.0f;
static GLfloat atlas_height = 0.0f;

static GLuint shader_program = 0;
static GLint texture_atlas_uniform = 0;

static GLint projection_uniform = -1;
static GLint model_uniform = -1;

static GLint atlas_size_uniform = -1;
static GLint texture_offset_uniform = -1;
static GLint sprite_size_uniform = -1;
static GLint tint_uniform = -1;

static DrawableItem2D drawables[MAX_DRAWABLE_ITEM_COUNT];
static uint16_t active_drawables = 0;
static int drawable_limit_warned = 0;

static Color clear_color = COLOR_BLACK_INIT;

void video_init(void)
{
	if (!SDL_InitSubSystem(SDL_INIT_VIDEO))
	{
		LOG_ERROR("Failed to initialize SDL video: %s", SDL_GetError());
	}

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);

	SDL_PropertiesID window_properties = SDL_CreateProperties();

	SDL_SetStringProperty(window_properties, SDL_PROP_WINDOW_CREATE_TITLE_STRING, "Game");
	SDL_SetBooleanProperty(window_properties, SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN, true);
	SDL_SetNumberProperty(window_properties, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, DEFAULT_WINDOW_WIDTH);
	SDL_SetNumberProperty(window_properties, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, DEFAULT_WINDOW_HEIGHT);
	SDL_SetNumberProperty(window_properties, SDL_PROP_WINDOW_CREATE_X_NUMBER, SDL_WINDOWPOS_CENTERED);
	SDL_SetNumberProperty(window_properties, SDL_PROP_WINDOW_CREATE_Y_NUMBER, SDL_WINDOWPOS_CENTERED);

	SDL_SetBooleanProperty(window_properties, SDL_PROP_WINDOW_CREATE_OPENGL_BOOLEAN, true);

	window = SDL_CreateWindowWithProperties(window_properties);

	SDL_DestroyProperties(window_properties);

	if (!window)
	{
		LOG_ERROR("Failed to create window: %s", SDL_GetError());
	}

	gl_context = SDL_GL_CreateContext(window);

	if (!gl_context)
	{
		LOG_ERROR("Failed to create GL context: %s", SDL_GetError());
	}

	SDL_GL_MakeCurrent(window, gl_context);
	SDL_GL_SetSwapInterval(1);

	if (!gladLoadGLES2((GLADloadfunc)SDL_GL_GetProcAddress))
	{
		LOG_ERROR("Failed to load GLES2 functions");
	}

	video_resize_viewport();

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// test quad

	shader_program = video_load_shader_program("asset/shader/2d.vert", "asset/shader/default.frag");
	glUseProgram(shader_program);

	texture_atlas_uniform = glGetUniformLocation(shader_program, "u_texture");

	projection_uniform = glGetUniformLocation(shader_program, "u_projection");
	model_uniform = glGetUniformLocation(shader_program, "u_model");

	atlas_size_uniform = glGetUniformLocation(shader_program, "u_atlas_size");
	texture_offset_uniform = glGetUniformLocation(shader_program, "u_texture_offset");
	sprite_size_uniform = glGetUniformLocation(shader_program, "u_sprite_size");
	tint_uniform = glGetUniformLocation(shader_program, "u_tint");

	glGenVertexArrays(1, &vao);
	glGenBuffers(1, &vbo);
	glGenBuffers(1, &ebo);

	glBindVertexArray(vao);

	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(quad_vertices), quad_vertices, GL_DYNAMIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(quad_indices), quad_indices, GL_DYNAMIC_DRAW);

	GLsizei stride = PER_VERTEX_DATA_COUNT * sizeof(GLfloat);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (const void*)0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (const void*)(3 * sizeof(GLfloat)));
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

	const char* vendor = (const char*)glGetString(GL_VENDOR);
	const char* renderer = (const char*)glGetString(GL_RENDERER);
	const char* version = (const char*)glGetString(GL_VERSION);

	LOG_INFO("VIDEO INITIALIZED: vendor=%s renderer=%s version=%s", vendor ? vendor : "unknown",
			 renderer ? renderer : "unknown", version ? version : "unknown");
}

void video_upload_texture_atlas(const char* path)
{
	SDL_Surface* loaded_surface = IMG_Load(path);

	if (!loaded_surface)
	{
		LOG_ERROR("Failed to load texture atlas: %s (%s)", path, SDL_GetError());
		return;
	}

	SDL_Surface* texture_atlas_surface = SDL_ConvertSurface(loaded_surface, SDL_PIXELFORMAT_RGBA32);

	if (!texture_atlas_surface)
	{
		LOG_ERROR("Failed to convert texture atlas: %s", SDL_GetError());
		SDL_DestroySurface(loaded_surface);
		return;
	}

	SDL_DestroySurface(loaded_surface);

	atlas_width = (GLfloat)texture_atlas_surface->w;
	atlas_height = (GLfloat)texture_atlas_surface->h;

	glGenTextures(1, &texture_atlas_sampler_id);
	glBindTexture(GL_TEXTURE_2D, texture_atlas_sampler_id);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture_atlas_surface->w, texture_atlas_surface->h, 0, GL_RGBA,
				 GL_UNSIGNED_BYTE, texture_atlas_surface->pixels);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glBindTexture(GL_TEXTURE_2D, texture_atlas_sampler_id);

	SDL_DestroySurface(texture_atlas_surface);
}

void video_update_event(const SDL_Event* event)
{
	if (!event)
	{
		return;
	}

	if (event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)
	{
		video_resize_viewport();
	}
}

void video_deinit(void)
{
	SDL_GL_DestroyContext(gl_context);
	SDL_DestroyWindow(window);

	SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

void video_resize_viewport(void)
{
	int32_t width = 0;
	int32_t height = 0;

	SDL_GetWindowSizeInPixels(window, &width, &height);
	glViewport(0, 0, width, height);
}

void video_clear_frame(void)
{
	glClearColor(clear_color.r, clear_color.g, clear_color.b, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	active_drawables = 0;
}

void video_render_frame(void)
{
	Mat3f projection = mat3f_orthographic(0.0, (float)DEFAULT_WINDOW_WIDTH, (float)DEFAULT_WINDOW_HEIGHT, 0.0f);

	glUseProgram(shader_program);
	glBindVertexArray(vao);

	glActiveTexture(GL_TEXTURE0);
	// TODO: dont rebind shit every frame
	glBindTexture(GL_TEXTURE_2D, texture_atlas_sampler_id);
	glUniform1i(texture_atlas_uniform, 0);
	glUniformMatrix3fv(projection_uniform, 1, GL_FALSE, projection.m);
	glUniform2f(atlas_size_uniform, atlas_width, atlas_height);

	for (uint16_t i = 0; i < active_drawables; i++)
	{
		glUniformMatrix3fv(model_uniform, 1, GL_FALSE, mat3f_get_from_transform_2d(drawables[i].transform).m);

		Vec2f offset = drawables[i].texture_atlas_rect.position;
		Vec2f size = drawables[i].texture_atlas_rect.size;
		Color tint = drawables[i].tint;

		glUniform2f(texture_offset_uniform, offset.x, offset.y);
		glUniform2f(sprite_size_uniform, size.x, size.y);
		glUniform4f(tint_uniform, tint.r, tint.g, tint.b, tint.a);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);
	}

	SDL_GL_SwapWindow(window);
}

GLuint video_compile_shader(const char* path, const GLenum type)
{
	char* source = read_file(path);

	if (!source)
	{
		LOG_ERROR("Failed to read shader: %s", path);
		return 0;
	}

	GLuint shader = glCreateShader(type);
	glShaderSource(shader, 1, (const GLchar**)&source, NULL);
	glCompileShader(shader);

	free(source);

	GLint success = GL_FALSE;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		GLint log_length = 0;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_length);

		char* log = malloc((size_t)log_length + 1);
		if (log)
		{
			glGetShaderInfoLog(shader, log_length, NULL, log);
			log[log_length] = '\0';
			LOG_ERROR("Shader compilation failed (%s): %s", path, log);
			free(log);
		}

		glDeleteShader(shader);
		return 0;
	}

	return shader;
}

GLuint video_load_shader_program(const char* vertex_path, const char* fragment_path)
{
	GLuint vertex = video_compile_shader(vertex_path, GL_VERTEX_SHADER);

	if (!vertex)
	{
		return 0;
	}

	GLuint fragment = video_compile_shader(fragment_path, GL_FRAGMENT_SHADER);

	if (!fragment)
	{
		glDeleteShader(vertex);
		return 0;
	}

	GLuint program = glCreateProgram();

	glAttachShader(program, vertex);
	glAttachShader(program, fragment);
	glLinkProgram(program);

	glDeleteShader(vertex);
	glDeleteShader(fragment);

	GLint success = GL_FALSE;
	glGetProgramiv(program, GL_LINK_STATUS, &success);

	if (!success)
	{
		GLint log_length = 0;
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &log_length);

		char* log = malloc((size_t)log_length + 1);

		if (log)
		{
			glGetProgramInfoLog(program, log_length, NULL, log);
			log[log_length] = '\0';
			LOG_ERROR("Shader linking failed: %s", log);
			free(log);
		}

		glDeleteProgram(program);
		return 0;
	}

	return program;
}

DrawableItem2D video_make_drawable_item_2d_tinted(const Vec2f position, const Vec2f scale, const Rect2f atlas_rect,
												  const Color tint)
{
	return (DrawableItem2D){
		.transform = {.size = scale, .position = position, .rotation = 0.0f},
		.texture_atlas_rect = atlas_rect,
		.tint = tint,
	};
}

DrawableItem2D video_make_drawable_item_2d(const Vec2f position, const Vec2f scale, const Rect2f atlas_rect)
{
	return video_make_drawable_item_2d_tinted(position, scale, atlas_rect, COLOR_WHITE);
}

void video_draw_item(const DrawableItem2D item)
{
	if (active_drawables >= MAX_DRAWABLE_ITEM_COUNT)
	{
		if (!drawable_limit_warned)
		{
			LOG_WARNING("Drawable limit exceeded: (%u)", MAX_DRAWABLE_ITEM_COUNT);
			drawable_limit_warned = 1;
		}

		return;
	}

	drawables[active_drawables] = item;

	active_drawables++;
}

void video_set_clear_color(Color color)
{
	if (color.a < 1.0f)
	{
		color.a = 1.0f;
	}

	clear_color = color;
}
