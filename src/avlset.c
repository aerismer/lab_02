#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int32_t key;
    struct Node *left;
    struct Node *right;

    int height;
    size_t size;
} Node;

static Node *node_insert(Node *root, int32_t key);
static Node *node_delete(Node *root, int32_t key);
static Node *node_create(int32_t key);
static Node *rotate_r(Node *node);
static Node *rotate_l(Node *node);
static Node *rebalance(Node *root);
static int height(Node const *root);
static size_t size(Node const *root);
static void update(Node *root);
static void tree_clear(Node *root);
static Node const *node_next(Node const *root, int32_t key);
static Node const *node_prev(Node const *root, int32_t key);
static Node const *node_find(Node const *root, int32_t key);
static Node const *kth(Node const *root, size_t k);
static size_t rank(Node const *root, int32_t key);
static size_t range_count(Node const *root, int32_t left, int32_t right);

struct AvlSet {
    Node *root;
};

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set) {
    if (!set) {
        return;
    }
    tree_clear(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (!set){
        return;
    }
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    if (!set) {
        return;
    }
    set->root = node_insert(set->root, key);
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (!set) {
        return;
    }
    set->root = node_delete(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    if (!set) {
        return false;
    }
    if (node_find(set->root, key)) {
        return true;
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set) {
        return false;
    }
    Node const *found = node_next(set->root, key);
    if (found){
        if (result) {
            *result = found->key;
        }
        return true;
    }
    return false;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set) {
        return false;
    }
    Node const *found = node_prev(set->root, key);
    if (found){
        if (result) {
            *result = found->key;
        }
        return true;
    }
    return false;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    if (!set) {
        return false;
    }
    Node const *found = kth(set->root, k);
    if (found){
        if (result) {
            *result = found->key;
        }
        return true;
    }
    return false;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    if (!set) {
        return 0;
    }
    return rank(set->root,key);
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    if (!set) {
        return 0;
    }
    return range_count(set->root, left, right);
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
}

static Node *node_insert(Node *root, int32_t key){
    if (!root){
        root = node_create(key);
        return root;
    }
    if (key < root->key){
        root->left = node_insert(root->left, key);
        root = rebalance(root);
        return root;
    }
    if (key > root->key){
        root->right = node_insert(root->right, key);
        root = rebalance(root); 
        return root;
    }
    return root;
}

static Node *node_create(int32_t key){    
    Node *new_node = malloc (sizeof(Node));
    if (!new_node) {
        fputs("out of memory\n", stderr);
        exit(EXIT_FAILURE);
    }

    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->height = 1;
    new_node->size = 1;

    return new_node;
}

static Node *rotate_r(Node *node){
    if (!node) {
        return NULL;
    }
    Node *new_root = node->left;

    node->left = new_root->right;
    new_root->right = node;

    update(node);
    update(new_root);

    return new_root;
}

static Node *rotate_l(Node *node){
    if (!node) {
        return NULL;
    }
    Node *new_root = node->right;

    node->right = new_root->left;
    new_root->left = node;

    update(node);
    update(new_root);

    return new_root;
}

static int height(Node const *root){
    return root ? root->height : 0;
}

static size_t size(Node const *root){
    return root ? root->size : 0;
}

static void update(Node *root){
    if (!root) {
        return;
    }

    root->height = (height(root->left) > height(root->right) ? height(root->left) : height(root->right)) + 1;
    root->size = size(root->right) + size(root->left) + 1;
}

static Node *rebalance(Node *root){
    if (!root) {
        return NULL;
    }
    update(root);

    int balance = height(root->left) - height(root->right);
    if (balance == -2){
        if (height(root->right->left) > height(root->right->right)){
            root->right = rotate_r(root->right);
        }
        root = rotate_l(root);
    }
    else if (balance == 2){
        if (height(root->left->left) < height(root->left->right)){
            root->left = rotate_l(root->left);
        }
        root = rotate_r(root);
    }
    
    return root;
}

static void tree_clear(Node *root){
    if (root == NULL) {
        return;
    }
    tree_clear(root->left);
    tree_clear(root->right);
    free(root);
}

static Node const *node_next(Node const *root, int32_t key){
    Node const *res = NULL;
    Node const *curr = root;

    while(curr != NULL){
        if(curr->key > key){
            res = curr;
            curr = curr->left;
        }
        else {
            curr = curr->right;
        }
    }

    return res;
}

static Node const *node_prev(Node const *root, int32_t key){
    Node const *res = NULL;
    Node const *curr = root;

    while(curr != NULL){
        if(curr->key < key){
            res = curr;
            curr = curr->right;
        }
        else {
            curr = curr->left;
        }
    }

    return res;
}

static Node const *node_find(Node const *root, int32_t key){
     while (root != NULL) {
        if (key < root->key) {
            root = root->left;
        } else if (key > root->key) {
            root = root->right;
        } else {
            return root;
        }
    }

    return NULL;
}

static Node const *kth(Node const *root, size_t k){
    if (!root || k >= root->size) {
        return NULL;
    }

    while (root) {
        size_t left_size = size(root->left);

        if (k == left_size) {
            return root;
        }
        if (k < left_size) {
            root = root->left;
        } else {
            k -= left_size + 1;
            root = root->right;
        }
    }

    return NULL;
}

static size_t rank(Node const *root, int32_t key){
    size_t res = 0;

    while (root) {
        if (key <= root->key) {
            root = root->left;
        } else {
            res += size(root->left) + 1;
            root = root->right;
        }
    }

    return res;
}

static size_t range_count(
    Node const *root,
    int32_t left,
    int32_t right
){
    if (left > right) {
        return 0;
    }

    size_t result = 0;
    Node const *curr = root;
    while (curr){
        if (right < curr->key){
            curr = curr->left;
        }
        else if (right >= curr->key){
            result += (curr->left ? curr->left->size : 0) + 1;
            curr = curr->right;
        }
    }
    curr = root;
    while (curr){
        if (left <= curr->key){
            curr = curr->left;
        }
        else if (left > curr->key){
            result -= (curr->left ? curr->left->size : 0) + 1;
            curr = curr->right;
        }
    }

    return result;
}

static Node *node_delete(Node* root, int32_t key){
    if (!root) {
        return NULL;
    }

    if (key < root->key){
        root->left = node_delete(root->left, key);
    }
    else if (key > root->key){
        root->right = node_delete(root->right, key);
    }
    else {
        if (root->left && root->right) {
            Node const *successor = node_next(root->right, key);
            root->key = successor->key;
            root->right = node_delete(root->right, successor->key);
        } else {
            Node *child = root->left ? root->left : root->right;
            free(root);
            return child;
        }
    }

    return rebalance(root);
}