#include <bits/stdc++.h>
using namespace std;

// ---------------- TRIE ----------------
struct Trie {
    bool end = false;
    unordered_map<char, Trie*> child;
};

class TrieStore {
public:
    Trie* root = new Trie();

    void insert(string s){
        Trie* t = root;
        for(char c : s){
            if(!t->child[c]) t->child[c] = new Trie();
            t = t->child[c];
        }
        t->end = true;
    }

    bool startsWith(string p){
        Trie* t = root;
        for(char c : p){
            if(!t->child[c]) return false;
            t = t->child[c];
        }
        return true;
    }
};

// ----------- KMP SEARCH -----------
vector<int> kmp(string t, string p){
    int n=t.size(), m=p.size();
    vector<int> lps(m), res;

    for(int i=1, len=0;i<m;){
        if(p[i]==p[len]) lps[i++] = ++len;
        else if(len) len = lps[len-1];
        else lps[i++] = 0;
    }

    for(int i=0,j=0;i<n;){
        if(t[i]==p[j]) i++, j++;
        if(j==m) res.push_back(i-j), j=lps[j-1];
        else if(i<n && t[i]!=p[j]) j? j=lps[j-1] : i++;
    }
    return res;
}

// ------------ DOCUMENT MANAGER -------------

class DocumentSystem {
    TrieStore trie;
    unordered_map<string,string> store; // title → content

public:
    void addDoc(string title, string content){
        trie.insert(title);
        store[title] = content;
    }

    bool prefixSearch(string prefix){
        return trie.startsWith(prefix);
    }

    vector<int> searchInside(string title, string word){
        return kmp(store[title], word);
    }
};

int main(){
    DocumentSystem ds;
    ds.addDoc("report2024","This is government report for e-governance.");
    cout << ds.prefixSearch("rep") << endl;

    auto pos = ds.searchInside("report2024","govern");
    cout << "Found at index: " << pos[0];
}
