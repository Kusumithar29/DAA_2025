#include <bits/stdc++.h>
using namespace std;

// Hash Table: SlotID → "Free" / "Occupied"
unordered_map<int, string> slotStatus;

void updateSlotStatus(int slotID, string status) {
    slotStatus[slotID] = status;           // O(1)
}

string getSlotStatus(int slotID) {
    return slotStatus[slotID];
}
