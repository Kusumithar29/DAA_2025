priority_queue<pair<long long,string>,
    vector<pair<long long,string>>,
    greater<>> alertHeap;

// Insert alert
void pushAlert(string msg, long long time) {
    alertHeap.push({time, msg});   // O(log n)
}

// Pop earliest alert
string popAlert() {
    if(alertHeap.empty()) return "";
    auto p = alertHeap.top();
    alertHeap.pop();
    return p.second;
}

// Rabin–Karp substring search
bool rabinKarp(string text, string pattern) {
    const int p = 31, mod = 1e9+9;
    long long hashP = 0, hashT = 0, powP = 1;

    for(char c : pattern) {
        hashP = (hashP*p + c) % mod;
        powP = (powP*p) % mod;
    }
    for(int i=0;i<pattern.size();i++)
        hashT = (hashT*p + text[i]) % mod;

    if(hashT == hashP) return true;

    for(int i=pattern.size(); i<text.size(); i++) {
        hashT = ((hashT*p + text[i]) -
                (text[i-pattern.size()] * powP) % mod + mod) % mod;
        if(hashT == hashP) return true;
    }
    return false;
}

