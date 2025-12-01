#include "diff_dump.h"
#include "diff_struct.h"
#include "diff.h"
#include "diff_tex.h"

//#include "TXlib.h"

int main()
{
    DiffTree_t tree = {};
    tree.root = GetDiffBaseFromFile();

    PrintDiffTreeInTex(&tree, "Итак: рассмотрим наш пример");

    DiffTreeDump(&tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER READING TREE", NoDiffError);

    tree.root = SimplifyDiffTree(tree.root);
    DiffTreeDump(&tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER SIMPLiFYING TREE", NoDiffError);

    PrintDiffTreeInTex(&tree, "Упростим его. Вот черт, неужели ничего не изменилось?");

    PrintDiffTreeGraphInTexFile(&tree, "Equal before differentiation");

    DiffTree_t *diff_tree = CreateDifferentialTree(&tree);
    DiffTreeDump(diff_tree, __FILE__, __FUNCTION__, __LINE__,
                 "DIFFERENTIAL TREE DUMP", NoDiffError);

    PrintDiffTreeInTex(diff_tree, "Производные я считать не шибко люблю, но чет такое мы получаем");

    bool IsTreeChanged = false;

    diff_tree->root = SimplifyDiffTree(diff_tree->root);
    DiffTreeDump(diff_tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER SIMPLiFYING TREE", NoDiffError);

    PrintDiffTreeInTex(diff_tree, "Люблю пытаться сложить 1 и 2...");

    PrintDiffTreeGraphInTexFile(diff_tree, "Differentiation result");

    FillVariableValue("x", 5);
    DiffTreeDump(diff_tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER 'x = 5'", NoDiffError);

    double result = CountNodeValue(tree.root);
    printf("Result is %0.lf\n\n", result);

    return 0;
}
