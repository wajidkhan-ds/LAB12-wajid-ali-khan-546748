#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
        height = 0;
    }
};

class AVL {
private:
    Node* root;

    int getHeight(Node* n) {
        if (n == nullptr) return -1;
        return n->height;
    }

    void updateHeight(Node* n) {
        if (n != nullptr) {
            int lh = getHeight(n->left);
            int rh = getHeight(n->right);
            n->height = (lh > rh ? lh : rh) + 1;
        }
    }

    int getBalance(Node* n) {
        if (n == nullptr) return 0;
        return getHeight(n->left) - getHeight(n->right);
    }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);
        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);
        return y;
    }

    Node* balanceNode(Node* node) {
        updateHeight(node);
        int balance = getBalance(node);

        if (balance > 1) {
            if (getBalance(node->left) < 0) {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);
        }
        if (balance < -1) {
            if (getBalance(node->right) > 0) {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);
        }
        return node;
    }

    Node* insert(Node* node, int val) {
        if (node == nullptr) return new Node(val);

        if (val < node->data)
            node->left = insert(node->left, val);
        else if (val > node->data)
            node->right = insert(node->right, val);
        else
            return node;

        return balanceNode(node);
    }

    Node* minValueNode(Node* node) {
        Node* current = node;
        while (current->left != nullptr)
            current = current->left;
        return current;
    }

    Node* deleteNode(Node* root, int val) {
        if (root == nullptr) return root;

        if (val < root->data)
            root->left = deleteNode(root->left, val);
        else if (val > root->data)
            root->right = deleteNode(root->right, val);
        else {
            if (root->left == nullptr || root->right == nullptr) {
                Node* temp = root->left ? root->left : root->right;
                if (temp == nullptr) {
                    temp = root;
                    root = nullptr;
                } else {
                    *root = *temp;
                }
                delete temp;
            } else {
                Node* temp = minValueNode(root->right);
                root->data = temp->data;
                root->right = deleteNode(root->right, temp->data);
            }
        }

        if (root == nullptr) return root;
        return balanceNode(root);
    }

    void printTreeHelper(Node* root, string prefix, bool isTail) {
        if (root != nullptr) {
            cout << prefix;
            cout << (isTail ? "└── " : "├── ");
            cout << root->data << " (BF: " << getBalance(root) << ")\n";

            if (root->left != nullptr || root->right != nullptr) {
                if (root->left != nullptr && root->right != nullptr) {
                    printTreeHelper(root->left, prefix + (isTail ? "    " : "│   "), false);
                    printTreeHelper(root->right, prefix + (isTail ? "    " : "│   "), true);
                } else if (root->left != nullptr) {
                    printTreeHelper(root->left, prefix + (isTail ? "    " : "│   "), true);
                } else {
                    printTreeHelper(root->right, prefix + (isTail ? "    " : "│   "), true);
                }
            }
        }
    }

    void getTopKHelper(Node* node, int& k, bool findMax, int& sum, int* result, int& count) {
        if (node == nullptr || k <= 0) return;

        if (findMax) {
            getTopKHelper(node->right, k, findMax, sum, result, count);
            if (k > 0) {
                result[count++] = node->data;
                sum += node->data;
                k--;
            }
            getTopKHelper(node->left, k, findMax, sum, result, count);
        } else {
            getTopKHelper(node->left, k, findMax, sum, result, count);
            if (k > 0) {
                result[count++] = node->data;
                sum += node->data;
                k--;
            }
            getTopKHelper(node->right, k, findMax, sum, result, count);
        }
    }

public:
    AVL() { root = nullptr; }

    void insert(int val) {
        root = insert(root, val);
        cout << "\nInserted " << val << ". Current Tree:\n";
        if (root) printTreeHelper(root, "", true);
        else cout << "Tree is empty.\n";
    }

    void remove(int val) {
        root = deleteNode(root, val);
        cout << "\nDeleted " << val << ". Current Tree:\n";
        if (root) printTreeHelper(root, "", true);
        else cout << "Tree is empty.\n";
    }

    void queryTopK(int k, bool findMax) {
        int sum = 0;
        int count = 0;
        int* result = new int[k];
        int tempK = k;

        getTopKHelper(root, tempK, findMax, sum, result, count);

        cout << "\nTop " << k << " elements (" << (findMax ? "Maximum" : "Minimum") << "): ";
        for (int i = 0; i < count; i++) {
            cout << result[i] << " ";
        }
        cout << "\nSum of top " << k << " elements: " << sum << "\n";
        delete[] result;
    }
};

int main() {
    AVL tree;
    int choice, val, k;
    
    while (true) {
        cout << "\n1. Insert Node\n";
        cout << "2. Delete Node\n";
        cout << "3. Query Top K Elements\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter value to insert: ";
            cin >> val;
            tree.insert(val);
        } 
        else if (choice == 2) {
            cout << "Enter value to delete: ";
            cin >> val;
            tree.remove(val);
        } 
        else if (choice == 3) {
            cout << "Enter K: ";
            cin >> k;
            int crit;
            cout << "1 for Maximum, 2 for Minimum: ";
            cin >> crit;
            tree.queryTopK(k, crit == 1);
        } 
        else if (choice == 4) {
            break;
        } 
        else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}