#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    map<string, int> cnt;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        if (cnt.find(s) != cnt.end()) {
            cnt[s]--;
        } else {
            cnt[s] = -1;
        }
    }
    cout << cnt.begin()->first << endl;
    for (auto x : cnt) {
        cout << x.first << ": " << -x.second << endl;
    }
}