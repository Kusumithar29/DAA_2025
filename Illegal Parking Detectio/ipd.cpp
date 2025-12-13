// Hash Table for entry times
unordered_map<string, long long> entryTime;

// List of vehicles to check regularly
vector<string> activeVehicles;

void addVehicle(string v, long long t) {
    entryTime[v] = t;
    activeVehicles.push_back(v);
}

void checkOverstay(long long now) {
    for(string v : activeVehicles) {
        long long parkedTime = (now - entryTime[v]) / 3600;

        if(parkedTime > 4) {  // allowed time = 4 hours
            cout << "Overstay detected for vehicle " << v
                 << " Parked for " << parkedTime << " hours.\n";
        }
    }
}

