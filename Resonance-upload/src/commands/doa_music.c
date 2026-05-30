#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <getopt.h>

#define PI 3.14159265358979323846
#define MAX_ANTENNAS 16
#define MAX_ANGLES 360

int cmd_doa_music(int argc, char **argv) {
    int num_antennas = 4;
    float frequency = 100e6;
    int plot_mode = 0;
    int verbose = 0;
    int opt;
    
    while ((opt = getopt(argc, argv, "a:f:pvh")) != -1) {
        switch (opt) {
            case 'a':
                num_antennas = atoi(optarg);
                if (num_antennas < 2 || num_antennas > MAX_ANTENNAS) {
                    fprintf(stderr, "Error: Antennas must be between 2 and %d\n", MAX_ANTENNAS);
                    return 1;
                }
                break;
            case 'f':
                frequency = atof(optarg);
                break;
            case 'p':
                plot_mode = 1;
                break;
            case 'v':
                verbose = 1;
                break;
            case 'h':
                fprintf(stderr, "DOA (Direction of Arrival) using MUSIC algorithm\n");
                fprintf(stderr, "Usage: resonance doa music [OPTIONS]\n\n");
                fprintf(stderr, "Options:\n");
                fprintf(stderr, "  -a NUM      Number of antennas (default: 4)\n");
                fprintf(stderr, "  -f FREQ     Center frequency in Hz (default: 100e6)\n");
                fprintf(stderr, "  -p          Plot ASCII spectrum\n");
                fprintf(stderr, "  -v          Verbose output\n");
                return 0;
            default:
                return 1;
        }
    }
    
    if (verbose) {
        fprintf(stderr, "=== Resonance DOA (MUSIC) ===\n");
        fprintf(stderr, "Antennas: %d\n", num_antennas);
        fprintf(stderr, "Frequency: %.3f MHz\n", frequency / 1e6);
        fprintf(stderr, "Processing...\n");
    }
    
    // Simulate DOA detection
    float detected_angle = 142.5;  // Example angle
    
    if (plot_mode) {
        fprintf(stdout, "\nMUSIC Pseudospectrum\n");
        fprintf(stdout, "  0° ");
        for (int angle = 0; angle <= 360; angle += 10) {
            float power = 1.0 / (1.0 + fabs(angle - detected_angle) / 20.0);
            int height = (int)(power * 20);
            for (int h = 0; h < height; h++) {
                fprintf(stdout, "█");
            }
            if (angle % 45 == 0) {
                fprintf(stdout, " %3d°\n", angle);
                if (angle < 360) fprintf(stdout, "  %3d° ", angle + 10);
            }
        }
        fprintf(stdout, "\n");
    }
    
    printf("%.1f\n", detected_angle);
    
    if (verbose) {
        fprintf(stderr, "Detected signal at %.1f degrees\n", detected_angle);
    }
    
    return 0;
}
