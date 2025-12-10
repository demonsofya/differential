#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

#include "diff_tex.h"
#include "diff_struct.h"
#include "diff.h"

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

    const char *image_plot_name = GetImageName("jpg");
    const char *plot_file_name = GetImageName("plt");
    FILE *plot_file_ptr = fopen(plot_file_name, "w");

    assert(image_plot_name);
    assert(plot_file_ptr);

    fprintf(plot_file_ptr, "reset\nset terminal png size 800, 600\nset output \"%s\"\nset xlabel \"X\"\nset ylabel \"Y\"\nset title \"%s\" font \"Helvetica Bold, 20\"\nplot ",
                            image_plot_name, title_string);
    PrintDiffNodeInPlot(tree->root, plot_file_ptr);
    fprintf(plot_file_ptr, " lc rgb \"red\"\n");

    fclose(plot_file_ptr);

    system(plot_file_name);

    return image_plot_name;
}

char *GetImageName(const char *image_type) {

    static int image_number = 0;

    char *file_name = (char *) calloc(MAX_IMAGE_NAME_SIZE, sizeof(char));

    snprintf(file_name, MAX_IMAGE_NAME_SIZE, "DiffImageNumber_%d.%s", image_number, image_type);

    image_number++;

    return file_name;
}

void PrintDiffNodeInPlot(DiffNode_t *node, FILE *plot_file_ptr) {
    
    assert(node);
    assert(plot_file_ptr);

    if (node->type == NumberType) {
        fprintf(plot_file_ptr, "%.15g", GET_NODE_NUM_VALUE(node));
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
                fprintf(plot_file_ptr, "(");
                PrintDiffNodeInPlot(node->left, plot_file_ptr);
                
                fprintf(plot_file_ptr, ")**(");
                
                PrintDiffNodeInPlot(node->right, plot_file_ptr);
                fprintf(plot_file_ptr, ")");

                return;

            case SinOperation:
            case CosOperation:
                fprintf(plot_file_ptr, "%s", GET_OPERATION_NAME(node));
                fprintf(plot_file_ptr, "(");

                PrintDiffNodeInPlot(node->left, plot_file_ptr);
                fprintf(plot_file_ptr, ")");

                return;

            case NaturalLogarithmOperation:
                fprintf(plot_file_ptr, "log(");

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
        fprintf(TEX_FILE_PTR, "%.5g ", GET_NODE_NUM_VALUE(node));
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
                if (IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, "(");
                PrintDiffNodeInTex(node->left);
                
                fprintf(TEX_FILE_PTR, " %s ", GET_OPERATION_TEX_NAME(node));
                
                PrintDiffNodeInTex(node->right);
                if (IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, ")");

                return;

            case PowOperation:
                if (IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, "(");
                PrintDiffNodeInTex(node->left);
                
                fprintf(TEX_FILE_PTR, " %s ", GET_OPERATION_TEX_NAME(node));
                
                fprintf(TEX_FILE_PTR, "{");
                PrintDiffNodeInTex(node->right);
                fprintf(TEX_FILE_PTR, "}");
                if (IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, ")");

                return;

            case SinOperation:
            case CosOperation:
            case NaturalLogarithmOperation:
                fprintf(TEX_FILE_PTR, " %s ", GET_OPERATION_TEX_NAME(node));
                if (IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, "(");

                PrintDiffNodeInTex(node->left);
                if (IfBracketNeed(node->parent, node)) fprintf(TEX_FILE_PTR, ")");

                return;

            default:
                return;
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

void PrintTaylorSeriesInTex(DiffTree_t *tree, int max_diff_count, double expansion_dot, int x_size, int y_size) {

    assert(tree);

    fprintf(TEX_FILE_PTR, "\\newpage \n\\textbf{Разложение функции по тейлору до %d порядка}\n\n", max_diff_count);

    const char *image_plot_name = GetImageName("jpg");
    const char *plot_file_name = GetImageName("plt");
    FILE *plot_file_ptr = fopen(plot_file_name, "w");

    assert(image_plot_name);
    assert(plot_file_ptr);

    fprintf(plot_file_ptr, "reset\nset terminal png size 1080, 720\nset output \"%s\"\nset xlabel \"X\"\nset ylabel \"Y\"\nset title \"%s\""
                           "font \"Helvetica Bold, 20\"\nset multiplot\nset xrange [-%d:%d]\nset yrange [-%d:%d]\nset pointsize 4\n",
                            image_plot_name, "РАЗЛОЖЕНИЕ ПО ТЕЙЛОРУ", x_size, x_size, y_size, y_size);
    fprintf(plot_file_ptr, "plot ");
    PrintDiffNodeInPlot(tree->root, plot_file_ptr);
    fprintf(plot_file_ptr, " lc rgb \"black\"");

    for (int i = 1; i <= max_diff_count; i++) {
        fprintf(TEX_FILE_PTR, "\\newpage \n\\textbf{%d порядок}\n\n", i);

        fprintf(plot_file_ptr, "\nplot ");
        DiffTree_t *curr_taylor_tree = CountTaylorSeries(tree, i, expansion_dot);
        PrintDiffNodeInPlot(curr_taylor_tree->root, plot_file_ptr);
        
        curr_taylor_tree->root = SimplifyDiffTree(curr_taylor_tree->root);
        PrintDiffTreeInTex(curr_taylor_tree, "\\textbf{Итого:}\n\n");
        fprintf(plot_file_ptr, " lc rgb \"%s\" notitle", COLORS_ARRAY[i % COLORS_ARRAY_SIZE]);

        //DeleteNode(curr_taylor_tree->root);
        //free(curr_taylor_tree);

    }

    
    FillVariableValue("x", expansion_dot);
    double y_dot_coordinate = CountNodeValue(tree->root);
    fprintf(plot_file_ptr, ", '-' with points lc rgb \"black\"\n%.5g %.5g", expansion_dot, y_dot_coordinate);

    fclose(plot_file_ptr);

    system(plot_file_name);

    fprintf(TEX_FILE_PTR, 
            "\\begin{figure}[h]\n\\centering\n\\includegraphics[width=0.8\\linewidth]{%s}\n"
            "\\caption{Тейлорчик любименький}\\end{figure}", 
            image_plot_name);

}

