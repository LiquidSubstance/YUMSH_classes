#include <bits/stdc++.h>
#include "UnorderedMap.h"
using namespace std;

int main() {
    //Так как  я написал только <int, int> мапу, то задачу написал по счету частот чисел
    int n;
    UnorderedMap cnt = UnorderedMap();
    set<int> keys;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        if (cnt.contains(x)) {
            cnt.update(x, cnt.get(x) + 1);
        } else {
            cnt.insert(x, 1);
        }
        keys.insert(x);
    }

    for (int x : keys) {
        cout << x << ": " << cnt.get(x) << endl;
    }

}