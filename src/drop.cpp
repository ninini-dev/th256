#include <own/glindex.h>
#include <own/player.h>
namespace Drop {
	float x[MAX_DROP] = {};
	float y[MAX_DROP] = {};
	GLuint d[MAX_DROP] = {};
	float g[MAX_DROP] = {};
	float s[MAX_DROP] = {0};
	bool c[MAX_DROP] = {};
	int count = 0;

	static const GLfloat u_sprite[128]{
	6.0/8.0,.75,1.0 / 16.0,.25,
	0,	0.75,0.09375,0.0625,
	};

	void render() {
		glUniform4fv(SpriteRender::U_SPR, 32, (const GLfloat*)u_sprite);
		glBindTexture(GL_TEXTURE_2D, SpriteRender::TEX_DROP);

		int off = 16 * sizeof(GLfloat);
		int offSize = MAX_BULLET * sizeof(GLfloat);
		//pos x
		glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLfloat), x);
		//pos y
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLfloat), y);
		//dir
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLuint), d);
		//sprite
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, count * sizeof(GLint), s);
		//draw
		glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, count);//IDK why (count+1) fails
	}
}
using namespace Drop;
void new_drop(float px, float py) {
	x[count] = px;
	y[count] = py;
	g[count] = 1;
	d[count] = 0;
	s[count] = 0;
	c[count] = 0;
	count++;
}
void del_drop(int i) {
	count--;
	x[i] = x[count];
	y[i] = y[count];
	g[i] = g[count];
	d[i] = d[count];
	s[i] = s[count];
	c[i] = c[count];
}
#include <iostream>
int move_towards_player(int i, float speed)
{
	float dx = pl_x - x[i];
	float dy = pl_y - y[i];

	float angle = atan2f(dy, dx);

	float vx = cosf(angle) * speed;
	float vy = sinf(angle) * speed;

	x[i] += vx * time_step;
	y[i] += vy * time_step;

	dx = pl_x - x[i];
	dy = pl_y - y[i];

	return dx * dx + dy * dy < .05f*.05f;
}

void dropLoop() {
	//if (count < 1)new_drop(0,0.6);
	for (size_t i = 0; i < count; )
	{
		y[i] += time_step * g[i];
		float dx = x[i] - pl_x;
		float dy = y[i] - pl_y;
		if (dx*dx+dy*dy < .2f * .2f) {
			c[i] = true;
		}
		if (!c[i]) {
			if (y[i] < -1.1) {
				del_drop(i);
				continue;
			}
			if (g[i] > -2) {
				g[i] -= time_step * 1.5;
				if (d[i] < 255)
					d[i] += 9;
				else
					d[i] = 255;
			}
		}
		else
			if (move_towards_player(i, 2)) {
				del_drop(i);
				continue;
			}
		i++;
	}
	render();
}