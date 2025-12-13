#include <bits/stdc++.h>
using namespace std;

class ServiceQueue {
    priority_queue<int, vector<int>, greater<int>> minHeap;

public:
    void addRequest(int priority){ minHeap.push(priority); }

    void process(){
        while(!minHeap.empty()){
            cout<<"Serving priority "<<minHeap.top()<<endl;
            minHeap.pop();
        }
    }

    void exportSorted(){
        vector<int> v;
        while(!minHeap.empty()){ v.push_back(minHeap.top()); minHeap.pop(); }
        sort(v.begin(), v.end());
        for(int x : v) cout<<x<<" ";
    }
};

int main(){
    ServiceQueue sq;
    sq.addRequest(3);
    sq.addRequest(1);
    sq.addRequest(2);
    sq.process();
}
