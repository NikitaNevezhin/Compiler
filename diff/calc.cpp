#include "calc.h"

#include <math.h>

#include "../utils/FloatTools.h"
#include "../common/op_table.h"

double CalcTree(Node* root, const double* var_values)
{
    assert(root);

    switch (root->node_type)
    {
        case NUM:
        {
            return root->val.num_val;
        }

        case VAR:
        {
            return var_values[root->val.var_idx];
        }

        case OP:
        {
            OpType op = root->val.op_type;
            int args = OP_TABLE[op].arg_amount;

            if (args == 2)
                return OP_TABLE[op].calc_func.binary(CalcTree(root->left,  var_values), 
                                                     CalcTree(root->right, var_values));

            else  // sin, cos, tg... do not have second arg
                return OP_TABLE[op].calc_func.unary(CalcTree(root->left, var_values));  
        }

        default: break;
    }

    return NAN;
}