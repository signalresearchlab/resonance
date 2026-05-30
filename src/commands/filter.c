#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cmd_filter(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: filter <type> [args]\n");
        fprintf(stderr, "Types: lowpass, highpass, bandpass\n");
        return 1;
    }
    
    // Simple passthrough for now
    float buffer[4096];
    ssize_t samples;
    while ((samples = fread(buffer, sizeof(float), 4096, stdin)) > 0) {
        fwrite(buffer, sizeof(float), samples, stdout);
        fflush(stdout);
    }
    return 0;
}
