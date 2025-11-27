#ifndef DIFF_TEX_H_INCLUDED
#define DIFF_TEX_H_INCLUDED

#include "diff_struct.h"

extern FILE *TEX_FILE_PTR;

#define PRINT_TREE_BEFORE_DIFFERENTIATION_IN_TEX(node)                  \
    fprintf(TEX_FILE_PTR, "\\begin{equation} \\frac{d}{dx} (\n");        \
    PrintDiffNodeInTex(node);                                           \
    fprintf(TEX_FILE_PTR, ") = \n");                                    \

#define PRINT_TREE_AFTER_DIFFERENTIATION_IN_TEX(node)                   \
    PrintDiffNodeInTex(node);                                           \
    fprintf(TEX_FILE_PTR, "\n\\end{equation}\n");                       \

FILE *OpenTexFile();
void CloseTexFile();

void PrintTextHeader(FILE *file_ptr);
void PrintTexEnd();

void PrintDiffTreeInTex(DiffTree_t *tree);
void PrintDiffNodeInTex(DiffNode_t *node);

#endif