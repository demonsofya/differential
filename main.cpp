#include "diff_dump.h"
#include "diff_struct.h"
#include "diff.h"
#include "diff_tex.h"

//#include "TXlib.h"

int main()
{
    DiffTree_t tree = {};
    tree.root = GetDiffBaseFromFile();

    PrintDiffTreeInTex(&tree);

    DiffTreeDump(&tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER READING TREE", NoDiffError);

    tree = *SimplifyDiffTree(&tree);
    DiffTreeDump(&tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER SIMPLiFYING TREE", NoDiffError);

    DiffTree_t *diff_tree = CreateDifferentialTree(&tree);
    DiffTreeDump(diff_tree, __FILE__, __FUNCTION__, __LINE__,
                 "DIFFERENTIAL TREE DUMP", NoDiffError);

    PrintDiffTreeInTex(diff_tree);

    bool IsTreeChanged = false;

    diff_tree = SimplifyDiffTree(diff_tree);
    DiffTreeDump(diff_tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER SIMPLiFYING TREE", NoDiffError);

    PrintDiffTreeInTex(diff_tree);

    return 0;
}
