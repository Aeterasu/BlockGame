#pragma once

#include "stdint.h"

typedef struct
{
	float x, y;
} Vec2f;

Vec2f vec2f_make(float x, float y);
Vec2f vec2f_add(Vec2f a, Vec2f b);
Vec2f vec2f_sub(Vec2f a, Vec2f b);
Vec2f vec2f_mul(Vec2f a, Vec2f b);
Vec2f vec2f_div(Vec2f a, Vec2f b);
float vec2f_length_squared(Vec2f v);
float vec2f_length(Vec2f v);
Vec2f vec2f_scale(Vec2f v, float s);
Vec2f vec2f_normalize(Vec2f v);
Vec2f vec2f_lerp(Vec2f a, Vec2f b, float t);

typedef struct
{
	int32_t x, y;
} Vec2i;

Vec2i vec2i_add(Vec2i a, Vec2i b);
Vec2i vec2i_sub(Vec2i a, Vec2i b);
Vec2i vec2i_mul(Vec2i a, Vec2i b);
Vec2i vec2i_div(Vec2i a, Vec2i b);

typedef struct
{
	Vec2f size;
	Vec2f position;
} Rect2f;

Rect2f rect2f_make(float width, float height, float x, float y);

typedef struct
{
	Vec2f size;
	Vec2f position;
	float rotation;
} Transform2D;

typedef struct
{
	float m[9];
} Mat3f;

Mat3f mat3f_identity(void);
Mat3f mat3f_multiply(Mat3f a, Mat3f b);
Mat3f mat3f_translate(float x, float y);
Mat3f mat3f_rotate(float angle); // in radians, obviously.
Mat3f mat3f_scale(float x, float y);
Mat3f mat3f_orthographic(float left, float right, float bottom, float top);

Mat3f mat3f_get_from_transform_2d(Transform2D transform);
