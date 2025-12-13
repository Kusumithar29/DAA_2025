// Conceptual: incoming requests pushed to min-heap (by timestamp) and max-heap (by severity)
#include <bits/stdc++.h>
using namespace std;
struct Req { int id; int severity; long long ts; };

struct BySeverity { bool operator()(const Req& a,const Req& b) const { return a.severity < b.severity; } };
struct ByTime { bool operator()(const Req& a,const Req& b) const { return a.ts > b.ts; } };

int main(){
    priority_queue<Req, vector<Req>, BySeverity> urgentHeap; // highest severity first
    priority_queue<Req, vector<Req>, ByTime> fifoHeap;       // earliest time first

    // sample requests
    Req r1{1, 2, time(nullptr)-10};
    Req r2{2, 9, time(nullptr)-5};
    Req r3{3, 5, time(nullptr)};

    urgentHeap.push(r1); urgentHeap.push(r2); urgentHeap.push(r3);
    fifoHeap.push(r1); fifoHeap.push(r2); fifoHeap.push(r3);

    cout<<"Serve by severity: "<<urgentHeap.top().id<<"\n"; // should be r2
    cout<<"Serve by FIFO: "<<fifoHeap.top().id<<"\n";      // should be r1
}

