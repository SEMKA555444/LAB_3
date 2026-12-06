#include "CompleteBinaryTree.hpp"

#include <cmath>
#include <queue>
#include <utility>

using namespace std;

void CompleteBinaryTree::destroySubtree(Node* node) noexcept {
    if (node == nullptr) {
        return;
    }
    destroySubtree(node->left);
    destroySubtree(node->right);
    delete node;
}

CompleteBinaryTree::Node* CompleteBinaryTree::cloneSubtree(const Node* node) {
    if (node == nullptr) {
        return nullptr;
    }
    Node* cloned = new Node{node->data, nullptr, nullptr};
    try {
        cloned->left = cloneSubtree(node->left);
        cloned->right = cloneSubtree(node->right);
    } catch (...) {
        destroySubtree(cloned);
        throw;
    }
    return cloned;
}

void CompleteBinaryTree::preOrderHelper(const Node* node, vector<double>& out) {
    if (node == nullptr) {
        return;
    }
    out.push_back(node->data);
    preOrderHelper(node->left, out);
    preOrderHelper(node->right, out);
}

void CompleteBinaryTree::inOrderHelper(const Node* node, vector<double>& out) {
    if (node == nullptr) {
        return;
    }
    inOrderHelper(node->left, out);
    out.push_back(node->data);
    inOrderHelper(node->right, out);
}

void CompleteBinaryTree::postOrderHelper(const Node* node, vector<double>& out) {
    if (node == nullptr) {
        return;
    }
    postOrderHelper(node->left, out);
    postOrderHelper(node->right, out);
    out.push_back(node->data);
}

void CompleteBinaryTree::printTreeHelper(const Node* node,
                                         const string& prefix,
                                         bool isLeft,
                                         ostream& os) {
    if (node == nullptr) {
        return;
    }
    os << prefix << (isLeft ? "├── " : "└── ") << node->data << '\n';
    const string nextPrefix = prefix + (isLeft ? "│   " : "    ");
    if (node->left != nullptr && node->right != nullptr) {
        printTreeHelper(node->left, nextPrefix, true, os);
        printTreeHelper(node->right, nextPrefix, false, os);
    } else if (node->left != nullptr) {
        printTreeHelper(node->left, nextPrefix, false, os);
    } else if (node->right != nullptr) {
        printTreeHelper(node->right, nextPrefix, false, os);
    }
}

CompleteBinaryTree::CompleteBinaryTree() noexcept : root_(nullptr), size_(0) {}

CompleteBinaryTree::CompleteBinaryTree(const CompleteBinaryTree& other)
    : root_(cloneSubtree(other.root_)), size_(other.size_) {}

CompleteBinaryTree& CompleteBinaryTree::operator=(const CompleteBinaryTree& other) {
    if (this == &other) {
        return *this;
    }
    CompleteBinaryTree copy(other);
    swap(root_, copy.root_);
    swap(size_, copy.size_);
    return *this;
}

CompleteBinaryTree::CompleteBinaryTree(CompleteBinaryTree&& other) noexcept
    : root_(other.root_), size_(other.size_) {
    other.root_ = nullptr;
    other.size_ = 0;
}

CompleteBinaryTree& CompleteBinaryTree::operator=(CompleteBinaryTree&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    clear();
    root_ = other.root_;
    size_ = other.size_;
    other.root_ = nullptr;
    other.size_ = 0;
    return *this;
}

CompleteBinaryTree::~CompleteBinaryTree() {
    clear();
}

void CompleteBinaryTree::insert(double value) {
    Node* newNode = new Node{value, nullptr, nullptr};
    if (root_ == nullptr) {
        root_ = newNode;
        size_ = 1;
        return;
    }

    queue<Node*> q;
    q.push(root_);
    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        if (current->left == nullptr) {
            current->left = newNode;
            ++size_;
            return;
        }
        q.push(current->left);

        if (current->right == nullptr) {
            current->right = newNode;
            ++size_;
            return;
        }
        q.push(current->right);
    }
}

bool CompleteBinaryTree::search(double value) const {
    if (root_ == nullptr) {
        return false;
    }
    queue<const Node*> q;
    q.push(root_);
    while (!q.empty()) {
        const Node* current = q.front();
        q.pop();
        if (fabs(current->data - value) < kEps) {
            return true;
        }
        if (current->left != nullptr) {
            q.push(current->left);
        }
        if (current->right != nullptr) {
            q.push(current->right);
        }
    }
    return false;
}

bool CompleteBinaryTree::isComplete() const {
    if (root_ == nullptr) {
        return true;
    }
    queue<const Node*> q;
    q.push(root_);
    bool mustBeLeaf = false;

    while (!q.empty()) {
        const Node* current = q.front();
        q.pop();

        if (current->left != nullptr) {
            if (mustBeLeaf) {
                return false;
            }
            q.push(current->left);
        } else {
            mustBeLeaf = true;
        }

        if (current->right != nullptr) {
            if (mustBeLeaf) {
                return false;
            }
            q.push(current->right);
        } else {
            mustBeLeaf = true;
        }
    }
    return true;
}

bool CompleteBinaryTree::remove(double value) {
    if (root_ == nullptr) {
        return false;
    }
    if (root_->left == nullptr && root_->right == nullptr) {
        if (fabs(root_->data - value) < kEps) {
            delete root_;
            root_ = nullptr;
            size_ = 0;
            return true;
        }
        return false;
    }

    Node* targetNode = nullptr;
    Node* lastNode = nullptr;
    Node* lastParent = nullptr;

    queue<pair<Node*, Node*>> q;
    q.push({root_, nullptr});

    while (!q.empty()) {
        auto frontPair = q.front();
        q.pop();
        Node* current = frontPair.first;
        Node* parent = frontPair.second;

        if (targetNode == nullptr && fabs(current->data - value) < kEps) {
            targetNode = current;
        }
        lastNode = current;
        lastParent = parent;

        if (current->left != nullptr) {
            q.push({current->left, current});
        }
        if (current->right != nullptr) {
            q.push({current->right, current});
        }
    }

    if (targetNode == nullptr || lastNode == nullptr) {
        return false;
    }

    targetNode->data = lastNode->data;
    if (lastParent != nullptr) {
        if (lastParent->right == lastNode) {
            lastParent->right = nullptr;
        } else if (lastParent->left == lastNode) {
            lastParent->left = nullptr;
        }
    }
    delete lastNode;
    --size_;
    return true;
}

bool CompleteBinaryTree::findSuccessor(double value, double& successor) const {
    vector<double> elements = toInOrderVector();
    for (size_t i = 0; i < elements.size(); ++i) {
        if (fabs(elements[i] - value) < kEps) {
            if (i + 1 < elements.size()) {
                successor = elements[i + 1];
                return true;
            }
            return false;
        }
    }
    return false;
}

bool CompleteBinaryTree::findPredecessor(double value, double& predecessor) const {
    vector<double> elements = toInOrderVector();
    for (size_t i = 0; i < elements.size(); ++i) {
        if (fabs(elements[i] - value) < kEps) {
            if (i > 0) {
                predecessor = elements[i - 1];
                return true;
            }
            return false;
        }
    }
    return false;
}

size_t CompleteBinaryTree::size() const noexcept {
    return size_;
}

bool CompleteBinaryTree::isEmpty() const noexcept {
    return root_ == nullptr;
}

void CompleteBinaryTree::clear() noexcept {
    destroySubtree(root_);
    root_ = nullptr;
    size_ = 0;
}

vector<double> CompleteBinaryTree::toBfsVector() const {
    vector<double> out;
    if (root_ == nullptr) {
        return out;
    }
    out.reserve(size_);
    queue<const Node*> q;
    q.push(root_);
    while (!q.empty()) {
        const Node* current = q.front();
        q.pop();
        out.push_back(current->data);
        if (current->left != nullptr) {
            q.push(current->left);
        }
        if (current->right != nullptr) {
            q.push(current->right);
        }
    }
    return out;
}

vector<double> CompleteBinaryTree::toInOrderVector() const {
    vector<double> out;
    out.reserve(size_);
    inOrderHelper(root_, out);
    return out;
}

vector<double> CompleteBinaryTree::toPreOrderVector() const {
    vector<double> out;
    out.reserve(size_);
    preOrderHelper(root_, out);
    return out;
}

vector<double> CompleteBinaryTree::toPostOrderVector() const {
    vector<double> out;
    out.reserve(size_);
    postOrderHelper(root_, out);
    return out;
}

static void printVectorLine(const vector<double>& values, ostream& os) {
    if (values.empty()) {
        os << "(empty tree)\n";
        return;
    }
    for (size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            os << ' ';
        }
        os << values[i];
    }
    os << '\n';
}

void CompleteBinaryTree::printPreOrder(ostream& os) const {
    printVectorLine(toPreOrderVector(), os);
}

void CompleteBinaryTree::printInOrder(ostream& os) const {
    printVectorLine(toInOrderVector(), os);
}

void CompleteBinaryTree::printPostOrder(ostream& os) const {
    printVectorLine(toPostOrderVector(), os);
}

void CompleteBinaryTree::printBFS(ostream& os) const {
    printVectorLine(toBfsVector(), os);
}

void CompleteBinaryTree::printTree(ostream& os) const {
    if (root_ == nullptr) {
        os << "(empty tree)\n";
        return;
    }
    os << root_->data << '\n';
    if (root_->left != nullptr && root_->right != nullptr) {
        printTreeHelper(root_->left, "", true, os);
        printTreeHelper(root_->right, "", false, os);
    } else if (root_->left != nullptr) {
        printTreeHelper(root_->left, "", false, os);
    } else if (root_->right != nullptr) {
        printTreeHelper(root_->right, "", false, os);
    }
}
