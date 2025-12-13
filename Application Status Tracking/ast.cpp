// Conceptual: Hash table for AppID -> status struct
#include <bits/stdc++.h>
using namespace std;
struct Status { string stage; string dept; string ts; };

int main(){
    unordered_map<int, Status> apps;
    apps[1001] = {"submitted", "receiving", "2025-12-11 10:00"};
    apps[1001].stage = "verified";
    cout << "App1001 stage: " << apps[1001].stage << " at " << apps[1001].ts << "\n";
}

