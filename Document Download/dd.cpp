// Conceptual: fileID -> path (hash). LRU cache for recently downloaded files.
#include <bits/stdc++.h>
using namespace std;

struct LRU {
    int cap;
    list<int> order; // front = most recent
    unordered_map<int, pair<string, list<int>::iterator>> mp; // id -> (data, it)
    LRU(int c):cap(c){}
    string get(int id){
        if(mp.find(id)==mp.end()) return ""; // miss
        order.erase(mp[id].second);
        order.push_front(id);
        mp[id].second = order.begin();
        return mp[id].first;
    }
    void put(int id, const string &data){
        if(mp.find(id)!=mp.end()){
            order.erase(mp[id].second);
        } else if((int)mp.size()==cap){
            int last = order.back(); order.pop_back();
            mp.erase(last);
        }
        order.push_front(id);
        mp[id] = {data, order.begin()};
    }
};

int main(){
    unordered_map<int,string> filePath; // fileID -> path
    filePath[11] = "/srv/fileA.pdf";
    filePath[22] = "/srv/fileB.pdf";

    LRU cache(2);
    // request file 11
    string d = cache.get(11);
    if(d.empty()){ // miss -> fetch from storage and cache it
        string path = filePath[11];
        cache.put(11, path);
        cout<<"Fetched & cached "<<path<<"\n";
    }
    // request 22
    cache.get(22); // miss
    string p = filePath[22]; cache.put(22,p);

    // request 11 again -> hit
    cout<<"Hit: "<<cache.get(11)<<"\n";
}

