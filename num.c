#include <stdbool.h>
#include <string.h>
#include "num.h"
#include "formatter.h"
#include "error_codes.h"


// Деление целого числа на дробное
int divide(const struct int_num_t *numerator,
    const struct denormalized_double_t *denominator,
    struct denormalized_double_t *res)
{
    // Инициализация натуральных делимого и делителя
    char dividend[MAX_DENORMILIZED_LEN] = { '\0' }, divider[MAX_DENORMILIZED_LEN] = { '\0' };
    // Вычисление знака результата
    res->is_negative = (numerator->is_negative || denominator->is_negative) &&
     !(numerator->is_negative && denominator->is_negative);
    // Приведение делителя к целому
    divs2natural(numerator, dividend, denominator, divider);
    
    // Если делитель равен 0
    if (divider[0] == '0')
        return ERR_DIVIDE_BY_ZERO;
    // Если делимое равно 0
    if (dividend[0] == '0')
    {
        strcpy(res->int_digits, "0");
        strcpy(res->double_digits, "0");
        res->is_negative = false;
        res->int_len = 1;
        res->double_len = 1;
        return OK;
    }
    // Деление выисленных натуральных чисел
    return divide_naturals(dividend, divider, res);
}

// Деление двух заведомо натуральных чисел
int divide_naturals(const char *dividend, const char *divider, struct denormalized_double_t *res)
{
    bool have_dot = false;
    char cur[MAX_DENORMILIZED_LEN];
    size_t dividend_len = strlen(dividend), cur_index = 0, cur_len = 0;
    res->int_len = 0;
    res->double_len = 0;
    // Цикл вычисления до тех пор, пока в результат не запишется максимальное кол-во символов
    for (size_t i = 0; i < MAX_MANTISSE_LEN + MAX_ORDER; i++, cur_index++)
    {
        if (cur_index >= dividend_len) // Если цифры в делимом закончились
        {
            if (cur[0] == '0') // Если остаток 0, закончить вычисление
                break;
            have_dot = true;
            cur[cur_len] = '0'; // Дописать 0
        }
        else
            cur[cur_len] = dividend[cur_index]; // Дописать текущую цифру
        cur_len++;
        cur[cur_len] = '\0';
        
        // Вычисление текущего разряда частного
        char res_digit = '0';
        while (cmp_big_positives(cur, divider))
        {
            subtract(cur, divider);
            res_digit += 1;
        }
        if (have_dot)
        {
            // Если разряды делимого закончились, записать разряд частного в дробную часть результата
            res->double_digits[res->double_len] = res_digit;
            (res->double_len)++;
        }
        else
        {
            // Если разряды делимого не закончились, записать разряд частного в целую часть результата
            res->int_digits[res->int_len] = res_digit;
            (res->int_len)++;
        }

        // Ограничение длины числа
        if (cur[0] == '0')
            cur[0] = '\0';
        cur_len = strlen(cur);
    }
    // Ограничение длины числа результата
    res->int_digits[res->int_len] = '\0';
    res->double_digits[res->double_len] = '\0';
    // Ограничение ведущих нулей целой части результата
    reduce_double_num_zeros(res);
    // Ограничение незначащих нулей дробной части результата
    res->double_len -= calc_end_zeros(res->double_digits, res->double_len);
    res->double_digits[res->double_len] = '\0';
    // Если результат слишком маленький - ошибка
    if (res->int_digits[0] == '0' && res->double_digits[0] == '0' && res->double_len == 1)
        return ERR_RESULT_OUT_OF_RANGE;
    return OK;
}

// Приведение делителя к целому
void divs2natural(const struct int_num_t *source_dividend, char *target_dividend,
 const struct denormalized_double_t *source_divider, char *target_divider)
{
    size_t dividend_len, divider_len;
    // Скопировать введённое делимое в натуральное делимое для вычислений
    strcpy(target_dividend, source_dividend->int_digits);
    // Если целая часть делителя пустая
    if (source_divider->int_digits[0] == 0)
    {
        // Скопировать дробную часть числа, как натуральный делитель
        strcpy(target_divider, source_divider->double_digits);
        // Дописать в делимое кол-во разрядов, равное длине делителя
        for (size_t i = 0; i < source_divider->double_len; i++)
            target_dividend[i + source_dividend->int_len] = '0';
    }
    else // Если целая часть делителя не пуста
    {
        // Копировать целую часть делителя, как натуральный делитель
        strcpy(target_divider, source_divider->int_digits);
        // Сдвиг делителя и делимого, пока в делители остаются дробные разряды
        for (size_t i = 0; i < source_divider->double_len; i++)
        {
            target_divider[i + source_divider->int_len] = source_divider->double_digits[i];
            target_dividend[i + source_dividend->int_len] = '0';
        }
        target_divider[source_divider->double_len + source_divider->int_len] = '\0';
    }
    target_dividend[source_divider->double_len + source_dividend->int_len] = '\0';

    dividend_len = source_divider->double_len + source_dividend->int_len;
    divider_len = source_divider->double_len + source_divider->int_len;
    // Сокращение, если делитель и делимое заканчиваются на 0
    for (size_t i = dividend_len - 1, j = divider_len - 1;
     target_dividend[i] == '0' && target_divider[j] == '0' && i != 0 && j != 0;
     i--, j++)
    {
        target_dividend[i] = '\0';
        target_divider[j] = '\0';
    }
    // Ограничение ведущих нулей целой части результата
    reduce_zeros(target_divider);
    if (target_divider[0] == '\0')
    {
        target_divider[0] = '0';
        target_divider[1] = '\0';
    }
}

// Сравнение двух больших целых неотрицательных чисел (true, если первый параметр больше)
bool cmp_big_positives(const char *first, const char *second)
{
    // Вычисление длины чисел
    size_t first_len = strlen(first), second_len = strlen(second);
    // По умолчанию, первый больше
    bool biggest1 = true;
    // Если длина второго числа больше, второе число больше
    if (first_len < second_len)
        biggest1 = false;
    // Если длина чисел одинакова - поразрядное сравнение
    else if (first_len == second_len)
    {
        for (size_t i = 0; i < first_len; i++)
        {
            if (first[i] > second[i])
                break;
            else if (first[i] < second[i])
            {
                biggest1 = false;
                break;
            }
        }
    }
    return biggest1;
}

// Вычитание двух больших целых неотрицательных чисел (true, если результат больше нуля)
bool subtract(char *reduced, const char *subtrahend)
{
    // Результат
    char diff[MAX_DENORMILIZED_LEN];
    size_t reduced_len = strlen(reduced), subtrahend_len = strlen(subtrahend);
    // Вычисление знака результа
    bool is_negative = !cmp_big_positives(reduced, subtrahend);
    
    // Вычисление модуля результата
    if (is_negative)
        subtract_big2lower(subtrahend, subtrahend_len, reduced, reduced_len, diff);
    else
        subtract_big2lower(reduced, reduced_len, subtrahend, subtrahend_len, diff);

    strcpy(reduced, diff);
    return !is_negative;
}

// Вычитание двух больших целых неотрицательных чисел (первый параметр заведомо больше второго)
void subtract_big2lower(const char *big, size_t big_len, const char *low, size_t low_len, char *res)
{
    bool extra_one = false;
    size_t i = big_len - 1, res_index = 0;
    char a, b;
    // Пока не достигнут старший разряд меньшего числа
    for (size_t j = low_len - 1; j != 0; i--, j--, res_index++)
    {
        // Число в текущем разряде
        a = big[i] - '0', b = low[j] - '0';
        // Если разница предыдущих разрядов < 0, к текущему вычитаемому разряду +1
        b = extra_one ? b + 1 : b;
        extra_one = false;
        // Вычисляет текущий разряд
        if (a >= b)
            res[res_index] = a - b + '0';
        else
        {
            res[res_index] = a + 10 - b + '0';
            extra_one = true;
        }
    }
    // Число в текущем разряде
    a = big[i] - '0', b = low[0] - '0';
    // Если разница предыдущих разрядов < 0, к текущему вычитаемому разряду +1
    b = extra_one ? b + 1 : b;
    extra_one = false;
    // Вычисляет текущий разряд
    if (a >= b)
        res[res_index] = a - b + '0';
    else
    {
        res[res_index] = a + 10 - b + '0';
        extra_one = true;
    }

    // Если остались разряды в уменьшаемом
    if (i != 0)
    {
        i--;
        res_index++;
        for (; i != 0; i--, res_index++)
        {
            // Число в текущем разряде
            a = big[i] - '0';
            // Вычисляет текущий разряд
            if (a == 0 && extra_one)
                res[res_index] = '9';
            else
            {
                res[res_index] = extra_one ? a - 1 + '0' : a + '0';
                extra_one = false;
            }
        }
        // Вычисляет последний разряд
        res[res_index] = extra_one ? big[0] - 1 : big[0];
    }
    
    // Ограничивает длину числа
    size_t res_len = res_index + 1;
    res[res_len] = '\0';
    // Убирает последнии нули
    res_len -= calc_end_zeros(res, res_len);
    res[res_len] = '\0';
    // Переворот числа
    reverse_str(res, res_len);
}
