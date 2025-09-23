#ifndef TEXT_TOOLS_H_
#define TEXT_TOOLS_H_

#include <stdio.h>

#include "trouble.h"
#include "setting.h"

typedef struct {
    char** arrayOfString;
    char* buf;
    size_t countStr;
} Text;

Trouble bufCreate(Text* text, Setting* setting);

size_t getCountString(char* buf);

Trouble textAlloc(Text* text);

int simpleSort(const void* param1, const void* param2);

int reverseSort(const void* param1, const void* param2);

Trouble write(Text* text, Setting* setting);

Trouble writeFromBuf(Text* text, Setting* setting);

Trouble textDistruct(Text* text);


#endif //TEXT_TOOLS_H_