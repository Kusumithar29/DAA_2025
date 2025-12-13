// Conceptual: store alerts with severity & timestamp, pop highest severity first
#include <bits/stdc++.h>
using namespace std;
struct Alert {
    int severity; long long ts; string msg;
    bool operator<(const Alert& o) const {
        if(severity!=o.severity) return severity < o.severity; // max-heap by severity
        return ts > o.ts; // older first for same severity
    }
};

int main(){
    priority_queue<Alert> pq;
    pq.push({5, time(nullptr), "Minor delay"});
    pq.push({10, time(nullptr), "Accident - emergency"});
    pq.push({7, time(nullptr), "Route diversion"});

    while(!pq.empty()){
        auto a = pq.top(); pq.pop();
        cout << "ALERT(sv="<<a.severity<<"): "<<a.msg<<"\n";
    }
}

