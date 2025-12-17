#include <iostream>
#include <bits/stdc++.h>
using namespace std;
struct Node
{
    int data;
    Node* left, * right;
};

Node* newNode(int data)
{
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->left = node->right = NULL;
    return (node);
}


Node* insertLevelOrder(int arr[],
                       int i, int n)
{
      Node *root = nullptr;
    
    if (i < n)
    {
        root = newNode(arr[i]);
        
       
        root->left = insertLevelOrder(arr,
                   2 * i + 1, n);

        
        root->right = insertLevelOrder(arr,
                  2 * i + 2, n);
    }
    return root;
}


struct QNode
{
    Node* data;
    QNode* next;
    QNode(Node* val) : data(val), next(NULL) {}
};

class Queue
{
private:

  QNode* head;
   
public:
    Queue() : head(NULL){};

    QNode* Qhead(){
        return head;
    }

    void push(Node* val){
        QNode* newNode = new QNode(val);
        newNode -> next = NULL;
       
        if(head == NULL){
            head = newNode;
            return;
        }
        QNode* P = head;
        while(P->next != NULL){
            P = P->next;
        }
        P->next=newNode;
    }

    Node* top(){
        if (empty()) { 
            return NULL;
        }
        return head->data;
    }

    void pop() {
        if (empty()) {
           
            return;
        }
        QNode* temp = head;
        head = head->next; 
       
        delete temp; 
    }

    bool empty(){
        return head == NULL;
    }
    
};


int minDepth(Node* root) {
    if (root == NULL) return 0;

    Queue q;
    q.push(root);
    int depth = 1;

    while (!q.empty()) {
        int size = 0;
        QNode* temp = q.Qhead();
        while (temp != NULL) {
            size++;
            temp = temp->next;
        }

        for (int i = 0; i < size; i++) {
            Node* current = q.top();
             q.pop();
            if (current->left == NULL && current->right == NULL)
                return depth;
            if (current->left) q.push(current->left);
            if (current->right) q.push(current->right);
        }
        depth++;
    }
    return depth;
}



int main()
{
    int n;
    cin>>n;
    int arr[n];
    for(int i=0 ; i<n ; i++){
        cin>>arr[i];
    }
    Node* root = insertLevelOrder(arr, 0, n);
    cout << minDepth(root) << endl;
    return 0;
}

