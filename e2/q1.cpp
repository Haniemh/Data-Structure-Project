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
    if (root == nullptr) {
        return new Node(val);
    }
    if (val < root->val)
        root->left = insert(root->left, val);
    else
        root->right = insert(root->right, val);
    return root;
}

//lowest_common_parrent
Node* findLCP(Node* root, int n1, int n2) {
    if (root == nullptr)
        return nullptr;

    
    if (n1 < root->val && n2 < root->val)
        return findLCP(root->left, n1, n2);

  
    if (n1 > root->val && n2 > root->val)
        return findLCP(root->right, n1, n2);


    return root;
}

int main() {
    int n;
    cin >> n;
    int val;

    Node* root = NULL;

    
    for (int i = 0; i < n; ++i) {
        cin >> val;
        root = insert(root, val);
    }

    int n1, n2;
    cin >> n1 >> n2;

    Node* lcp = findLCP(root, n1, n2);
 
    cout << lcp->val << endl;
    return 0;
}