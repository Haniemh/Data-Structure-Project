#include <iostream>
#include <stack>
using namespace std;

struct Node {
    int data;
    Node* next;
    
    Node(int val) : data(val), next(NULL) {}
};

class Stack
{
private:

  Node* head;
   
public:
    Stack() : head(NULL){};

    void push(int val){
        Node* newNode = new Node(val);
        newNode -> next = head;
        head=newNode;
        
    }
    int top(){
        if (empty()) { 
            return -1;
        }
        return head->data;
    }

    void pop() {
        if (empty()) {
           
            return;
        }
        Node* temp = head;
        head = head->next; 
       
        delete temp; 
    }

    bool empty(){
        return head== NULL;
    }
    
};

    int main(){
        int n;
        cin>>n;
        int arr[n];
        for(int i=0 ; i<n ; i++){
            cin>>arr[i];
        }

       Stack  s;
        long long sum = 0 ;
        int left[n];
        int right[n];
        for (int i = 0; i < n; ++i) {
            while (!s.empty() && arr[s.top()] < arr[i]) {
                s.pop();
            }
            left[i] = s.empty() ? -1 : s.top();
            s.push(i);
        }
    
        while(!s.empty())
          s.pop();
          
    
        
        for (int i = n - 1; i >= 0; --i) {
            while (!s.empty() && arr[s.top()] <= arr[i]) {
                s.pop();
            }
            right[i] = s.empty() ? n : s.top();
            s.push(i);
        }
    
        
        for (int i = 0; i < n; ++i) {
            sum += (long long)arr[i] * (i - left[i]) * (right[i] - i);
        }
    
        
    cout<<sum;
    return 0 ;
    }
    
