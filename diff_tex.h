#ifndef DIFF_TEX_H_INCLUDED
#define DIFF_TEX_H_INCLUDED

#include "diff_struct.h"

extern FILE *TEX_FILE_PTR;

#define PRINT_TREE_BEFORE_DIFFERENTIATION_IN_TEX(node)                                                \
    fprintf(TEX_FILE_PTR, "\\begin{equation} \\frac{d}{dx}");                                     \
    if (!IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, "(\n"); else fprintf(TEX_FILE_PTR, "\n");         \
    PrintDiffNodeInTex(node);                                                                         \
    if (!IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, ") = \n"); else fprintf(TEX_FILE_PTR, " = \n");   \

#define PRINT_TREE_AFTER_DIFFERENTIATION_IN_TEX(node)                   \
    PrintDiffNodeInTex(node);                                           \
    fprintf(TEX_FILE_PTR, "\n\\end{equation}\n");                       \

FILE *OpenTexFile();
void CloseTexFile();

void PrintTextHeader(FILE *file_ptr);
void PrintTexEnd();

void PrintDiffTreeInTex(DiffTree_t *tree, const char *message);
void PrintDiffNodeInTex(const DiffNode_t *node);

void PrintTex(const char *message);

bool IfBracketNeed(const DiffNode_t *parent_node, const DiffNode_t *node);

void PrintDiffTreeGraphInTexFile(DiffTree_t *tree, const char *image_title_string);
const char *CreateDiffTreeImageInPlot(DiffTree_t *tree, const char *title_string);
char *GetImageName();
void PrintDiffNodeInPlot(DiffNode_t *node, FILE *plot_file_ptr);

#endif