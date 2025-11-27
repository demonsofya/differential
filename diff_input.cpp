#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "lib\onegin\buffer.h"
#include "diff_struct.h"
#include "diff_dump.h"

#define INPUT_FILE_FOR_TREE "diff_input.txt"

// TODO: not global

//=============================================================================

DiffNode_t *GetDiffBaseFromFile() {

    size_t buffer_size = 0;
    char *buffer = GetBuffer(INPUT_FILE_FOR_TREE, &buffer_size);

    if (buffer == NULL) {
        printf("Input file error\n");
        return NULL;
    }

ON_DEBUG(buffer_begin = buffer);

    DiffVariable_t *variables_array = (DiffVariable_t *) calloc(1, sizeof(DiffVariable_t) * 1);
    unsigned int variables_count = 0;

    return ReadCurrNode(&buffer, variables_array, variables_count, NULL);
}

 //-----------------------------------------------------------------------------

void SkipSpaces(char **curr_pos) {

    assert(curr_pos);

    while (isspace(**curr_pos) && **curr_pos != '\0')
        (*curr_pos)++;

ON_DEBUG(Print_Curr_Input_Information(*curr_pos, "Dump after skipping spaces"));

}

//-----------------------------------------------------------------------------

DiffNode_t *ReadCurrNode(char **curr_symbol, DiffVariable_t *variables_array, unsigned int variables_count, DiffNode_t *parent_node) {

    assert(curr_symbol);

    SkipSpaces(curr_symbol);

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "Dump in the begin of recursion"));

    if (**curr_symbol == '(') { // TODO: read node info

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "Dump in the begin of reading new node"));

        DiffNode_t *new_node = (DiffNode_t *) calloc(1, sizeof(DiffNode_t));
        (*curr_symbol)++;

        new_node->parent = parent_node;

        bool filling_result = FillTypeAndValue(curr_symbol, new_node, variables_array, variables_count);

        if (filling_result == false) {
            fprintf(stderr, "Read from input file error: ERROR WITH READING VALUE\n");
            return NULL;
        }

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "Tree dump after creating new node without sons"));
ON_DEBUG(DifTreeDumpCreateGraphFile(new_node));

//ON_DEBUG(fprintf(SEREGA, "data is %s[%p]\n", new_node->value, &new_node->value));

        new_node->left = ReadCurrNode(curr_symbol, variables_array, variables_count, new_node);

        new_node->right = ReadCurrNode(curr_symbol, variables_array, variables_count, new_node);

        SkipSpaces(curr_symbol);

        if (**curr_symbol != ')') {
            fprintf(stderr, "Read from input file error: SYNTAX ERROR\n");
            return NULL;
        }

        (*curr_symbol)++;

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "Dump after reading new node"));
ON_DEBUG(DifTreeDumpCreateGraphFile(new_node));

        return new_node;
    }

    else { // TODO: read node nil

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "Dump before nil"));

        if (strncmp(*curr_symbol, "nil", strlen("nil")) == 0)
            *curr_symbol += strlen("nil");

        else
            fprintf(stderr, "Read from input file error: SYNTAX ERROR\n");

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "Dump after nil"));

        return NULL;
    }

    return NULL;
}

//-----------------------------------------------------------------------------

bool FillTypeAndValue(char **curr_symbol, DiffNode_t *curr_node, DiffVariable_t *variables_array, unsigned int variables_count) {

    assert(curr_symbol);
    assert(curr_node);

    SkipSpaces(curr_symbol);

    size_t data_len = 0;
    sscanf(*curr_symbol, " %*s%n", &data_len);

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "Dump before reading digit"));

    if (isdigit(**curr_symbol))
       return GetEndFillNumber(curr_symbol, curr_node, data_len);

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "Dump before reading operation"));

    char *data_string = GetNextWord(curr_symbol, data_len);
    int data_hash = CountStringHashDJB2(data_string);

    const Operation_t *curr_operation = CheckIfDataIsOperationAndReturnIt(data_string, data_hash);

    if (curr_operation != NULL)
        return FillOperation(curr_operation, curr_symbol, curr_node, data_len);

ON_DEBUG(Print_Curr_Input_Information(*curr_symbol, "Dump before reading variable"));

    DiffVariable_t *curr_variable = GetVariable(data_string, data_hash, variables_array, variables_count);

    if (curr_variable != NULL) 
        return FillVariable(curr_symbol, curr_node, curr_variable, data_len);

    return false;
}

bool FillVariable(char **curr_symbol, DiffNode_t *curr_node, DiffVariable_t *curr_variable, int data_len) {
    
    assert(curr_node);
    assert(curr_variable);
    assert(curr_variable);

    curr_node->type = VariableType;
    curr_node->value.variable_type_value = *curr_variable; 

    (*curr_symbol) += data_len;
    return true;
}

bool GetEndFillNumber(char **curr_symbol, DiffNode_t *curr_node, size_t data_len) {

    assert(curr_symbol);
    assert(curr_node);

    curr_node->type = NumberType;
    sscanf(*curr_symbol, " %lf", &(curr_node->value.num_type_value));
    
    (*curr_symbol) += data_len;
    return true;
}

bool FillOperation(const Operation_t *curr_operation, char **curr_symbol, DiffNode_t *curr_node, size_t data_len) {
    
    assert(curr_operation);
    assert(curr_symbol);
    assert(curr_node);

    curr_node->type = OperationType;
    curr_node->value.op_type_value = *curr_operation;

    (*curr_symbol) += data_len;
    return true;
}

char *GetNextWord(char **curr_symbol, size_t data_len) {

    assert(curr_symbol);

    char *data_string = (char *) calloc(data_len, sizeof(char));
    sscanf(*curr_symbol, " %s", data_string);    

    return data_string;
}

const Operation_t *CheckIfDataIsOperationAndReturnIt(char *data_string, int data_hash) {

    assert(data_string);

    for (int i = 0; i < OPERATIONS_COUNT; i++)
        if (data_hash == OPERATIONS_ARRAY[i].operation_hash)
            if (strcmp(data_string, OPERATIONS_ARRAY[i].operation_name) == 0)

                return &(OPERATIONS_ARRAY[i]);

    return NULL;
}

DiffVariable_t *GetVariable(char *data_string, int data_hash, DiffVariable_t *variables_array, unsigned int variables_count) {

    assert(data_string);

    for (int i = 0; i < variables_count; i++)
        if (data_hash == variables_array[i].variable_hash)
             return &(variables_array[i]);

    variables_count++;
    variables_array = (DiffVariable_t *) realloc(variables_array, sizeof(DiffVariable_t) * variables_count);

    variables_array[variables_count - 1] = {data_string, int(variables_count), CountStringHashDJB2(data_string), 0};
    return &(variables_array[variables_count - 1]);
}

//=============================================================================

int CountStringHashDJB2(const char *curr_string) {

    assert(curr_string);

    int curr_hash = 5381, curr_num = 0;

    while (curr_string[curr_num]) {
        curr_hash = ((curr_hash << 5) + curr_hash) + curr_string[curr_num];

        curr_num++;
    }

    return curr_hash;
}

