#include "treemap.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Help functions
// --------------

/**
 * Return the node associated with a given key in a tree map
 *
 * Note: if the key does not exist in the tree map, return NULL.
 *
 * @param node  The current node
 * @param key   The key to search
 * @return      The node associated with the key
 */
struct TreeNode* treemap_get_node(struct TreeNode* node,
                                  const char* key) {
  if (node == NULL) {
    return NULL;
  } else {
    int cmp = strcmp(key, node->key);
    if (cmp == 0)
      return (struct TreeNode*)node;
    else if (cmp < 0)
      return treemap_get_node(node->left, key);
    else
      return treemap_get_node(node->right, key);
  }
}

/**
 * Insert a key-value node in a tree map
 *
 * @param node   The current node
 * @param key    The key to insert
 * @param value  The value to insert
 */
void treemap_insert_node(struct TreeNode** node,
                         const char* key,
                         double value) {
  if (*node == NULL) {
    *node = malloc(sizeof(struct TreeNode));
    (*node)->key = strdup(key);
    (*node)->value = value;
    (*node)->left = NULL;
    (*node)->right = NULL;
  } else if (strcmp(key, (*node)->key) < 0) {
    treemap_insert_node(&(*node)->left, key, value);
  } else {
    treemap_insert_node(&(*node)->right, key, value);
  }
}

/**
 * Print the tree map starting from the given node
 *
 * @param node  The current node
 */
void treemap_print_node(const struct TreeNode* node) {
  if (node != NULL) {
    treemap_print_node(node->left);
    printf("  %s: %f\n", node->key, node->value);
    treemap_print_node(node->right);
  }
}

/**
 * Delete all nodes referenced by the given node
 *
 * @param node  The current node
 */
void treemap_delete_node(struct TreeNode* node) {
  if (node != NULL) {
    treemap_delete_node(node->left);
    treemap_delete_node(node->right);
    free(node->key);
    free(node);
  }
}

// Implementation
// --------------

void treemap_initialize(struct Treemap* t) {
  t->root = NULL;
}

double treemap_get(const struct Treemap* t, const char* key) {
  struct TreeNode* node = treemap_get_node(t->root, key);
  return node == NULL ? 0.0 : node->value;
}

void treemap_set(struct Treemap* t, const char* key, double value) {
  struct TreeNode* node = treemap_get_node(t->root, key);
  if (node != NULL) {
    node->value = value;
  } else {
    treemap_insert_node(&(t->root), key, value);
  }
}

bool treemap_has_key(const struct Treemap* t, const char* key) {
  return treemap_get_node(t->root, key) != NULL;
}

void treemap_print(const struct Treemap *t) {
  printf("Treemap {\n");
  treemap_print_node(t->root);
  printf("}\n");
}

void treemap_delete(struct Treemap *t) {
    treemap_delete_node(t->root);
}
