#include <iostream>
using namespace std;

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int v) {
        val = v;
        left = right = nullptr;
    }
};

Node* insert(Node* root, int val) {
    if (root == NULL) return new Node(val);
    if (val < root->val)
        root->left = insert(root->left, val);
    else
        root->right = insert(root->right, val);
    return root;
}


bool isDeadEnd(Node* root, int minVal, int maxVal) {
    if (root == NULL)
        return false;

   
    if (minVal == maxVal)
        return true;

    return isDeadEnd(root->left, minVal, root->val - 1) ||
           isDeadEnd(root->right, root->val + 1, maxVal);
}

int main() {
    int n;
    cin >> n;
    Node* root = NULL;
    int val;
    for (int i = 0; i < n; ++i) {
        cin >> val;
        root = insert(root, val);
    }

    if (isDeadEnd(root, 1, 100000)) 
        cout << "YES" << endl;
    else
        cout << "NO" << endl;

    return 0;
}