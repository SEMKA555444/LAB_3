#ifndef COMPLETE_BINARY_TREE_H
#define COMPLETE_BINARY_TREE_H

#include <string>

using namespace std;

// Complete binary tree (Variant 15) storing string values.
class CompleteBinaryTree {
private:
    struct Node {
        string value;
        Node* left;
        Node* right;
        Node* parent;
        explicit Node(const string& val)
            : value(val), left(nullptr), right(nullptr), parent(nullptr) {}
    };

    Node* root;
    int nodeCount;

    void clearNode(Node* node);
    void collectInOrder(Node* node, string* out, int& idx) const;
    void collectBFS(Node** queue) const;
    void printPreOrderHelper(Node* node) const;
    void printInOrderHelper(Node* node) const;
    void printPostOrderHelper(Node* node) const;
    void printTreeHelper(Node* node, int depth) const;

public:
    CompleteBinaryTree();
    ~CompleteBinaryTree();
    CompleteBinaryTree(const CompleteBinaryTree&) = delete;
    CompleteBinaryTree& operator=(const CompleteBinaryTree&) = delete;

    void create();
    void insert(const string& value);
    bool find(const string& value) const;
    bool remove(const string& value);
    bool isComplete() const;
    string findSuccessor(const string& value) const;
    string findPredecessor(const string& value) const;
    int getSize() const;

    void printPreOrder() const;
    void printInOrder() const;
    void printPostOrder() const;
    void printBFS() const;
    void printTree() const;
    void swap(CompleteBinaryTree& other);

    bool saveToFile(const string& fileName) const;
    bool loadFromFile(const string& fileName);
    bool saveBinary(const string& fileName) const;
    bool loadBinary(const string& fileName);
};

#endif
