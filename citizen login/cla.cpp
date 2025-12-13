// Conceptual: salted hashing + storing session tokens in a hash table
#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;

string salt = "R@nd0mS@lt";
ull simpleHash(const string &s){
    ull h = 1469598103934665603ULL;
    for(char c: s) h = (h ^ (unsigned char)c) * 1099511628211ULL;
    return h;
}
string hashPassword(const string &pwd){
    return to_string(simpleHash(pwd + salt));
}

int main(){
    unordered_map<string,string> userDB;      // username -> passwordHash
    unordered_map<string,string> sessions;    // sessionToken -> username

    // register
    userDB["alice"] = hashPassword("alice_pass");

    // login attempt
    string input = "alice_pass";
    if(userDB["alice"] == hashPassword(input)){
        string token = "sess_" + to_string(simpleHash("alice"+to_string(time(nullptr))));
        sessions[token] = "alice";
        cout << "Login OK, token=" << token << "\n";
    } else cout << "Invalid\n";

    // validate token
    string t = sessions.begin()->first;
    cout << "Token belongs to: " << sessions[t] << "\n";
}

