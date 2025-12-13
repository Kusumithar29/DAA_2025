// BST implemented using std::set of (distance, busID)
set<pair<double,int>> bstNearest;

void updateBusDistance(int busID, double distance) {
    bstNearest.insert({distance, busID});
}

pair<double,int> nearestBus() {
    return *bstNearest.begin();  // O(log n)
}

