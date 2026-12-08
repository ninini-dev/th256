#include <own/player.h>
#include <own/enemy.h>
#include <own/glindex.h>
#include <GLFW/glfw3.h>
#include <own/input.h>
#include <iostream>
#include <own/nmath.h>
#include <own/drop.h>
float pl_x = 0;
float pl_y = -0.9;
bool pl_keys[1024] = {};


namespace Player {

	int b_count = 0;
	float b_x[MAX_PL] = { 0 };
	float b_y[MAX_PL] = { -0.9 };
	GLuint bh_dir[MAX_PL] = {0};
	GLuint bh_lt[MAX_PL] = {};
	uint8_t bh_tar[MAX_PL] = {};
	uint8_t bh_eid[MAX_PL] = {};
	float bh_s[MAX_PL] = {};

	int sprite[MAX_PL] = {2};

	uint16_t bf_col_map[48 * 48][32] = {};
	uint8_t bf_col_size[48*48] = {};

	static const GLfloat u_sprite[128]{
		0,0.25,0.25,0.0625,
		0,0.25 + 0.0625,0.0625,0.0625,
		0,0.8125,0.125,0.1875,

	};

	void render() {

		glUniform4fv(SpriteRender::U_SPR, 32, (const GLfloat*)u_sprite);
		glBindTexture(GL_TEXTURE_2D, SpriteRender::TEX_PL);

		int off = 16 * sizeof(GLfloat);
		int offSize = MAX_BULLET * sizeof(GLfloat);
		float one = 1, zero = 0, sub = -1;
		//pos x
		glBufferSubData(GL_ARRAY_BUFFER, off, (b_count+1)* sizeof(GLfloat), b_x);
		//pos y
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, (b_count + 1)* sizeof(GLfloat), b_y);
		//dir X
		off += offSize;
		//glBufferSubData(GL_ARRAY_BUFFER, off, sizeof(GLuint), &u0d);
		glBufferSubData(GL_ARRAY_BUFFER, off, (b_count + 1) * sizeof(GLuint), bh_dir);
		//glClearBufferSubData(GL_ARRAY_BUFFER, GL_R32UI, off, (bf_count+1) * sizeof(GLuint), GL_RED_INTEGER, GL_UNSIGNED_INT, &u90d);
		//sprite
		off += offSize;
		glBufferSubData(GL_ARRAY_BUFFER, off, (b_count + 1) * sizeof(GLint), sprite);

		//draw
		glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, b_count + 1);
	}

	void new_ptama(bool isHom) {
		if (b_count >= MAX_PL)return;
		b_count++;
		b_x[b_count] = pl_x;
		b_y[b_count] = pl_y;
		bh_dir[b_count] = 192;
		bh_lt[b_count] = 60;
		bh_tar[b_count] = 0;
		bh_eid[b_count] = 0;
		bh_s[b_count] = 2;
		sprite[b_count] = isHom;
	}
	void del_ptama(uint16_t i) {
		b_x[i] = b_x[b_count];
		b_y[i] = b_y[b_count];
		bh_dir[i] = bh_dir[b_count];
		bh_lt[i] = bh_lt[b_count];
		bh_tar[i] = bh_tar[b_count];
		bh_eid[i] = bh_eid[b_count];
		bh_s[i] = bh_s[b_count];
		sprite[i] = sprite[b_count];
		b_count--;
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
					float dx = b_x[bf_col_map[codePos2][i]] - x;
					float dy = b_y[bf_col_map[codePos2][i]] - y;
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
	static bool isHom;
	if (frame == 0) {
		frame = 2;
		if (Input::down(GLFW_KEY_Z)) {
			isHom = !isHom;
			new_ptama(isHom);
		}   
	}

	for (size_t i = 1; i <= b_count;)
	{
		//homing
		if (sprite[i]) {
			if (bh_lt[i] > 0) {
				bh_lt[i]--;


				if (!Enemy::isAlive(bh_tar[i], bh_eid[i]))
				{
					Enemy::findNearest(b_x[i], b_y[i], bh_tar[i], bh_eid[i]);
				}
				if (bh_eid[i] != 0) {
					
					float tx, ty;
					Enemy::getPos(tx, ty, bh_tar[i]);
					tx -= b_x[i];
					ty -= b_y[i];
					int targetDir = atan8(
						(int32_t)(tx * 10000),
						(int32_t)(-ty * 10000)
					);


					int diff = (int)targetDir - (int)bh_dir[i];

					if (diff > 127)  diff -= 256;
					if (diff < -128) diff += 256;

					int turn = abs(diff);

					if (turn >= 32)
					{
						float slower = bh_s[i] - 0.025f;
						bh_s[i] = 0.5f > slower ? 0.5f : slower;
					}
					else if (turn < 11)
					{
						float faster = bh_s[i] + 0.025f;
						bh_s[i] = 2.0f < faster ? 2.0f : faster;
					}

					targetDir = bh_dir[i] + roundf((float)diff * 0.08);

					if (targetDir >= 256)targetDir -= 256;
					if (targetDir < 0)targetDir += 256;

					bh_dir[i] = targetDir;
				}
			}
			else {
				bh_s[i] += .025;
			}

			//movement
			b_x[i] += n_cos(bh_dir[i]) * bh_s[i] * time_step;
			b_y[i] += n_sin(bh_dir[i]) * -bh_s[i] * time_step;
		}
		else {
			b_y[i] += 2 * time_step;
		}
		//out of bounds
		if (b_x[i] > 1 || b_y[i] > 1 || b_x[i] < -1 || b_y[i] < -1) {
			del_ptama(i);
			continue;
		}

		//collision
		int codeX = (int)((b_x[i] + 1.5f) * 16.0f);
		int codeY = (int)((b_y[i] + 1.5f) * 16.0f);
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
	b_x[0] = pl_x;
	b_y[0] = pl_y;

	//RENDER
	Player::render();
}