// Graph: caller → {receiver, call_weight}
unordered_map<string, vector<pair<string,int>>> callGraph;

// Sliding window: track call frequency
unordered_map<string, deque<int>> freqWin;

void addCall(string from, string to, int w) {
    callGraph[from].push_back({to, w});
    freqWin[from].push_back(1);
    if(freqWin[from].size() > 10)
        freqWin[from].pop_front();
}

// BFS to detect call loops/clusters
bool detectLoop(string start) {
    queue<string> q;
    unordered_set<string> vis;
    q.push(start);
    vis.insert(start);

    while(!q.empty()) {
        string u = q.front(); q.pop();
        for(auto &p : callGraph[u]) {
            string v = p.first;
            if(vis.count(v)) return true;
            vis.insert(v);
            q.push(v);
        }
    }
    return false;
}

// Dijkstra: detect risky high-weight call paths
int detectRiskScore(string start) {
    unordered_map<string,int> dist;
    priority_queue<pair<int,string>, vector<pair<int,string>>, greater<>> pq;

    dist[start] = 0;
    pq.push({0,start});

    while(!pq.empty()) {
        auto [d,u] = pq.top(); pq.pop();
        for(auto &p: callGraph[u]) {
            string v = p.first;
            int w = p.second;
            if(!dist.count(v) || d+w < dist[v]) {
                dist[v] = d+w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist.size();
}

