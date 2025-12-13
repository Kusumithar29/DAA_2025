unordered_map<int,int> expectedNodeForBus;  // busID → expected node
unordered_map<int,int> currentNodeForBus;   // busID → detected node

bool checkDeviation(int busID) {
    return expectedNodeForBus[busID] != currentNodeForBus[busID];
}

