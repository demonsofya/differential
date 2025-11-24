#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "diff_dump.h"
#include "diff_struct.h"
#include "diff.h"
#include "lib/math/mathematics.h"

Operation_t OPERATIONS_ARRAY[OperationsCount] = {};
bool fill_result = FillOperationsArray();

bool FillOperationsArray() {

    OPERATIONS_ARRAY[AddictionOperation]      = { AddictionOperation,     "+", CountStringHashDJB2("+"), RunAddictionOperation      , Binary };
    OPERATIONS_ARRAY[SubstractionOperation]   = { SubstractionOperation,  "-", CountStringHashDJB2("-"), RunSubstractionOperation   , Binary };
    OPERATIONS_ARRAY[MultiplicationOperation] = { MultiplicationOperation,"*", CountStringHashDJB2("*"), RunMultuplicationOperation , Binary };
    OPERATIONS_ARRAY[DivisionOperation]       = { DivisionOperation,      "/", CountStringHashDJB2("/"), RunDIvisionOperation       , Binary };

    return true;
}

#define diffLeft(node) GetNodeDiffirential(node->left)
#define diffRight(node) GetNodeDiffirential(node->right)

#define copyRight(node) CopyNode(node->right)
#define copyLeft(node)  CopyNode(node->left)

#define Create_Add_Node_Op(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[AddictionOperation])

#define Create_Mul_Node_Op(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[MultiplicationOperation])


DiffTree_t *CreateDiffirentialTree(DiffTree_t *tree) {

    assert(tree);

    DiffTree_t *diff_tree = (DiffTree_t *) calloc(1, sizeof(DiffTree_t));
    diff_tree->root = GetNodeDiffirential(tree->root);

    return diff_tree;
}

DiffNode_t *CreateNewNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, value_t value) {
    
    DiffNode_t *new_node = (DiffNode_t *) calloc(1, sizeof(DiffNode_t));
    *new_node = {type, left, right, value};

    return new_node;
}

DiffNode_t *CreateNewNumNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, double value) {
    
    DiffNode_t *new_node = (DiffNode_t *) calloc(1, sizeof(DiffNode_t));
    value_t new_value = {};
    new_value.num_type_value = value;
    *new_node = {type, left, right, new_value};

    return new_node;
}

DiffNode_t *CreateNewOperationNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, Operation_t value) {
    
    DiffNode_t *new_node = (DiffNode_t *) calloc(1, sizeof(DiffNode_t));
    value_t new_value = {};
    new_value.op_type_value = value;
    *new_node = {type, left, right, new_value};

    return new_node;
}

DiffNode_t *CreateNewVariableNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, DiffVariable_t value) {
    
    DiffNode_t *new_node = (DiffNode_t *) calloc(1, sizeof(DiffNode_t));
    value_t new_value = {};
    new_value.variable_type_value = value;
    *new_node = {type, left, right, new_value};

    return new_node;
}

DiffNode_t *CopyNode(DiffNode_t *node) {
    
    return CreateNewNode(node->type, node->left, node->right, node->value);
}

DiffNode_t *GetNodeDiffirential(DiffNode_t *node) {

    assert(node);

    DiffNode_t *diff_node = (DiffNode_t *) calloc(1, sizeof(DiffNode_t));
    switch (node->type) {
        case NumberType:
            *diff_node = {NumberType, NULL, NULL, };
            return diff_node;

        case VariableType: {
            value_t new_value = {};
            new_value.num_type_value = 1;
            *diff_node = {NumberType, NULL, NULL, new_value};
            return diff_node;
        }

        case OperationType:
            return DiffirentialOperationNode(node);

        default:
            return NULL;
    }

    return NULL;
}

DiffNode_t *DiffirentialOperationNode(DiffNode_t *node) {

    assert(node);

    switch (node->value.op_type_value.operation_type) {
        case AddictionOperation:
            return CreateNewOperationNode(OperationType, diffLeft(node), diffRight(node), OPERATIONS_ARRAY[AddictionOperation]);

        case DivisionOperation:
            return CreateNewOperationNode(OperationType, diffLeft(node), diffRight(node), OPERATIONS_ARRAY[DivisionOperation]);

        case MultiplicationOperation:
            return Create_Add_Node_Op(Create_Mul_Node_Op(diffLeft(node), copyRight(node)), 
                                      Create_Mul_Node_Op(copyLeft(node), diffRight(node)));

        default:
            return NULL;
    }

    return NULL;
}

#undef diffLeft
#undef diffRight

#undef copyRight
#undef copyLeft

#undef Create_Add_Node_Op
#undef Create_Mul_Node_Op

bool IsTreeChanged = false;

DiffNode_t *CountConstants(DiffNode_t *curr_node) {

    assert(curr_node);

    DiffNode_t *new_left_node = NULL;
    DiffNode_t *new_right_node = NULL;

    if (curr_node->type == NumberType)
        return curr_node;

    if (curr_node->type == VariableType)
        return NULL;
    
    if (curr_node->left != NULL)
        new_left_node = CountConstants(curr_node->left);

    if (curr_node->right != NULL)
        new_right_node = CountConstants(curr_node->right);

    OperationArgumetsCount arguments_count_type = curr_node->value.op_type_value.arguments_count;

    if ((arguments_count_type == Binary && new_left_node == NULL || new_right_node == NULL) ||
        (arguments_count_type == Unary  && new_left_node == NULL && new_right_node == NULL))
        return NULL;

    curr_node->type = NumberType;
    curr_node->value.num_type_value = curr_node->value.op_type_value.operation_func_ptr(new_left_node->value.num_type_value, new_right_node->value.num_type_value);
    
    curr_node->left = NULL;
    curr_node->right = NULL;

    free(new_left_node);
    free(new_right_node);
    
    IsTreeChanged = true;

    return curr_node;
}

DiffNode_t *CountConstants(DiffNode_t *curr_node) {

    assert(curr_node);

    if (curr_node->type != OperationType)
        return NULL;

    if (curr_node->value.op_type_value.arguments_count == Unary)
        return NULL;

    assert(curr_node->left);
    assert(curr_node->right);

    Operations operation_type = curr_node->value.op_type_value.operation_type;

    curr_node->left = CountConstants(curr_node->left);
    curr_node->right = CountConstants(curr_node->right);

    if (curr_node->left->type == NumberType) {
        if (CompareDoubles(curr_node->left->value.num_type_value, 0)) {
            if (operation_type == AddictionOperation || operation_type == SubstractionOperation) {
                DeleteNode(curr_node->left); 
                
                curr_node = CopyNode(curr_node->right);
                free(curr_node->right);

                IsTreeChanged = true;
                return curr_node;
            }

            if (operation_type == MultiplicationOperation) {
                DeleteNode(curr_node->right);
                DeleteNode(curr_node->left);

                curr_node->type = NumberType;
                curr_node->value.num_type_value = 0;

                IsTreeChanged = true;
                return curr_node;
            }
        } else if (CompareDoubles(curr_node->left->value.num_type_value, 1)) {
            if (operation_type == MultiplicationOperation || operation_type == DivisionOperation) {
                DeleteNode(curr_node->left);

                curr_node = CopyNode(curr_node->right);
                free(curr_node->right);

                IsTreeChanged = true;
                return curr_node;
            }    
        }
    }
    
    if (curr_node->right->type)

    return NULL;
}

double RunAddictionOperation(double first_num, double second_num) {
    return first_num + second_num;
}

double RunMultuplicationOperation(double first_num, double second_num) {
    return first_num * second_num;
}

double RunDIvisionOperation(double first_num, double second_num) {

    if (second_num == NAN)
        return 0;

    return first_num / second_num;
}

double RunSubstractionOperation(double first_num, double second_num) {
    return first_num - second_num;
}

void DeleteNode(DiffNode_t *node) {

    assert(node);

    if (node->left != NULL)
        DeleteNode(node->left);

    if (node->right != NULL)
        DeleteNode(node->right);

    free(node);
}