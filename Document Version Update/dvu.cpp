#include <bits/stdc++.h>
using namespace std;

// -------- AVL NODE -------
struct Node {
    string version;
    Node *l,*r;
    int h;
    Node(string v):version(v),l(NULL),r(NULL),h(1){}
};

int height(Node* n){ return n? n->h:0; }

Node* rotateRight(Node* y){
    Node* x=y->l; Node* T=x->r;
    x->r=y; y->l=T;
    y->h=max(height(y->l),height(y->r))+1;
    x->h=max(height(x->l),height(x->r))+1;
    return x;
}

Node* rotateLeft(Node* x){
    Node* y=x->r; Node* T=y->l;
    y->l=x; x->r=T;
    x->h=max(height(x->l),height(x->r))+1;
    y->h=max(height(y->l),height(y->r))+1;
    return y;
}

int getBalance(Node* n){ return n? height(n->l)-height(n->r):0; }

Node* insertAVL(Node* node,string v){
    if(!node) return new Node(v);
    if(v < node->version) node->l = insertAVL(node->l, v);
    else node->r = insertAVL(node->r, v);

    node->h = 1 + max(height(node->l), height(node->r));
    int bal = getBalance(node);

    if(bal > 1 && v < node->l->version) return rotateRight(node);
    if(bal < -1 && v > node->r->version) return rotateLeft(node);
    if(bal > 1 && v > node->l->version){
        node->l = rotateLeft(node->l); 
        return rotateRight(node);
    }
    if(bal < -1 && v < node->r->version){
        node->r = rotateRight(node->r); 
        return rotateLeft(node);
    }
    return node;
}

// ---------------- TRIE (for doc names) ----------------
struct Trie {
    bool end=false;
    unordered_map<char,Trie*> child;
};

class DocVersionSystem {
    Trie* troot = new Trie();
    unordered_map<string, Node*> versionsAVL;      // name → AVL tree root
    unordered_map<string, vector<string>> verList; // sorted list for binary search

public:

    // insert document name into Trie
    void addDocName(string name){
        Trie* t = troot;
        for(char c : name){
            if(!t->child[c]) t->child[c] = new Trie();
            t = t->child[c];
        }
        t->end = true;
    }

    // insert version into AVL and vector list
    void addVersion(string name, string ver){
        versionsAVL[name] = insertAVL(versionsAVL[name], ver);

        verList[name].push_back(ver);
        sort(verList[name].begin(), verList[name].end()); // keep sorted
    }

    // ---------- BINARY SEARCH FOR A VERSION ----------
    bool versionExists(string name, string ver){
        if(!verList.count(name)) return false;
        return binary_search(verList[name].begin(), verList[name].end(), ver);
    }
};

int main(){
    DocVersionSystem dv;

    dv.addDocName("policy");

    dv.addVersion("policy", "v1");
    dv.addVersion("policy", "v3");
    dv.addVersion("policy", "v2");

    cout << "Searching v2: " 
         << (dv.versionExists("policy","v2") ? "Found" : "Not Found") << endl;

    cout << "Searching v5: " 
         << (dv.versionExists("policy","v5") ? "Found" : "Not Found") << endl;

    cout << "Done";
}
