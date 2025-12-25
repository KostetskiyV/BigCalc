#ifndef IO_MANAGER_H__
#define IO_MANAGER_H__

#include <stddef.h>
#include "num.h"

#define MAX_INPUT_LEN 75

#define INPUT_INT_MESSAGE "Input int (-9.(9)*10^39 <= x <= 9.(9)*10^39) numerator:\n"
#define INPUT_DOUBLE_MESSAGE "Input float denominator with mantisse 40 and 5 digits order:\n"

void print_linage(void);                                    // Выводит на экран линейку
int input(char *input_message, char *buf, size_t buf_len);  // Считывает строку введённую пользователем
int parse_int(struct int_num_t *num, char *buf);            // Парсит введённую строку в целое число
int parse_double(struct double_num_t *num, char *buf);      // Парсит введённую строку в дробное число
void print_double(const struct double_num_t *num);          // Выводит на экран дробное число

#endif
