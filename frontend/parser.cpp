#include "parser.h"

#include <assert.h>

#include "../common/dsl.h"
#include "../common/op_table.h"
#include "lexer.h"
#include "../utils/PrintColor.h"

// --------------------------------
//        HELPER FUNCTIONS
// --------------------------------

static Node*        ParseProgram           (TokenList* token_list);

static Node*        ParseBlock             (TokenList* token_list);

static Node*        ParseStatement         (TokenList* token_list);

static Node*        ParseIf                (TokenList* token_list);

static Node*        ParsePrint             (TokenList* token_list);

static Node*        ParseAssignment        (TokenList* token_list);

static Node*        ParseCondition         (TokenList* token_list);

static Node*        ParseExpression        (TokenList* token_list);

static Node*        ParseTerm              (TokenList* token_list);

static Node*        ParseUnary             (TokenList* token_list);

static Node*        ParsePower             (TokenList* token_list);

static Node*        ParseFactor            (TokenList* token_list);


int ParseTree(Tree* tree, const char* tree_filename)
{
    if (tree == NULL) PRINT_RED("tree is NULL!\n");
    assert(tree);
    assert(tree_filename);

    TokenList token_list = {};
    TokenizeFile(tree_filename, &token_list);

    tree->root = ParseProgram(&token_list);
    tree->name_table = token_list.name_table;

    TokenListDtor(&token_list); // name_table is not destroyed

    return 0;
}

static Node* ParseProgram(TokenList* token_list)
{
    assert(token_list);

    if (token_list->data[token_list->pos].token_type == TOKEN_END) return NULL;

    Node* left = ParseStatement(token_list);
    if (left == NULL) return NULL;

    while (token_list->data[token_list->pos].token_type != TOKEN_END)
    {
        Node* right = ParseStatement(token_list);
        if (right == NULL) return NULL;

        
        left = NewNode(STATEMENT_LINK, {}, left, right);
    }

    return left;
}

static Node* ParseBlock(TokenList* token_list)
{
    assert(token_list);

    if (token_list->data[token_list->pos].token_type != TOKEN_LBRACE)
    {
        PRINT_RED("Syntax error in %s: expected '{'\n", __func__);
        return NULL;
    }

    // skip '{'
    token_list->pos++;

    Node* left = ParseStatement(token_list);
    if (left == NULL) return NULL;

    while ( token_list->data[token_list->pos].token_type != TOKEN_RBRACE &&
            token_list->data[token_list->pos].token_type != TOKEN_END )
    {
        Node* right = ParseStatement(token_list);
        if (right == NULL) return NULL;

        left = NewNode(STATEMENT_LINK, {}, left, right);
    }

    if (token_list->data[token_list->pos].token_type != TOKEN_RBRACE)
    {
        PRINT_RED("Syntax error, expected '}' at the end of block - block was never closed\n");
        return NULL;
    }

    // skip '{'
    token_list->pos++;

    return left;
}

static Node* ParseStatement(TokenList* token_list)
{
    assert(token_list);

    Token curr_token = token_list->data[token_list->pos];

    if (curr_token.token_type == TOKEN_IF)
    {
        return ParseIf(token_list);
    }

    else if (curr_token.token_type == TOKEN_PRINT)
    {
        return ParsePrint(token_list);
    }

    return ParseAssignment(token_list);
}

static Node* ParseIf(TokenList* token_list)
{
    assert(token_list);

    // skip 'if'
    token_list->pos++;

    if (token_list->data[token_list->pos].token_type != TOKEN_LPAREN)
    {
        PRINT_RED("Syntax error in %s, expected '('\n", __func__);
        return NULL;
    }
    
    // skip '('
    token_list->pos++;

    Node* condition = ParseCondition(token_list);
    if (condition == NULL) return NULL;

    if (token_list->data[token_list->pos].token_type != TOKEN_RPAREN)
    {
        PRINT_RED("Syntax error in %s, expected ')'\n", __func__);
        return NULL;
    }

    // skip ')'
    token_list->pos++;

    Node* if_body = ParseBlock(token_list);
    if (if_body == NULL) return NULL;

    return NewNode(STATEMENT_IF, {}, condition, if_body);
}

static Node* ParsePrint(TokenList* token_list)
{
    assert(token_list);

    // skip 'print'
    token_list->pos++;

    if (token_list->data[token_list->pos].token_type != TOKEN_LPAREN)
    {
        PRINT_RED("Syntax error in %s, expected '('\n", __func__);
        return NULL;
    }

    // skip '('
    token_list->pos++;

    Node* expression = ParseExpression(token_list);
    if (expression == NULL) return NULL;

    if (token_list->data[token_list->pos].token_type != TOKEN_RPAREN)
    {
        PRINT_RED("Syntax error in %s, expected ')'\n", __func__);
        return NULL;
    }

    // skip ')'
    token_list->pos++;

    if (token_list->data[token_list->pos].token_type != TOKEN_SEMICOLON)
    {
        PRINT_RED("Syntax error, unfinished assignment statement on pos %d - expected ';'\n", token_list->pos);
        return NULL;
    }

    // skip ';'
    token_list->pos++;

    return NewNode(STATEMENT_PRINT, {}, expression, NULL);
}

static Node* ParseAssignment(TokenList* token_list)
{
    assert(token_list);

    Token var_token = token_list->data[token_list->pos];

    if (var_token.token_type != TOKEN_VAR)
    {
        PRINT_RED("Syntax error, cannot assign to non-variable on pos %d\n", token_list->pos);
        return NULL;
    }

    // skip variable
    token_list->pos++;

    if (!IsCurrTokenOp(token_list, ASSIGN))
    {
        PRINT_RED("Syntax error, expected '=' after variable on pos %d\n", token_list->pos);
        return NULL;
    }

    //skip '='
    token_list->pos++;

    Node* rvalue = ParseExpression(token_list);
    if (rvalue == NULL) return NULL;

    if (token_list->data[token_list->pos].token_type != TOKEN_SEMICOLON)
    {
        PRINT_RED("Syntax error, unfinished assignment statement on pos %d - expected ';'\n", token_list->pos);
        return NULL;
    }

    //skip ';'
    token_list->pos++;

    Node* lvalue = NewNode(VAR, {.ram_idx = var_token.token_value.ram_idx}, NULL, NULL);

    token_list->name_table->data[var_token.token_value.ram_idx].is_declared = true;

    return NewNode(OP, {.op_type = ASSIGN}, lvalue, rvalue);
}

static Node* ParseCondition(TokenList* token_list)
{
    assert(token_list);

    Node* left = ParseExpression(token_list);
    if (left == NULL) return NULL;

    //FIXME: checks for any operator, must check for comparison
    if (token_list->data[token_list->pos].token_type != TOKEN_OP) // for cases like if (x) {...}
    {
        return left;
    }

    OpType op = token_list->data[token_list->pos].token_value.op_type;
    token_list->pos++;

    Node* right = ParseExpression(token_list);
    if (right == NULL) return NULL;

    return NewNode(OP, {.op_type = op}, left, right);
}

static Node* ParseExpression(TokenList* token_list)
{
    assert(token_list);
    

    Node* left = ParseTerm(token_list);
    if (left == NULL) return NULL;

    while (IsCurrTokenOp(token_list, ADD) || IsCurrTokenOp(token_list, SUB))
    {
        NodeVal op_val = token_list->data[token_list->pos].token_value;
        token_list->pos++;

        Node* right = ParseTerm(token_list);
        if (right == NULL) return NULL;

        
        left = NewNode(OP, op_val, left, right);
    }

    return left;
}


static Node* ParseTerm(TokenList* token_list)
{
    assert(token_list);
    

    Node* left = ParseUnary(token_list);
    if (left == NULL) return NULL;

    while (IsCurrTokenOp(token_list, DIV) || IsCurrTokenOp(token_list, MUL))
    {
        NodeVal op_val = token_list->data[token_list->pos].token_value;
        token_list->pos++;

        Node* right = ParseUnary(token_list);
        if (right == NULL) return NULL;

        
        left = NewNode(OP, op_val, left, right);
    }

    return left;
}

static Node* ParseUnary(TokenList* token_list)
{
    assert(token_list);
    

    if (token_list->data[token_list->pos].token_type == TOKEN_OP &&
        token_list->data[token_list->pos].token_value.op_type == SUB)
    {
        token_list->pos++;
        return _NEG(ParsePower(token_list));
    }

    return ParsePower(token_list);
}

static Node* ParsePower(TokenList* token_list)
{
    assert(token_list);
    

    Node* left = ParseFactor(token_list);
    if (left == NULL) return NULL;

    if (IsCurrTokenOp(token_list, POW))
    {
        NodeVal op_val = token_list->data[token_list->pos].token_value;
        token_list->pos++;

        Node* right = ParsePower(token_list);
        if (right == NULL) return NULL;

        
        left = NewNode(OP, op_val, left, right);
    }

    return left;
}

static Node* ParseFactor(TokenList* token_list)
{
    assert(token_list);
    

    Token curr_token = token_list->data[token_list->pos];

    switch (curr_token.token_type)
    {
        case TOKEN_NUM:
        {
            token_list->pos++;
            
            return NewNode(NUM, curr_token.token_value, NULL, NULL);
        }

        case TOKEN_VAR:
        {
            if (token_list->name_table->data[curr_token.token_value.ram_idx].is_declared == false)
            {
                PRINT_RED
                (
                    "Declaration error, variable <%s> used before declaration\n", 
                    token_list->name_table->data[curr_token.token_value.ram_idx].name
                );

                return NULL;
            }
            
            token_list->pos++;
            
            return NewNode(VAR, curr_token.token_value, NULL, NULL);
        }

        case TOKEN_LPAREN:
        {
            token_list->pos++;
            Node* node = ParseExpression(token_list);

            if (node == NULL) return NULL;
            
            // if expression was parsed but its opening paren was never closed
            if (token_list->data[token_list->pos].token_type != TOKEN_RPAREN)
            {
                PRINT_RED("Syntax error in %s: expected ')' on pos %d\n", __func__, token_list->pos);
                return NULL;
            }

            token_list->pos++;
            return node;
        }

        case TOKEN_OP:
        {
            OpType curr_op = curr_token.token_value.op_type;
            
            if (OP_TABLE[curr_op].arg_amount == 1)
            {
                token_list->pos++;
                if (token_list->data[token_list->pos].token_type != TOKEN_LPAREN)
                {
                    PRINT_RED("Syntax error in %s: expected '(' after sin\n", __func__);
                    return NULL;
                }

                token_list->pos++;
                Node* single_arg = ParseExpression(token_list);

                if (single_arg == NULL) return NULL;

                if (token_list->data[token_list->pos].token_type != TOKEN_RPAREN)
                {
                    PRINT_RED("Syntax error in %s: expected ')' on pos %d\n", __func__, token_list->pos);
                    return NULL;
                }

                token_list->pos++;
                
                return NewNode(OP, (NodeVal){.op_type = curr_op}, single_arg, NULL);
            }

            PRINT_RED("Got binary operation in ParseFactor - some syntax error\n");
            return NULL;
        }

        default:
        {
            PRINT_RED("IDK, some error in %s, I am tired of writing errors\n", __func__);
            return NULL;
        }
    }
}