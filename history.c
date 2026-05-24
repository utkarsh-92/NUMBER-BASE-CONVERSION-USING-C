#include "history.h"

#include <stdio.h>

static int file_exists(const char *filename);

int save_conversion_history(const char *number, int source_base, int target_base, const char *result)
{
    int exists = file_exists(HISTORY_FILE);
    FILE *file = fopen(HISTORY_FILE, "a");

    if (file == NULL)
    {
        return 0;
    }

    if (!exists)
    {
        fprintf(file, "input_number,source_base,target_base,result\n");
    }

    fprintf(file, "%s,%d,%d,%s\n", number, source_base, target_base, result);
    fclose(file);
    return 1;
}

static int file_exists(const char *filename)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        return 0;
    }

    fclose(file);
    return 1;
}
