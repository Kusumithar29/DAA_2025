// Sliding window: store last N readings per appliance
unordered_map<int, deque<double>> slidingWin;

// Queue for alerts
queue<string> alerts;

void addReadingSliding(int applianceID, double reading, int windowSize) {
    auto &w = slidingWin[applianceID];

    w.push_back(reading);
    if(w.size() > windowSize)
        w.pop_front();       // maintain sliding window O(1)
}

// Check if consumption average crosses threshold
void checkOveruse(int applianceID, double threshold) {
    auto &w = slidingWin[applianceID];
    if(w.size() == 0) return;

    double avg = accumulate(w.begin(), w.end(), 0.0) / w.size();

    if(avg > threshold) {
        alerts.push("Alert: Appliance " + to_string(applianceID) +
                    " exceeded limit!");
    }
}

// Get notifications
string getNextAlert() {
    if(alerts.empty()) return "";
    string msg = alerts.front();
    alerts.pop();
    return msg;
}

