#ifndef DIFF_H_INCLUDED
#define DIFF_H_INCLUDED

#include "diff_struct.h"
#include "diff_dump.h"

DiffNode_t *CreateNewNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, value_t value);
DiffNode_t *CopyNode(DiffNode_t *node);

DiffNode_t *CreateNewNumNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, double value);
DiffNode_t *CreateNewOperationNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, Operation_t value);
DiffNode_t *CreateNewVariableNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, DiffVariable_t value);

DiffTree_t *CreateDiffirentialTree(DiffTree_t *tree);
DiffNode_t *GetNodeDiffirential(DiffNode_t *node);

DiffNode_t *DiffirentialOperationNode(DiffNode_t *node);


DiffNode_t *CountConstants(DiffNode_t *curr_node);

DiffNode_t *DeleteUselessElements(DiffNode_t *curr_node);

double RunAddictionOperation(double first_num, double second_num);
double RunMultuplicationOperation(double first_num, double second_num);
double RunDIvisionOperation(double first_num, double second_num);
double RunSubstractionOperation(double first_num, double second_num);

void DeleteNode(DiffNode_t *node);

#endif // DIFF_H_INCLUDED