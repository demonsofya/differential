#include <assert.h>

#include "diff_dump.h"
#include "diff_struct.h"
#include "diff.h"
#include "diff_tex.h"
#include "reading.h"

//#include "TXlib.h"

int main()
{
    int x_size = 10, y_size = 10;
    DiffTree_t *tree = GetGraph(&x_size, &y_size);

    PrintDiffTreeInTex(tree, "Итак: рассмотрим наш пример");

    DiffTreeDump(tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER READING TREE", NoDiffError);

    tree->root = SimplifyDiffTree(tree->root);
    DiffTreeDump(tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER SIMPLiFYING TREE", NoDiffError);

    PrintDiffTreeInTex(tree, "Упростим его. Вот черт, неужели ничего не изменилось?");
    
    DiffTreeDump(tree, __FILE__, __FUNCTION__, __LINE__,
                 "AVARAGE TREE DUMP", NoDiffError);

    PrintDiffTreeGraphInTexFile(tree, "before differentiation");

    DiffTreeDump(tree, __FILE__, __FUNCTION__, __LINE__,
                 "AVARAGE TREE DUMP", NoDiffError);

    DiffTree_t *diff_tree = CreateDifferentialTree(tree);
    DiffTreeDump(diff_tree, __FILE__, __FUNCTION__, __LINE__,
                 "DIFFERENTIAL TREE DUMP", NoDiffError);

    PrintDiffTreeInTex(diff_tree, "\\textbf{Производные я считать не шибко люблю, но чет такое мы получаем:}\n\n");

    DiffTreeDump(tree, __FILE__, __FUNCTION__, __LINE__,
                 "AVARAGE TREE DUMP", NoDiffError);

    PrintDiffTreeGraphInTexFile(diff_tree, "Differentiation result");

    FillVariableValue("x", 5);
    DiffTreeDump(diff_tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER 'x = 5'", NoDiffError);

    //assert(tree->root);
    DiffTreeDump(tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP BEFORE COUNTING TREE", NoDiffError);

    double result = CountNodeValue(tree->root);
    printf("Result is %.15g\n\n", result);
    //,e,e,e

    //DiffTree_t *taylor_tree = CountTaylorSeries(tree, 3, 0);
    //DiffTreeDump(taylor_tree, __FILE__, __FUNCTION__, __LINE__,
    //             "TAYLOR TREE DUMP IN MAIN", NoDiffError);
//ON_DEBUG(printf("taylor tree created\n\n"));
    //PrintDiffTreeGraphInTexFile(taylor_tree, "Taylor functionm 3");

    //DiffTreeDump(tree, __FILE__, __FUNCTION__, __LINE__,
    //             "DUMP BEFORE SECOND TAYLORING", NoDiffError);

    //taylor_tree = CountTaylorSeries(tree, 5, 0);
    //DiffTreeDump(taylor_tree, __FILE__, __FUNCTION__, __LINE__,
    //             "TAYLOR TREE DUMP", NoDiffError);
    //PrintDiffTreeGraphInTexFile(taylor_tree, "Taylor function 5");

    printf("Print  taylor dot and count of taylor series\n");
    int max_diff_count = 0, expansion_dot = 0;
    scanf("%d %d", &expansion_dot, &max_diff_count);
    PrintTaylorSeriesInTex(tree, max_diff_count, expansion_dot, x_size, y_size);

    return 0;
}
