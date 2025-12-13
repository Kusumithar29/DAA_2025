#include <bits/stdc++.h>
using namespace std;

struct Alert {
    int severity;
    string msg;
    bool operator<(const Alert& other) const {
        return severity < other.severity;  // max-heap
    }
};

class AlertSystem {
    priority_queue<Alert> pq;

public:
    void pushAlert(int sev, string msg){
        pq.push({sev,msg});
    }

    void bruteSearch(string word){
        vector<string> all = {"network issue","server down","payment failed"};
        for(string s : all)
            if(s.find(word)!=string::npos)
                cout << "Found: " << s << endl;
    }

    void heapSortAlerts(){
        vector<Alert> temp;
        while(!pq.empty()){ temp.push_back(pq.top()); pq.pop(); }

        sort(temp.begin(), temp.end(),
            [](Alert a, Alert b){ return a.severity > b.severity; });

        for(auto &a : temp) cout<<a.severity<<" → "<<a.msg<<endl;
    }
};

int main(){
    AlertSystem a;
    a.pushAlert(5,"Server down");
    a.pushAlert(2,"Low battery");
    a.bruteSearch("server");
    a.heapSortAlerts();
}
