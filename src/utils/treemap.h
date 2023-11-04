#ifndef TREEMAP_H
#define TREEMAP_H

#include <stdbool.h>

// Types
// -----

// A node with string key and double value
struct TreeNode {
  char* key;              // Key
  double value;           // Value
  struct TreeNode* left;  // Left subtree
  struct TreeNode* right; // Right subtree
};

// A treemap associating strings with doubles
struct Treemap {
  struct TreeNode* root; // Root of tree
};

// Interface
// ---------

/**
 * Initialize an empty tree map
 *
 * @param t  The tree map to initialize
 */
void treemap_initialize(struct Treemap* t);

/**
 * Return the value associated with the given key in a tree map
 *
 * Note: if the key does not exist, return 0.0.
 *
 * @param t    The tree map
 * @param key  The key to search
 */
double treemap_get(const struct Treemap* t, const char* key);

/**
 * Set the value for the given key in a tree map
 *
 * @param t      The tree map
 * @param key    The key
 * @param value  The value
 */
void treemap_set(struct Treemap* t, const char* key, double value);

/**
 * Indicate if a key exists in a tree map
 *
 * @param t    The tree map
 * @param key  The key
 * @return     True if and only if the key exists in the tree map
 */
bool treemap_has_key(const struct Treemap* t, const char* key);

/**
 * Print a tree map to stdout
 *
 * @param t  The tree map to print
 */
void treemap_print(const struct Treemap* t);

/**
 * Delete a tree map
 *
 * @param t  The tree map to delete
 */
void treemap_delete(struct Treemap* t);

#endif
