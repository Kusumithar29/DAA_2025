vector<int> boyerMoore(string text, string pattern) {
    int n = text.size(), m = pattern.size();
    if(m > n) return {};

    vector<int> bad(256, -1);
    for(int i = 0; i < m; i++) bad[(int)pattern[i]] = i;

    vector<int> result;
    int shift = 0;

    while(shift <= n - m) {
        int j = m - 1;
        while(j >= 0 && pattern[j] == text[shift + j]) j--;

        if(j < 0) {
            result.push_back(shift);
            shift += (shift + m < n) ? m - bad[text[shift + m]] : 1;
        }
        else {
            shift += max(1, j - bad[text[shift + j]]);
        }
    }
    return result;
}

