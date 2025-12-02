#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "diff_dump.h"
#include "diff_struct.h"
#include "diff.h"
#include "lib/math/mathematics.h"
#include "diff_tex.h"
#include "random_frases.h"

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

    SetNodeParent(diff_tree->root, NULL);
    //SetNodeParent(tree->root, NULL);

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

DiffNode_t *CreateNewVariableNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, DiffVariable_t *value) {
    
    DiffNode_t *new_node = (DiffNode_t *) calloc(1, sizeof(DiffNode_t));
    value_t new_value = {};
    new_value.variable_type_value = value;
    *new_node = {type, left, right, new_value};

    return new_node;
}

DiffNode_t *CopyNode(DiffNode_t *node) {

    assert(node);
    
    return CreateNewNode(node->type, node->left, node->right, node->value);
}

DiffNode_t *GetNodeDifferential(const DiffNode_t *node) {

    assert(node);
    
    DiffNode_t *diff_node = (DiffNode_t *) calloc(1, sizeof(DiffNode_t));
    
    switch (node->type) {
        case NumberType:
            diff_node = CreateNumNode(0);
            //*diff_node = {NumberType, NULL, NULL, };
            return diff_node;

        case VariableType: {
            diff_node = CreateNumNode(1);
            return diff_node;
        }

        case OperationType: {

ON_DEBUG(DifTreeDumpCreateGraphFile(node));

            DiffNode_t *new_node =  DifferentialOperationNode(node);
            assert(new_node);

ON_DEBUG(DifTreeDumpCreateGraphFile(node));
ON_DEBUG(DifTreeDumpCreateGraphFile(new_node));
ON_DEBUG(fprintf(stderr, "Phrases size %ld simplify phrases size %ld\n", PHRASES_SIZE, SIMPLIFY_PHRASES_SIZE));
            
            PrintTex(PHRASES[rand() % PHRASES_SIZE]);
            PRINT_TREE_BEFORE_DIFFERENTIATION_IN_TEX(node);
            PRINT_TREE_AFTER_DIFFERENTIATION_IN_TEX(new_node);

            PrintTex(SIMPLIFY_PHRASES[rand() % SIMPLIFY_PHRASES_SIZE]);
            new_node = SimplifyDiffTree(new_node);

            PRINT_TREE_BEFORE_DIFFERENTIATION_IN_TEX(node);
            PRINT_TREE_AFTER_DIFFERENTIATION_IN_TEX(new_node);

ON_DEBUG(DifTreeDumpCreateGraphFile(new_node));
ON_DEBUG(DifTreeDumpCreateGraphFile(node));
            //CountConstants(new_node, &IsTreeChanged);

            //TryToOptimizeNode(tree)

            return new_node;
        }

        default:
            return NULL;
    }

    return NULL;
}

DiffNode_t *DifferentialOperationNode(const DiffNode_t *node) {

    assert(node);

//ON_DEBUG(DifTreeDumpCreateGraphFile(node));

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

        case CosHyperbolicOperation:
            return MUL_(SHIN_(cL, NULL), dL);

        case SinHyperbolicOperation:
            return MUL_(CHOS_(cL, NULL), dL);

        case TanOperation:
            return MUL_(DIV_(CreateNumNode(1), POW_(COS_(cL, NULL), CreateNumNode(2))), dL);

        case TanHyperbolicOperation:
            return MUL_(DIV_(CreateNumNode(1), POW_(CHOS_(cL, NULL), CreateNumNode(2))), dL);

        case ArcSinOperation:
            return MUL_(DIV_(CreateNumNode(1), POW_(SUB_(CreateNumNode(1), POW_(cL, CreateNumNode(2))), CreateNumNode(0.5))), dL);

        case ArcCosOperation:
            return MUL_(DIV_(CreateNumNode(-1), POW_(SUB_(CreateNumNode(1), POW_(cL, CreateNumNode(2))), CreateNumNode(0.5))), dL);

        case ArcTanOperation:
            return MUL_(DIV_(CreateNumNode(1), ADD_(CreateNumNode(1), POW_(cL, CreateNumNode(2)))), dL);

        default:
            return NULL;
    }

    return NULL;
}

#define UNDEF_DSL
#include "dsl.h"

DiffNode_t *SimplifyDiffTree(DiffNode_t *node) {

    assert(node);
    
    bool IsTreeChanged = true;

    while (IsTreeChanged) {

        IsTreeChanged = false;
        CountConstants(node, &IsTreeChanged);
        
        //DiffTreeDump(tree, __FILE__, __FUNCTION__, __LINE__,
        //            "DUMP AFTER COUNTING CONSTANTS TREE", NoDiffError);

        node = DeleteUselessElements(node, &IsTreeChanged);
    }

    return node;
}

DiffNode_t *CountConstants(DiffNode_t *curr_node, bool *IsTreeChanged) {

    assert(curr_node);
    assert(IsTreeChanged);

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
    assert(IsTreeChanged);

    if (curr_node->type != OperationType)
        return curr_node;

    if (GET_OPERATION_ARGUMENTS_COUNT(curr_node) == Unary)
        return curr_node;

    assert(curr_node->left);
    assert(curr_node->right);

    //Operations operation_type = GET_OPERATION_TYPE(curr_node);

    curr_node->left = DeleteUselessElements(curr_node->left, IsTreeChanged);
    curr_node->right = DeleteUselessElements(curr_node->right, IsTreeChanged);

    return TryToOptimizeNode(curr_node, IsTreeChanged);
}

DiffNode_t *TryToOptimizeNode(DiffNode_t *curr_node, bool *IsTreeChanged) {

    assert(curr_node);
    assert(IsTreeChanged);

    if (curr_node->type != OperationType)
        return curr_node;

    Operations operation_type = curr_node->value.op_type_value.operation_type;

    if (curr_node->left != NULL) {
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
    }

    if (curr_node->right != NULL) {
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

double RunArcSinOperation(double first_num, double second_num) {

    return asin(first_num);
}

double RunArcCosOperation(double first_num, double second_num) {

    return acos(first_num);
}

double RunArcTanOperation(double first_num, double second_num) {

    return atan(first_num);
}

double RunAddictionOperation(double first_num, double second_num) {
   
    return first_num + second_num;
}

double RunMultiplicationOperation(double first_num, double second_num) {
    
    return first_num * second_num;
}

double RunDIvisionOperation(double first_num, double second_num) {

    assert(second_num);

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

double RunSinHyperbolicOperation(double first_num, double second_num) {
    return sinh(first_num);
}

double RunCosHyperbolicOperation(double first_num, double second_num) {
    return cosh(first_num);
}

double RunTanOperation(double first_num, double second_num) {
    return tan(first_num);
}

double RunTanHyperbolicOperation(double first_num, double second_num) {
    return tanh(first_num);
}


void DeleteNode(DiffNode_t *node) {

    assert(node);

    if (node->left != NULL)
        DeleteNode(node->left);

    if (node->right != NULL)
        DeleteNode(node->right);

    free(node);
}

//=============================================================

double CountNodeValue(DiffNode_t* node) {
    
    if (node == NULL)
        return 0;

ON_DEBUG(DifTreeDumpCreateGraphFile(node));

    switch(node->type) {
        case NumberType:
            return GET_NODE_NUM_VALUE(node);

        case VariableType:
            return GET_VARIABLE_VALUE(node);

        case OperationType:
            return GET_OPERATION_FUNC_PTR(node)(CountNodeValue(node->left), CountNodeValue(node->right));

        default:
            return 0;
    }
}

void FillVariableValue(const char *variable_name, double variable_value) {

    assert(variable_name);

    int variable_hash = CountStringHashDJB2(variable_name);

    for (unsigned int i = 0; i < variables_count; i++)
        if (variable_hash == variables_array[i].variable_hash)
            if (strcmp(variable_name, variables_array[i].variable_name) == 0) {
                
                variables_array[i].variable_value = variable_value;
                return;
            }

    printf("Variable didn't find\n\n");
    return;
}


DiffNode_t *SetNodeParent(DiffNode_t *node, DiffNode_t *parent) {

    if (node == NULL)
        return NULL;

    node->parent = parent;

    SetNodeParent(node->left, node);
    SetNodeParent(node->right, node);

    return node;
}