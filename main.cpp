#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <assert.h>

#include "trouble.h"
#include "textTools.h"
#include "UI.h"

int main(const int argc, const char* argv[]) {
    int err = 0;

    // FIXME - struct settings + FILE*
    // char* fileIN = NULL;
    // char* fileOUT = NULL;
    Setting settings = {};
    err += Construct(&settings, argc, argv);

// FIXME - struct + height?
    /*char** text = NULL;
    char* buf = NULL;
    size_t numStr = 0;*/
    Text text = {};
//FIXME - constructor
    err += bufCreate(&text, &settings);

    err += textAlloc(&text);
    
    qsort(text.arrayOfString, text.countStr, sizeof(char*), reverseSort);
    err += write(&text, &settings);
    
    fprintf(settings.fileOut, "-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    
    qsort(text.arrayOfString, text.countStr, sizeof(char*), simpleSort);
    err += write(&text, &settings);

    fprintf(settings.fileOut, "------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");

    err += writeFromBuf(&text, &settings);
    
// FIXME - destruct
    err += settingDistruct(&settings);
    err += textDistruct(&text);

    return err;
}