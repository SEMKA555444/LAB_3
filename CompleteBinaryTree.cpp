#include "CompleteBinaryTree.h"
#include <cstdint>
#include <fstream>
#include <iostream>

using namespace std;

CompleteBinaryTree::CompleteBinaryTree() : root(nullptr), nodeCount(0) {}

CompleteBinaryTree::~CompleteBinaryTree() {
    create();
}

void CompleteBinaryTree::clearNode(Node* node) {
    if (!node) {
        return;
    }
    clearNode(node->left);
    clearNode(node->right);
    delete node;
}

void CompleteBinaryTree::create() {
    clearNode(root);
    root = nullptr;
    nodeCount = 0;
}

void CompleteBinaryTree::collectBFS(Node** queue) const {
    if (!root) {
        return;
    }
    int front = 0;
    int back = 0;
    queue[back++] = root;
    while (front < back) {
        Node* cur = queue[front++];
        if (cur->left) {
            queue[back++] = cur->left;
        }
        if (cur->right) {
            queue[back++] = cur->right;
        }
    }
}

void CompleteBinaryTree::insert(const string& value) {
    Node* newNode = new Node(value);
    if (!root) {
        root = newNode;
        nodeCount = 1;
        return;
    }

    Node** queue = new Node*[static_cast<size_t>(nodeCount)];
    int front = 0;
    int back = 0;
    queue[back++] = root;

    while (front < back) {
        Node* cur = queue[front++];
        if (!cur->left) {
            cur->left = newNode;
            newNode->parent = cur;
            break;
        }
        queue[back++] = cur->left;
        if (!cur->right) {
            cur->right = newNode;
            newNode->parent = cur;
            break;
        }
        queue[back++] = cur->right;
    }

    delete[] queue;
    ++nodeCount;
}

bool CompleteBinaryTree::find(const string& value) const {
    if (!root) {
        return false;
    }
    Node** queue = new Node*[static_cast<size_t>(nodeCount)];
    collectBFS(queue);
    bool found = false;
    for (int i = 0; i < nodeCount; ++i) {
        if (queue[i]->value == value) {
            found = true;
            break;
        }
    }
    delete[] queue;
    return found;
}

bool CompleteBinaryTree::remove(const string& value) {
    if (!root) {
        return false;
    }

    Node** queue = new Node*[static_cast<size_t>(nodeCount)];
    collectBFS(queue);

    Node* target = nullptr;
    for (int i = 0; i < nodeCount; ++i) {
        if (queue[i]->value == value) {
            target = queue[i];
            break;
        }
    }

    if (!target) {
        delete[] queue;
        return false;
    }

    if (nodeCount == 1) {
        delete root;
        root = nullptr;
        nodeCount = 0;
        delete[] queue;
        return true;
    }

    Node* last = queue[nodeCount - 1];
    target->value = last->value;

    if (last->parent) {
        if (last->parent->left == last) {
            last->parent->left = nullptr;
        } else {
            last->parent->right = nullptr;
        }
    }
    delete last;
    --nodeCount;
    delete[] queue;
    return true;
}

bool CompleteBinaryTree::isComplete() const {
    if (!root) {
        return true;
    }
    Node** queue = new Node*[static_cast<size_t>(nodeCount)];
    int front = 0;
    int back = 0;
    queue[back++] = root;
    bool seenNull = false;
    bool ok = true;

    while (front < back) {
        Node* cur = queue[front++];
        if (cur->left) {
            if (seenNull) {
                ok = false;
                break;
            }
            queue[back++] = cur->left;
        } else {
            seenNull = true;
        }
        if (cur->right) {
            if (seenNull) {
                ok = false;
                break;
            }
            queue[back++] = cur->right;
        } else {
            seenNull = true;
        }
    }

    delete[] queue;
    return ok;
}

void CompleteBinaryTree::collectInOrder(Node* node, string* out, int& idx) const {
    if (!node) {
        return;
    }
    collectInOrder(node->left, out, idx);
    out[idx++] = node->value;
    collectInOrder(node->right, out, idx);
}

string CompleteBinaryTree::findSuccessor(const string& value) const {
    if (!root) {
        return "NOT_FOUND";
    }
    string* order = new string[static_cast<size_t>(nodeCount)];
    int idx = 0;
    collectInOrder(root, order, idx);
    string res = "NOT_FOUND";
    for (int i = 0; i + 1 < idx; ++i) {
        if (order[i] == value) {
            res = order[i + 1];
            break;
        }
    }
    delete[] order;
    return res;
}

string CompleteBinaryTree::findPredecessor(const string& value) const {
    if (!root) {
        return "NOT_FOUND";
    }
    string* order = new string[static_cast<size_t>(nodeCount)];
    int idx = 0;
    collectInOrder(root, order, idx);
    string res = "NOT_FOUND";
    for (int i = 1; i < idx; ++i) {
        if (order[i] == value) {
            res = order[i - 1];
            break;
        }
    }
    delete[] order;
    return res;
}

int CompleteBinaryTree::getSize() const {
    return nodeCount;
}

void CompleteBinaryTree::printPreOrderHelper(Node* node) const {
    if (!node) {
        return;
    }
    cout << node->value << " ";
    printPreOrderHelper(node->left);
    printPreOrderHelper(node->right);
}

void CompleteBinaryTree::printInOrderHelper(Node* node) const {
    if (!node) {
        return;
    }
    printInOrderHelper(node->left);
    cout << node->value << " ";
    printInOrderHelper(node->right);
}

void CompleteBinaryTree::printPostOrderHelper(Node* node) const {
    if (!node) {
        return;
    }
    printPostOrderHelper(node->left);
    printPostOrderHelper(node->right);
    cout << node->value << " ";
}

void CompleteBinaryTree::printTreeHelper(Node* node, int depth) const {
    if (!node) {
        return;
    }
    printTreeHelper(node->right, depth + 1);
    for (int i = 0; i < depth; ++i) {
        cout << "    ";
    }
    cout << node->value << endl;
    printTreeHelper(node->left, depth + 1);
}

void CompleteBinaryTree::printPreOrder() const {
    printPreOrderHelper(root);
    cout << endl;
}

void CompleteBinaryTree::printInOrder() const {
    printInOrderHelper(root);
    cout << endl;
}

void CompleteBinaryTree::printPostOrder() const {
    printPostOrderHelper(root);
    cout << endl;
}

void CompleteBinaryTree::printBFS() const {
    if (!root) {
        cout << "[EMPTY TREE]" << endl;
        return;
    }
    Node** queue = new Node*[static_cast<size_t>(nodeCount)];
    collectBFS(queue);
    for (int i = 0; i < nodeCount; ++i) {
        cout << queue[i]->value << " ";
    }
    cout << endl;
    delete[] queue;
}

void CompleteBinaryTree::printTree() const {
    if (!root) {
        cout << "[EMPTY TREE]" << endl;
        return;
    }
    printTreeHelper(root, 0);
}

void CompleteBinaryTree::swap(CompleteBinaryTree& other) {
    Node* tmpRoot = root;
    root = other.root;
    other.root = tmpRoot;

    int tmpCount = nodeCount;
    nodeCount = other.nodeCount;
    other.nodeCount = tmpCount;
}

bool CompleteBinaryTree::saveToFile(const string& fileName) const {
    ofstream out(fileName);
    if (!out) {
        return false;
    }
    out << "T\n";
    if (root) {
        Node** queue = new Node*[static_cast<size_t>(nodeCount)];
        collectBFS(queue);
        for (int i = 0; i < nodeCount; ++i) {
            out << queue[i]->value << "\n";
        }
        delete[] queue;
    }
    return out.good();
}

bool CompleteBinaryTree::loadFromFile(const string& fileName) {
    ifstream in(fileName);
    if (!in) {
        return false;
    }
    string type;
    if (!getline(in, type) || type != "T") {
        return false;
    }
    CompleteBinaryTree loaded;
    string line;
    while (getline(in, line)) {
        loaded.insert(line);
    }
    swap(loaded);
    return true;
}

bool CompleteBinaryTree::saveBinary(const string& fileName) const {
    ofstream out(fileName, ios::binary);
    if (!out) {
        return false;
    }
    out.write("T", 1);
    uint32_t count = static_cast<uint32_t>(nodeCount);
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    if (root) {
        Node** queue = new Node*[static_cast<size_t>(nodeCount)];
        collectBFS(queue);
        for (int i = 0; i < nodeCount; ++i) {
            uint32_t len = static_cast<uint32_t>(queue[i]->value.size());
            out.write(reinterpret_cast<const char*>(&len), sizeof(len));
            if (len > 0) {
                out.write(queue[i]->value.data(), static_cast<streamsize>(len));
            }
        }
        delete[] queue;
    }
    return out.good();
}

bool CompleteBinaryTree::loadBinary(const string& fileName) {
    ifstream in(fileName, ios::binary);
    if (!in) {
        return false;
    }
    char type = 0;
    if (!in.read(&type, 1) || type != 'T') {
        return false;
    }
    uint32_t count = 0;
    if (!in.read(reinterpret_cast<char*>(&count), sizeof(count))) {
        return false;
    }
    CompleteBinaryTree loaded;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t len = 0;
        if (!in.read(reinterpret_cast<char*>(&len), sizeof(len))) {
            return false;
        }
        string item(static_cast<size_t>(len), '\0');
        if (len > 0 && !in.read(&item[0], static_cast<streamsize>(len))) {
            return false;
        }
        loaded.insert(item);
    }
    swap(loaded);
    return true;
}
