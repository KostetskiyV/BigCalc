#ifndef FORMATTER_H__
#define FORMATTER_H__

#include <stddef.h>
#include "num.h"

void reverse_str(char *str, size_t str_len);                                                            // Переворот строки
size_t reduce_zeros(char *int_num);                                                                     // Убирает незначащие нули из строки
void reduce_double_num_zeros(struct denormalized_double_t *num_denorm);                                 // Убирает незначащие нули из целой части дробного числа
size_t calc_end_zeros(const char *num, size_t len);                                                     // Подсчёт кол-ва нулей в конце строки
void denormalize_double(const struct double_num_t *num, struct denormalized_double_t *num_denorm);      // Денормализация дробного числа
int normalize_double(struct denormalized_double_t *num_denorm, struct double_num_t *num);               // Нормализация дробного числа
void reduce_double(struct double_num_t *num);                                                           // Округление дроби

#endif
