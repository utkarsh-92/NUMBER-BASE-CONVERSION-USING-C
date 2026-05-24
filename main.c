#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "converter.h"
#include "history.h"

static void remove_newline(char *text);
static void print_examples(void);
static void clear_input_buffer(void);
static int ask_to_continue(void);

int main(void)
{
    char number[MAX_INPUT_LENGTH];
    char result[MAX_INPUT_LENGTH];

    printf("========================================\n");
    printf("        Number Base Converter\n");
    printf("========================================\n");
    printf("Supported bases: 2 to 36\n");
    printf("Digits allowed: 0-9 and A-Z\n");
    printf("History file  : %s\n\n", HISTORY_FILE);

    print_examples();

    while (1)
    {
        int source_base;
        int target_base;
        int is_negative = 0;
        unsigned long long decimal_value = 0;

        printf("\nEnter number: ");
        if (fgets(number, sizeof(number), stdin) == NULL)
        {
            printf("Error: Could not read number.\n");
            return EXIT_FAILURE;
        }
        remove_newline(number);

        printf("Enter current/source base: ");
        if (scanf("%d", &source_base) != 1)
        {
            printf("Error: Source base must be a number.\n");
            clear_input_buffer();
            if (!ask_to_continue())
            {
                break;
            }
            continue;
        }

        printf("Enter target base: ");
        if (scanf("%d", &target_base) != 1)
        {
            printf("Error: Target base must be a number.\n");
            clear_input_buffer();
            if (!ask_to_continue())
            {
                break;
            }
            continue;
        }
        clear_input_buffer();

        if (!is_valid_base(source_base) || !is_valid_base(target_base))
        {
            printf("Error: Base must be between %d and %d.\n", MIN_BASE, MAX_BASE);
            if (!ask_to_continue())
            {
                break;
            }
            continue;
        }

        if (!validate_number(number, source_base))
        {
            printf("Error: '%s' is not valid for base %d.\n", number, source_base);
            if (!ask_to_continue())
            {
                break;
            }
            continue;
        }

        if (!convert_to_decimal(number, source_base, &decimal_value, &is_negative))
        {
            printf("Error: Number is too large for this beginner version.\n");
            printf("Try a smaller input number.\n");
            if (!ask_to_continue())
            {
                break;
            }
            continue;
        }

        convert_from_decimal(decimal_value, target_base, is_negative, result);

        printf("\n----------------------------------------\n");
        printf("Input number : %s\n", number);
        printf("From base    : %d\n", source_base);
        printf("To base      : %d\n", target_base);
        printf("Result       : %s\n", result);
        printf("----------------------------------------\n");

        if (save_conversion_history(number, source_base, target_base, result))
        {
            printf("Saved to     : %s\n", HISTORY_FILE);
        }
        else
        {
            printf("Warning: Could not save conversion history.\n");
        }

        if (!ask_to_continue())
        {
            break;
        }
    }

    printf("\nThank you for using Number Base Converter.\n");

    return EXIT_SUCCESS;
}

static void remove_newline(char *text)
{
    size_t length = strlen(text);

    if (length > 0 && text[length - 1] == '\n')
    {
        text[length - 1] = '\0';
    }
}

static void print_examples(void)
{
    printf("Examples:\n");
    printf("  Binary 1010 base 2 to base 10 = 10\n");
    printf("  Decimal 255 base 10 to base 16 = FF\n");
    printf("  Hexadecimal FF base 16 to base 2 = 11111111\n");
}

static void clear_input_buffer(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

static int ask_to_continue(void)
{
    char choice[16];

    printf("\nDo you want to convert another number? (y/n): ");
    if (fgets(choice, sizeof(choice), stdin) == NULL)
    {
        return 0;
    }

    return choice[0] == 'y' || choice[0] == 'Y';
}
