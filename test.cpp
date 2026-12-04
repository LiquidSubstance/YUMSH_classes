#include <iostream>

#include "PriorityQueue.h"

using namespace std;

int main() {
    PriorityQueue<int> pq = PriorityQueue<int>();
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int data;
        cin >> data;
        pq.insert(data, data);
    }
    for (int i = 0; i < n; i++) {
        cout << pq.extract() << endl;
    }
}