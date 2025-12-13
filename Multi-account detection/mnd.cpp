// Graph: account → linked accounts
unordered_map<string, vector<pair<string,int>>> accGraph;

// BFS for suspicious clusters
bool detectCluster(string start) {
    queue<string> q;
    unordered_set<string> vis;

    q.push(start); vis.insert(start);

    int count = 0;
    while(!q.empty()) {
        string u = q.front(); q.pop();
        count++;
        for(auto &p : accGraph[u]) {
            string v = p.first;
            if(!vis.count(v)) {
                vis.insert(v);
                q.push(v);
            }
        }
    }
    return count > 3;   // cluster size threshold
}

// Heap: rank risky accounts
vector<string> rankRisk() {
    priority_queue<pair<int,string>> pq;

    for(auto &kv : accGraph)
        pq.push({kv.second.size(), kv.first});

    vector<string> result;
    while(!pq.empty()) {
        result.push_back(pq.top().second);
        pq.pop();
    }
    return result;
}

