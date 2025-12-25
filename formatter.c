#include <string.h>
#include <stdbool.h>
#include "formatter.h"
#include "error_codes.h"

// Переворот строки
void reverse_str(char *str, size_t str_len)
{
    // Одновременный обход строки вперёд и назад
    for (size_t i = 0, j = str_len - 1; i < j; i++, j--)
    {
        // Перестановка элементов, симметричных к середине массива
        char t = str[i];
        str[i] = str[j];
        str[j] = t;
    }
}

// Убирает незначащие нули из строки
size_t reduce_zeros(char *int_num)
{
    size_t diff = 0;
    bool first_num = false;
    // Обход строки
    for (size_t i = 0; i < MAX_DENORMILIZED_LEN; i++)
    {
        char ch = int_num[i];
        // Если текущий символ - ведущий нуль
        if (ch == '0' && !first_num)
            diff++;
        else
        {
            // Значащее число перемещается на свой индекс
            first_num = true;
            int_num[i - diff] = ch;
        }
    }
    // Возвращает кол-во удалённых нулей
    return diff;
}

// Убирает незначащие нули из целой части дробного числа
void reduce_double_num_zeros(struct denormalized_double_t *num_denorm)
{
    // Убирает ведущие нули из числа
    size_t diff = reduce_zeros(num_denorm->int_digits);
    // Корректировка длины целой части числа
    num_denorm->int_len -= diff;
    // Если не осталось цифр в целой части числа
    if (num_denorm->int_len == 0)
    {
        num_denorm->int_digits[0] = '0';
        num_denorm->int_len = 1;
    }
}

// Подсчёт кол-ва нулей в конце строки
size_t calc_end_zeros(const char *num, size_t len)
{
    // Если длина числа 0, считать нечего
    if (len == 0)
        return 0;
    size_t zeros = 0;
    // Подсчёт нулей пока символы '0'
    for (size_t i = len - 1; i != 0 && num[i] == '0'; i--, zeros++)
        ;
    return zeros;
}

// Приведение дробного числа в ненормализованную форму
void denormalize_double(const struct double_num_t *num, struct denormalized_double_t *num_denorm)
{
    // Установка знака для денормализованного числа
    num_denorm->is_negative = num->is_negative;
    if (num->order > 0) // Если порядок числа положительный
    {
        // Копирование целой части исходного в целую часть денормализованного
        for (size_t i = 0; i < num->int_len; i++)
            num_denorm->int_digits[i] = num->int_digits[i];
        // Копирование дробной части исходного в целую денормализованного в кол-ве равном порядку исходного
        for (size_t i = num->int_len, j = 0;
             i < num->int_len + num->order && j < num->double_len;
             i++, j++)
            num_denorm->int_digits[i] = num->double_digits[j];
        // Вычисление неиспользованных дробных разрядов исходного числа
        int rank_diff = num->order - num->double_len;
        if (rank_diff >= 0) // Если неиспользованных разрядов не осталось
        {
            // Дописывание в денормализованное число нулей, в кол-ве неиспользованного порядка
            for (size_t i = num->int_len + num->double_len, j = 0; ((int) j) < rank_diff; i++, j++)
                num_denorm->int_digits[i] = '0';
            // Дробная часть равна нулю
            num_denorm->double_digits[0] = '0';
            num_denorm->double_len = 1;
        }
        else
        {
            // Дописывание в дробь денормализованного числа неиспользованных дробных разрядов исходного числа
            for (size_t i = 0; ((int) i) < -rank_diff; i++)
                num_denorm->double_digits[i] = num->double_digits[num->order + i];
            // Установка длины дробной части
            num_denorm->double_len = -rank_diff;
        }
        // Установка длины целой части
        num_denorm->int_len = num->int_len + num->order;
    }
    else if (num->order < 0) // Если порядок числа отрицательный
    {
        // Вычисление неиспользованных целых разрядов исходного числа
        int rank_diff = -num->order - num->int_len;
        if (rank_diff >= 0) // Если неиспользованных разрядов не осталось
        {
            // Дописывание в денормализованное число нулей, в кол-ве оставшегося порядка
            for (size_t i = 0; ((int) i) < rank_diff; i++)
                num_denorm->double_digits[i] = '0';
            // Копирование в дробную часть денормализованного целой части исходного
            for (size_t i = rank_diff, j = 0; j < num->int_len; i++, j++)
                num_denorm->double_digits[i] = num->int_digits[j];
            // Копирование в дробную часть денормализованного дробной части исходного
            for (size_t i = rank_diff + num->int_len, j = 0; j < num->double_len; i++, j++)
                num_denorm->double_digits[i] = num->double_digits[j];
            // Целая часть равна нулю
            num_denorm->int_digits[0] = '0';
            num_denorm->int_len = 1;
        }
        else
        {
            // Копирование в целую часть денормализованного целой части исходного, отстающих от конца целой части больше, чем модуль порядка этого числа
            for (size_t i = 0; ((int) i) < -rank_diff; i++)
                num_denorm->int_digits[i] = num->int_digits[i];
            // Копирование оставшейся целой части исходного в дробную часть денормализованного
            for (size_t i = 0; i < num->int_len + rank_diff; i++)
                num_denorm->double_digits[i] = num->int_digits[-rank_diff + i];
            // Копирование в дробную часть денормализованного дробной части исходного
            for (size_t i = num->int_len + rank_diff, j = 0; j < num->double_len; i++, j++)
                num_denorm->double_digits[i] = num->double_digits[j];
            // Ограничение длины целой части денормализованного числа
            num_denorm->int_len = -rank_diff;
        }
        // Ограничение длины дробной части денормализованного числа
        num_denorm->double_len = num->double_len - num->order;
    }
    else // Если порядок числа равен 0
    {
        // Копирование целой части исходного в целую часть денормализованного
        for (size_t i = 0; i < num->int_len; i++)
            num_denorm->int_digits[i] = num->int_digits[i];
        // Копирование дробного части исходного в дробную часть денормализованного
        for (size_t i = 0; i < num->double_len; i++)
            num_denorm->double_digits[i] = num->double_digits[i];
        // Установка длины денормализованного числа
        num_denorm->int_len = num->int_len;
        num_denorm->double_len = num->double_len;
    }


    // Удаление ведущих нулей из целой части числа
    reduce_double_num_zeros(num_denorm);
    // Ограничение длины числа
    num_denorm->int_digits[num_denorm->int_len] = '\0';
    num_denorm->double_digits[num_denorm->double_len] = '\0';
    // Удаление незначащих нулей из дробной части денормализованного числа
    num_denorm->double_len -= calc_end_zeros(num_denorm->double_digits, num_denorm->double_len);
    num_denorm->double_digits[num_denorm->double_len] = '\0';
}

// Приведение дробного числа в нормализованную форму
int normalize_double(struct denormalized_double_t *num_denorm, struct double_num_t *num)
{
    // Установка знака для нормализованного числа
    num->is_negative = num_denorm->is_negative;
    // Сокращение ведущих нулей в целой части исходного числа
    reduce_double_num_zeros(num_denorm);
    int order = 0;
    char double_digits[MAX_MANTISSE_LEN + 1] = { '\0' };
    // Целая часть нормализованного числа равна нулю
    num->int_digits[0] = '0';
    num->int_digits[1] = '\0';
    num->int_len = 1;
    // Если в целой части исходного числа есть цифры отличные от нуля
    if (num_denorm->int_len > 1 || (num_denorm->int_len == 1 && num_denorm->int_digits[0] != '0'))
    {
        // Перевод этих цифр в список дробных, параллельно вычисляет порядок
        for (size_t i = 0; i < num_denorm->int_len; i++, order++)
        {
            if (i < MAX_MANTISSE_LEN)
                double_digits[i] = num_denorm->int_digits[i];
        }
        // Если переполнения порядка - ошибка
        if (order > MAX_ORDER)
            return ERR_RESULT_OUT_OF_RANGE;
        // Если максимальная длина мантиссы не превышена дописываем разряды из дробной части исходного
        for (size_t i = num_denorm->int_len, j = 0;
             i < MAX_MANTISSE_LEN && j < num_denorm->double_len;
             i++, j++)
            double_digits[i] = num_denorm->double_digits[j];
    }
    else // Если целая часть исходного равна нулю
    {
        // Вычисление кол-ва нулей в начале дробной части исходного
        for (size_t i = 0; i < num_denorm->double_len && num_denorm->double_digits[i] == '0'; i++, order--)
            ;
        // Если переполнения порядка - ошибка
        if (order < MIN_ORDER)
            return ERR_RESULT_OUT_OF_RANGE;
        // Смещение цифр из дробной части к нормализованному виду
        for (size_t i = 0, j = -order;
             i < MAX_MANTISSE_LEN && j < num_denorm->double_len;
             i++, j++)
            double_digits[i] = num_denorm->double_digits[j];
    }
    // Корректировка длины дробной части нормализованного числа
    num->double_len = strlen(double_digits);
    // Копирование дроби в нормализованное число
    strncpy(num->double_digits, double_digits, num->double_len);
    num->double_digits[num->double_len] = '\0';
    // Сохранение нового порядка числа
    num->order = order;
    // Округление числа
    reduce_double(num);
    // Убирает незначащие нули из дробной части нормализованного числа
    num->double_len -= calc_end_zeros(num->double_digits, num->double_len);
    // Если результат равен 0, устанавливает корректное отображение дроби
    if (num->double_len == 0)
    {
        num->double_len = 1;
        num->double_digits[0] = '0';
    }
    // Корректировка длины дробной части нормализованного числа
    num->double_digits[num->double_len] = '\0';
    // Если результат равен 0, порядок не важен
    if (num->int_digits[0] == '0' && num->double_digits[0] == '0' && num->double_len == 1)
        num->order = 0;
    return OK;
}

// Сокращение дробного числа
void reduce_double(struct double_num_t *num)
{
    // Только если длина числа превышает максимальную длину мантиссы
    if (num->double_len >= MAX_MANTISSE_LEN - 1)
    {
        bool extra_one = false;
        // Если последняя цифра больше 5, сокращаем
        if (((int) num->double_digits[MAX_MANTISSE_LEN - 1] - '0') >= 5)
        {
            num->double_digits[MAX_MANTISSE_LEN - 1] = '0';
            extra_one = true;
        }

        // Обработка числа, пока есть доп. 1 с предыдущего разряда
        for (size_t i = MAX_MANTISSE_LEN - 2; i != 0 && extra_one; i--)
        {
            char ch = num->double_digits[i];
            extra_one = false;
            // Если последняя цифра 9, сокращение продолжается
            if (ch == '9')
            {
                num->double_digits[i] = '0';
                extra_one = true;
            }
            else
                num->double_digits[i] = ch + 1;
        }

        // Повторение алгоритма сокращения для первого разряда дробной части
        if (extra_one)
        {
            char ch = num->double_digits[0];
            extra_one = false;
            if (ch == '9')
            {
                num->double_digits[0] = '0';
                extra_one = true;
            }
            else
                num->double_digits[0] = ch + 1;
        }

        // Если сокращение дошло до целой части, порядок увеличивается
        if (extra_one)
        {
            num->double_digits[0] = '1';
            (num->order)++;
        }
    }
}
