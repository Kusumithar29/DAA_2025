#include <bits/stdc++.h>
using namespace std;

unordered_map<int, pair<double,double>> busLocation; // busID → (lat, lon)
vector<int> recentUpdates; // store latest updated busIDs

void updateGPS(int busID, double lat, double lon) {
    busLocation[busID] = {lat, lon};  // O(1)
    recentUpdates.push_back(busID);   // O(1) amortized
}

