#include "op_table.h"

#include <math.h>

#include "op_calc.h"

// USER! (and future Nikita who will do smth here)
// If you wanna add a new operation, remember to:
// 1) Add op_code in enum OpType in tree/tree.h
// 2) Add CalcOp  in op_calc.cpp
// and your command will be ready to be used

const OpInfo OP_TABLE[TOTAL_OPS] =
{   
    {   ADD,      "+",    "ADD",  2,            {.binary = CalcAdd} },              // USER!!!!!!!!!!!
    {   SUB,      "-",    "SUB",  2,            {.binary = CalcSub} },              // DONT CHANGE THE ORDER!!!!!
    {   MUL,      "*",    "MUL",  2,            {.binary = CalcMul} },              // GET THE FUCK OUT!!!!!!!!!!
    {   DIV,      "/",    "DIV",  2,            {.binary = CalcDiv} },              // please
    {   POW,      "^",    "POW",  2,            {.binary =     pow} },
    {   SIN,    "sin",    "SIN",  1,            {.unary  =     sin} },
    {   COS,    "cos",    "COS",  1,            {.unary  =     cos} },
    {   TAN,    "tan",    "TAN",  1,            {.unary  =     tan} },
    {   COT,    "cot",    "COT",  1,            {.unary  = CalcCot} },
    {    LN,     "ln",     "LN",  1,            {.unary  =     log} },
    {ARCSIN, "arcsin", "ARCSIN",  1,            {.unary  =    asin} },
    {ARCCOS, "arccos", "ARCCOS",  1,            {.unary  =    acos} },
    {ARCTAN, "arctan", "ARCTAN",  1,            {.unary  =    atan} },
    {  SINH,   "sinh",   "SINH",  1,            {.unary  =    sinh} },
    {  COSH,   "cosh",   "COSH",  1,            {.unary  =    cosh} },
    {  TANH,   "tanh",   "TANH",  1,            {.unary  =    tanh} },
    {   EXP,    "exp",    "EXP",  1,            {.unary  =     exp} },
    {  SQRT,   "sqrt",   "SQRT",  1,            {.unary  =    sqrt} },
    {ASSIGN,      "=", "ASSIGN",  2,            {.binary =    NULL} },
    {    EQ,     "==",    "JNE",  2,            {.binary =    NULL} },  // jump if not equal
    {   AEQ,     ">=",    " JA",  2,            {.binary =    NULL} },
    {   BEQ,     "<=",     "JB",  2,            {.binary =    NULL} }, 
    {   NEQ,     "!=",     "JE",  2,            {.binary =    NULL} },  // jump if equal
    { BELOW,      "<",    "JBE",  2,            {.binary =    NULL} },
    { ABOVE,      ">",    "JAE",  2,            {.binary =    NULL} }



};