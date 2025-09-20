#include "textTools.h"

#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <assert.h>
#include <ctype.h>
#include <sys/stat.h>

#include "trouble.h"

Trouble bufCreate(char** buf, const char* file) {
    assert(file != NULL);
    assert(buf != NULL);

    struct stat info;
    FILE* f = fopen(file, "r");
    
    // FIXME - NULL
    if (f == NULL)
        return PTR_TROUBLE;

    stat(file, &info);
    free(*buf);
    *buf = (char*)calloc((size_t)(info.st_size + 1), sizeof(char));

    // FIXME NULL
    if (*buf == NULL)
        return PTR_TROUBLE;

    fread(*buf, sizeof(char), (size_t)info.st_size, f);

    (*buf)[info.st_size] = '\0';
    fclose(f);

    return OK;
}

size_t getCountString(char* buf) {
    size_t res = 0;
    char* ptr = buf;
    for (res = 0; (ptr = strchr(ptr, '\n')) != NULL; res++) {ptr++;}
    return res + 1;
}

size_t textAlloc(char*** text, char* buf) {
    //FIXME - assert
    assert(text != NULL);
    free(*text);
    assert(buf != NULL);

    size_t countStr = getCountString(buf);
    *text = (char**)calloc(countStr, sizeof(char*));
    assert(*text != NULL);
    
    (*text)[0] = buf;
    char* ptr = strchr(buf, '\n');

    for (size_t j = 1; ptr != NULL; j++) {
        (*text)[j] = ptr + 1;
        *(ptr) = '\0';
        ptr = strchr(ptr + 1, '\n');
    }

    return countStr;
}

int simpleSort(const void* param1, const void* param2) {
    assert(param1 != NULL);
    assert(param2 != NULL);

    const char* str1 = *(char* const*)param1;
    const char* str2 = *(char* const *)param2;

    assert(str1 != NULL);
    assert(str2 != NULL);
    
    size_t len1 = strlen(str1);
    size_t len2 = strlen(str2);

    for (size_t i = 0; (!isalpha(str1[i]) && (i < len1)); i++)
        str1++;
    for (size_t i = 0; (!isalpha(str2[i]) && (i < len2)); i++)
        str2++;
    
    return strcmp(str1, str2);
}
int reverseSort(const void* param1, const void* param2) {
    assert(param1 != NULL);
    assert(param2 != NULL);

    const char* str1 = *(char* const*)param1;
    const char* str2 = *(char* const*)param2;

    assert(str1 != NULL);
    assert(str2 != NULL);
    
    size_t len1 = strlen(str1);
    size_t len2 = strlen(str2);

    for (; (!isalpha(str1[len1 - 1]) && (len1 > 0)); len1--);
    for (; (!isalpha(str2[len2 - 1]) && (len2 > 0)); len2--);

    for (size_t i = len1, j = len2; ((i > 0) && (j > 0)); i--, j--) {
        if (tolower(str1[i - 1]) < tolower(str2[j - 1]))
            return -1;
        else if (tolower(str1[i - 1]) > tolower(str2[j - 1]))
            return 1;
    }
    return 0;
}

int write(char*** text, size_t height, char* file) {
    assert(file != NULL);
    assert(*text != NULL);

    FILE* f = fopen(file, "a");

    for (size_t i = 0; i < height && ((*text)[i] != NULL); i++) {
        fprintf(f, "%s\n", (*text)[i]);
    }

    fclose(f);

    return 0;
}