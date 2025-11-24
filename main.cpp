#include "diff_dump.h"
#include "diff_struct.h"
#include "diff.h"

//#include "TXlib.h"

int main()
{
    DiffTree_t tree = {};
    tree.root = GetDiffBaseFromFile();
    DiffTreeDump(&tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER READING TREE", NoDiffError);

    DiffTree_t *diff_tree = CreateDiffirentialTree(&tree);
    DiffTreeDump(diff_tree, __FILE__, __FUNCTION__, __LINE__,
                 "DIFFERENTIAL TREE DUMP", NoDiffError);

    CountConstants(diff_tree->root);
    DiffTreeDump(diff_tree, __FILE__, __FUNCTION__, __LINE__,
                 "DUMP AFTER COUNTIONG CONSTANTS", NoDiffError);

    return 0;
}
