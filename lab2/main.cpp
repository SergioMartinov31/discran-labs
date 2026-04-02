#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cctype>

class BTree {
    struct Node {
        bool leaf;
        std::vector<std::pair<std::string, uint64_t>> data;
        std::vector<Node*> children;

        Node(bool leaf) : leaf(leaf) {}
    };

public:
    BTree(int t) : t(t) {
        root = new Node(true);
    }

    // 🔍 поиск значения
    bool searchValue(const std::string& key, uint64_t& value) {
        Node* node = find(root, key);
        if (!node) return false;

        for (auto& p : node->data) {
            if (p.first == key) {
                value = p.second;
                return true;
            }
        }
        return false;
    }

    // ➕ вставка
    bool insertSafe(const std::string& key, uint64_t value) {
        uint64_t tmp;
        if (searchValue(key, tmp)) return false;

        insertInternal(key, value);
        return true;
    }

    // ➖ удаление
    bool removeSafe(const std::string& key) {
        uint64_t tmp;
        if (!searchValue(key, tmp)) return false;

        remove(key);
        return true;
    }

private:
    Node* root;
    int t;

    // =========================
    // 🔍 поиск
    // =========================
    Node* find(Node* node, const std::string& key) {
        int i = 0;

        while (i < node->data.size() && key > node->data[i].first) {
            i++;
        }

        if (i < node->data.size() && key == node->data[i].first) {
            return node;
        }

        if (node->leaf) return nullptr;

        return find(node->children[i], key);
    }

    // =========================
    // INSERT
    // =========================
    void insertInternal(const std::string& key, uint64_t value) {
        if (root->data.size() == 2 * t - 1) {
            Node* newRoot = new Node(false);
            newRoot->children.push_back(root);
            splitChild(newRoot, 0);
            root = newRoot;
        }

        insertNonFull(root, key, value);
    }

    void insertNonFull(Node* node, const std::string& key, uint64_t value) {
        int i = node->data.size() - 1;

        if (node->leaf) {
            while (i >= 0 && key < node->data[i].first) {
                i--;
            }
            node->data.insert(node->data.begin() + i + 1, {key, value});
        } else {
            while (i >= 0 && key < node->data[i].first) {
                i--;
            }
            i++;

            if (node->children[i]->data.size() == 2 * t - 1) {
                splitChild(node, i);

                if (key > node->data[i].first) {
                    i++;
                }
            }

            insertNonFull(node->children[i], key, value);
        }
    }

    void splitChild(Node* parent, int i) {
        Node* full = parent->children[i];
        Node* newNode = new Node(full->leaf);

        int mid = t - 1;

        for (int j = mid + 1; j < full->data.size(); j++) {
            newNode->data.push_back(full->data[j]);
        }

        if (!full->leaf) {
            for (int j = mid + 1; j < full->children.size(); j++) {
                newNode->children.push_back(full->children[j]);
            }
        }

        auto midPair = full->data[mid];

        full->data.resize(mid);

        if (!full->leaf) {
            full->children.resize(mid + 1);
        }

        parent->children.insert(parent->children.begin() + i + 1, newNode);
        parent->data.insert(parent->data.begin() + i, midPair);
    }

    // =========================
    // REMOVE
    // =========================

    void remove(const std::string& key) {
        if (!root) return;

        removeInternal(root, key);

        if (root->data.empty()) {
            Node* oldRoot = root;

            if (root->leaf) {
                root = nullptr;
            } else {
                root = root->children[0];
            }

            delete oldRoot;
        }
    }

    void removeInternal(Node* node, const std::string& key) {
        int idx = 0;

        while (idx < node->data.size() && node->data[idx].first < key) {
            idx++;
        }

        if (idx < node->data.size() && node->data[idx].first == key) {
            if (node->leaf) {
                node->data.erase(node->data.begin() + idx);
            } else {
                removeFromNonLeaf(node, idx);
            }
        } else {
            if (node->leaf) return;

            bool last = (idx == node->data.size());

            if (node->children[idx]->data.size() < t) {
                fill(node, idx);
            }

            if (last && idx > node->data.size()) {
                removeInternal(node->children[idx - 1], key);
            } else {
                removeInternal(node->children[idx], key);
            }
        }
    }

    void removeFromNonLeaf(Node* node, int idx) {
        auto key = node->data[idx];

        if (node->children[idx]->data.size() >= t) {
            auto pred = getPredecessor(node, idx);
            node->data[idx] = pred;
            removeInternal(node->children[idx], pred.first);
        }
        else if (node->children[idx + 1]->data.size() >= t) {
            auto succ = getSuccessor(node, idx);
            node->data[idx] = succ;
            removeInternal(node->children[idx + 1], succ.first);
        }
        else {
            merge(node, idx);
            removeInternal(node->children[idx], key.first);
        }
    }

    std::pair<std::string, uint64_t> getPredecessor(Node* node, int idx) {
        Node* cur = node->children[idx];
        while (!cur->leaf) cur = cur->children.back();
        return cur->data.back();
    }

    std::pair<std::string, uint64_t> getSuccessor(Node* node, int idx) {
        Node* cur = node->children[idx + 1];
        while (!cur->leaf) cur = cur->children[0];
        return cur->data[0];
    }

    void fill(Node* node, int idx) {
        if (idx > 0 && node->children[idx - 1]->data.size() >= t) {
            borrowFromPrev(node, idx);
        }
        else if (idx < node->data.size() && node->children[idx + 1]->data.size() >= t) {
            borrowFromNext(node, idx);
        }
        else {
            if (idx < node->data.size()) merge(node, idx);
            else merge(node, idx - 1);
        }
    }

    void borrowFromPrev(Node* node, int idx) {
        Node* child = node->children[idx];
        Node* sibling = node->children[idx - 1];

        child->data.insert(child->data.begin(), node->data[idx - 1]);

        if (!child->leaf) {
            child->children.insert(child->children.begin(), sibling->children.back());
            sibling->children.pop_back();
        }

        node->data[idx - 1] = sibling->data.back();
        sibling->data.pop_back();
    }

    void borrowFromNext(Node* node, int idx) {
        Node* child = node->children[idx];
        Node* sibling = node->children[idx + 1];

        child->data.push_back(node->data[idx]);

        if (!child->leaf) {
            child->children.push_back(sibling->children[0]);
            sibling->children.erase(sibling->children.begin());
        }

        node->data[idx] = sibling->data[0];
        sibling->data.erase(sibling->data.begin());
    }

    void merge(Node* node, int idx) {
        Node* child = node->children[idx];
        Node* sibling = node->children[idx + 1];

        child->data.push_back(node->data[idx]);

        for (auto& x : sibling->data) child->data.push_back(x);

        if (!child->leaf) {
            for (auto c : sibling->children) child->children.push_back(c);
        }

        node->data.erase(node->data.begin() + idx);
        node->children.erase(node->children.begin() + idx + 1);

        delete sibling;
    }
};

// =========================
// 🔧 normalize
// =========================
std::string normalize(std::string s) {
    for (auto& c : s) c = std::tolower(c);
    return s;
}

// =========================
// 🚀 MAIN
// =========================
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    BTree tree(8); // можно 8 или 16

    std::string line;

    while (std::getline(std::cin, line)) {
        try {
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string cmd;
            ss >> cmd;

            if (cmd == "+") {
                std::string word;
                uint64_t val;

                ss >> word >> val;
                word = normalize(word);

                if (tree.insertSafe(word, val)) {
                    std::cout << "OK\n";
                } else {
                    std::cout << "Exist\n";
                }
            }
            else if (cmd == "-") {
                std::string word;
                ss >> word;

                word = normalize(word);

                if (tree.removeSafe(word)) {
                    std::cout << "OK\n";
                } else {
                    std::cout << "NoSuchWord\n";
                }
            }
            else {
                std::string word = normalize(cmd);
                uint64_t val;

                if (tree.searchValue(word, val)) {
                    std::cout << "OK: " << val << "\n";
                } else {
                    std::cout << "NoSuchWord\n";
                }
            }
        }
        catch (...) {
            std::cout << "ERROR: unknown error\n";
        }
    }

    return 0;
}