// Conceptual: Trie for doc names + balanced map for versions (simulate AVL with std::map)
#include <bits/stdc++.h>
using namespace std;

struct Trie { bool end=false; array<Trie*,26> ch{}; void insert(const string&s){Trie*cur=this;for(char c:s){int i=tolower(c)-'a'; if(i<0||i>=26) continue; if(!cur->ch[i])cur->ch[i]=new Trie(); cur=cur->ch[i];}cur->end=true;} };
int main(){
    Trie trie;
    unordered_map<string, map<int,string>> versions; // doc -> (version -> content). map is balanced (conceptual AVL)

    trie.insert("policy_doc");
    versions["policy_doc"][1] = "Initial";
    versions["policy_doc"][2] = "Revise A";

    // keep last N versions (simple)
    auto &m = versions["policy_doc"];
    while(m.size() > 5) m.erase(m.begin()); // drop oldest

    cout << "Latest version: " << prev(m.end())->first << " -> " << prev(m.end())->second << "\n";
}

