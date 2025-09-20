#include "UI.h"

#include <stdio.h>
#include <getopt.h>
#include <assert.h>
#include <stdlib.h>

#include "colors.h"
#include "trouble.h"


void help() {
    printf(MAGENTA ""
        "--help                                  prints what command arguments there are \n" 
        "--in                                    BEBEBEBEBEBE\n"
        "--out                                   GOIDAAAA\n"
    RESET);
}

int chooseMode(const int argc, const char* argv[], char** fileIN, char** fileOUT) {
    assert(fileIN != NULL);
    assert(fileOUT != NULL);

    int opt = 0;
    while (1) {
        const struct option long_options[] = {
            {"help",        0, 0, 'h'},
            {"out",         1, 0, 'o'},
            {"in",          1, 0, 'i'},
            {0, 0, 0, 0}
        };
        opt = getopt_long(argc, (char* const*) argv, "ho:i:", long_options, NULL);
        if (opt == -1)
            break;
        switch (opt) {
            case 'h':
                help();
                exit(0);
                break;
            case 'o':
                if (optarg != NULL) {
                    *fileOUT = optarg;
                }
                break;
            case 'i':
                if (optarg != NULL) {
                    *fileIN = optarg;
                }
                break;
            default:
            case '?':
                fprintf(stdout, "Invalid argument");
                break;
        }
    }
    return 0;
}