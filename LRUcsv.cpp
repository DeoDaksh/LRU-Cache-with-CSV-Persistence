#include <iostream>
#include <fstream>
#include <unordered_map>
using namespace std;
class LRUCache {
public:
    class Node {
    public:
        int key;
        string value;
        Node* prev;
        Node* next;
        Node(int k, string v) {
            key = k;
            value = v;
            prev = next = NULL;
        }
    };

    Node* head;
    Node* tail;
    unordered_map<int, Node*> m;
    int limit;

    LRUCache(int capacity) {
        limit = capacity;
        head = new Node(-1, "default");
        tail = new Node(-1, "default");
        head->next = tail;
        tail->prev = head;
    }

    void addNode(Node* node) {
        Node* temp = head->next;
        node->next = temp;
        node->prev = head;
        head->next = node;
        temp->prev = node;
    }

    void delNode(Node* node) {
        Node* p = node->prev;
        Node* n = node->next;
        p->next = n;
        n->prev = p;
    }

    string get(int key) {
        if (m.find(key) == m.end()) return "NOT FOUND";

        Node* node = m[key];
        string res = node->value;

        delNode(node);
        addNode(node);

        return res;
    }

    void put(int key, string value) {
        if (m.find(key) != m.end()) {
            Node* node = m[key];
            delNode(node);
            m.erase(key);
            delete node;
        }

        if (m.size() == limit) {
            Node* lru = tail->prev;
            delNode(lru);
            m.erase(lru->key);
            delete lru;
        }

        Node* newNode = new Node(key, value);
        addNode(newNode);
        m[key] = newNode;
    }
};
void help(LRUCache &kache){
    cout<<"to input data press 1\n";
    cout<<"to get data press 2\n";
    cout<<"to exit press any key\n";
    int n;
    cin>>n;
    if(n==1){
        int key;
        string value;
        cout<<"enter key and value:";
        cin>>key>>value;
        kache.put(key,value);
        help(kache);
    }
    else if(n==2){
        int key;
        cout<<"enter key to get value:";
        cin>>key;
        cout<<kache.get(key)<<endl;
        help(kache);
    }
    else{
        return;
    }
    return;
}
int main()
{
    string s;
    cout<<"enter file path:";
    cin>>s;
    int l;
    cout<<"enter the limit:";
    cin>>l;
    LRUCache kache(l);
    ifstream fin(s);
    if (!fin.good()) {
        ofstream fout(s);
        fout << "id,name\n";
        fout.close();
        cout << "CSV file created.\n";
    } 
    else {
        string line;
        getline(fin, line);
        while (getline(fin, line)) {
            int commaPos = line.find(',');
            int id = stoi(line.substr(0, commaPos));
            string name = line.substr(commaPos + 1);
            kache.put(id,name);
            cout<<id<<" "<<name<<endl;
        }
    }
    help(kache);
    ofstream fout(s);
    fout << "id,name\n";
    LRUCache::Node* current = kache.head->next;
    while(current != kache.tail){
        fout<<current->key<<","<<current->value<<"\n";
        current = current->next;
    }
    fout.close();
    fin.close();
    return 0;
}   