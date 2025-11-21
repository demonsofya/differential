#ifndef DIFF_H_INCLUDED
#define DIFF_H_INCLUDED

#include "diff_struct.h"
#include "diff_dump.h"

DiffNode_t *CreateNewNode(DiffTypes type, DiffNode_t *left, DiffNode_t *right, value_t value);
DiffNode_t *CopyNode(DiffNode_t *node);

DiffTree_t *CreateDiffirentialTree(DiffTree_t *tree);
DiffNode_t *GetNodeDiffirential(DiffNode_t *node);

DiffNode_t *DiffirentialOperationNode(DiffNode_t *node);

#endif // DIFF_H_INCLUDED