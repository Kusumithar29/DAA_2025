Trie* msgTrie = new Trie();
unordered_map<string, int> msgCount;

// Insert spam keywords in Trie
void insertSpamWord(string s) {
    Trie* t = msgTrie;
    for(char c : s) {
        if(!t->ch[c]) t->ch[c] = new Trie();
        t = t->ch[c];
    }
    t->end = true;
}

// Check sender frequency
bool checkFreq(string sender) {
    return msgCount[sender] > 10;
}

// Rabin-Karp pattern match
bool containsSpam(string text, string pat) {
    return rabinKarp(text, pat);
}

// Record message
bool detectSpamMessage(string sender, string text, string keyword) {
    msgCount[sender]++;

    if(checkFreq(sender)) return true;

    if(containsSpam(text, keyword)) return true;

    return false;
}

