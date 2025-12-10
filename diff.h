#ifndef DIFF_H_INCLUDED
#define DIFF_H_INCLUDED

#include "diff_struct.h"
#include "diff_dump.h"

DiffNode_t *CreateNewNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, value_t value);
DiffNode_t *CopyNode(DiffNode_t *node);

DiffNode_t *CreateNewNumNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, double value);
DiffNode_t *CreateNewOperationNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, Operation_t value);
DiffNode_t *CreateNewVariableNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, DiffVariable_t *value);

DiffTree_t *CreateDifferentialTree(const DiffTree_t *tree);
DiffNode_t *GetNodeDifferential(DiffNode_t *node);

DiffNode_t *DifferentialOperationNode(DiffNode_t *node);

DiffNode_t *SimplifyDiffTree(DiffNode_t *node);

DiffNode_t *CountConstants(DiffNode_t *curr_node, bool *IsTreeChanged);

DiffNode_t *DeleteUselessElements(DiffNode_t *curr_node, bool *IsTreeChanged);
DiffNode_t *TryToOptimizeNode(DiffNode_t *curr_node, bool *IsTreeChanged);

DiffNode_t *DeleteOneNeutralElement(DiffNode_t *parent_node, DiffNode_t *first_Neutral_elem_node, DiffNode_t *second_node, bool *IsTreeChanged);
DiffNode_t *DeleteBothNeutralElementsAndChangeValueToZero(DiffNode_t *curr_node, bool *IsTreeChanged);

void DeleteNode(DiffNode_t *node);

double CountNodeValue(DiffNode_t* node);

DiffVariable_t *FillVariableValue(const char *variable_name, double variable_value);

DiffNode_t *SetNodeParent(DiffNode_t *node, DiffNode_t *parent);

DiffTree_t *CountTaylorSeries(const DiffTree_t *tree, int diff_count, double expansion_dot);
#endif // DIFF_H_INCLUDED