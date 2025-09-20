#ifndef TEXT_TOOLS_H_
#define TEXT_TOOLS_H_

#include <stdio.h>

#include "trouble.h"

Trouble bufCreate(char** buf, const char* file);

size_t textAlloc(char*** text, char* buf);

size_t getCountString(char* buf);

int simpleSort(const void* param1, const void* param2);

int reverseSort(const void* param1, const void* param2);

int write(char*** text, size_t height, char* file);


#endif //TEXT_TOOLS_H_