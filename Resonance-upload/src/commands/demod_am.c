#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>

#define BUFFER_SIZE 2048

typedef float complex complexf;

int cmd_demod_am(int argc, char **argv) {
    complexf input[BUFFER_SIZE];
    float output[BUFFER_SIZE];
    ssize_t samples;
    
    float dc_estimate = 0;
    const float alpha = 0.001f;
    
    while ((samples = fread(input, sizeof(complexf), BUFFER_SIZE, stdin)) > 0) {
        for (int i = 0; i < samples; i++) {
            output[i] = cabsf(input[i]);
            dc_estimate = dc_estimate * (1 - alpha) + output[i] * alpha;
            output[i] -= dc_estimate;
        }
        fwrite(output, sizeof(float), samples, stdout);
        fflush(stdout);
    }
    
    return 0;
}
