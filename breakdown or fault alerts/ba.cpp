priority_queue<pair<int,string>> faultQueue; // severity, message
unordered_map<int,string> busHealth;

void reportFault(int busID, int severity, string issue) {
    busHealth[busID] = issue;
    faultQueue.push({severity, "Bus " + to_string(busID) + ": " + issue});
}

string getNextFault() {
    if(faultQueue.empty()) return "";
    auto f = faultQueue.top(); faultQueue.pop();
    return f.second;
}

