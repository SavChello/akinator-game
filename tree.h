typedef char* elem_t;

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <ctype.h>
#include <sys/stat.h>

//TODO: сравнение двух обьектов по признакам

#define MAX_SIZE 256
    

struct treeNode_t {
    elem_t      data;  

    treeNode_t* left;
    treeNode_t* right;
    treeNode_t* parent;
};


int         akinatorTest    (treeNode_t** node);
void        createNewObject (treeNode_t** node);
void        nodeMakeBranches(treeNode_t*  tree);
void        treeTextReturn  (treeNode_t*  tree, const char* filename);  
void        treePrint       (treeNode_t*  tree, FILE* file);
treeNode_t* preOrderRead    (const char*  file_name);
void        nodeDumpInit    (treeNode_t*  node, FILE* graph, int i);
void        nodeDumpLink    (treeNode_t*  node, FILE* graph, int i);
void        treeDump        (treeNode_t*  tree);
void        treeDestruct    (treeNode_t*  node);



