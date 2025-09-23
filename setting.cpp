#include "setting.h"

#include <stdio.h>

#include "trouble.h"
#include "UI.h"

Trouble Construct(Setting* setting, const int argc, const char* argv[]) {
    if (setting == NULL)
        return PTR_TROUBLE;

    char* fileInName = NULL;
    char* fileOutName = NULL;

    chooseMode(argc, argv, &fileInName, &fileOutName);

    setting->fileIn = fopen(fileInName, "r");
    setting->fileOut = fopen(fileOutName, "w");
    if (setting->fileIn == NULL || setting->fileOut == NULL) 
        return FILE_TROUBLE;

    return OK;
}
Trouble settingDistruct(Setting* setting) {
    if (setting == NULL)
        return PTR_TROUBLE;

    if (setting->fileIn == NULL || setting->fileOut == NULL) {
        return PTR_TROUBLE;
    }

    fclose(setting->fileIn);
    fclose(setting->fileOut);

    return OK;
}
