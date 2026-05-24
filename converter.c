#include "converter.h"

#include <ctype.h>
#include <limits.h>
#include <string.h>

static int char_to_value(char ch);
static char value_to_char(int value);

int is_valid_base(int base)
{
    return base >= MIN_BASE && base <= MAX_BASE;
}

int validate_number(const char *number, int base)
{
    int i = 0;
    int digit_count = 0;

    if (number == NULL || number[0] == '\0')
    {
        return 0;
    }

    if (number[0] == '-')
    {
        i = 1;
    }

    for (; number[i] != '\0'; i++)
    {
        int digit_value = char_to_value(number[i]);

        if (digit_value < 0 || digit_value >= base)
        {
            return 0;
        }

        digit_count++;
    }

    return digit_count > 0;
}

int convert_to_decimal(const char *number, int source_base, unsigned long long *decimal_value, int *is_negative)
{
    int i = 0;
    unsigned long long value = 0;

    *is_negative = 0;

    if (number[0] == '-')
    {
        *is_negative = 1;
        i = 1;
    }

    for (; number[i] != '\0'; i++)
    {
        int digit_value = char_to_value(number[i]);

        if (value > (ULLONG_MAX - (unsigned long long)digit_value) / (unsigned long long)source_base)
        {
            return 0;
        }

        value = value * (unsigned long long)source_base + (unsigned long long)digit_value;
    }

    *decimal_value = value;
    return 1;
}

void convert_from_decimal(unsigned long long decimal_value, int target_base, int is_negative, char *result)
{
    char reversed[MAX_INPUT_LENGTH];
    int index = 0;
    int output_index = 0;

    if (decimal_value == 0)
    {
        strcpy(result, "0");
        return;
    }

    while (decimal_value > 0)
    {
        int remainder = (int)(decimal_value % (unsigned long long)target_base);
        reversed[index++] = value_to_char(remainder);
        decimal_value /= (unsigned long long)target_base;
    }

    if (is_negative)
    {
        result[output_index++] = '-';
    }

    while (index > 0)
    {
        result[output_index++] = reversed[--index];
    }

    result[output_index] = '\0';
}

static int char_to_value(char ch)
{
    ch = (char)toupper((unsigned char)ch);

    if (ch >= '0' && ch <= '9')
    {
        return ch - '0';
    }

    if (ch >= 'A' && ch <= 'Z')
    {
        return ch - 'A' + 10;
    }

    return -1;
}

static char value_to_char(int value)
{
    if (value >= 0 && value <= 9)
    {
        return (char)('0' + value);
    }

    return (char)('A' + value - 10);
}
