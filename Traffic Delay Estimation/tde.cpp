unordered_map<int, vector<int>> slidingWindow; // roadID → recent speeds
unordered_map<int,int> lookupNormal; // normal speed table

void updateSpeed(int roadID, int speed) {
    auto &w = slidingWindow[roadID];
    w.push_back(speed);
    if(w.size() > 5) w.erase(w.begin());  // window size = 5
}

bool detectDelay(int roadID) {
    auto &w = slidingWindow[roadID];
    if(w.size() < 5) return false;

    int avg = accumulate(w.begin(), w.end(), 0) / w.size();
    return avg < lookupNormal[roadID]; 
}

