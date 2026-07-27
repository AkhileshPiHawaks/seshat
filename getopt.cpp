#include "getopt.h"
#include <string.h>
#include <stdio.h>

int opterr = 1;   // if error message should be printed
int optind = 1;   // index into parent argv vector
int optopt;       // character checked for validity
char* optarg;     // argument associated with option

int getopt(int argc, char* const argv[], const char* optstring) {
    static int optpos = 1; // position in current argv[optind]

    if (optind >= argc || argv[optind][0] != '-' || argv[optind][1] == '\0') {
        return -1; // no more options
    }

    char c = argv[optind][optpos];
    const char* optdecl = strchr(optstring, c);

    if (!optdecl) {
        if (opterr) {
            fprintf(stderr, "Unknown option '-%c'\n", c);
        }
        optopt = c;
        if (argv[optind][++optpos] == '\0') {
            optind++;
            optpos = 1;
        }
        return '?';
    }

    if (*(optdecl + 1) == ':') {
        // option requires argument
        if (argv[optind][optpos + 1] != '\0') {
            optarg = &argv[optind][optpos + 1];
            optind++;
            optpos = 1;
        } else if (optind + 1 < argc) {
            optarg = argv[++optind];
            optind++;
            optpos = 1;
        } else {
            if (opterr) {
                fprintf(stderr, "Option '-%c' requires an argument\n", c);
            }
            optopt = c;
            optind++;
            optpos = 1;
            return '?';
        }
    } else {
        // option does not take argument
        if (argv[optind][++optpos] == '\0') {
            optind++;
            optpos = 1;
        }
        optarg = NULL;
    }

    return c;
}
