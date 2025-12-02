#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

#include "diff_tex.h"
#include "diff_struct.h"

#define DEFINE_DSL
#include "dsl.h"

FILE *TEX_FILE_PTR = OpenTexFile();
#define DEFAULT_TEX_FILE_NAME  "diff.tex"

const int MAX_IMAGE_NAME_SIZE = 100;

FILE *OpenTexFile() {
    
    FILE *file_ptr = fopen(DEFAULT_TEX_FILE_NAME, "w");
    atexit(CloseTexFile);

    PrintTextHeader(file_ptr);
    return file_ptr;
}

void CloseTexFile() {

    PrintTexEnd();
    assert(TEX_FILE_PTR);
    fclose(TEX_FILE_PTR);

    system("pdfLaTex " DEFAULT_TEX_FILE_NAME);
    
    printf("Tex file closed successfully\n");
}

void PrintTextHeader(FILE *file_ptr) {

    assert(file_ptr);
    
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
            "\\title{\\underline{Лабораторная работа \"Дифференцирование функций\"}}\n"
            "\\author{Малеева Софья, Б01-505}\n"
            "\\begin{document}\n\n"
            "\\maketitle\n\\textbf{Изучение производных на примере деревьев}\n\n");
}

void PrintTexEnd() {
    
    fprintf(TEX_FILE_PTR, "\\end{document}");
}

void PrintDiffTreeInTex(DiffTree_t *tree, const char *message) {

    assert(tree);

    if (message != NULL)
        fprintf(TEX_FILE_PTR, "%s\n", message);     

    fprintf(TEX_FILE_PTR, "\\begin{equation}\n");
    PrintDiffNodeInTex(tree->root);
    fprintf(TEX_FILE_PTR, "\n\\end{equation}\n");
}

void PrintDiffTreeGraphInTexFile(DiffTree_t *tree, const char *image_title_string) {

    assert(tree);

    const char *image_plot_name = CreateDiffTreeImageInPlot(tree, image_title_string);

    assert(image_plot_name);

    fprintf(TEX_FILE_PTR, 
            "\\begin{figure}[h]\n\\centering\n\\includegraphics[width=0.8\\linewidth]{%s}\n"
            "\\caption{Чет там gnuplot накалякал}\\label{fig:mpr}\\end{figure}", 
            image_plot_name);
}

void PrintTex(const char *message) {
    
    assert(message);

    fprintf(TEX_FILE_PTR, "%s\n", message);
}

const char *CreateDiffTreeImageInPlot(DiffTree_t *tree, const char *title_string) {

    assert(tree);
    assert(title_string);

    const char *image_plot_name = GetImageName();
    FILE *plot_file_ptr = fopen("diff_plot_file.plt", "w");

    assert(image_plot_name);
    assert(plot_file_ptr);

    fprintf(plot_file_ptr, "reset\nset terminal png size 800, 600\nset output \"%s\"\nset xlabel \"X\"\nset ylabel \"Y\"\nset title \"%s\" font \"Helvetica Bold, 20\"\nplot ",
                            image_plot_name, title_string);
    PrintDiffNodeInPlot(tree->root, plot_file_ptr);
    fprintf(plot_file_ptr, " lc rgb \"red\"\n");

    fclose(plot_file_ptr);

    system("diff_plot_file.plt");

    return image_plot_name;
}

char *GetImageName() {

    static int image_number = 0;

    char *file_name = (char *) calloc(MAX_IMAGE_NAME_SIZE, sizeof(char));

    snprintf(file_name, MAX_IMAGE_NAME_SIZE, "DiffImageNumber_%d.jpg", image_number);

    image_number++;

    return file_name;
}

void PrintDiffNodeInPlot(DiffNode_t *node, FILE *plot_file_ptr) {
    
    assert(node);
    assert(plot_file_ptr);

    if (node->type == NumberType) {
        fprintf(plot_file_ptr, "%.0lf", GET_NODE_NUM_VALUE(node));
        return;
    }

    if (node->type == VariableType) {
        fprintf(plot_file_ptr, "%s", GET_VARIABLE_NAME(node));
        return;
    }

    if (node->type == OperationType) {
        switch (GET_OPERATION_TYPE(node)) {

            case MultiplicationOperation:
            case SubstractionOperation:
            case AddictionOperation:
            case DivisionOperation:
                fprintf(plot_file_ptr, "(");
                PrintDiffNodeInPlot(node->left, plot_file_ptr);
                
                fprintf(plot_file_ptr, ")%s(", GET_OPERATION_NAME(node));
                
                PrintDiffNodeInPlot(node->right, plot_file_ptr);
                fprintf(plot_file_ptr, ")");

                return;

            case PowOperation:
                if (IfBracketNeed(node->parent, node)) fprintf(plot_file_ptr, "(");
                PrintDiffNodeInPlot(node->left, plot_file_ptr);
                
                fprintf(plot_file_ptr, "**");
                
                PrintDiffNodeInPlot(node->right, plot_file_ptr);
                if (IfBracketNeed(node->parent, node)) fprintf(plot_file_ptr, ")");

                return;

            case SinOperation:
            case CosOperation:
                fprintf(plot_file_ptr, "%s", GET_OPERATION_NAME(node));
                fprintf(plot_file_ptr, "(");

                PrintDiffNodeInPlot(node->left, plot_file_ptr);
                fprintf(plot_file_ptr, ")");

                return;

            default:
                return;

        }
    }
}

void PrintDiffNodeInTex(const DiffNode_t *node) {
    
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
                fprintf(TEX_FILE_PTR, "%s{", GET_OPERATION_TEX_NAME(node));
                PrintDiffNodeInTex(node->left);
                
                fprintf(TEX_FILE_PTR, "}{");
                PrintDiffNodeInTex(node->right);

                fprintf(TEX_FILE_PTR, "}");
                return;

            case MultiplicationOperation:
            case SubstractionOperation:
            case AddictionOperation:
            case PowOperation:
                if (IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, "(");
                PrintDiffNodeInTex(node->left);
                
                fprintf(TEX_FILE_PTR, " %s ", GET_OPERATION_TEX_NAME(node));
                
                PrintDiffNodeInTex(node->right);
                if (IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, ")");

                return;

            case SinOperation:
            case CosOperation:
                fprintf(TEX_FILE_PTR, " %s ", GET_OPERATION_TEX_NAME(node));
                if (IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, "(");

                PrintDiffNodeInTex(node->left);
                if (IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, ")");

                return;

            default:
                return;

            /*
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

            */
        }
    }

    return;
}

bool IfBracketNeed(const DiffNode_t *parent_node, const DiffNode_t *node) {

    assert(node);

    if (parent_node == NULL)
        return false;

    int parent_operation = GET_OPERATION_TYPE(parent_node);
    int node_operation = GET_OPERATION_TYPE(node);

    if (parent_operation == SinOperation || parent_operation == CosOperation)
        return true;

    if (parent_operation == MultiplicationOperation)
        if (node_operation == SubstractionOperation || node_operation == AddictionOperation)
            return true;

    if (parent_operation == PowOperation)
        if (node_operation == MultiplicationOperation || node_operation == SubstractionOperation || node_operation == MultiplicationOperation)
            return true;

    return false;
    
}