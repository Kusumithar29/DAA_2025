struct Trie {
    bool end = false;
    unordered_map<char, Trie*> ch;
};

Trie* root = new Trie();
unordered_map<string,string> customerToDoc;

// Insert customer name
void insertTrie(string s) {
    Trie* t = root;
    for(char c: s) {
        if(!t->ch[c]) t->ch[c] = new Trie();
        t = t->ch[c];
    }
    t->end = true;
}

// BFS for overlapping people with same document
unordered_map<string, vector<string>> graphDoc;

bool detectDuplicate(string doc) {
    queue<string> q;
    unordered_set<string> vis;

    q.push(doc); vis.insert(doc);

    int count = 0;
    while(!q.empty()) {
        string u = q.front(); q.pop();
        count++;

        for(auto &v: graphDoc[u]) {
            if(!vis.count(v)) {
                vis.insert(v);
                q.push(v);
            }
        }
    }
    return count > 1;   // more than 1 user sharing doc → fraud
}

