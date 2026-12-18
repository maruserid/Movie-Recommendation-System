// BST.h - Binary Search Tree that stores movies by TITLE (alphabetical order)
// Inorder traversal gives an alphabetical list; exact title search is O(log n) for a balanced tree
#ifndef BST_H
#define BST_H

#include "Movie.h"

class TreeNode {                        // one node of the tree
public:
    string key;                         // lowercase title (the value we compare)
    int movieId;                        // id of the movie with that title
    TreeNode* left;                     // subtree with smaller titles
    TreeNode* right;                    // subtree with bigger titles
    TreeNode(const string& k, int id) { // constructor
        key = k;
        movieId = id;
        left = nullptr;                 // new node has no children
        right = nullptr;
    }
};

class BST {
private:
    TreeNode* root;                     // top node of the tree

    // RECURSION: insert into the correct side of the tree
    TreeNode* insertHelper(TreeNode* node, const string& key, int id) {
        if (node == nullptr) {          // found an empty place
            return new TreeNode(key, id);   // create the node here
        }
        if (key < node->key) {          // smaller title goes to the left
            node->left = insertHelper(node->left, key, id);
        } else {                        // bigger or equal title goes to the right
            node->right = insertHelper(node->right, key, id);
        }
        return node;                    // return this node unchanged
    }

    // RECURSION: search for an exact title
    int searchHelper(TreeNode* node, const string& key) const {
        if (node == nullptr) return -1; // reached the end: not found
        if (key == node->key) return node->movieId;   // found
        if (key < node->key) {          // smaller: search the left side
            return searchHelper(node->left, key);
        }
        return searchHelper(node->right, key);        // bigger: search the right side
    }

    // RECURSION: inorder traversal = left, node, right (gives sorted order)
    void inorderHelper(TreeNode* node, int out[], int& count) const {
        if (node == nullptr) return;    // base case: nothing here
        inorderHelper(node->left, out, count);        // 1) visit all smaller titles
        out[count] = node->movieId;     // 2) visit this node
        count++;
        inorderHelper(node->right, out, count);       // 3) visit all bigger titles
    }

    // RECURSION: delete every node (post-order)
    void destroy(TreeNode* node) {
        if (node == nullptr) return;    // base case
        destroy(node->left);            // delete left subtree first
        destroy(node->right);           // then right subtree
        delete node;                    // finally this node
    }

public:
    BST() {                             // constructor
        root = nullptr;                 // empty tree
    }

    ~BST() {                            // destructor
        destroy(root);                  // free everything
    }

    void clear() {                      // empty the tree (used when movies change)
        destroy(root);
        root = nullptr;
    }

    void insert(const string& title, int id) {     // public insert
        root = insertHelper(root, toLower(title), id);   // store lowercase title
    }

    int search(const string& title) const {        // returns movie id or -1
        return searchHelper(root, toLower(title));
    }

    int inorder(int out[]) const {                 // fills 'out' with ids sorted by title
        int count = 0;                  // how many ids were written
        inorderHelper(root, out, count);
        return count;
    }
};

#endif
