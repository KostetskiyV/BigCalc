#ifndef NUM_H__
#define NUM_H__

#include <stdbool.h>
#include <stddef.h>

#define MAX_INT_LEN 40
#define MAX_MANTISSE_LEN 40

#define MIN_ORDER -99999
#define MAX_ORDER 99999

#define MAX_DENORMILIZED_LEN 100050

// Хранит целое число
struct int_num_t
{
    bool is_negative;                           // Знак числа
    size_t int_len;                             // Длина числа (<= 40)
    char int_digits[MAX_INT_LEN + 1];           // Разряды числа
};

// Хранит дробное число
struct double_num_t
{
    bool is_negative;                           // Знак числа
    size_t int_len;                             // Количество цифр в целой части числа
    size_t double_len;                          // Количество цифр в дробной части числа
    char int_digits[MAX_MANTISSE_LEN + 1];      // Разряды в целой части числа
    char double_digits[MAX_MANTISSE_LEN + 1];   // Разряды в дробной части числа
    int order;                                  // Порядок числа
};

// Хранит дробное число в денормализованной форме
struct denormalized_double_t
{
    bool is_negative;                           // Знак числа
    size_t int_len;                             // Количество цифр в целой части числа
    size_t double_len;                          // Количество цифр в дробной части числа
    char int_digits[MAX_DENORMILIZED_LEN];      // Разряды в целой части числа
    char double_digits[MAX_DENORMILIZED_LEN];   // Разряды в дробной части числа
};


int divide(const struct int_num_t *numerator, const struct denormalized_double_t *denominator, struct denormalized_double_t *res);      // Деление целого числа на дробное в денормализованной форме
int divide_naturals(const char *dividend, const char *divider, struct denormalized_double_t *res);                                      // Деление двух натуральных чисел
void divs2natural(const struct int_num_t *source_dividend, char *target_dividend,
 const struct denormalized_double_t *source_divider, char *target_divider);                                                             // Приведение делителя и делимого к натуральным
bool cmp_big_positives(const char *first, const char *second);                                                                          // Сравнение двух длинных неотрицательных чисел
bool subtract(char *reduced, const char *subtrahend);                                                                                   // Вычитание натурального числа из другого натурального
void subtract_big2lower(const char *big, size_t big_len, const char *low, size_t low_len, char *res);                                   // Вычитание натурального числа из другого, большего натурального

#endif
