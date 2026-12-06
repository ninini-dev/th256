#pragma once
#define ENM_COL_TILES 48
#define MAX_COL_PER_CELL 32
#include <vector>
namespace Enemy {
	extern int col_map[ENM_COL_TILES * ENM_COL_TILES][MAX_COL_PER_CELL];
	extern int col_map_size[ENM_COL_TILES * ENM_COL_TILES];

	extern bool isAlive(uint8_t i, uint8_t eid);
	extern void findNearest(float x, float y, uint8_t& bh_tar, uint8_t& bh_eid);
	extern void getPos(float& rx, float& ry, int i);

	extern float mv_path_x[64][3];
	extern float mv_path_y[64][3];
	extern float mv_path_t[64];
} 
void enemyLoop();
