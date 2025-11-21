#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

#include "diff_dump.h"
#include "diff_struct.h"
#include "diff.h"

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