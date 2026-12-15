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

static inline float lerp_ease_in_sine(float t)
{
	return 1.0f - cosf((t * LERP_PI) / 2.0f);
}

static inline float lerp_ease_out_sine(float t)
{
	return sinf((t * LERP_PI) / 2.0f);
}

static inline float lerp_ease_in_out_sine(float t)
{
	return -(cosf(LERP_PI * t) - 1.0f) / 2.0f;
}

static inline float lerp_ease_in_quad(float t)
{
	return t * t;
}

static inline float lerp_ease_out_quad(float t)
{
	return 1.0f - (1.0f - t) * (1.0f - t);
}

static inline float lerp_ease_in_out_quad(float t)
{
	if (t < 0.5f)
	{
		return 2.0f * t * t;
	}

	float f = -2.0f * t + 2.0f;
	return 1.0f - (f * f) / 2.0f;
}

static inline float lerp_ease_in_cubic(float t)
{
	return t * t * t;
}

static inline float lerp_ease_out_cubic(float t)
{
	float f = 1.0f - t;
	return 1.0f - f * f * f;
}

static inline float lerp_ease_in_out_cubic(float t)
{
	if (t < 0.5f)
	{
		return 4.0f * t * t * t;
	}

	float f = -2.0f * t + 2.0f;
	return 1.0f - (f * f * f) / 2.0f;
}

static inline float lerp_ease_in_quart(float t)
{
	return t * t * t * t;
}

static inline float lerp_ease_out_quart(float t)
{
	float f = 1.0f - t;
	return 1.0f - f * f * f * f;
}

static inline float lerp_ease_in_out_quart(float t)
{
	if (t < 0.5f)
	{
		return 8.0f * t * t * t * t;
	}

	float f = -2.0f * t + 2.0f;
	return 1.0f - (f * f * f * f) / 2.0f;
}

static inline float lerp_ease_in_quint(float t)
{
	return t * t * t * t * t;
}

static inline float lerp_ease_out_quint(float t)
{
	float f = 1.0f - t;
	return 1.0f - f * f * f * f * f;
}

static inline float lerp_ease_in_out_quint(float t)
{
	if (t < 0.5f)
	{
		return 16.0f * t * t * t * t * t;
	}

	float f = -2.0f * t + 2.0f;
	return 1.0f - (f * f * f * f * f) / 2.0f;
}

static inline float lerp_ease_in_expo(float t)
{
	if (t == 0.0f)
	{
		return 0.0f;
	}

	return powf(2.0f, 10.0f * t - 10.0f);
}

static inline float lerp_ease_out_expo(float t)
{
	if (t == 1.0f)
	{
		return 1.0f;
	}

	return 1.0f - powf(2.0f, -10.0f * t);
}

static inline float lerp_ease_in_out_expo(float t)
{
	if (t == 0.0f)
	{
		return 0.0f;
	}
	if (t == 1.0f)
	{
		return 1.0f;
	}

	if (t < 0.5f)
	{
		return powf(2.0f, 20.0f * t - 10.0f) / 2.0f;
	}

	return (2.0f - powf(2.0f, -20.0f * t + 10.0f)) / 2.0f;
}

static inline float lerp_ease_in_circ(float t)
{
	return 1.0f - sqrtf(1.0f - t * t);
}

static inline float lerp_ease_out_circ(float t)
{
	float f = t - 1.0f;
	return sqrtf(1.0f - f * f);
}

static inline float lerp_ease_in_out_circ(float t)
{
	if (t < 0.5f)
	{
		float f = 2.0f * t;
		return (1.0f - sqrtf(1.0f - f * f)) / 2.0f;
	}

	float f = -2.0f * t + 2.0f;
	return (sqrtf(1.0f - f * f) + 1.0f) / 2.0f;
}

static inline float lerp_ease_in_back(float t)
{
	const float c1 = 1.70158f;
	const float c3 = c1 + 1.0f;

	return c3 * t * t * t - c1 * t * t;
}

static inline float lerp_ease_out_back(float t)
{
	const float c1 = 1.70158f;
	const float c3 = c1 + 1.0f;
	float f = t - 1.0f;

	return 1.0f + c3 * f * f * f + c1 * f * f;
}

static inline float lerp_ease_in_out_back(float t)
{
	const float c1 = 1.70158f;
	const float c2 = c1 * 1.525f;

	if (t < 0.5f)
	{
		float f = 2.0f * t;
		return (f * f * ((c2 + 1.0f) * f - c2)) / 2.0f;
	}

	float f = 2.0f * t - 2.0f;
	return (f * f * ((c2 + 1.0f) * f + c2) + 2.0f) / 2.0f;
}

static inline float lerp_ease_in_elastic(float t)
{
	const float c4 = (2.0f * LERP_PI) / 3.0f;

	if (t == 0.0f)
	{
		return 0.0f;
	}
	if (t == 1.0f)
	{
		return 1.0f;
	}

	return -powf(2.0f, 10.0f * t - 10.0f) * sinf((t * 10.0f - 10.75f) * c4);
}

static inline float lerp_ease_out_elastic(float t)
{
	const float c4 = (2.0f * LERP_PI) / 3.0f;

	if (t == 0.0f)
	{
		return 0.0f;
	}
	if (t == 1.0f)
	{
		return 1.0f;
	}

	return powf(2.0f, -10.0f * t) * sinf((t * 10.0f - 0.75f) * c4) + 1.0f;
}

static inline float lerp_ease_in_out_elastic(float t)
{
	const float c5 = (2.0f * LERP_PI) / 4.5f;

	if (t == 0.0f)
	{
		return 0.0f;
	}
	if (t == 1.0f)
	{
		return 1.0f;
	}

	if (t < 0.5f)
	{
		return -(powf(2.0f, 20.0f * t - 10.0f) * sinf((20.0f * t - 11.125f) * c5)) / 2.0f;
	}

	return (powf(2.0f, -20.0f * t + 10.0f) * sinf((20.0f * t - 11.125f) * c5)) / 2.0f + 1.0f;
}

static inline float lerp_ease_out_bounce(float t)
{
	const float n1 = 7.5625f;
	const float d1 = 2.75f;

	if (t < 1.0f / d1)
	{
		return n1 * t * t;
	}
	if (t < 2.0f / d1)
	{
		t -= 1.5f / d1;
		return n1 * t * t + 0.75f;
	}
	if (t < 2.5f / d1)
	{
		t -= 2.25f / d1;
		return n1 * t * t + 0.9375f;
	}

	t -= 2.625f / d1;
	return n1 * t * t + 0.984375f;
}

static inline float lerp_ease_in_bounce(float t)
{
	return 1.0f - lerp_ease_out_bounce(1.0f - t);
}

static inline float lerp_ease_in_out_bounce(float t)
{
	if (t < 0.5f)
	{
		return (1.0f - lerp_ease_out_bounce(1.0f - 2.0f * t)) / 2.0f;
	}

	return (1.0f + lerp_ease_out_bounce(2.0f * t - 1.0f)) / 2.0f;
}
