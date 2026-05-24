#ifndef CONVERTER_H
#define CONVERTER_H

#define MIN_BASE 2
#define MAX_BASE 36
#define MAX_INPUT_LENGTH 128

int is_valid_base(int base);
int validate_number(const char *number, int base);
int convert_to_decimal(const char *number, int source_base, unsigned long long *decimal_value, int *is_negative);
void convert_from_decimal(unsigned long long decimal_value, int target_base, int is_negative, char *result);

#endif
