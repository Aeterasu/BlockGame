#include <math.h>

#include "lerp.h"
#include "vector.h"

Vec2f vec2f_make(const float x, const float y)
{
	return (Vec2f){x, y};
}

Vec2f vec2f_add(Vec2f a, Vec2f b)
{
	return (Vec2f){a.x + b.x, a.y + b.y};
}

Vec2f vec2f_sub(Vec2f a, Vec2f b)
{
	return (Vec2f){a.x - b.x, a.y - b.y};
}

Vec2f vec2f_mul(Vec2f a, Vec2f b)
{
	return (Vec2f){a.x * b.x, a.y * b.y};
}

Vec2f vec2f_div(Vec2f a, Vec2f b)
{
	return (Vec2f){a.x / b.x, a.y / b.y};
}

float vec2f_length_squared(Vec2f v)
{
	return v.x * v.x + v.y * v.y;
}

float vec2f_length(Vec2f v)
{
	return sqrtf(vec2f_length_squared(v));
}

Vec2f vec2f_scale(Vec2f v, float s)
{
	return (Vec2f){v.x * s, v.y * s};
}

Vec2f vec2f_normalize(Vec2f v)
{
	float len = vec2f_length(v);

	if (len == 0.0f)
	{
		return (Vec2f){0.0f, 0.0f};
	}

	return vec2f_scale(v, 1.0f / len);
}

Vec2f vec2f_lerp(Vec2f a, Vec2f b, float t)
{
	return (Vec2f){lerp_float(a.x, b.x, t), lerp_float(a.y, b.y, t)};
}

Rect2f rect2f_make(const float width, const float height, const float x, const float y)
{
	return (Rect2f){(Vec2f){width, height}, (Vec2f){x, y}};
}

Vec2i vec2i_add(Vec2i a, Vec2i b)
{
	return (Vec2i){a.x + b.x, a.y + b.y};
}
Vec2i vec2i_sub(Vec2i a, Vec2i b)
{
	return (Vec2i){a.x - b.x, a.y - b.y};
}
Vec2i vec2i_mul(Vec2i a, Vec2i b)
{
	return (Vec2i){a.x * b.x, a.y * b.y};
}
Vec2i vec2i_div(Vec2i a, Vec2i b)
{
	return (Vec2i){a.x / b.x, a.y / b.y};
}

Mat3f mat3f_identity(void)
{
	// clang-format off
	return (Mat3f)
	{{
		1, 0, 0,
		0, 1, 0,
		0, 0, 1
	}};
	// clang-format on
}

// TODO: this is mildly ugly. can avoid a copy?
Mat3f mat3f_multiply(const Mat3f a, const Mat3f b)
{
	Mat3f result = {0};

	for (int col = 0; col < 3; col++)
	{
		for (int row = 0; row < 3; row++)
		{
			for (int k = 0; k < 3; k++)
			{
				result.m[col * 3 + row] += a.m[k * 3 + row] * b.m[col * 3 + k];
			}
		}
	}

	return result;
}

Mat3f mat3f_translate(const float x, const float y)
{
	// clang-format off
	return (Mat3f)
	{{
		1, 0, 0,
		0, 1, 0,
		x, y, 1
	}};
	// clang-format on
}

Mat3f mat3f_rotate(const float angle)
{
	float c = cosf(angle);
	float s = sinf(angle);

	// clang-format off
	
	return (Mat3f)
	{{
		c, s, 0,
		-s, c, 0,
		0, 0, 1
	}};

	// clang-format on
}

Mat3f mat3f_scale(const float x, const float y)
{
	// clang-format off
	return (Mat3f)
	{{
		x, 0, 0,
		0, y, 0,
		0, 0, 1
	}};
	// clang-format on
}

Mat3f mat3f_orthographic(const float left, const float right, const float bottom, const float top)
{
	// clang-format off
	Mat3f result = 
	{{
		2.0f / (right - left), 0, 0,
		0, 2.0f / (top - bottom), 0,
		-(right + left) / (right - left),
		-(top + bottom) / (top - bottom), 
		1
	}};
	// clang-format on

	return result;
}

Mat3f mat3f_get_from_transform_2d(const Transform2D transform)
{
	Mat3f t = mat3f_translate(transform.position.x, transform.position.y);
	Mat3f r = mat3f_rotate(transform.rotation);
	Mat3f s = mat3f_scale(transform.size.x, transform.size.y);

	return mat3f_multiply(t, mat3f_multiply(r, s));
}
