#include <own/enemy.h>
#include <own/bullet.h>
#include <own/glindex.h>
#include <GLFW/glfw3.h>
#include <own/random.h>
#include <own/player.h>
#include <own/drop.h>
namespace Enemy {
	float x[MAX_ENM] = {};
	float y[MAX_ENM] = {};
	float mv_t[MAX_ENM] = {};
	float p0x[MAX_ENM] = {};
	float p0y[MAX_ENM] = {};
	int mv[MAX_ENM] = {};
	int mv_left[MAX_ENM] = {};
	float sh_timer[MAX_ENM] = {};
	int hp[MAX_ENM] = {};
	int sprite[MAX_ENM] = {};
	uint8_t eid[MAX_ENM] = {};
	uint16_t enm_count=0;
	uint8_t next_eid=1;
	uint16_t drop[MAX_ENM] = {};

	static const GLfloat u_sprite[128]{
	0,	0.9375,0.09375,0.0625,
	0,	0.75,0.09375,0.0625,
	};

	bool isAlive(uint8_t i, uint8_t e) {
		return eid[i] == e && eid[i]!=0;
	}
	void getPos(float& rx, float& ry, int i) {
		rx = x[i];
		ry = y[i];
	}
	void findNearest(float px, float py, uint8_t& bh_tar, uint8_t& bh_eid) {
		uint16_t n_i = 0;
		uint16_t n_eid = 0;
		float n_d2 = 10;
		for (size_t i = 0; i < enm_count; i++)
		{
			float dx = x[i] - px;
			float dy = y[i] - py;
			float d2 = dx * dx + dy * dy;
			if (d2 < n_d2) {
				n_i = i;
				n_eid = eid[i];
				n_d2 = d2;
			}
		}
		bh_tar = n_i;
		bh_eid = n_eid;
	}

	void render() {
		glUniform4fv(SpriteRender::U_SPR, 32, (const GLfloat*)u_sprite);
		glBindTexture(GL_TEXTURE_2D, SpriteRender::TEX_ENM);

		int off = 16 * sizeof(GLfloat);
		int offSize = MAX_BULLET * sizeof(GLfloat);
		//pos x
		glBufferSubData(GL_ARRAY_BUFFER, off, enm_count * sizeof(GLfloat), x);
		//pos y
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, enm_count * sizeof(GLfloat), y);
		//dir
		off += offSize;
		GLuint uzero=0;
		glClearBufferSubData(GL_ARRAY_BUFFER, GL_R32UI, off + sizeof(GLuint), enm_count * sizeof(GLuint), GL_RED_INTEGER, GL_UNSIGNED_INT, &uzero);
		//sprite
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, enm_count * sizeof(GLint), sprite);
		//draw
		glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, enm_count);//IDK why (count+1) fails
	}
}
using namespace Enemy;
void new_enm() {
	x[enm_count] = getRandomRange(-1,1);
	y[enm_count] = getRandomRange(0, 1);
	p0x[enm_count] = x[enm_count];
	p0y[enm_count] = y[enm_count];
	mv[enm_count] = 0;
	mv_left[enm_count] = 2;
	mv_t[enm_count] = 0;
	sh_timer[enm_count] = 3;
	hp[enm_count] = 10;
	eid[enm_count]=next_eid++;
	drop[enm_count] = 0;
	static bool cur_sprite = false;
	cur_sprite = !cur_sprite;
	sprite[enm_count] = cur_sprite;
	if (next_eid == 0) next_eid = 1;
	enm_count++;
	
}

void del_enm(uint16_t i) {
	enm_count--;
	x[i] = x[enm_count];
	y[i] = y[enm_count];
	p0x[i] = p0x[enm_count];
	p0y[i] = p0y[enm_count];
	mv[i] = mv[enm_count];
	mv_left[i] = mv_left[enm_count];
	mv_t[i] = mv_t[enm_count];
	sh_timer[i] = sh_timer[enm_count];
	hp[i] = hp[enm_count];
	eid[i] = eid[enm_count];
	eid[enm_count] = 0;
	sprite[i] = sprite[enm_count];
	drop[i] = drop[enm_count];
}

void kill_enm(uint16_t i) {
	drop_items(x[i], y[i],0);
	del_enm(i);
}

float calc_bez(float t, float p[3]) {
	float c = 1 - t;
	return 0 * c * c * c + p[0] * c * c * t * 3.f + p[1] * c * t * t * 3.f + p[2] * t * t * t;
}
void enemyLoop() {
	static int frame = 4;
	frame--;
	if (frame==0) {
		if(enm_count<5) new_enm();
		frame = 4;
	}

	for (size_t i = 0; i < enm_count; )
	{	
		if (Player::collide(x[i], y[i], 0.3f, hp[i])) {
			kill_enm(i);
			continue;
		}
		//movement
		mv_t[i] += time_step / mv_path_t[mv[i]];
		if (mv_t[i]>=1) {
			mv_left[i]--;

			if (mv_left[i] < 0) {
				del_enm(i);
				continue;
			}

			p0x[i] += mv_path_x[mv[i]][2];
			p0y[i] += mv_path_y[mv[i]][2];
			mv[i]++;
			mv_t[i] -= 1;
		}

		x[i] = p0x[i] + calc_bez(mv_t[i], mv_path_x[mv[i]]);
		y[i] = p0y[i] + calc_bez(mv_t[i], mv_path_y[mv[i]]);

		if(frame==4)
		sprite[i] = (sprite[i] & 0xFFFF) | ((((sprite[i] >> 16) + 1) & 3) << 16);//index|offset

		sh_timer[i] --;
		if (sh_timer[i] <= 0) {
			sh_timer[i] = 31;
			new_etama(x[i], y[i]);
		}

		i++;
	}

	Enemy::render();
}
