#include <bits/stdc++.h>
using namespace std;

// Hash table: applianceID → latest consumption value
unordered_map<int, double> latestReading;

// Arrays storing full time-series readings per appliance
unordered_map<int, vector<double>> historyData;

// Collect readings
void updateConsumption(int applianceID, double reading) {
    latestReading[applianceID] = reading;         // O(1)
    historyData[applianceID].push_back(reading);  // O(1) amortized
}

// Heap Sort to get sorted usage values
vector<double> heapSortUsage(int applianceID) {
    priority_queue<double> maxHeap;

    for(double r : historyData[applianceID])
        maxHeap.push(r);

    vector<double> sorted;
    while(!maxHeap.empty()) {
        sorted.push_back(maxHeap.top());
        maxHeap.pop();
    }
    return sorted;   // O(n log n)
}

