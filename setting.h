#ifndef SETTING_H_
#define SETTING_H_

#include <stdio.h>

#include "trouble.h"

typedef struct Setting {
    FILE* fileIn;
    FILE* fileOut;
} Setting;

Trouble Construct(Setting* setting, const int argc, const char* argv[]);

Trouble settingDistruct(Setting* setting);

#endif //SETTING_H_