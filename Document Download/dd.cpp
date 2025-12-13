#include <bits/stdc++.h>
using namespace std;

class DownloadSys {
    unordered_map<string,string> db; // file → content
    queue<string> cache;            // simple LRU queue

public:
    void addFile(string f,string c){ db[f]=c; }

    string download(string f){
        cache.push(f); // cached
        return db[f];
    }

    void sortLogs(vector<int>& logs){
        stable_sort(logs.begin(), logs.end()); // merge sort equivalent in STL
    }
};

int main(){
    DownloadSys d;
    d.addFile("a.pdf","PDF DATA");

    cout<<d.download("a.pdf");
}
