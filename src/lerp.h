#pragma once

#include <math.h>

#define LERP_PI 3.14f

static inline float lerp_float(float a, float b, float t)
{
	return a + (b - a) * t;
}

static inline float lerp_float_angle(float a, float b, float t)
{
	float delta = fmodf(b - a + LERP_PI, 2.0f * LERP_PI);

	if (delta < 0.0f)
	{
		delta += 2.0f * LERP_PI;
	}
	delta -= LERP_PI;

	return a + delta * t;
}

// https://easings.net/

static inline float lerp_ease_in_sine(float a, float b, float t)
{
	return a + (b - a) * (1.0f - cosf((t * LERP_PI) / 2.0f));
}

static inline float lerp_ease_out_sine(float a, float b, float t)
{
	return a + (b - a) * sinf((t * LERP_PI) / 2.0f);
}

static inline float lerp_ease_in_out_sine(float a, float b, float t)
{
	return a + (b - a) * (-(cosf(LERP_PI * t) - 1.0f) / 2.0f);
}

static inline float lerp_ease_in_quad(float a, float b, float t)
{
	return a + (b - a) * (t * t);
}

static inline float lerp_ease_out_quad(float a, float b, float t)
{
	return a + (b - a) * (1.0f - (1.0f - t) * (1.0f - t));
}

static inline float lerp_ease_in_out_quad(float a, float b, float t)
{
	if (t < 0.5f)
	{
		return a + (b - a) * (2.0f * t * t);
	}

	float f = -2.0f * t + 2.0f;
	return a + (b - a) * (1.0f - (f * f) / 2.0f);
}

static inline float lerp_ease_in_cubic(float a, float b, float t)
{
	return a + (b - a) * (t * t * t);
}

static inline float lerp_ease_out_cubic(float a, float b, float t)
{
	float f = 1.0f - t;
	return a + (b - a) * (1.0f - f * f * f);
}

static inline float lerp_ease_in_out_cubic(float a, float b, float t)
{
	if (t < 0.5f)
	{
		return a + (b - a) * (4.0f * t * t * t);
	}

	float f = -2.0f * t + 2.0f;
	return a + (b - a) * (1.0f - (f * f * f) / 2.0f);
}

static inline float lerp_ease_in_quart(float a, float b, float t)
{
	return a + (b - a) * (t * t * t * t);
}

static inline float lerp_ease_out_quart(float a, float b, float t)
{
	float f = 1.0f - t;
	return a + (b - a) * (1.0f - f * f * f * f);
}

static inline float lerp_ease_in_out_quart(float a, float b, float t)
{
	if (t < 0.5f)
	{
		return a + (b - a) * (8.0f * t * t * t * t);
	}

	float f = -2.0f * t + 2.0f;
	return a + (b - a) * (1.0f - (f * f * f * f) / 2.0f);
}

static inline float lerp_ease_in_quint(float a, float b, float t)
{
	return a + (b - a) * (t * t * t * t * t);
}

static inline float lerp_ease_out_quint(float a, float b, float t)
{
	float f = 1.0f - t;
	return a + (b - a) * (1.0f - f * f * f * f * f);
}

static inline float lerp_ease_in_out_quint(float a, float b, float t)
{
	if (t < 0.5f)
	{
		return a + (b - a) * (16.0f * t * t * t * t * t);
	}

	float f = -2.0f * t + 2.0f;
	return a + (b - a) * (1.0f - (f * f * f * f * f) / 2.0f);
}

static inline float lerp_ease_in_expo(float a, float b, float t)
{
	if (t == 0.0f)
	{
		return a;
	}

	return a + (b - a) * powf(2.0f, 10.0f * t - 10.0f);
}

static inline float lerp_ease_out_expo(float a, float b, float t)
{
	if (t == 1.0f)
	{
		return b;
	}

	return a + (b - a) * (1.0f - powf(2.0f, -10.0f * t));
}

static inline float lerp_ease_in_out_expo(float a, float b, float t)
{
	if (t == 0.0f)
	{
		return a;
	}
	if (t == 1.0f)
	{
		return b;
	}

	if (t < 0.5f)
	{
		return a + (b - a) * (powf(2.0f, 20.0f * t - 10.0f) / 2.0f);
	}

	return a + (b - a) * ((2.0f - powf(2.0f, -20.0f * t + 10.0f)) / 2.0f);
}

static inline float lerp_ease_in_circ(float a, float b, float t)
{
	return a + (b - a) * (1.0f - sqrtf(1.0f - t * t));
}

static inline float lerp_ease_out_circ(float a, float b, float t)
{
	float f = t - 1.0f;
	return a + (b - a) * sqrtf(1.0f - f * f);
}

static inline float lerp_ease_in_out_circ(float a, float b, float t)
{
	if (t < 0.5f)
	{
		float f = 2.0f * t;
		return a + (b - a) * ((1.0f - sqrtf(1.0f - f * f)) / 2.0f);
	}

	float f = -2.0f * t + 2.0f;
	return a + (b - a) * ((sqrtf(1.0f - f * f) + 1.0f) / 2.0f);
}

static inline float lerp_ease_in_back(float a, float b, float t)
{
	const float c1 = 1.70158f;
	const float c3 = c1 + 1.0f;

	return a + (b - a) * (c3 * t * t * t - c1 * t * t);
}

static inline float lerp_ease_out_back(float a, float b, float t)
{
	const float c1 = 1.70158f;
	const float c3 = c1 + 1.0f;
	float f = t - 1.0f;

	return a + (b - a) * (1.0f + c3 * f * f * f + c1 * f * f);
}

static inline float lerp_ease_in_out_back(float a, float b, float t)
{
	const float c1 = 1.70158f;
	const float c2 = c1 * 1.525f;

	if (t < 0.5f)
	{
		float f = 2.0f * t;
		return a + (b - a) * ((f * f * ((c2 + 1.0f) * f - c2)) / 2.0f);
	}

	float f = 2.0f * t - 2.0f;
	return a + (b - a) * ((f * f * ((c2 + 1.0f) * f + c2) + 2.0f) / 2.0f);
}

static inline float lerp_ease_in_elastic(float a, float b, float t)
{
	const float c4 = (2.0f * LERP_PI) / 3.0f;

	if (t == 0.0f)
	{
		return a;
	}
	if (t == 1.0f)
	{
		return b;
	}

	return a + (b - a) * (-powf(2.0f, 10.0f * t - 10.0f) * sinf((t * 10.0f - 10.75f) * c4));
}

static inline float lerp_ease_out_elastic(float a, float b, float t)
{
	const float c4 = (2.0f * LERP_PI) / 3.0f;

	if (t == 0.0f)
	{
		return a;
	}
	if (t == 1.0f)
	{
		return b;
	}

	return a + (b - a) * (powf(2.0f, -10.0f * t) * sinf((t * 10.0f - 0.75f) * c4) + 1.0f);
}

static inline float lerp_ease_in_out_elastic(float a, float b, float t)
{
	const float c5 = (2.0f * LERP_PI) / 4.5f;

	if (t == 0.0f)
	{
		return a;
	}
	if (t == 1.0f)
	{
		return b;
	}

	if (t < 0.5f)
	{
		return a + (b - a) * (-(powf(2.0f, 20.0f * t - 10.0f) * sinf((20.0f * t - 11.125f) * c5)) / 2.0f);
	}

	return a + (b - a) * ((powf(2.0f, -20.0f * t + 10.0f) * sinf((20.0f * t - 11.125f) * c5)) / 2.0f + 1.0f);
}

static inline float lerp_ease_out_bounce(float a, float b, float t)
{
	const float n1 = 7.5625f;
	const float d1 = 2.75f;

	if (t < 1.0f / d1)
	{
		return a + (b - a) * (n1 * t * t);
	}
	if (t < 2.0f / d1)
	{
		t -= 1.5f / d1;
		return a + (b - a) * (n1 * t * t + 0.75f);
	}
	if (t < 2.5f / d1)
	{
		t -= 2.25f / d1;
		return a + (b - a) * (n1 * t * t + 0.9375f);
	}

	t -= 2.625f / d1;
	return a + (b - a) * (n1 * t * t + 0.984375f);
}

static inline float lerp_ease_in_bounce(float a, float b, float t)
{
	return a + (b - a) * (1.0f - lerp_ease_out_bounce(0.0f, 1.0f, 1.0f - t));
}

static inline float lerp_ease_in_out_bounce(float a, float b, float t)
{
	if (t < 0.5f)
	{
		return a + (b - a) * ((1.0f - lerp_ease_out_bounce(0.0f, 1.0f, 1.0f - 2.0f * t)) / 2.0f);
	}

	return a + (b - a) * ((1.0f + lerp_ease_out_bounce(0.0f, 1.0f, 2.0f * t - 1.0f)) / 2.0f);
}
