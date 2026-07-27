#ifndef BST_H
#define BST_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BST_Node {
    int value;
    struct BST_Node *left;
    struct BST_Node *right;
} BST_Node;

typedef struct BST {
    BST_Node * root;
    size_t size;
} BST;

BST* create_bst (void);
void bst_insert(BST * tree , int value);
int bst_contains(BST * tree , int value);
int bst_remove(BST* tree , int value);

void print_inorder_bst(BST* tree);
void print_leveloder_bst(BST* tree);
size_t height(BST* tree);
void bst_destroy(BST* tree);

#ifdef __cplusplus
}
#endif


#endif 

