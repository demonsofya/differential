#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "diff_dump.h"
#include "diff_struct.h"
#include "diff.h"
#include "lib/math/mathematics.h"

//#include "TXlib.h"

const Operation_t* const OPERATIONS_ARRAY = FillOperationsArray();

Operation_t *FillOperationsArray() {

    static Operation_t tmp_operations_array[OperationsCount] = {};

    tmp_operations_array[AddictionOperation]      = { AddictionOperation,     "+", CountStringHashDJB2("+"), RunAddictionOperation      , Binary };
    tmp_operations_array[SubstractionOperation]   = { SubstractionOperation,  "-", CountStringHashDJB2("-"), RunSubstractionOperation   , Binary };
    tmp_operations_array[MultiplicationOperation] = { MultiplicationOperation,"*", CountStringHashDJB2("*"), RunMultuplicationOperation , Binary };
    tmp_operations_array[DivisionOperation]       = { DivisionOperation,      "/", CountStringHashDJB2("/"), RunDIvisionOperation       , Binary };

    return tmp_operations_array;
}

// TODO: dsl.h 

#define diffLeft(node) GetNodeDiffirential(node->left)
#define diffRight(node) GetNodeDiffirential(node->right)

#define copyRight(node) CopyNode(node->right)
#define copyLeft(node)  CopyNode(node->left)

#define Create_Add_Node_Op(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[AddictionOperation])

#define Create_Mul_Node_Op(node_1, node_2) \
    CreateNewOperationNode(OperationType, node_1, node_2, OPERATIONS_ARRAY[MultiplicationOperation])

#define NodeNumValue(node) node->value.num_type_value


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
            return CreateNewOperationNode(OperationType, diffLeft(node), diffRight(node), node->value.op_type_value);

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

// TODO: remove global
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

    curr_node->type = NumberType; // TODO: define GET_OPERATION_FUNC_PTR(curr_node)
    curr_node->value.num_type_value = curr_node->value.op_type_value.operation_func_ptr(new_left_node->value.num_type_value,
                                                                                        new_right_node->value.num_type_value);
    
    curr_node->left = NULL;
    curr_node->right = NULL;

    free(new_left_node);
    free(new_right_node);
    
    IsTreeChanged = true;

    return curr_node;
}

DiffNode_t *DeleteUselessElements(DiffNode_t *curr_node) {

    assert(curr_node);

    if (curr_node->type != OperationType)
        return curr_node;

    if (curr_node->value.op_type_value.arguments_count == Unary)
        return curr_node;

    assert(curr_node->left);
    assert(curr_node->right);

    Operations operation_type = curr_node->value.op_type_value.operation_type;

    curr_node->left = DeleteUselessElements(curr_node->left);
    curr_node->right = DeleteUselessElements(curr_node->right);

// TODO: try to optimise node
    if (curr_node->left->type == NumberType) {
        if (CompareDoubles(curr_node->left->value.num_type_value, 0)) {
            if (operation_type == AddictionOperation || operation_type == SubstractionOperation) {
                DeleteNode(curr_node->left); 
                
                curr_node = CopyNode(curr_node->right);
                //free(curr_node->right);

                IsTreeChanged = true;
                return curr_node;
            }

            if (operation_type == MultiplicationOperation) {
                DeleteNode(curr_node->right);
                DeleteNode(curr_node->left);

                curr_node->type = NumberType;
                curr_node->value.num_type_value = 0;
                curr_node->left = NULL;
                curr_node->right = NULL;

                IsTreeChanged = true;
                return curr_node;
            }
        } else if (CompareDoubles(curr_node->left->value.num_type_value, 1)) {
            if (operation_type == MultiplicationOperation || operation_type == DivisionOperation) {
                DeleteNode(curr_node->left);
                
                curr_node = CopyNode(curr_node->right);
                //free(curr_node->right);

                IsTreeChanged = true;
                return curr_node;
            }    
        }
    }
    
    if (curr_node->right->type == NumberType) {
        if (CompareDoubles(curr_node->right->value.num_type_value, 0)) {
            if (operation_type == AddictionOperation || operation_type == SubstractionOperation) {
                DeleteNode(curr_node->right); 
                
                curr_node = CopyNode(curr_node->left);
                //free(curr_node->left);

                IsTreeChanged = true;
                return curr_node;
            }

            if (operation_type == MultiplicationOperation) {
                DeleteNode(curr_node->right);
                DeleteNode(curr_node->left);

                curr_node->type = NumberType;
                curr_node->value.num_type_value = 0;
                curr_node->left = NULL;
                curr_node->right = NULL;

                IsTreeChanged = true;
                return curr_node;
            }
        } else if (CompareDoubles(curr_node->right->value.num_type_value, 1)) {
            if (operation_type == MultiplicationOperation || operation_type == DivisionOperation) {
                DeleteNode(curr_node->right);
                
                curr_node = CopyNode(curr_node->left);
                //free(curr_node->left);

                IsTreeChanged = true;
                return curr_node;
            }    
        }
    }

    return curr_node;
}

DiffNode_t *TryToOptimiseNode(DiffNode_t *curr_node, bool *IsTreeChanged) {

    assert(curr_node);
    assert(IsTreeChanged);

    Operations operation_type = curr_node->value.op_type_value.operation_type;

    if (curr_node->left->type == NumberType) {
        if (CompareDoubles(NodeNumValue(curr_node->left), 0)) {
            if (operation_type == AddictionOperation || operation_type == SubstractionOperation)
                return DeleteOneNeitralElement(curr_node, curr_node->left, curr_node->right, IsTreeChanged);

            if (operation_type == MultiplicationOperation)
                return DeleteBothNeitralElementsAndChangeValueToZero(curr_node, IsTreeChanged);
        
        } else if (CompareDoubles(NodeNumValue(curr_node->left), 1)) 
            if (operation_type == MultiplicationOperation || operation_type == DivisionOperation)
                return DeleteOneNeitralElement(curr_node, curr_node->left, curr_node->right, IsTreeChanged);
        
    }

    if (curr_node->right->type == NumberType) {
        if (CompareDoubles(NodeNumValue(curr_node->right), 0)) {
            if (operation_type == AddictionOperation || operation_type == SubstractionOperation)
                return DeleteOneNeitralElement(curr_node, curr_node->right, curr_node->left, IsTreeChanged);

            if (operation_type == MultiplicationOperation)
                return DeleteBothNeitralElementsAndChangeValueToZero(curr_node, IsTreeChanged);
        
        } else if (CompareDoubles(NodeNumValue(curr_node->right), 1)) 
            if (operation_type == MultiplicationOperation || operation_type == DivisionOperation)
                return DeleteOneNeitralElement(curr_node, curr_node->right, curr_node->left, IsTreeChanged);    
    }
}

DiffNode_t *DeleteOneNeitralElement(DiffNode_t *parent_node, DiffNode_t *first_neitral_elem_node, DiffNode_t *second_node, bool *IsTreeChanged) {

    assert(parent_node);
    assert(first_neitral_elem_node);
    assert(second_node);
    assert(IsTreeChanged);

    DeleteNode(first_neitral_elem_node); 
                
    parent_node = CopyNode(second_node);
    free(second_node);

    *IsTreeChanged = true;
    return parent_node;
}

DiffNode_t *DeleteBothNeitralElementsAndChangeValueToZero(DiffNode_t *curr_node, bool *IsTreeChanged) {

    assert(curr_node);
    assert(IsTreeChanged);

    DeleteNode(curr_node->right);
    DeleteNode(curr_node->left);

    curr_node->type = NumberType;
    curr_node->value.num_type_value = 0;
    curr_node->left = NULL;
    curr_node->right = NULL;

    *IsTreeChanged = true;
    return curr_node; 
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