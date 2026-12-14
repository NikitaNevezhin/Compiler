#ifndef NAME_TABLE_H

#define NAME_TABLE_H

#include <stdbool.h>

struct VarInfo
{
    const char* name;
    int ram_idx; 

    bool is_declared;
};

struct NameTable
{
    VarInfo* data;
    int size;
    int capacity;
};

int     NameTableCtor   (NameTable* name_table, int capacity);

int     NameTableDtor   (NameTable* name_table);

int     NameSetOrGet    (NameTable* name_table, const char* name);

#endif