#include "tree.h"

int main(int argc, char* argv[]) {
    treeNode_t* node = preOrderRead(argv[1]);

    akinatorTest(&node);

    treeDump(node);
    treeTextReturn(node, argv[1]);
    treeDestruct(node);
}