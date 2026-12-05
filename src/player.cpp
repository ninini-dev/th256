#include <own/player.h>
#include <own/enemy.h>
#include <own/glindex.h>
#include <GLFW/glfw3.h>
#include <own/input.h>
#include <iostream>
#include <own/nmath.h>
float pl_x = 0;
float pl_y = -0.9;
bool pl_keys[1024] = {};


namespace Player {

	int bf_count = 0;
	float bf_x[MAX_PL] = { 0 };
	float bf_y[MAX_PL] = { -0.9 };
	GLuint bf_dir[MAX_PL] = {0};
	GLuint bf_lt[MAX_PL] = {};
	uint8_t bh_tar[MAX_PL] = {};
	uint8_t bh_eid[MAX_PL] = {};
	float bh_s[MAX_PL] = {};

	int sprite[MAX_PL] = {};

	uint16_t bf_col_map[48 * 48][32] = {};
	uint8_t bf_col_size[48*48] = {};

	static const GLfloat u_sprite[128]{
		0,0.25,0.25,0.0625,
		0,0.8125,0.125,0.1875,
	};

	void render() {

		glUniform4fv(SpriteRender::U_SPR, 32, (const GLfloat*)u_sprite);
		glBindTexture(GL_TEXTURE_2D, SpriteRender::TEX_PL);

		int off = 16 * sizeof(GLfloat);
		int offSize = MAX_BULLET * sizeof(GLfloat);
		float one = 1, zero = 0, sub = -1;
		//pos x
		glBufferSubData(GL_ARRAY_BUFFER, off, (bf_count+1)* sizeof(GLfloat), bf_x);
		//pos y
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, (bf_count + 1)* sizeof(GLfloat), bf_y);
		//dir X
		off += offSize;
		//glBufferSubData(GL_ARRAY_BUFFER, off, sizeof(GLuint), &u0d);
		glBufferSubData(GL_ARRAY_BUFFER, off, (bf_count + 1) * sizeof(GLuint), bf_dir);
		//glClearBufferSubData(GL_ARRAY_BUFFER, GL_R32UI, off, (bf_count+1) * sizeof(GLuint), GL_RED_INTEGER, GL_UNSIGNED_INT, &u90d);
		//sprite
		off += offSize;
		GLint ione = 1, izero = 0;
		glBufferSubData(GL_ARRAY_BUFFER, off, sizeof(GLint), &ione);
		glClearBufferSubData(GL_ARRAY_BUFFER, GL_R32I, off + sizeof(GLint), bf_count * sizeof(GLint), GL_RED_INTEGER, GL_INT, &izero);

		//draw
		glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, bf_count + 1);
	}

	void new_ptama() {
		if (bf_count >= MAX_PL)return;
		bf_count++;
		bf_x[bf_count] = pl_x;
		bf_y[bf_count] = pl_y;
		bf_dir[bf_count] = 192;
		bf_lt[bf_count] = 30;
		bh_tar[bf_count] = 0;
		bh_eid[bf_count] = 0;
		bh_s[bf_count] = 1;
	}
	void del_ptama(uint16_t i) {
		bf_x[i] = bf_x[bf_count];
		bf_y[i] = bf_y[bf_count];
		bf_dir[i] = bf_dir[bf_count];
		bf_lt[i] = bf_lt[bf_count];
		bh_tar[i] = bh_tar[bf_count];
		bh_eid[i] = bh_eid[bf_count];
		bh_s[i] = bh_s[bf_count];
		bf_count--;
	}

	int collide(float x, float y, float r,int& hp) {

		int codeX = (int)((x + 1.5f) * 16.0f);
		int codeY = (int)((y + 1.5f) * 16.0f);
		int codePos = codeX + codeY * 48;
		static const int grid[9] = { -49, -48, -47, -1, 0, 1, 47, 48, 49 };

		for (size_t a = 0; a < 9; a++){
			int codePos2 = codePos + grid[a];
				
				for (size_t i = 0; i < bf_col_size[codePos2]; )
				{
					float dx = bf_x[bf_col_map[codePos2][i]] - x;
					float dy = bf_y[bf_col_map[codePos2][i]] - y;
					if (dx * dx + dy * dy <= r * r) {
						del_ptama(bf_col_map[codePos2][i]);
						bf_col_size[codePos2]--;
						bf_col_map[codePos2][i] = bf_col_map[codePos2][bf_col_size[codePos2]];
						hp--;
						if (hp == 0)return 1;
						continue;
					}
					i++;
				}
			}
		return 0;
	}
}
using namespace Player;

#include <iostream>
void playerLoop() {
	memset(bf_col_size, 0, sizeof(bf_col_size));
	float speed = time_step * 2;
	static int frame = 8;
	frame--;
	if (frame == 0) {
		frame = 2;
		if (Input::down(GLFW_KEY_Z)) {
			new_ptama();
		}   
	}

	for (size_t i = 1; i <= bf_count;)
	{
		//homing

		if (bf_lt[i] > 0) {
			bf_lt[i]--;


			if (!Enemy::isAlive(bh_tar[i], bh_eid[i]))
			{
				Enemy::findNearest(bf_x[i], bf_y[i], bh_tar[i], bh_eid[i]);
			}
			if (bh_eid[i] != 0) {
				float tx, ty;
				Enemy::getPos(tx, ty, bh_tar[i]);
				tx -= bf_x[i];
				ty -= bf_y[i];
				int targetDir = atan8(
					(int32_t)(tx * 10000),
					(int32_t)(-ty * 10000)
				);

				int diff = (int)targetDir - (int)bf_dir[i];

				if (diff > 127)  diff -= 256;
				if (diff < -128) diff += 256;

				
				int turn = abs(diff);
				if (turn >= 10)
				{
					float slower = bh_s[i] - 0.025f;
					bh_s[i] = 0.25f > slower ? 0.25f : slower;
				}
				else if (turn < 32)
				{
					float faster = bh_s[i] + 0.025f;
					bh_s[i] = 1.0f < faster ? 1.0f : faster;
				}

				targetDir = bf_dir[i] + diff * 0.08;

				if (targetDir >= 256)targetDir -= 256;
				if (targetDir < 0)targetDir += 256;

				bf_dir[i] = targetDir;
			}
		}
		else {
			bh_s[i] += .025;
		}

		//movement
		bf_x[i] += n_cos(bf_dir[i]) * bh_s[i] * time_step;
		bf_y[i] += n_sin(bf_dir[i]) * -bh_s[i] * time_step;

		//out of bounds
		if (bf_x[i] > 1 || bf_y[i] > 1 || bf_x[i] < -1 || bf_y[i] < -1) {
			del_ptama(i);
			continue;
		}

		//collision
		int codeX = (int)((bf_x[i] + 1.5f) * 16.0f);
		int codeY = (int)((bf_y[i] + 1.5f) * 16.0f);
		int codePos = codeX + codeY * 48;

		if (bf_col_size[codePos] < 32) {
			bf_col_map[codePos][bf_col_size[codePos]] = i;
			bf_col_size[codePos]++;
		}

		i++;
	}

	//MOVEMENT
	pl_x += (Input::down(GLFW_KEY_RIGHT) - Input::down(GLFW_KEY_LEFT)) * speed;
	pl_y += (Input::down(GLFW_KEY_UP) - Input::down(GLFW_KEY_DOWN)) * speed;
	bf_x[0] = pl_x;
	bf_y[0] = pl_y;

	//RENDER
	Player::render();
}