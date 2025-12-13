// Hash table: applianceID → total usage
unordered_map<int, double> totalUsage;
// Array (vector) for hourly usage pattern
unordered_map<int, vector<double>> hourlyUsage; // 24 values

void recordHourlyUsage(int applianceID, int hour, double units) {
    if(hourlyUsage[applianceID].size() == 0)
        hourlyUsage[applianceID] = vector<double>(24, 0.0);

    hourlyUsage[applianceID][hour] += units;    // Array update O(1)
    totalUsage[applianceID] += units;           // Hash table update
}

// Compare latest usage with average (for anomaly detection)
bool detectAnomaly(int applianceID, double latestReading) {
    auto &use = historyData[applianceID];
    if(use.size() < 5) return false;

    double avg = accumulate(use.begin(), use.end(), 0.0) / use.size();

    return latestReading > avg * 1.5;  // 50% spike
}

