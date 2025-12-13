unordered_map<int,string> busStatus;
queue<string> eventQueue;

void pushUpdate(int busID, string msg) {
    busStatus[busID] = msg; // latest status
    eventQueue.push("Bus " + to_string(busID) + ": " + msg);
}

string popAppNotification() {
    if(eventQueue.empty()) return "";
    string msg = eventQueue.front();
    eventQueue.pop();
    return msg;
}

