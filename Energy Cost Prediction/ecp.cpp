// Lookup table: hour → cost per unit (peak/off-peak)
unordered_map<int, double> tariff;   // O(1) lookup

double predictDailyCost(const vector<double> &hourlyUnits) {
    double cost = 0;
    for(int hour = 0; hour < 24; hour++) {
        cost += hourlyUnits[hour] * tariff[hour]; // O(1)
    }
    return cost;
}

// Monthly prediction using array of daily totals
double predictMonthlyCost(const vector<double> &dailyTotals) {
    double total = accumulate(dailyTotals.begin(), dailyTotals.end(), 0.0);
    return total * 7.5; // assume fixed cost/unit for batch estimate
}

