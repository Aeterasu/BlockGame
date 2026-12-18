#version 300 es
precision mediump float;

in vec2 v_uv;
in vec4 v_color;
out vec4 out_color;

uniform float u_time;

vec3 pico(int i)
{
	switch (i)
	{
		case 0: 
			return vec3(0.0, 0.0, 0.0) / 255.0;
		case 1:
			return vec3(29.0, 43.0, 83.0) / 255.0;
		case 2:
			return vec3(126.0, 37.0, 83.0) / 255.0;
		case 3:
			return vec3(0.0, 135.0, 81.0) / 255.0;
		case 4:
			return vec3(171.0, 82.0, 54.0) / 255.0;
		case 5:
			return vec3(95.0, 87.0, 79.0) / 255.0;
		case 6:
			return vec3(194.0, 195.0, 199.0) / 255.0;
		case 7:
			return vec3(255.0, 241.0, 232.0) / 255.0;
		case 8:
			return vec3(255.0, 0.0, 77.0) / 255.0;
		case 9:
			return vec3(255.0, 163.0, 0.0) / 255.0;
		case 10:
			return vec3(255.0, 236.0, 39.0) / 255.0;
		case 11:
			return vec3(0.0, 228.0, 54.0) / 255.0;
		case 12:
			return vec3(41.0, 173.0, 255.0) / 255.0;
		case 13:
			return vec3(131.0, 118.0, 156.0) / 255.0;
		case 14:
			return vec3(255.0, 119.0, 168.0) / 255.0;
		default: 
			return vec3(255.0, 204.0, 170.0) / 255.0;
	}
}

void main()
{ 
    int idx = int(mod(floor(u_time), 16.0));

    int next_idx = (idx + 1) % 16;

    out_color = vec4(mix(pico(idx), pico(next_idx), fract(u_time)), 1.0);
}
