// Conceptual: store form data in hash, processing queue for FIFO
#include <bits/stdc++.h>
using namespace std;
int main(){
    queue<int> processingQ;
    unordered_map<int,string> formStore; // appID -> serialized form

    // submit
    formStore[2001] = "{name:Bob}";
    processingQ.push(2001);

    // worker processes FIFO
    while(!processingQ.empty()){
        int id = processingQ.front(); processingQ.pop();
        cout << "Processing App " << id << " data=" << formStore[id] << "\n";
        // update status somewhere (e.g., hash table)
    }
}

