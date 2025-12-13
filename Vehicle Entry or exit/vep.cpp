// Queue for entry/exit requests
queue<string> requestQueue;

// Array/list for storing arrival history
vector<pair<string,long long>> arrivalHistory;

// Insertion sort to insert new arrival in sorted order by time
void insertSorted(pair<string,long long> p) {
    arrivalHistory.push_back(p);
    int i = arrivalHistory.size() - 1;

    // insertion sort step
    while(i > 0 && arrivalHistory[i].second < arrivalHistory[i-1].second) {
        swap(arrivalHistory[i], arrivalHistory[i-1]);
        i--;
    }
}

void processEntry(string vehicle, long long timeIn) {
    requestQueue.push(vehicle);

    // store in sorted arrival list
    insertSorted({vehicle, timeIn});

    cout << "Vehicle " << vehicle << " entered at " << timeIn << "\n";
}

void processExit() {
    if(!requestQueue.empty()) {
        string v = requestQueue.front();
        requestQueue.pop();
        cout << "Vehicle exited: " << v << "\n";
    }
}

