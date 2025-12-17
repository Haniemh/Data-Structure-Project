#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    
    Node(int val) : data(val), next(NULL) {}
};


class LinkedList {
private:
    Node* head;
    
public:
    LinkedList() : head(NULL) {}
    
   
    void insertSorted(int value) {
        Node* newNode = new Node(value);
       
        if (head == NULL || value < head->data) {
            newNode->next = head;
            head = newNode;
            return;
        }
        
        Node* current = head;
        
        while (current->next != NULL && current->next->data < value) {
            current = current->next;
        }
        
        
        newNode->next = current->next;
        current->next = newNode;
    }
    
    
    void printList() {
        Node* current = head;
        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }
    
    
};

int main() {
    int n, x;
    LinkedList list;
    
   
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        int num;
        cin >> num;
        list.insertSorted(num);
    }
    
    cin >> x;
    
  
    list.insertSorted(x);
    
   
    list.printList();
    
    return 0;
}