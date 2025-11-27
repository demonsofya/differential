#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "diff_dump.h"
#include "diff_struct.h"
#include "diff.h"
#include "lib/math/mathematics.h"
#include "diff_tex.h"

//#include "TXlib.h"

bool CheckIfOperationsArrayCorrect() {

    for (int i = 0; i < OPERATIONS_COUNT; i++)
        assert(OPERATIONS_ARRAY[i].operation_type == i);

    return true;
}

#define DEFINE_DSL
#include "dsl.h"

DiffTree_t *CreateDifferentialTree(DiffTree_t *tree) {

    assert(tree);

    DiffTree_t *diff_tree = (DiffTree_t *) calloc(1, sizeof(DiffTree_t));
    diff_tree->root = GetNodeDifferential(tree->root);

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

DiffNode_t *GetNodeDifferential(DiffNode_t *node) {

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

        case OperationType: {
            DiffNode_t *new_node =  DifferentialOperationNode(node);
            PRINT_TREE_BEFORE_DIFFERENTIATION_IN_TEX(node);
            PRINT_TREE_AFTER_DIFFERENTIATION_IN_TEX(new_node);

            return new_node;
        }

        default:
            return NULL;
    }

    return NULL;
}

DiffNode_t *DifferentialOperationNode(DiffNode_t *node) {

    assert(node);

    switch (GET_OPERATION_TYPE(node)) {
        case AddictionOperation:
            return ADD_(dL, dR);
        
        case SubstractionOperation:
            return SUB_(dL, dR);

        case MultiplicationOperation:
            return ADD_(MUL_(dL, cR), MUL_(cL, dR));

        case DivisionOperation:
            return DIV_(ADD_(MUL_(dL, cR), MUL_(cR, dL)), MUL_(cR, cR));

        case SinOperation:
            return MUL_(COS_(cL, NULL), dL);

        case CosOperation:
            return MUL_(SIN_(cL, NULL), MUL_(dL, CreateNumNode(-1)));

        case PowOperation:
            return MUL_(MUL_(CreateNumNode(GET_NODE_NUM_VALUE(node->right)), POW_(cL, CreateNumNode(GET_NODE_NUM_VALUE(node->right) - 1))), dL);

        default:
            return NULL;
    }

    return NULL;
}

#define UNDEF_DSL
#include "dsl.h"

DiffTree_t *SimplifyDiffTree(DiffTree_t *tree) {

    assert(tree);
    
    bool IsTreeChanged = true;

    while (IsTreeChanged) {

        IsTreeChanged = false;
        CountConstants(tree->root, &IsTreeChanged);
        
        DiffTreeDump(tree, __FILE__, __FUNCTION__, __LINE__,
                    "DUMP AFTER COUNTING CONSTANTS TREE", NoDiffError);

        tree->root = DeleteUselessElements(tree->root, &IsTreeChanged);
    }

    return tree;
}

DiffNode_t *CountConstants(DiffNode_t *curr_node, bool *IsTreeChanged) {

    assert(curr_node);

    DiffNode_t *new_left_node = NULL;
    DiffNode_t *new_right_node = NULL;

    if (curr_node->type == NumberType)
        return curr_node;

    if (curr_node->type == VariableType)
        return NULL;
    
    if (curr_node->left != NULL)
        new_left_node = CountConstants(curr_node->left, IsTreeChanged);

    if (curr_node->right != NULL)
        new_right_node = CountConstants(curr_node->right, IsTreeChanged);

    OperationArgumentsCount arguments_count_type = GET_OPERATION_ARGUMENTS_COUNT(curr_node);

    if ((arguments_count_type == Binary && (new_left_node == NULL || new_right_node == NULL)) ||
        (arguments_count_type == Unary  && new_left_node == NULL && new_right_node == NULL))
        return NULL;

    curr_node->type = NumberType;
    GET_NODE_NUM_VALUE(curr_node) = GET_OPERATION_FUNC_PTR(curr_node)(GET_NODE_NUM_VALUE(new_left_node), GET_NODE_NUM_VALUE(new_right_node));
    
    curr_node->left = NULL;
    curr_node->right = NULL;

    free(new_left_node);
    free(new_right_node);
    
    *IsTreeChanged = true;

    return curr_node;
}

DiffNode_t *DeleteUselessElements(DiffNode_t *curr_node, bool *IsTreeChanged) {

    assert(curr_node);

    if (curr_node->type != OperationType)
        return curr_node;

    if (GET_OPERATION_ARGUMENTS_COUNT(curr_node) == Unary)
        return curr_node;

    assert(curr_node->left);
    assert(curr_node->right);

    Operations operation_type = GET_OPERATION_TYPE(curr_node);

    curr_node->left = DeleteUselessElements(curr_node->left, IsTreeChanged);
    curr_node->right = DeleteUselessElements(curr_node->right, IsTreeChanged);

    return TryToOptimizeNode(curr_node, IsTreeChanged);
}

DiffNode_t *TryToOptimizeNode(DiffNode_t *curr_node, bool *IsTreeChanged) {

    assert(curr_node);
    assert(IsTreeChanged);

    Operations operation_type = curr_node->value.op_type_value.operation_type;

    if (curr_node->left->type == NumberType) {
        if (CompareDoubles(GET_NODE_NUM_VALUE(curr_node->left), 0)) {
            if (operation_type == AddictionOperation || operation_type == SubstractionOperation)
                return DeleteOneNeutralElement(curr_node, curr_node->left, curr_node->right, IsTreeChanged);

            if (operation_type == MultiplicationOperation)
                return DeleteBothNeutralElementsAndChangeValueToZero(curr_node, IsTreeChanged);
        
        } else if (CompareDoubles(GET_NODE_NUM_VALUE(curr_node->left), 1)) 
            if (operation_type == MultiplicationOperation || operation_type == DivisionOperation)
                return DeleteOneNeutralElement(curr_node, curr_node->left, curr_node->right, IsTreeChanged);
        
    }

    if (curr_node->right->type == NumberType) {
        if (CompareDoubles(GET_NODE_NUM_VALUE(curr_node->right), 0)) {
            if (operation_type == AddictionOperation || operation_type == SubstractionOperation)
                return DeleteOneNeutralElement(curr_node, curr_node->right, curr_node->left, IsTreeChanged);

            if (operation_type == MultiplicationOperation)
                return DeleteBothNeutralElementsAndChangeValueToZero(curr_node, IsTreeChanged);
        
        } else if (CompareDoubles(GET_NODE_NUM_VALUE(curr_node->right), 1)) 
            if (operation_type == MultiplicationOperation || operation_type == DivisionOperation || operation_type == PowOperation)
                return DeleteOneNeutralElement(curr_node, curr_node->right, curr_node->left, IsTreeChanged);    
    }

    return curr_node;
}

DiffNode_t *DeleteOneNeutralElement(DiffNode_t *parent_node, DiffNode_t *first_Neutral_elem_node, DiffNode_t *second_node, bool *IsTreeChanged) {

    assert(parent_node);
    assert(first_Neutral_elem_node);
    assert(second_node);
    assert(IsTreeChanged);

    DeleteNode(first_Neutral_elem_node); 
                
    parent_node = CopyNode(second_node);
    free(second_node);

    *IsTreeChanged = true;
    return parent_node;
}

DiffNode_t *DeleteBothNeutralElementsAndChangeValueToZero(DiffNode_t *curr_node, bool *IsTreeChanged) {

    assert(curr_node);
    assert(IsTreeChanged);

    DeleteNode(curr_node->right);
    DeleteNode(curr_node->left);

    curr_node->type = NumberType;
    GET_NODE_NUM_VALUE(curr_node) = 0;
    curr_node->left = NULL;
    curr_node->right = NULL;

    *IsTreeChanged = true;
    return curr_node; 
}

double RunAddictionOperation(double first_num, double second_num) {
   
    return first_num + second_num;
}

double RunMultiplicationOperation(double first_num, double second_num) {
    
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

double RunSinOperation(double first_num, double second_num) {
    return sin(first_num);   
}

double RunCosOperation(double first_num, double second_num) {
    return cos(first_num);   
}

double RunPowOperation(double first_num, double second_num) {
    return pow(first_num, second_num);
}

void DeleteNode(DiffNode_t *node) {

    assert(node);

    if (node->left != NULL)
        DeleteNode(node->left);

    if (node->right != NULL)
        DeleteNode(node->right);

    free(node);
}