#include "lexer.h"

#include <assert.h>
#include <stdio.h>

#include "../common/name_table.h"
#include "../common/op_table.h"
#include "../utils/FileTools.h"
#include "../utils/FloatTools.h"
#include "../utils/StringTools.h"

static int          TokenCtor              (Token* token, const char* val_buff, NameTable* name_table);

static int          TokenListCtor          (TokenList* token_list, int capacity);

static const char*  GetTokenType           (Token token);

static int          Tokenize               (const char* file_buff, TokenList* token_list);


int TokenizeFile(const char* filename, TokenList* token_list)
{
    assert(filename);
    assert(token_list);

    int size = GetFileSize(filename);

    char* file_buff = (char*)calloc(size + 1, sizeof(char));

    if (file_buff == NULL)
    {
        PRINT_RED("callocation failure in %s\n", __func__);
        return 1;
    }

    ReadFromFile(filename, file_buff, size);
    StripSpaces(file_buff);

    TokenListCtor(token_list, size + 1);

    Tokenize(file_buff, token_list);

    free(file_buff);

    return 0;
}

int TokenListDtor(TokenList* list)
{
    assert(list);

    free(list->data);
    list->data     = NULL;
    list->size     = 0;
    list->capacity = 0;
    list->pos      = 0;

    return 0;
}

bool IsCurrTokenOp(TokenList* token_list, OpType target_op)
{
    assert(token_list);

    Token curr = token_list->data[token_list->pos];
    return (curr.token_type == TOKEN_OP && curr.token_value.op_type == target_op);
}

int PrintTokenList(TokenList* token_list)
{
    assert(token_list);

    int size = token_list->size;

    for (int i = 0; i < size; i++)
    {
        Token curr_token = token_list->data[i];

        printf("Token #%d: type=%s\n", i, GetTokenType(curr_token));
    }

    return 0;
}

static int TokenCtor(Token* token, const char* val_buff, NameTable* name_table)
{
    assert(val_buff);
    assert(token);


    if (IsStrDouble(val_buff))
    {   
        token->token_type = TOKEN_NUM;
        token->token_value.num_val = strtod(val_buff, NULL);
        return 0;
    }

    if (strlen(val_buff) > 0)  // operator or variable or if statement or print_statement
    {
        if (strcmp(val_buff, "(") == 0) 
        {
            token->token_type = TOKEN_LPAREN;
            return 0;
        }

        if (strcmp(val_buff, ")") == 0)
        {
            token->token_type = TOKEN_RPAREN;
            return 0;
        }

        if (strcmp(val_buff, "{") == 0)
        {
            token->token_type = TOKEN_LBRACE;
            return 0;
        }

        if (strcmp(val_buff, "}") == 0)
        {
            token->token_type = TOKEN_RBRACE;
            return 0;
        }

        if (strcmp(val_buff, ";") == 0)
        {
            token->token_type = TOKEN_SEMICOLON;
            return 0;
        }

        if (strcmp(val_buff, "if") == 0)
        {
            token->token_type = TOKEN_IF;
            return 0;
        }

        if (strcmp(val_buff, "print") == 0)
        {
            token->token_type = TOKEN_PRINT;
            return 0;
        }

        for (int i = 0; i < TOTAL_OPS; i++)
        {
            if (strcmp(val_buff, OP_TABLE[i].designation) == 0)
            {
                token->token_type = TOKEN_OP;
                token->token_value.op_type = OP_TABLE[i].op;
                return 0;
            }
        }

        // otherwise it is a variable

        token->token_type = TOKEN_VAR;
        token->token_value.ram_idx = NameSetOrGet(name_table, strdup(val_buff));

        return 0;
    }

    return 1;  // could not get value
}

static int TokenListCtor(TokenList* token_list, int capacity)
{
    assert(token_list);

    Token* tokens_data = (Token*)calloc(capacity, sizeof(Token));

    if (tokens_data == NULL)
    {
        PRINT_RED("callocation failure in %s\n", __func__);
        return 1;
    }

    token_list->data = tokens_data;
    token_list->size = 0;
    token_list->capacity = capacity;
    token_list->pos = 0;

    token_list->name_table = (NameTable*)calloc(1, sizeof(NameTable));
    NameTableCtor(token_list->name_table, 256); //FIXME: magic number

    return 0;
}

static int Tokenize(const char* file_buff, TokenList* token_list)
{
    assert(file_buff);
    assert(token_list);

    token_list->size = 0;
    token_list->pos = 0;

    while (*file_buff != '\0')
    {
        Token* curr_token = &token_list->data[token_list->size];

        if (isdigit(*file_buff) || *file_buff == '.')  // cases like 3.1.4 will be processed by in TokenCtor in IsStrDouble
        {
            char num_buff[256] = {};
            int curr_idx = 0;
            while (isdigit(*file_buff) || *file_buff == '.')
            {
                num_buff[curr_idx] = *file_buff;
                curr_idx++;
                file_buff++;
            }
            num_buff[curr_idx] = '\0';

            if (TokenCtor(curr_token, num_buff, token_list->name_table) == 1)
            {
                PRINT_RED("Could not read token %c in %s\n", *file_buff, __func__);
                return 1;
            }

            token_list->size++;
        }

        else if (isalpha(*file_buff) || *file_buff == '_')
        {
            char word_buff[256] = {};
            int curr_idx = 0;
            while (isalnum(*file_buff) || *file_buff == '_') // if we got here, then first symbol is already not a digit hence it is a variable
            {
                word_buff[curr_idx] = *file_buff;
                curr_idx++;
                file_buff++;
            }

            word_buff[curr_idx] = '\0';
            if (TokenCtor(curr_token, word_buff, token_list->name_table) != 0)
            {
                PRINT_RED("Unknown word '%s' in %s\n", word_buff, __func__);
                return 1;
            }

            token_list->size++;
        }

        else
        {
            char val_buff[] = {*file_buff, '\0'};
            if (TokenCtor(curr_token, val_buff, token_list->name_table) == 1)
            {
                PRINT_RED("Could not read token %c in %s\n", *file_buff, __func__);
                return 1;
            }

            file_buff++;
            token_list->size++;
        }
    }

    token_list->data[token_list->size].token_type = TOKEN_END;

    return 0;
}



static const char* GetTokenType(Token token)
{
    #define CASE_ENUM(x) case x: return #x;

    switch (token.token_type)
    {
        CASE_ENUM(TOKEN_NUM)
        CASE_ENUM(TOKEN_VAR)
        CASE_ENUM(TOKEN_OP)
        CASE_ENUM(TOKEN_IF)
        CASE_ENUM(TOKEN_LPAREN)
        CASE_ENUM(TOKEN_RPAREN)
        CASE_ENUM(TOKEN_LBRACE)
        CASE_ENUM(TOKEN_RBRACE)
        CASE_ENUM(TOKEN_SEMICOLON)
        CASE_ENUM(TOKEN_END)
        default: return "UNKNOWN_TOKEN_TYPE";
    }

    #undef CASE_ENUM
}
