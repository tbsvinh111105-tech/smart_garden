#include "Utils.h"

int angleToPcaTick(int angle)
{
    if (angle < 0)
    {
        angle = 0;
    }
    if (angle > 180)
    {
        angle = 180;
    }
    int tick = map(angle, 0, 180, PCA_PULSE_MIN, PCA_PULSE_MAX);
    return tick;
}

void pcaServoWrite(uint8_t ch, int angle)
{
    int tick = angleToPcaTick(angle);
    pca.setPWM(ch, 0, tick);
}

void avg_init()
{
    int i;
    for (i = 0; i < AVG_WINDOW; i = i + 1)
    {
        avg_trai_buf[i] = 0.0f;
        avg_phai_buf[i] = 0.0f;
        avg_quat_buf[i] = 0.0f;
    }
    avg_idx = 0;
    avg_initialized = true;
}

void avg_add_sample(float t, float p, float q)
{
    avg_trai_buf[avg_idx] = t;
    avg_phai_buf[avg_idx] = p;
    avg_quat_buf[avg_idx] = q;
    avg_idx = (avg_idx + 1) % AVG_WINDOW;
}

float avg_get(float *buf)
{
    float s = 0.0f;
    int i;
    for (i = 0; i < AVG_WINDOW; i = i + 1)
    {
        s += buf[i];
    }
    float res = s / (float)AVG_WINDOW;
    return res;
}

float avg_get_trai()
{
    return avg_get(avg_trai_buf);
}

float avg_get_phai()
{
    return avg_get(avg_phai_buf);
}

float avg_get_quat()
{
    return avg_get(avg_quat_buf);
}
