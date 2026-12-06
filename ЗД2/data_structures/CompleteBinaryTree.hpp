#pragma once

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class CompleteBinaryTree {
private:
    struct Node {
        double data;
        Node* left;
        Node* right;
    };

    Node* root_;
    size_t size_;

    static constexpr double kEps = 1e-9;

    static void destroySubtree(Node* node) noexcept;
    static Node* cloneSubtree(const Node* node);
    static void preOrderHelper(const Node* node, vector<double>& out);
    static void inOrderHelper(const Node* node, vector<double>& out);
    static void postOrderHelper(const Node* node, vector<double>& out);
    static void printTreeHelper(const Node* node, const string& prefix, bool isLeft, ostream& os);

public:
    CompleteBinaryTree() noexcept;
    CompleteBinaryTree(const CompleteBinaryTree& other);
    CompleteBinaryTree& operator=(const CompleteBinaryTree& other);
    CompleteBinaryTree(CompleteBinaryTree&& other) noexcept;
    CompleteBinaryTree& operator=(CompleteBinaryTree&& other) noexcept;
    ~CompleteBinaryTree();

    void insert(double value);
    bool search(double value) const;
    bool remove(double value);
    bool isComplete() const;
    bool findSuccessor(double value, double& successor) const;
    bool findPredecessor(double value, double& predecessor) const;

    size_t size() const noexcept;
    bool isEmpty() const noexcept;
    void clear() noexcept;

    vector<double> toBfsVector() const;
    vector<double> toInOrderVector() const;
    vector<double> toPreOrderVector() const;
    vector<double> toPostOrderVector() const;

    void printPreOrder(ostream& os = cout) const;
    void printInOrder(ostream& os = cout) const;
    void printPostOrder(ostream& os = cout) const;
    void printBFS(ostream& os = cout) const;
    void printTree(ostream& os = cout) const;
};
