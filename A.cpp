#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    map<string, int> cnt;
    for (int i = 0; i < n; i++) {
        string name;
        int x;
        cin >> name >> x;
        if (cnt.find(name) == cnt.end()) {
            if (x < 0) {
                throw invalid_argument("Недостаточно товаров на складе");
            } else {
                cnt[name] = x;
            }
        } else {
            if (cnt[name] + x < 0) {
                throw invalid_argument("Недостаточно товаров на складе");
            } else {
                cnt[name] += x;
            }
        }
    }
    for (auto x : cnt) {
        cout << x.first << ":  " << x.second << endl;
    }
}