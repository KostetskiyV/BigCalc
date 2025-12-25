#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include "num.h"
#include "io_manager.h"
#include "error_codes.h"

#define MAX_ORDER_LEN 5

// Считывание массива char в int
int text_to_int(char *line, int *res)
{
    char first = line[0];
    int multiplyer = 1;
    size_t start = 0;
    if (first == '-')
    {
        multiplyer = -1;
        start = 1;
    }
    else if (first == '+')
        start = 1;
    for (size_t i = start; line[i] != '\0'; i++)
    {
        if (isdigit(line[i]) == 0)
            return ERR_IO;
    }
    *res = atoi(line + start);
    *res *= multiplyer;
    return OK;
}

// Вывод линейки символов
void print_linage(void)
{
    printf("|0   |5   |10  |15  |20  |25  |30  |35  |40  |45  |50\n");
    printf("-----------------------------------------------------\n");
}

// Пользовательский ввод
int input(char *input_message, char *buf, size_t buf_len)
{
    char *p;
    // Приглашение к вводу
    printf("%s\n", input_message);
    // Ввод линейки символов
    print_linage();
    // Проверка успешности ввода
    if (!fgets(buf, buf_len, stdin))
        return ERR_IO;
    // Проверка переполнения буфера ввода
    p = strrchr(buf, '\n');
    if (p)
        *p = 0;
    else
        return ERR_LINE_BUFFER_TOO_SMALL;
    return OK;
}

// Считывание целого числа из буфера ввода
int parse_int(struct int_num_t *num, char *buf)
{
    num->is_negative = false;
    size_t begin = 0, digits = 0;
    bool have_zeros = false;
    // Проверка знака числа
    if (buf[0] == '-')
    {
        num->is_negative = true;
        begin++;
    }

    // Цикл посимвольной обработки ввода
    for (size_t i = begin; i < MAX_INPUT_LEN; i++)
    {
        char ch = buf[i];
        // Прекращение считывание если достигнут конец строки
        if (ch == 0)
            break;
        // Ошибка если превышен предел длины целого числа
        if (digits == MAX_INT_LEN)
            return ERR_PARSE_INT_ERROR;
        if (isdigit(ch) != 0)
        {
            if (ch == '0' && digits == 0) // Обработка ведущих нулей
            {
                begin++;
                have_zeros = true;
            }
            else // Обработка цифровых символов
            {
                num->int_digits[i - begin] = ch;
                digits++;
            }
        }
        else // Ошибка если символ не цифра
            return ERR_PARSE_INT_ERROR;
    }
    if (digits == 0) // Ввод пустой или состоит из ведущих нулей
    {
        if (have_zeros) // Состоит из ведущих нулей
        {
            num->int_digits[0] = '0';
            digits++;
        }
        else // Ввод пустой
            return ERR_PARSE_INT_ERROR;
    }
    // Ограничение длины числа
    num->int_digits[digits] = '\0';
    num->int_len = digits;
    return OK;
}

// Считывание дробного числа из буфера ввода
int parse_double(struct double_num_t *num, char *buf)
{
    num->is_negative = false;
    size_t begin = 0, int_digits = 0, double_digits = 0, order_digits = 0;
    char order[MAX_ORDER_LEN + 2] = { '\0' };
    bool have_dot = false, have_order = false, have_zeros = false, have_sign = false;
    // Проверка знака числа
    if (buf[0] == '-')
    {
        num->is_negative = true;
        begin++;
    }

    // Цикл посимвольной обработки ввода
    for (size_t i = begin; i < MAX_INPUT_LEN; i++)
    {
        char ch = buf[i];
        // Прекращение считывание если достигнут конец строки
        if (ch == 0)
            break;
        // Ошибка если превышен предел длины мантиссы или предел порядка
        if (int_digits + double_digits > MAX_MANTISSE_LEN || order_digits > MAX_ORDER_LEN)
            return ERR_PARSE_DOUBLE_ERROR;

        if (isdigit(ch) != 0) // Обработка цифровых символов
        {
            if (have_dot && !have_order) // Если сейчас пишется дробная часть
            {
                num->double_digits[double_digits] = ch;
                double_digits++;
            }
            else if (have_order) // Если сейчас пишется порядок числа
            {
                order[order_digits + 1] = ch;
                order_digits++;
            }
            else // Если сейчас пишется целая часть
            {
                if (ch == '0' && int_digits == 0) // Обработка ведущих нулей
                    have_zeros = true;
                else // Обработка цифровых символов
                {
                    num->int_digits[int_digits] = ch;
                    int_digits++;
                }
            }
        }
        else if (ch == '.') // Если текущий символ "."
        {
            // Обработка ошибок (точка после символа порядка, двойная точка, точка - первый символ)
            if (have_order || have_dot || (int_digits == 0 && !have_zeros))
                return ERR_PARSE_DOUBLE_ERROR;
            have_dot = true;
        }
        else if (ch == 'E') // Если текущий символ "E"
        {
            // Обработка ошибок ("E" первый символ строки или после точки, двойной порядок)
            if (have_order || (int_digits == 0 && !have_zeros) || (double_digits == 0 && have_dot))
                return ERR_PARSE_DOUBLE_ERROR;
            have_order = true;
        }
        else if (ch == '+' || ch == '-') // Если текущий символ - знак
        {
            // Обработка ошибок (символ порядка ещё не введён, двойной знак, числа после порядка уже введены)
            if (have_order && order_digits == 0 && !have_sign)
            {
                have_sign = true;
                order[0] = ch;
            }
            else
                return ERR_PARSE_DOUBLE_ERROR;
        }
        else // Если символ другой - ошибка
            return ERR_PARSE_DOUBLE_ERROR;
    }

    // Ошибка если превышен предел длины мантиссы или предел порядка
    if (int_digits + double_digits > MAX_MANTISSE_LEN || order_digits > MAX_ORDER_LEN)
        return ERR_PARSE_DOUBLE_ERROR;

    if (int_digits == 0) // Ввод пустой или состоит из ведущих нулей
    {
        if (have_zeros) // Состоит из ведущих нулей
        {
            num->int_digits[0] = '0';
            int_digits++;
        }
        else // Ввод пустой
            return ERR_PARSE_INT_ERROR;
    }

    if (have_order) // Если введён порядок
    {
        if (order_digits == 0 || !have_sign) // Если отсутствует знак и/или не введено число порядка
            return ERR_PARSE_DOUBLE_ERROR;
        // Перевод порядка в число
        (void) text_to_int(order, &(num->order));
    }
    else // Если порядок не введён
        num->order = 0;

    // Ошибка, если ни одной цифры в целой части числа или введена точка, но не введено ни одной цифры в дробной части
    if ((int_digits == 0 && !have_zeros) || (double_digits == 0 && have_dot))
        return ERR_PARSE_DOUBLE_ERROR;

    // Если дробная часть не вводилась
    if (!have_dot)
    {
        num->double_digits[0] = '0';
        double_digits++;
    }
    // Ограничение длины числа
    num->int_digits[int_digits] = '\0';
    num->double_digits[double_digits] = '\0';
    num->int_len = int_digits;
    num->double_len = double_digits;
    
    return OK;
}

// Вывод дробного числа
void print_double(const struct double_num_t *num)
{
    // Печать "-", если число отрицательное
    if (num->is_negative)
        printf("-");
    // Печать целой и дробной части числа
    printf("%s.%s", num->int_digits, num->double_digits);
    // Печать порядка при наличии
    if (num->order != 0)
        printf("E%c%d", num->order > 0 ? '+' : '-', abs(num->order));
    printf("\n");
}
