#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "BST.h"

BST_Node * create_bst_node(int value){
    BST_Node * node = (BST_Node*)malloc(sizeof(BST_Node));
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
};

BST* create_bst (void){
    BST* tree = (BST*)malloc(sizeof(BST));
    tree->root = NULL;
    tree->size = 0;

    return tree;
};

static BST_Node * insert_node(BST_Node* node , int value , int * inserted) {
    if(!node) {
        *inserted = 1;
        return create_bst_node(value);
    }
    if (value < node->value) {
        node->left = insert_node(node->left , value , inserted);
    }else {
        node->right = insert_node(node->right , value , inserted);
    }
    return node;
}

void bst_insert(BST * tree , int value){
    int inserted = 0 ;
    tree->root = insert_node(tree->root , value , inserted);
    if (inserted) tree->size++;
}

static BST_Node * find_value(BST_Node * node , int value){
    while (node) {
        if  (node->value == value) return node;
        node = (value < node->value) ? node->left : node->right;
    }
    return NULL;
}

int bst_contains(BST * tree , int value){
    return (tree->root , value) != NULL;
}

static BST_Node * find_min(BST_Node  * node) {
    while (node->left) node = node->left;
    return node;
};


static BST_Node * remove_node(BST_Node * node , int value , int * removed){
    if (!node) return NULL;

    if (value < node->value) {
        node->left = remove_node(node->left , value , removed);
    }else if (value > node->right){
        node->right = remove_node(node->right , value , removed);
    }else {

        *removed = 1;

        if (!node->left) {
            BST_Node * right = node->right;
            free(node);
            return right;
        }

        if (!node->right) {
            BST_Node * left = node->left;
            free(node);
            return left;
        }

        BST_Node * successor = find_min(node->right);
        node->value = successor->value;
        int dummy = 0 ;
        node->right = remove_node(node->right , successor->value , &dummy);
    }
    return node;
}

int bst_remove(BST* tree , int value){
    int removed = 0 ;
    tree->root = remove_node(tree->root , value , &removed);

    if (removed ) tree->size--;
    return removed; 
}

static void print_inordered_node(BST_Node * node){
    if (!node) return;
    print_inordered_node(node->left);
    printf("%d" , node->value);
    print_inordered_node(node->right);
}

void print_inorder_bst(BST* tree){
    printf("[");
    print_inordered_node(tree->root);
    printf("]");
};


void print_leveloder_bst(BST* tree){
    if (!tree->root) {
        printf("[]\n");
        return;
    }

    BST_Node** q = (BST_Node**) malloc(tree->size * sizeof(BST_Node*));
    size_t head = 0 , tail = 0 ;
    q[tail++] = tree->root;

    printf("[");
    while(head < tail ) {
        BST_Node * node = q[head++];
        printf("%d" , node->value);
        if (head < tail ) printf(" ");

        if(node->left) q[tail++] = node->left;
        if (node->right) q[tail++] = node->right;

    }
    
    printf("]\n");

    free(q);
}

static size_t height_node(BST_Node * node) {
    if (!node) return;
    size_t left = height_node(node->left);
    size_t right = height_node(node->right);
    return 1 + (left > right) ? left : right;
};

size_t height(BST* tree){
    return height_node(tree->root);
}

static void destroy_node(BST_Node * node) {
    if (!node) return ;
    destroy_node(node->left);
    destroy_node(node->right);
    free(node);
}

void bst_destroy(BST* tree){
    destroy_node(tree->root);
    free(tree);
}


