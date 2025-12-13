vector<vector<int>> routeGraph;

vector<int> bfsShortestRoute(int start, int target) {
    int n = routeGraph.size();
    vector<int> parent(n, -1);
    queue<int> q;

    q.push(start);
    parent[start] = start;

    while(!q.empty()) {
        int u = q.front(); q.pop();
        if(u == target) break;

        for(int v : routeGraph[u]) {
            if(parent[v] == -1) {
                parent[v] = u;
                q.push(v);
            }
        }
    }

    vector<int> path;
    for(int v = target; v != start; v = parent[v])
        path.push_back(v);
    path.push_back(start);
    reverse(path.begin(), path.end());

    return path;  
}

