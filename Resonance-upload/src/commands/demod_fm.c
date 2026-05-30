#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>

#define BUFFER_SIZE 2048

typedef float complex complexf;

int cmd_demod_fm(int argc, char **argv) {
    float prev_phase = 0;
    float output[BUFFER_SIZE];
    complexf input[BUFFER_SIZE];
    ssize_t samples;
    
    while ((samples = fread(input, sizeof(complexf), BUFFER_SIZE, stdin)) > 0) {
        for (int i = 0; i < samples; i++) {
            float phase = cargf(input[i]);
            float diff = phase - prev_phase;
            
            if (diff > M_PI) diff -= 2 * M_PI;
            if (diff < -M_PI) diff += 2 * M_PI;
            
            output[i] = diff / M_PI;
            prev_phase = phase;
        }
        fwrite(output, sizeof(float), samples, stdout);
        fflush(stdout);
    }
    
    return 0;
}
