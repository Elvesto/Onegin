#include "textTools.h"

#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <assert.h>
#include <ctype.h>

#include <sys/stat.h>

#include "trouble.h"

Trouble bufCreate(Text* text, Setting* setting) {
    //assert(setting != NULL);
    assert(text != NULL);

    struct stat info;
    
    // FIXME - NULL
    if (setting == NULL)
        return PTR_TROUBLE;

    if (fstat(fileno(setting->fileIn), &info) != 0) {
        return FILE_TROUBLE;
    };
    free(text->buf);
    text->buf = (char*)calloc((size_t)(info.st_size + 1), sizeof(char));

    // FIXME NULL
    if (text->buf == NULL)
        return PTR_TROUBLE;

    fread(text->buf, sizeof(char), (size_t)info.st_size, setting->fileIn);

    (text->buf)[info.st_size] = '\0';
    //printf("%s\n", *buf);

    return OK;
}

size_t getCountString(char* buf) {
    assert(buf != NULL);
    size_t res = 0;
    char* ptr = buf;
    for (res = 0; (ptr = strchr(ptr, '\n')) != NULL; res++) {ptr++;}
    return res + 1;
}

Trouble textAlloc(Text* text) {
    //FIXME - assert
    assert(text != NULL);

    free(text->arrayOfString);

    text->countStr = getCountString(text->buf);

    text->arrayOfString = (char**)calloc(text->countStr, sizeof(char*));
    if (text->arrayOfString == NULL)
        return PTR_TROUBLE;
    
    (text->arrayOfString)[0] = text->buf;

    char* ptr = strchr(text->buf, '\n');
    for (size_t j = 1; ptr != NULL; j++) {
        (text->arrayOfString)[j] = ptr + 1;
        *(ptr) = '\0';
        ptr = strchr(ptr + 1, '\n');
    }

    return OK;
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

Trouble write(Text* text, Setting* setting) {
    assert(setting != NULL);
    assert(text != NULL);
    assert(text->arrayOfString != NULL);

    for (size_t i = 0; i < text->countStr && ((text->arrayOfString)[i] != NULL); i++) {
        fprintf(setting->fileOut, "%s\n", (text->arrayOfString)[i]);
    }

    return OK;
}

Trouble writeFromBuf(Text* text, Setting* setting) {
    assert(text != NULL);
    assert(setting != NULL);

    size_t countStr = text->countStr;
    char* buf = text->buf;

    for (size_t i = 0; i < countStr; i++) {
        fprintf(setting->fileOut, "%s\n", buf);
        buf += strlen(buf) + 1;
    }
    // text->buf = buf;
    return OK;
}

Trouble textDistruct(Text* text) {
    assert(text != NULL);

    free(text->buf);
    free(text->arrayOfString);

    return OK;
}