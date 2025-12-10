#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "reading.h"
#include "lib/onegin/buffer.h"
#include "diff_dump.h"
#include "diff_struct.h"
#include "diff.h"

#define DEFINE_DSL
#include "dsl.h"

#define SYNTAX_ERROR SyntaxError(__FILE__, __FUNCTION__, __LINE__)

#define INPUT_FILE_FOR_TREE "input.txt"

DiffNode_t *GetNumber(char **curr_symbol) {

    double val = 0;
    int data_len = 0;
    bool IsNumRead = false;

    SkipSpaces(curr_symbol);

    /*
    while ('0' <= **curr_symbol && **curr_symbol <= '9') {
        IsNumRead = true;

        val = val * 10 + ((**curr_symbol) - '0');
        (*curr_symbol)++;
    }
    */

    //if (IsNumRead == false)
    //    SyntaxError();


    if (sscanf(*curr_symbol, " %lf%n", &val, &data_len)) {
        DiffNode_t *new_node = CreateNewNumNode(NumberType, NULL, NULL, val);

        (*curr_symbol) += data_len;
        return new_node;
    }
    

    return NULL;
}

DiffTree_t *GetGraph(int *x_size, int *y_size) {

    size_t buffer_size = 0;
    char *buffer = GetBuffer(INPUT_FILE_FOR_TREE, &buffer_size);
ON_DEBUG(buffer_begin = buffer);
ON_DEBUG(fprintf(stderr, "%s", buffer));

    DiffNode_t *root = GetSubstractionOrAddiction(&buffer);

    if (buffer == NULL) {
        printf("Input file error\n");
        return NULL;
    }

    SkipSpaces(&buffer);

    if ((*buffer) != '$') {
       SYNTAX_ERROR; 
       return NULL;
    }

    (buffer)++;

    DiffTree_t *tree = (DiffTree_t *) calloc(1, sizeof(DiffTree_t));
    tree->root = root;

    SetNodeParent(tree->root, NULL);

ON_DEBUG(fprintf(stderr, "BUFFER IS THIS \n\n\n%s\n\n\n", buffer));
    SkipSpaces(&buffer);
    if (x_size != NULL && y_size != NULL)
        sscanf(buffer, " %d %d", x_size, y_size);

    //free(buffer);
    return tree;
}

DiffNode_t *GetSubstractionOrAddiction(char **curr_symbol) {

    assert(curr_symbol);
    SkipSpaces(curr_symbol);

    DiffNode_t *node = GetMultiplicationOrDivision(curr_symbol);

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, ""));

    while (**curr_symbol == '-' || **curr_symbol == '+') {

        DiffNode_t *new_node = NULL;

        if (**curr_symbol == '-')
            new_node = CreateNewOperationNode(OperationType, NULL, NULL, OPERATIONS_ARRAY[SubstractionOperation]);
        else    
            new_node = CreateNewOperationNode(OperationType, NULL, NULL, OPERATIONS_ARRAY[AddictionOperation]);

        assert(new_node);

        (*curr_symbol)++;
        
        new_node->left = CopyNode(node);

        new_node->right = GetMultiplicationOrDivision(curr_symbol);

        free(node);
        node = new_node;

        SkipSpaces(curr_symbol);
    }

    return node;
}

DiffNode_t *GetMultiplicationOrDivision(char **curr_symbol) {

    assert(curr_symbol);
    
    DiffNode_t *node = GetPow(curr_symbol);
    
    SkipSpaces(curr_symbol);
    while (**curr_symbol == '*' || **curr_symbol == '/') {

        DiffNode_t *new_node = NULL;

        if (**curr_symbol == '*')
            new_node = CreateNewOperationNode(OperationType, NULL, NULL, OPERATIONS_ARRAY[MultiplicationOperation]);
        else    
            new_node = CreateNewOperationNode(OperationType, NULL, NULL, OPERATIONS_ARRAY[DivisionOperation]);

        (*curr_symbol)++;

        assert(new_node);
        
        new_node->left = CopyNode(node);

        new_node->right = GetPow(curr_symbol);

        free(node);
        node = new_node;

        SkipSpaces(curr_symbol);
    }

    return node;
}

DiffNode_t *GetPow(char **curr_symbol) {

    assert(curr_symbol);

    DiffNode_t *node = GetBracket(curr_symbol);

    SkipSpaces(curr_symbol);

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "GET POW"));

    if (**curr_symbol == '^') {
        DiffNode_t *new_node = CreateNewOperationNode(OperationType, NULL, NULL, OPERATIONS_ARRAY[PowOperation]);  
        (*curr_symbol)++;

        new_node->left = CopyNode(node);
        new_node->right = GetBracket(curr_symbol);

        free(node);
        node = new_node;
    }

    return node;
}

DiffNode_t *GetBracket(char **curr_symbol) {

    assert(curr_symbol);
    SkipSpaces(curr_symbol);

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "GET BRACKET"));

    if (**curr_symbol == '(') {
        
        (*curr_symbol)++;
        DiffNode_t *node = GetSubstractionOrAddiction(curr_symbol);

        SkipSpaces(curr_symbol);
        if (**curr_symbol != ')') {
            SYNTAX_ERROR;
            return NULL;
        }    

        (*curr_symbol)++;
        return node;
    }

    if (isdigit(**curr_symbol))
        return GetNumber(curr_symbol);
    
    DiffNode_t *func_node = GetFunction(curr_symbol);
    if (func_node)
        return func_node;
    else   
        return GetVariable(curr_symbol);

    return NULL;
}

void SyntaxError(const char *file_name, const char *function_name, int line_number) {

    assert(file_name);
    assert(function_name);

    fprintf(stderr, "SYNTAX ERROR from %s at %s:%d\n\n", file_name, function_name, line_number);
    return;
}

DiffNode_t *GetFunction(char **curr_symbol) {

    assert(curr_symbol);

    size_t data_len = 0;
    sscanf(*curr_symbol, " %*[a-z]%n", &data_len);

    char *function_name = GetWord(curr_symbol, data_len);
    int function_hash = CountStringHashDJB2(function_name);

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "GETTING FUNCTION"));
ON_DEBUG(fprintf(stderr, "Curr command is %s hash is %d; function name is %s hash is %d\n", function_name, function_hash,
                                                                                            OPERATIONS_ARRAY[SinOperation].operation_name,
                                                                                            OPERATIONS_ARRAY[SinOperation].operation_hash));
ON_DEBUG(fprintf(stderr, "Operation count is %d\n", OPERATIONS_COUNT));

    for (int i = 0; i < OPERATIONS_COUNT; i++) {
        if (function_hash == OPERATIONS_ARRAY[i].operation_hash) {
            if (strcmp(function_name, OPERATIONS_ARRAY[i].operation_name) == 0) {
                DiffNode_t *new_node = CreateNewOperationNode(OperationType, NULL, NULL, OPERATIONS_ARRAY[i]);
                (*curr_symbol) += data_len;

                if (**curr_symbol != '(') {
                    SYNTAX_ERROR;
                    return NULL;
                }
                (*curr_symbol)++;

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "READING ARGUMENT IN FUNCTION"));
ON_DEBUG(fprintf(stderr, "function read"));

                new_node->left = GetSubstractionOrAddiction(curr_symbol);

                SkipSpaces(curr_symbol);
                if (**curr_symbol != ')') {
                    SYNTAX_ERROR;
                    return NULL;  
                } 
                (*curr_symbol)++;

                return new_node;
            }
        }
    }

    return NULL;
}

char *GetWord(char **curr_symbol, size_t data_len) {

    assert(curr_symbol);

    char *data_string = (char *) calloc(data_len, sizeof(char));
    
    SkipSpaces(curr_symbol);
    if (!sscanf(*curr_symbol, " %[A-Za-z]", data_string)) {
        SYNTAX_ERROR;
        return NULL;
    } 
    
ON_DEBUG(fprintf(stderr, "Curr word is %s\n\n", data_string));
    //(*curr_symbol) += data_len;

    return data_string;
}

DiffNode_t *GetVariable(char **curr_symbol) {

    assert(curr_symbol);
    SkipSpaces(curr_symbol);

    size_t first_data_len = 0;
    sscanf(*curr_symbol, " %*[A-Za-z]%n", &first_data_len);

    char *data = GetWord(curr_symbol, first_data_len);

    size_t second_data_len = 0;
    sscanf(*curr_symbol + first_data_len, "%*[A-Za-z0-9]%n", &second_data_len);

    if (second_data_len != 0) {
        data = (char *) realloc(data, sizeof(char) * (first_data_len + second_data_len)); // TODO: recalloc
        sscanf(*curr_symbol + first_data_len, "%*[A-Za-z0-9]", data + first_data_len);
    }

    int variable_hash = CountStringHashDJB2(data);
    for (int i = 0; i < variables_count; i++)
        if (variable_hash == variables_array[i].variable_hash) 
            if (strcmp(data, variables_array[i].variable_name) == 0) {
                DiffNode_t *new_node = CreateNewVariableNode(VariableType, NULL, NULL, &variables_array[i]);

                (*curr_symbol) += first_data_len + second_data_len;
                return new_node;
            }

    variables_count++;
    variables_array = (DiffVariable_t *) realloc(variables_array, sizeof(DiffVariable_t) * variables_count);
    variables_array[variables_count - 1] = {data, variables_count - 1, variable_hash, 0};      

    (*curr_symbol) += first_data_len;
    DiffNode_t *new_node = CreateNewVariableNode(VariableType, NULL, NULL, &variables_array[variables_count - 1]);
    return new_node;
}