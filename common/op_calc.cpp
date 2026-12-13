#include "op_calc.h"

#include <math.h>

#include "../utils/FloatTools.h"
#include "../utils/PrintColor.h"

double CalcAdd(double a, double b)
{
    return a + b;
}

double CalcSub(double a, double b)
{
    return a - b;
}

double CalcMul(double a, double b)
{
    return a * b;
}

double CalcDiv(double a, double b)
{
    if (IsFloatEqual(b, 0))
    {
        PRINT_RED("Zero division error in %s\n", __func__);
        return NAN;
    }

    return a / b;
}

double CalcCot(double arg)
{   
    if (IsFloatEqual(tan(arg), 0))
    {
        PRINT_RED("COT of given angle doesnt exist\n");
        return NAN;
    }
    
    return 1 / tan(arg);
}