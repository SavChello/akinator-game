#include "tree.h"

// FIXME: can't add new characters
//
int main(int argc, char* argv[]) {
	// XXX, FIXME: segfault due no argc cheking before argv[1]
	// reference
    treeNode_t* node = preOrderRead(argv[1]);

    akinatorTest(&node);

    treeDump(node);
    treeTextReturn(node, argv[1]);
    treeDestruct(node);
    // FIXME: return 0?
}
