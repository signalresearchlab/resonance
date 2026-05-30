#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cmd_fft(int argc, char **argv) {
    fprintf(stderr, "FFT command coming soon!\n");
    
    float buffer[4096];
    ssize_t samples;
    while ((samples = fread(buffer, sizeof(float), 4096, stdin)) > 0) {
        fwrite(buffer, sizeof(float), samples, stdout);
        fflush(stdout);
    }
    return 0;
}
