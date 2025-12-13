vector<vector<pair<int,int>>> graphETA; // node → {neighbor, weight}

vector<int> dijkstra(int start) {
    int n = graphETA.size();
    vector<int> dist(n, INT_MAX);

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while(!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if(d > dist[u]) continue;

        for(auto &e : graphETA[u]) {
            int v = e.first, w = e.second;
            if(dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist; // ETA values
}

