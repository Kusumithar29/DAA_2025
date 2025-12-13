#include <bits/stdc++.h>
using namespace std;

// Hash table: phone → last SIM change timestamp
unordered_map<string, long long> lastSimChange;

// Sliding window: last N security events
unordered_map<string, deque<long long>> simActivity; 

void recordSimChange(string phone, long long t) {
    lastSimChange[phone] = t;      // store latest
    simActivity[phone].push_back(t);

    if(simActivity[phone].size() > 5)   // sliding window of 5 events
        simActivity[phone].pop_front();
}

bool detectSimSwap(string phone, long long now) {
    auto &w = simActivity[phone];
    if(w.size() < 2) return false;

    return (now - w[w.size()-2]) < 24*3600;  // SIM swap within 24 hours
}

