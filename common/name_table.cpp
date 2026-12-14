#include "name_table.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../utils/PrintColor.h"

int NameTableCtor(NameTable* name_table, int capacity)
{
    assert(name_table);

    if (capacity < 0)
    {
        PRINT_RED("Error in %s, non-positive capacity\n", __func__);
        return 1;
    }

    VarInfo* given_memory = (VarInfo*)calloc(capacity, sizeof(VarInfo));

    if (given_memory == NULL)
    {
        PRINT_RED("Error in %s, allocation failure\n", __func__);
        return 1;
    }

    name_table->data = given_memory;
    name_table->size = 0;
    name_table->capacity = capacity;

    return 0;
}

int NameTableDtor(NameTable* name_table)
{
    if (name_table == NULL)
    {
        PRINT_RED("Cannot destroy NULL NameTable\n");
        return 1;
    }

    if (name_table->data != NULL)
    {
        free(name_table->data);
        name_table->data = NULL;
    }

    name_table->size = 0;
    name_table->capacity = 0;

    return 0;
}

int NameSetOrGet(NameTable* name_table, const char* name)
{
    assert(name_table);
    assert(name);

    for (int i = 0; i < name_table->size; i++)
    {
        if (strcmp(name, name_table->data[i].name) == 0)
        {
            return name_table->data[i].ram_idx;
        }
    }

    // name was no found

    if (name_table->size == name_table->capacity)
    {
        PRINT_RED("Too much variables for program - cannot hold it\n");
        return -1;
    }

    int ram_idx = name_table->size;

    name_table->data[name_table->size] = {.name = name, .ram_idx = ram_idx};
    name_table->size++;

    return ram_idx;
}