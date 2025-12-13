// Conceptual: Trie for prefix search + HashTable for metadata (file path)
#include <bits/stdc++.h>
using namespace std;

struct Trie {
    bool end=false;
    array<Trie*,26> ch{};
    void insert(const string &s){
        Trie* cur = this;
        for(char c: s){
            int i = tolower(c)-'a';
            if(i<0||i>=26) continue;
            if(!cur->ch[i]) cur->ch[i]=new Trie();
            cur = cur->ch[i];
        }
        cur->end = true;
    }
    bool prefixExists(const string &p){
        Trie* cur = this;
        for(char c: p){
            int i = tolower(c)-'a';
            if(i<0||i>=26) continue;
            if(!cur->ch[i]) return false;
            cur = cur->ch[i];
        }
        return true;
    }
};

int main(){
    Trie trie;
    unordered_map<string,string> meta; // docName -> storagePath

    // add document
    trie.insert("income_certificate");
    meta["income_certificate"] = "/server/docs/income.pdf";

    // search prefix
    cout << "prefix 'inc' exists? " << trie.prefixExists("inc") << "\n";
    cout << "path: " << meta["income_certificate"] << "\n";
}

