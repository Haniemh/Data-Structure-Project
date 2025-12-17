#include <iostream>
#include <fstream>
#include <string> 
#include <sstream>
using namespace std;

const int ENTERIES = 800000;
const int TIME_STEP = 40998;
const int MAX = 2008;
const string name = "large";

struct Point
{
    int index;
    int A,B,C,D,E,F,G;
};

class Node
{
    public:
        Point data;
        Node* parent = nullptr;
        Node* children = nullptr;
        Node* sibling = nullptr;

        Node(Point value) {
            data = value;
            parent = nullptr;
            children = nullptr;
            sibling = nullptr;
        }
};

struct Time_Step
{
    Node* node = nullptr;
    int start;
    int end;
    Time_Step* next_start = nullptr;
    Time_Step* next_end = nullptr;
};

bool dominates(Node* a, Node* b)
{
    bool flag = false;
    if(a->data.A > b->data.A)
        return false;
    else if(a->data.A < b->data.A)
        flag = true;
    if(a->data.B > b->data.B)
        return false;
    else if(a->data.B < b->data.B)
        flag = true;
    if(a->data.C > b->data.C)
        return false;
    else if(a->data.C < b->data.C)
        flag = true;
    if(a->data.D > b->data.D)
        return false;
    else if(a->data.D < b->data.D)
        flag = true;
    if(a->data.E > b->data.E)
        return false;
    else if(a->data.E < b->data.E)
        flag = true;
    if(a->data.F > b->data.F)
        return false;
    else if(a->data.F < b->data.F)
        flag = true;
    if(a->data.G > b->data.G)
        return false;
    else if(a->data.G < b->data.G)
        flag = true;
    return flag;
}

class BJR_Tree
{
    public:
    Node* root;
    Node* p;

    BJR_Tree(Node* l)
    {
        root = l;
        p = l;
    }

 void lazyInject(Node* root , Node* v){
    int d = 24;
    if (root == nullptr || Depth(root) < d) {
        Node* c = root->children;
        int g = INT_MAX;
        Node* t = nullptr;
        while (c != nullptr) {
            if (dominates(c, v) && Desc(c)<g ) {
                 t=c; 
                 g=Desc(c);
                   
                
            }
            c = c->sibling;
        }

        if (t!= nullptr) {
            inject(t, v);  
            return;
        }
    }

    v->parent = root;
    v->sibling = root->children;
    root->children = v;

    if(root == nullptr || Depth(root) < d){
        
      Node** prevLink = &(v->sibling);
      Node* c = v->sibling;
 
      while (c != nullptr) {
         Node* next = c->sibling;
         if (dominates(v, c)) {
             *prevLink = next;
             c->parent = v;
             c->sibling = v->children;
             v->children = c;
        } else {
             prevLink = &(c->sibling);
        }
        c = next;
    }
 }
}
 
void inject(Node* parent , Node* e)
    {
        Node* c = parent->children;
        while(c != nullptr){
            if(dominates(c, e)){
                inject(c, e);
                return;
            }
            c = c->sibling;
        }

        e->parent = parent;
        e->sibling = parent->children;
        parent->children = e;

        Node** prevLink = &(e->sibling);
        c = e->sibling;

        while (c != nullptr) {
            Node* next = c->sibling;
            if (dominates(e, c)) {
                *prevLink = next;
                c->parent = e;
                c->sibling = e->children;
                e->children = c;
            } else {
                prevLink = &(c->sibling);
            }
            c = next;
        }
    }
int Depth(Node* node){
        int depth = 0;
        while (node->parent != nullptr) {
        depth++;
        node = node->parent;
    }
    return depth;
   }
   
   int Desc(Node* node){
        if (node == nullptr) return 0;
        int count = 0;
        Node* c = node->children;
        while (c != nullptr) {
        count += 1 + Desc(c);
        c = c->sibling;
    }
    return count;
 }
  
void eject(Node* e) 
    {
        Node* parent = e->parent;
        Node* c = e->children;
        Node* prev = nullptr;
        Node* iter = parent->children;

        while (iter != nullptr) {
            if (iter == e) {
                if (prev == nullptr)
                    parent->children = iter->sibling;
                else
                    prev->sibling = iter->sibling;
                break;
            }
            prev = iter;
            iter = iter->sibling;
        }

        while (c != nullptr) {
            Node* next = c->sibling;
            lazyInject
            (parent, c);
            c = next;
        }
    }
};

void makeData(Node** dataset)
{
    string path = "C:\\Users\\Asus\\Desktop\\DS-FP-402243094_402243096-HanaLashkari_HanieMahmmoudali\\dataset\\" + name + "\\" + name + ".input";
    ifstream file(path);

    if (file.is_open()) {
        for(int i=0 ; i < ENTERIES ; i++) {
            Point p = {};
            file >> p.A;
            file >> p.B;
            file >> p.C;
            file >> p.D;
            file >> p.E;
            file >> p.F;
            file >> p.G;
            p.index = i;
            dataset[i] = new Node(p);
        }
        file.close();
    }
}

void makeTime(Time_Step*** set , Node** dataset)
{
    string path = "C:\\Users\\Asus\\Desktop\\DS-FP-402243094_402243096-HanaLashkari_HanieMahmmoudali\\dataset\\" + name + "\\" + name + ".times";
    ifstream file(path);
    Time_Step** times = new Time_Step*[ENTERIES];

    for(int i = 0; i < TIME_STEP; i++)
    {
        set[i][0] = nullptr;
        set[i][1] = nullptr;
    }
    
    if (file.is_open()) {
        for(int i=0; i < ENTERIES ; i++) {
            int start , end;
            times[i] = new Time_Step();
            file >> times[i]->start;
            file >> times[i]->end;
            times[i]->node = dataset[i];
        }
        file.close();
    }

    for(int j = 0 ; j < ENTERIES ; j++)
    {
        int i = times[j]->start;
        if(set[i][0] == nullptr)
        {
            set[i][0] = times[j];
        }
        else 
        {
            Time_Step* p = set[i][0];
            while(p->next_start != nullptr)
                {p = p->next_start;}
            p->next_start = times[j];
        }
    }

    for(int j = 0 ; j < ENTERIES ; j++)
    {
        int i = times[j]->end;
        if(set[i][1] == nullptr)
        {
            set[i][1] = times[j];
        }
        else 
        {
            Time_Step* p = set[i][1];
            while(p->next_end != nullptr)
                {p = p->next_end;}
            p->next_end = times[j];
        }
    }
    delete[] times;
}

void computation(BJR_Tree tree , Time_Step*** times)
{
    string path = "C:\\Users\\Asus\\Desktop\\DS-FP-402243094_402243096-HanaLashkari_HanieMahmmoudali\\dataset\\" + name + "\\" + name + ".out";
    ofstream out(path);

    if (!out.is_open()) {
        cerr << "Cannot open file: " << path << endl;
        return;
    }

    for(int i = 0 ; i < TIME_STEP - 9 ; i++)
    {
        Time_Step* first_inject = times[i][0];
        Time_Step* first_eject = times[i][1];

        while(first_inject != nullptr){
            tree.lazyInject(tree.root , first_inject->node);
            first_inject = first_inject->next_start;
        }

        while(first_eject != nullptr){
            tree.eject(first_eject->node);
            Time_Step* p = first_eject;
            first_eject = first_eject->next_end;
            delete p->node;
            delete p;
        }
        
        Node* c = tree.root->children;
        int count = 0;
        while (c) {
            ++count;
            c = c->sibling;
        }
        Node** arr = new Node*[count];
        c = tree.root->children;
        for (int i = 0; i < count; ++i) {
            arr[i] = c;
            c = c->sibling;
        }

        for (int i = 0; i < count - 1; ++i) {
            int minIdx = i;
            for (int j = i + 1; j < count; ++j) {
                if (arr[j]->data.index < arr[minIdx]->data.index) {
                    minIdx = j;
                }
            }
            if (minIdx != i) {
                Node* tmp = arr[i];
                arr[i] = arr[minIdx];
                arr[minIdx] = tmp;
            }
        }

        for (int i = 0; i < count; ++i) {
            out << arr[i]->data.index << " ";
        }
        if(i < TIME_STEP-1)
            out << endl;
        delete[] arr;
    }
    out.close();
}

void compareFiles()
{
    string path1 = "C:\\Users\\Asus\\Desktop\\DS-FP-402243094_402243096-HanaLashkari_HanieMahmmoudali\\dataset\\" + name + "\\" + name + ".out";
    string path2 = "C:\\Users\\Asus\\Desktop\\DS-FP-402243094_402243096-HanaLashkari_HanieMahmmoudali\\dataset\\" + name + "\\" + name + ".refout";
    ifstream f1(path1);
    ifstream f2(path2);

    if (!f1.is_open() || !f2.is_open()) {
        cerr << "can not open" << endl;
        return;
    }

    string line1, line2;
    int line_number = 1;
    while (true) {
        bool end1 = !getline(f1, line1);
        bool end2 = !getline(f2, line2);
        if (end1 && end2) break;
        if (end1 || end2) {
            cout << "Mismatch in number of lines at line " << line_number << endl;
            cout << "incorrect skylines" << endl;
            return;
        }
        istringstream s1(line1), s2(line2);
        string word1, word2;
        int word_index = 1;
        while (true) {
            bool w1 = bool(s1 >> word1);
            bool w2 = bool(s2 >> word2);
            if (!w1 && !w2) break;
            if (w1 != w2 || word1 != word2) {
                cout << "Difference found at line " << line_number << ", word " << word_index << endl;
                cout << "  File 1: " << (w1 ? word1 : "[none]") << endl;
                cout << "  File 2: " << (w2 ? word2 : "[none]") << endl;
                cout << "incorrect skylines" << endl;
                return;
            }
            word_index++;
        }
        line_number++;
    }
    cout << "correct skylines" << endl;
}

int main(int argc, char const *argv[])
{
    Node** dataset = new Node*[ENTERIES];
    Time_Step*** times = new Time_Step**[TIME_STEP];
    for (int i = 0; i < TIME_STEP; ++i) {
        times[i] = new Time_Step*[2];
        times[i][0] = nullptr;
        times[i][1] = nullptr;
    }
    makeData(dataset);
    makeTime(times , dataset);
    Point O = {0,0,0,0,0,0,0};
    BJR_Tree tree(new Node(O));
    computation(tree , times);
    for (int i = 0; i < TIME_STEP; ++i) {
        delete[] times[i];
    }
    delete[] times;
    delete[] dataset;
    compareFiles();
    return 0;
}