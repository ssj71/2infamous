#include <math.h>

#include "bentdly.c"

static float buffer[0x10000];

static void check_close(float actual, float expected)
{
    if (fabsf(actual - expected) >= 0.0001f) {
        fprintf(stderr, "expected %f, got %f\n", expected, actual);
        abort();
    }
}

int main(void)
{
    buffer[65533] = -3.0f;
    buffer[65534] = -2.0f;
    buffer[65535] = -1.0f;
    buffer[0] = 0.0f;
    buffer[1] = 1.0f;
    buffer[2] = 2.0f;

    check_close(cubic(buffer, -1.5f), -1.5f);
    check_close(cubic(buffer, -0.25f), -0.25f);
    check_close(cubic(buffer, 0.25f), 0.25f);
    check_close(cubic(buffer, 65535.75f), -0.25f);
    check_close(cubic(buffer, -65535.75f), 0.25f);

    delayer_t delayer = {0};
    delayer.buf = buffer;
    delayer.sample_rate = 192000.0f;
    delayer.dly = 1;
    delayer.fb = 1.0f;
    delayer.wet = 1.0f;
    delayer.fb2 = 1.0f;
    envfollow_init(&delayer.env, delayer.sample_rate);
    randlfo_init(&delayer.dlfo, delayer.sample_rate, BLOCKMASK + 1);
    randlfo_init(&delayer.fblfo, delayer.sample_rate, BLOCKMASK + 1);
    float input = 0.0f;
    float output;
    run_delayer(&delayer, &input, &output, 1, 0, 0.5f, 0, 0, 1, 1, 0, 1, 1, 2);
    check_close(output, -1.0f);
    check_close(buffer[0], -1.0f);

    delayer.w = 255;
    delayer.dly = 0;
    delayer.dstep = 0;
    run_delayer(&delayer, &input, &output, 1, 0, 0.5f, 0, 0, 1, -1, 0, 1, 1, 1);
    check_close(delayer.dstep, 0.0f);

    delayer.w = 255;
    run_delayer(&delayer, &input, &output, 1, 0, 0.5f, 0, 0, 1, 1400, 0, 1, 1, 1);
    check_close(delayer.dstep, 65535.0f / 256.0f);

    float inputs[64] = {0};
    float outputs[64];
    delayer.w = 1;
    delayer.dly = 1.0f;
    delayer.dstep = -1.0f / 256.0f;
    run_delayer(&delayer, inputs, outputs, 64, 0, 0.5f, 0, 0, 1, 1, 0, 1, 1, 1);
    check_close(delayer.dly, 0.75f);
    run_delayer(&delayer, inputs, outputs, 64, 0, 0.5f, 0, 0, 1, 1, 0, 1, 1, 1);
    check_close(delayer.dly, 0.5f);
    return 0;
}
