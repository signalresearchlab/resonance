#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BUFFER_SIZE 2048
#define TARGET_LEVEL 0.3f
#define ATTACK 0.01f
#define DECAY 0.001f

int cmd_agc(int argc, char **argv) {
    float input[BUFFER_SIZE];
    float output[BUFFER_SIZE];
    float gain = 1.0f;
    ssize_t samples;
    
    while ((samples = fread(input, sizeof(float), BUFFER_SIZE, stdin)) > 0) {
        for (int i = 0; i < samples; i++) {
            float abs_sample = fabsf(input[i]);
            
            if (abs_sample > TARGET_LEVEL) {
                gain *= (1.0f - ATTACK);
            } else {
                gain *= (1.0f + DECAY);
            }
            
            if (gain > 10.0f) gain = 10.0f;
            if (gain < 0.1f) gain = 0.1f;
            
            output[i] = input[i] * gain;
        }
        fwrite(output, sizeof(float), samples, stdout);
        fflush(stdout);
    }
    
    return 0;
}
