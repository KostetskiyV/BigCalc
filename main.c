// Вариант 4
// Поделить целое число на дробное
// 
// Целое число вводится в формате /-?m0/, где m0 набор цифровых символов длинной до 40.
// Ведущие нули в расчёты длинны не входят.
// Если число положительное знак '+' не ставится.
//
// Дробное число вводится в формате /-?m(.n)?(E(-|+)k)/,
// где m и n набор цифровых символов общей длинной до 40, k - целое число, 0 <= k <= 99999.
// Ведущие нули в расчёты длинны не входят.
// Если число положительное знак '+' не ставится.
//
// Ответ выводится в формате /-?0.n1(E(-|+)k1)?/,
// где n набор цифровых символов длинной до 40, k1 - целое число, 0 <= k1 <= 99999.
// Если k1 = 0, подвыражение /E(-|+)k1/ не пишется. Если число положительное знак '+' не ставится.
// 
// В случае, если нарушен формат ввода или программа не может вычислить результат,
// программа завершается ненулевым код, выводиться соответствующее сообщение об ошибке.


#include <stdio.h>
#include "io_manager.h"
#include "num.h"
#include "formatter.h"
#include "error_codes.h"

int main(void)
{
    // Сюда считывается делимое
    struct int_num_t numerator = { 0 };
    // Сюда считывается делитель, записывается нормализованный результат
    struct double_num_t denominator = { 0 }, res = { 0 };
    // Сюда записывается денормализованный делитель, денормализованный результат
    struct denormalized_double_t denominator_denormalized = { 0 }, res_denormalized = { 0 };
    // Сюда считывается пользовательский ввод
    char buf[MAX_INPUT_LEN];

    // Ввод делимого
    int rc = input(INPUT_INT_MESSAGE, buf, sizeof(buf));
    // Обработка ввода и запись в структурную переменную целого числа
    if (rc == OK)
        rc = parse_int(&numerator, buf);

    // Ввод делителя
    if (rc == OK)
        rc = input(INPUT_DOUBLE_MESSAGE, buf, sizeof(buf));
    // Обработка ввода и запись в структурную переменную дробного числа
    if (rc == OK)
        rc = parse_double(&denominator, buf);
    // Денормализация дробного числа
    if (rc == OK)
        denormalize_double(&denominator, &denominator_denormalized);

    // Деление чисел и запись результата в денормализованную структурную переменную
    if (rc == OK)
        rc = divide(&numerator, &denominator_denormalized, &res_denormalized);
    // Нормализация результата
    if (rc == OK)
        rc = normalize_double(&res_denormalized, &res);
    // Вывод результата
    if (rc == OK)
        print_double(&res);
    
    // Вывод ошибок
    if (rc == ERR_IO)
        printf("Input error!\n");
    else if (rc == ERR_LINE_BUFFER_TOO_SMALL)
        printf("Line lenght is too big!\n");
    else if (rc == ERR_PARSE_INT_ERROR)
        printf("Incorrect format of numerator!\n");
    else if (rc == ERR_PARSE_DOUBLE_ERROR)
        printf("Incorrect format of denominator!\n");
    else if (rc == ERR_RESULT_OUT_OF_RANGE)
        printf("Result is out of range!\n");
    else if (rc == ERR_DIVIDE_BY_ZERO)
        printf("Can`t divide on zero!\n");

    return rc;
}
