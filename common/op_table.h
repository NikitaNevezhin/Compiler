#ifndef OP_TABLE_H

#define OP_TABLE_H

#include "../tree/tree.h"

typedef double (*UnaryCalcFunc)(double);

typedef double (*BinaryCalcFunc)(double, double);

typedef Node*  (*DiffFunc)(const Node*, VarIdx);

typedef int    (*TexDumpFunc)(FILE*, Node*);

union CalcFunc
{
    UnaryCalcFunc  unary;
    BinaryCalcFunc binary;
};

struct OpInfo
{
    OpType op;
    const char* designation;
    const char* op_name;
    int arg_amount;

    CalcFunc    calc_func; // for functions that need it
};

extern const OpInfo OP_TABLE[TOTAL_OPS];

#endif