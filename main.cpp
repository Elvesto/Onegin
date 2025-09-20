#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <assert.h>

#include "trouble.h"
#include "textTools.h"
#include "UI.h"

int main(const int argc, const char* argv[]) {
    // FIXME - struct settings + FILE*
    char* fileIN = NULL;
    char* fileOUT = NULL;

    chooseMode(argc, argv, &fileIN, &fileOUT);
    assert(fileIN != NULL);
    assert(fileOUT != NULL);
// FIXME - struct + height?
    char** text = NULL;
    char* buf = NULL;
    size_t numStr = 0;
//FIXME - constructor
    bufCreate(&buf, fileIN);

    numStr = textAlloc(&text, buf);
    
    qsort(text, numStr, sizeof(char*), reverseSort);
    write(&text, numStr, fileOUT);
    qsort(text, numStr, sizeof(char*), simpleSort);
    write(&text, numStr, fileOUT);
    
// FIXME - destruct
    free(buf);
    free(text);
}