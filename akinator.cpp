#include "tree.h"

int akinatorTest(treeNode_t** node) {
    char buffer[MAX_SIZE] = "";
    printf("ваш персонаж - %s?\n", (*node)->data);

    do {
        scanf("%255s", buffer);
	// FIXME: magic numbers: 4, 6
        if (strncmp(buffer, "да", 4) == 0) {
            if (!(*node)->left) {
                printf("поздравляю!! ваш персонаж - %s\n", (*node)->data);
                return 0;
            } else {
                return akinatorTest(&((*node)->left));
            }
        } else if (strncmp(buffer, "нет", 6) == 0) {
            if (!(*node)->right) {
                createNewObject(node);
                return 0;
            } else {
                return akinatorTest(&((*node)->right));
            }
        } 
        printf("wrong type, try again\n");
    } while(1);
}

void createNewObject(treeNode_t** node) {
    char person[MAX_SIZE] = "";
    char new_data[MAX_SIZE] = "";

    getchar(); // убираем остаточный '\n' после scanf

    printf("кого вы загадали?\n");
    fgets(person, sizeof(person), stdin);
    person[strcspn(person, "\n")] = '\0';

    printf("чем %s отличается от %s?\n", person, (*node)->data);
    fgets(new_data, sizeof(new_data), stdin);
    new_data[strcspn(new_data, "\n")] = '\0';

    printf("персонаж %s добавлен, спасибо что помогаете нам стать лучше!\n", person);

    nodeMakeBranches(*node);
    (*node)->right->data = (*node)->data;
    (*node)->left->data  = strdup(person);
    (*node)->data        = strdup(new_data);
}

void nodeMakeBranches(treeNode_t* tree) {
	// FIXME: assert
    treeNode_t* left_tree  = (treeNode_t*)calloc(1, sizeof(treeNode_t));
    treeNode_t* right_tree = (treeNode_t*)calloc(1, sizeof(treeNode_t));

    if (left_tree) {
        tree->left = left_tree;
        left_tree->parent = tree;
    }
    if (right_tree) {
        tree->right = right_tree;
        right_tree->parent = tree;
    }
}

treeNode_t* createNode(const char** ptr) {
	// FIXME: assert
    int i = 0;
    char buffer[MAX_SIZE] = "";
    treeNode_t* node;

    if (**ptr == '(') {
        buffer[0] = '\0';
        i = 0;
        *ptr += 2;
        node = (treeNode_t*)malloc(sizeof(treeNode_t));
        if (!node) return NULL;
        node->parent = NULL;

        while (**ptr != '\"') {
            buffer[i++] = **ptr;
            (*ptr)++;
        }
        buffer[i] = '\0';
        (*ptr)++;

        node->data  = strdup(buffer);
        node->left  = createNode(ptr);
        node->right = createNode(ptr);

        if (node->left)  node->left->parent  = node;
        if (node->right) node->right->parent = node;
        if (**ptr == ')') (*ptr)++;
        return node;
    } else {
        return NULL;
    }
}

treeNode_t* preOrderRead(const char* file_name) {
	// FIXME: assert
    char* buffer;
    FILE* file = fopen(file_name, "r");

    if (!file)
        return NULL;

    struct stat file_info;
    fstat(fileno(file), &file_info);

    buffer = (char*)malloc((size_t)(file_info.st_size) + 1);
    // FIXME: assert after malloc
    size_t count_chars = fread(buffer, 1, (size_t)(file_info.st_size), file);
    buffer[count_chars] = '\0';
    fclose(file);

    const char* ptr = buffer;
    treeNode_t* tree = createNode(&ptr);
    free(buffer);

    return tree;
}

void treeTextReturn(treeNode_t* tree, const char* filename) {
	// FIXME: assert
    FILE* file = fopen(filename, "w");
    if (!file) return;
    treePrint(tree, file);
    fclose(file);
}

void treePrint(treeNode_t* tree, FILE* file) {
	// FIXME: assert
    fprintf(file, "(");
    fprintf(file, "\"%s\"", tree->data);

    if (tree->left)  treePrint(tree->left,  file);
    if (tree->right) treePrint(tree->right, file);
    fprintf(file, ")");
}

void nodeDumpInit(treeNode_t* node, FILE* graph) {
	// FIXME: assert
    fprintf(graph, 
        "node%p [shape=none, margin=0, label=<\n"                                                           
        "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" cellpadding=\"4\" bgcolor=\"#99FF99\">\n" 
        "<tr><td colspan=\"2\"><b>%s</b></td></tr>\n<tr><td colspan=\"2\">%p</td></tr>\n"             
        "<tr> <td>%p</td> <td>%p</td> </tr>\n</table>\n>];\n",                                              
        (void*)node, node->data, (void*)&node->data,                                                         
        (void*)node->left, (void*)node->right);

    if (node->left)  nodeDumpInit(node->left,  graph);
    if (node->right) nodeDumpInit(node->right, graph);
}

void nodeDumpLink(treeNode_t* node, FILE* graph) {
	// FIXME: assert
    if (node->left) {
        fprintf(graph, "node%p -> node%p;\n", (void*)node, (void*)node->left);
        nodeDumpLink(node->left, graph);
    }
    if (node->right) {
        fprintf(graph, "node%p -> node%p;\n", (void*)node, (void*)node->right);
        nodeDumpLink(node->right, graph);
    }
}

void treeDump(treeNode_t* tree) {
	// FIXME: assert
    FILE* graph = fopen("graph.dot", "w");
    fprintf(graph, "digraph G {\n");

    nodeDumpInit(tree, graph);
    nodeDumpLink(tree, graph);
    fprintf(graph, "}\n");
    fclose(graph);
    system("dot -Tpng graph.dot -o graph_dump.png");
}

void treeDestruct(treeNode_t* node) {
    if (!node) return;

    treeDestruct(node->left);
    treeDestruct(node->right);

    free(node->data);
    free(node);
}
