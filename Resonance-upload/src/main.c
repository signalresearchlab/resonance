/**
 * resonance - Advanced DSP Toolkit for SDR
 * Main entry point and command dispatcher
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <unistd.h>

#define RESONANCE_VERSION "0.1.0"

// Command function declarations
int cmd_convert(int argc, char **argv);
int cmd_demod_fm(int argc, char **argv);
int cmd_demod_am(int argc, char **argv);
int cmd_agc(int argc, char **argv);
int cmd_filter(int argc, char **argv);
int cmd_fft(int argc, char **argv);
int cmd_doa_music(int argc, char **argv);
int cmd_help(int argc, char **argv);

// Command registry structure
typedef struct {
    const char *name;
    const char *alias;
    const char *description;
    int (*handler)(int argc, char **argv);
} resonance_command_t;

// Command table
static resonance_command_t commands[] = {
    {"convert", "conv", "Convert between data formats", cmd_convert},
    {"fm", "fmdemod", "FM demodulation", cmd_demod_fm},
    {"am", "amdemod", "AM demodulation", cmd_demod_am},
    {"agc", NULL, "Automatic gain control", cmd_agc},
    {"filter", "filt", "Apply filters (lowpass/bandpass/highpass)", cmd_filter},
    {"fft", NULL, "Fast Fourier Transform", cmd_fft},
    {"doa", "music", "Direction of arrival (MUSIC algorithm)", cmd_doa_music},
    {"help", "h", "Show this help message", cmd_help},
    {NULL, NULL, NULL, NULL}
};

void print_banner() {
    fprintf(stderr, "\n");
    fprintf(stderr, "╔══════════════════════════════════════════╗\n");
    fprintf(stderr, "║     R E S O N A N C E   v%-8s      ║\n", RESONANCE_VERSION);
    fprintf(stderr, "║     Advanced DSP Toolkit for SDR          ║\n");
    fprintf(stderr, "╚══════════════════════════════════════════╝\n\n");
}

void print_usage(const char *progname) {
    fprintf(stderr, "Usage: %s [OPTIONS] COMMAND [ARGS]\n\n", progname);
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  -h, --help      Show this help\n");
    fprintf(stderr, "  -v, --version   Show version\n");
    fprintf(stderr, "  -a, --async     Run asynchronously (continuous processing)\n\n");
    fprintf(stderr, "Commands:\n");
    
    for (int i = 0; commands[i].name != NULL; i++) {
        fprintf(stderr, "  %-12s", commands[i].name);
        if (commands[i].alias) {
            fprintf(stderr, " (%s)", commands[i].alias);
        }
        fprintf(stderr, "  %s\n", commands[i].description);
    }
    
    fprintf(stderr, "\nExamples:\n");
    fprintf(stderr, "  cat iq.dat | resonance fm | aplay\n");
    fprintf(stderr, "  resonance doa music -a 4 -f 100e6\n");
}

int cmd_help(int argc, char **argv) {
    print_usage("resonance");
    return 0;
}

int main(int argc, char **argv) {
    int opt;
    int async_mode = 0;
    
    // Parse global options
    while ((opt = getopt(argc, argv, "hva")) != -1) {
        switch (opt) {
            case 'h':
                print_usage(argv[0]);
                return 0;
            case 'v':
                printf("resonance version %s\n", RESONANCE_VERSION);
                printf("Build: %s %s\n", __DATE__, __TIME__);
                return 0;
            case 'a':
                async_mode = 1;
                break;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }
    
    // Check if command was provided
    if (optind >= argc) {
        print_usage(argv[0]);
        return 1;
    }
    
    // Print banner (optional, can be disabled)
    if (!async_mode && isatty(STDERR_FILENO)) {
        print_banner();
    }
    
    // Find and execute command
    const char *cmd_name = argv[optind];
    for (int i = 0; commands[i].name != NULL; i++) {
        if (strcmp(cmd_name, commands[i].name) == 0 ||
            (commands[i].alias && strcmp(cmd_name, commands[i].alias) == 0)) {
            
            // Shift arguments for command handler
            int cmd_argc = argc - optind;
            char **cmd_argv = argv + optind;
            
            // Set async mode as environment variable for commands
            if (async_mode) {
                setenv("RESONANCE_ASYNC", "1", 1);
            }
            
            return commands[i].handler(cmd_argc, cmd_argv);
        }
    }
    
    fprintf(stderr, "Error: Unknown command '%s'\n", cmd_name);
    fprintf(stderr, "Try 'resonance --help' for available commands\n");
    return 1;
}
