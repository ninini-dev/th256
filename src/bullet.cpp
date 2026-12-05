#include <own/bullet.h>
#include <own/glindex.h>
#include <GLFW/glfw3.h>

namespace Bullet {
	float bt_x[MAX_BULLET] = {};
	float bt_y[MAX_BULLET] = {};
	uint16_t bt_count;

	static const GLfloat u_sprite[128]{
		0,	0.9375	,0.0625	,0.0625,
		0,	0.875	,0.0625	,0.0625,
		0,	0.8125	,0.0625	,0.0625,
		0,	0.75	,0.0625	,0.0625,
		0,	0.6875	,0.0625	,0.0625,
		0,	0.625	,0.0625	,0.0625,
		0,	0.5625	,0.0625	,0.0625,
		0,	0.5		,0.0625	,0.0625,
		0,	0.4375	,0.0625	,0.0625,
		0,	0.375	,0.0625	,0.0625,
		0,	0.3125	,0.0625	,0.0625,
		0,	0.25	,0.0625	,0.0625,
		0,	0.1875	,0.0625	,0.0625,
		0,	0.125	,0.0625	,0.0625,
		0,	0.0625	,0.0625	,0.0625,
		0,	0		,0.0625	,0.0625,
	};

	void render() {
		glUniform4fv(SpriteRender::U_SPR, 32, (const GLfloat*)u_sprite);
		glBindTexture(GL_TEXTURE_2D, SpriteRender::TEX_ETAMA);

		int off = 16 * sizeof(GLfloat);
		int size = (bt_count) * sizeof(GLfloat);
		int offSize = MAX_BULLET * sizeof(GLfloat);
		float one = 1, zero = 0, sub = -1;
		//pos x
		glBufferSubData(GL_ARRAY_BUFFER, off, size + sizeof(GLfloat), bt_x);
		//pos y
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, size + sizeof(GLfloat), bt_y);
		//dir X
		off += offSize;
		glClearBufferSubData(GL_ARRAY_BUFFER, GL_R32F, off + sizeof(GLfloat), size, GL_RED, GL_FLOAT, &zero);
		//dir Y
		off += offSize;
		glClearBufferSubData(GL_ARRAY_BUFFER, GL_R32F, off + sizeof(GLfloat), size, GL_RED, GL_FLOAT, &one);
		//sprite
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, sizeof(GLint), &one);
		//draw
		glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, bt_count);//IDK why (count+1) fails
	}
}
using namespace Bullet;
void new_etama(float x, float y) {
	if (bt_count == MAX_BULLET) return;
	bt_x[bt_count] = x;
	bt_y[bt_count] = y;
	bt_count++;
}
void del_etama(uint16_t i) {
	bt_x[i] = bt_x[bt_count - 1];
	bt_y[i] = bt_y[bt_count - 1];
	bt_count--;
}
void bulletLoop() {
	for (size_t i = 0; i < bt_count; )
	{
		bt_y[i]+=time_step*2;

		if (bt_x[i] > 1 || bt_y[i] > 1 || bt_x[i] < -1 || bt_y[i] < -1) {
			del_etama(i);
			continue;
		}
		i++;
	}

	Bullet::render();
}
