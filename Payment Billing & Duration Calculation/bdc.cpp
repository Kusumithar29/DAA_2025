// Hash Table: Vehicle → timeIn
unordered_map<string, long long> timeInTable;

// Lookup table: hour → rate
int rateTable[24];

void setRate(int hour, int rate) {
    rateTable[hour] = rate;
}

void logEntryTime(string v, long long t) {
    timeInTable[v] = t;
}

int calculateBill(string v, long long timeOut) {
    long long tIn = timeInTable[v];
    long long duration = (timeOut - tIn) / 3600;  // hours

    duration = max(1LL, duration);  // min 1 hour
    int rate = rateTable[duration % 24];

    return duration * rate;
}

