#pragma once
#include <cstdint>
struct DropData {
	uint8_t type;
	uint8_t amount;
	uint8_t left;
	float rMin, rMax;
	
};
void dropLoop();
void new_drop(float px, float py, int type);
void drop_items(uint16_t id, float px, float py);