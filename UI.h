#ifndef UI_H_
#define UI_H_

/**
 * @brief Печатает информацию --help
 */
void help();

/**
 * @brief Обрабатывает аргументы командной строки
 */
int chooseMode(const int argc, const char* argv[], char** fileIN, char** fileOUT);


#endif // MODES_H_
