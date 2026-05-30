#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <math.h>

#define BUFFER_SIZE 4096

int cmd_convert(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: convert <from>_<to>\n");
        fprintf(stderr, "Formats: u8, s16, f32\n");
        fprintf(stderr, "Example: convert u8_f32\n");
        return 1;
    }
    
    char *format = argv[1];
    
    if (strcmp(format, "u8_f32") == 0) {
        uint8_t input[BUFFER_SIZE];
        float output[BUFFER_SIZE];
        ssize_t bytes;
        
        while ((bytes = fread(input, 1, BUFFER_SIZE, stdin)) > 0) {
            for (int i = 0; i < bytes; i++) {
                output[i] = (input[i] - 127.5f) / 127.5f;
            }
            fwrite(output, sizeof(float), bytes, stdout);
            fflush(stdout);
        }
    } 
    else if (strcmp(format, "f32_s16") == 0) {
        float input[BUFFER_SIZE];
        int16_t output[BUFFER_SIZE];
        ssize_t samples;
        
        while ((samples = fread(input, sizeof(float), BUFFER_SIZE, stdin)) > 0) {
            for (int i = 0; i < samples; i++) {
                float sample = input[i] * 32767.0f;
                if (sample > 32767.0f) sample = 32767.0f;
                if (sample < -32768.0f) sample = -32768.0f;
                output[i] = (int16_t)sample;
            }
            fwrite(output, sizeof(int16_t), samples, stdout);
            fflush(stdout);
        }
    }
    else if (strcmp(format, "f32_u8") == 0) {
        float input[BUFFER_SIZE];
        uint8_t output[BUFFER_SIZE];
        ssize_t samples;
        
        while ((samples = fread(input, sizeof(float), BUFFER_SIZE, stdin)) > 0) {
            for (int i = 0; i < samples; i++) {
                float sample = (input[i] * 127.5f) + 127.5f;
                if (sample > 255.0f) sample = 255.0f;
                if (sample < 0.0f) sample = 0.0f;
                output[i] = (uint8_t)sample;
            }
            fwrite(output, 1, samples, stdout);
            fflush(stdout);
        }
    }
    else {
        fprintf(stderr, "Unknown format: %s\n", format);
        return 1;
    }
    
    return 0;
}
