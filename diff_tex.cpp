#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

#include "diff_tex.h"
#include "diff_struct.h"

#define DEFINE_DSL
#include "dsl.h"

FILE *TEX_FILE_PTR = OpenTexFile();

const char *DEFAULT_TEX_FILE_NAME = "diff.tex";

FILE *OpenTexFile() {
    
    FILE *file_ptr = fopen(DEFAULT_TEX_FILE_NAME, "w");
    atexit(CloseTexFile);

    PrintTextHeader(file_ptr);
    return file_ptr;
}

void CloseTexFile() {

    PrintTexEnd();
    fclose(TEX_FILE_PTR);
    
    printf("Tex file closed succesfully\n");
}

void PrintTextHeader(FILE *file_ptr) {
    
    fprintf(file_ptr, 
            "\\documentclass[a4paper,12pt]{article}\n"
            "\\usepackage[a4paper,top=1.3cm,bottom=2cm,left=1.5cm,right=1.5cm,marginparwidth=0.75cm]{geometry}\n"
            "\\usepackage{cmap}\n"
            "\\usepackage{mathtext}\n"
            "\\usepackage[T2A]{fontenc}\n"
            "\\usepackage[utf8]{inputenc}\n"
            "\\usepackage[english,russian]{babel}\n"
            "\\usepackage{multirow}\n"
            "\\usepackage{graphicx}\n"
            "\\usepackage{wrapfig}\n"
            "\\usepackage{tabularx}\n"
            "\\usepackage{hyperref}\n"
            "\\usepackage[rgb]{xcolor}\n"
            "\\hypersetup{\ncolorlinks=true,urlcolor=blue\n}\n"
            "\\usepackage{amsmath,amsfonts,amssymb,amsthm,mathtools}\n"
            "\\usepackage{euscript}\n"
            "\\usepackage{mathrsfs}\n"
            "\\date{\\today}\n"
            "\\title{\\underline{Лабораторная работа \"Диффиренцирование фукнций\"}}\n"
            "\\author{Малеева Софья, Б01-505}\n"
            "\\begin{document}\n\n"
            "\\maketitle\n\\textbf{Изучение производных на примере деревьев}\n\n");
}

void PrintTexEnd() {
    
    fprintf(TEX_FILE_PTR, "\\end{document}");
}

void PrintDiffTreeInTex(DiffTree_t *tree) {

    assert(tree);

    fprintf(TEX_FILE_PTR, "\\begin{equation}\n");
    PrintDiffNodeInTex(tree->root);
    fprintf(TEX_FILE_PTR, "\n\\end{equation}\n");
}

void PrintDiffNodeInTex(DiffNode_t *node) {
    
    assert(node);

    if (node->type == NumberType) {
        fprintf(TEX_FILE_PTR, "%.0lf ", GET_NODE_NUM_VALUE(node));
        return;
    }

    if (node->type == VariableType) {
        fprintf(TEX_FILE_PTR, "%s", GET_VARIABLE_NAME(node));
        return;
    }

    if (node->type == OperationType) {
        switch (GET_OPERATION_TYPE(node)) {
            case DivisionOperation:
                fprintf(TEX_FILE_PTR, "\\frac{");
                PrintDiffNodeInTex(node->left);
                
                fprintf(TEX_FILE_PTR, "}{");
                PrintDiffNodeInTex(node->right);

                fprintf(TEX_FILE_PTR, "}");
                return;

            case MultiplicationOperation:
                PrintDiffNodeInTex(node->left);
                PrintDiffNodeInTex(node->right);

                return;

            case SubstractionOperation:
                fprintf(TEX_FILE_PTR, "(");
                PrintDiffNodeInTex(node->left);
                
                fprintf(TEX_FILE_PTR, "-");
                
                PrintDiffNodeInTex(node->right);
                fprintf(TEX_FILE_PTR, ")");

                return;

            case AddictionOperation:
                fprintf(TEX_FILE_PTR, "(");
                PrintDiffNodeInTex(node->left);
                
                fprintf(TEX_FILE_PTR, "+");
                
                PrintDiffNodeInTex(node->right);
                fprintf(TEX_FILE_PTR, ")");

                return;

            case PowOperation:
                fprintf(TEX_FILE_PTR, "(");
                PrintDiffNodeInTex(node->left);
                
                fprintf(TEX_FILE_PTR, "^");
                
                PrintDiffNodeInTex(node->right);
                fprintf(TEX_FILE_PTR, ")");

                return;

            case CosOperation:
                fprintf(TEX_FILE_PTR, "\\cos(");
                PrintDiffNodeInTex(node->left);
                fprintf(TEX_FILE_PTR, ")");

                return;

            case SinOperation:
                fprintf(TEX_FILE_PTR, "\\sin(");
                PrintDiffNodeInTex(node->left);
                fprintf(TEX_FILE_PTR, ")");

                return;

            default:
                return;
        }
    }

    return;
}

bool IfBracketNeed(DiffNode_t *parent_node, DiffNode_t *node) {

    assert(parent_node);
    assert(node);

    
}