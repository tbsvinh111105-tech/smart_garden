#pragma once

#include "Globals.h"

int angleToPcaTick(int angle);
void pcaServoWrite(uint8_t ch, int angle);

void avg_init();
void avg_add_sample(float t, float p, float q);
float avg_get(float *buf);
float avg_get_trai();
float avg_get_phai();
float avg_get_quat();
