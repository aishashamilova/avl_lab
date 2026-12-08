#include "avlset.h"
#include <stdlib.h>

typedef struct Node {
    int32_t key;
    struct Node *left;
    struct Node *right;
} Node;

struct AvlSet {
    Node *root;
};

static Node *node_create(int32_t key) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL){
        return NULL;
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static Node *node_insert(Node *node, int32_t key) {
    if (node ==NULL){
        return node_create(key);
    }

    if (key < node->key){
        node->left = node_insert(node->left, key);
    }
    else if (key > node->key){
        node->right = node_insert(node->right, key);
    }

    return node;
}

static Node *node_min(Node *node) {
    while (node->left != NULL){
        node = node->left;
    }
    return node;
}

static Node *node_delete(Node *node, int32_t key) {
    if (node == NULL) {
        return NULL;
    }

    if (key < node->key) {
        node->left = node_delete(node->left, key);
        return node;
    }

    if (key > node->key) {
        node->right = node_delete(node->right, key);
        return node;
    }
    if (node->left == NULL) {
        Node *right = node->right;
        free(node);
        return right;
    }

    if (node->right == NULL) {
        Node *left = node->left;
        free(node);
        return left;
    }

    Node *smallest = node_min(node->right);
    node->key = smallest->key;
    node->right = node_delete(node->right, node->key);

    return node;
}

static void node_destroy(Node *node) {
    if (node == NULL) {
        return;
    }

    node_destroy(node->left);
    node_destroy(node->right);
    free(node);
}

AvlSet *avlset_create(void) {
    AvlSet *set = malloc(sizeof(AvlSet));

    if (set == NULL) {
        return NULL;
    }

    set->root = NULL;
    return set;
}

void avlset_clear(AvlSet *set) {
    if (set == NULL) {
        return;
    }

    node_destroy(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (set == NULL) {
        return;
    }

    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    if (set == NULL) {
        return;
    }

    set->root = node_insert(set->root, key);
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (set == NULL) {
        return;
    }
    set->root = node_delete(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    if (set == NULL) {
        return false;
    }
    Node *node = set->root;
    while (node != NULL) {
        if (key == node->key) {
            return true;
        }
        if (key < node->key) {
            node = node->left;
        } else {
            node = node->right;
        }
    }

    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL || result == NULL) {
        return false;
    }
    Node *node = set->root;
    Node *answer = NULL;
    while (node != NULL) {
        if (node->key > key) {
            answer = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    if (answer == NULL) {
        return false;
    }
    *result = answer->key;
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL || result == NULL) {
        return false;
    }

    Node *node = set->root;
    Node *answer = NULL;

    while (node != NULL) {
        if (node->key < key) {
            answer = node;
            node = node->right;
        } else {
            node = node->left;
        }
    }

    if (answer == NULL) {
        return false;
    }

    *result = answer->key;
    return true;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    (void)set;
    (void)k;
    (void)result;
    return false;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    (void)set;
    (void)key;
    return 0;
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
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
