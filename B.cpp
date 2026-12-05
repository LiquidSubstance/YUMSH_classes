#include <bits/stdc++.h>
using namespace std;


class Point {
private:
    pair<double, double> c;
public:
    Point(double x, double y): c({x, y}){}
    pair<double, double> get_c() {
        return c;
    }
    double get_dist(Point b) {
        return sqrt((c.first - b.c.first) * (c.first - b.c.first) + (c.second - b.c.second) * (c.second - b.c.second));
    }
    ~Point() {}
};

class Figure {
private:
    vector<Point> v;
public:
    Figure(): v({}){}

    void add_vertex(Point c) {
        v.push_back(c);
    }

    double perimeter() {
        int n = v.size();
        if (n < 2) {
            return 0;
        }
        if (n == 2) {
            return v[0].get_dist(v[1]);
        }
        double p = 0;
        for (int i = 0; i < n; i++) {
            p += v[i].get_dist(v[(i + 1) % n]);
        }
        return p;
    }

    int side_count() {
        if (v.size() < 3) {
            return 0;
        }
        return v.size();
    }

    bool has_equal_sides() {
        int n = v.size();
        if (n < 3) {
            return false;
        }
        vector<double> d;
        for (int i = 0; i < n; i++) {
            d.push_back(v[i].get_dist(v[(i + 1) % n]));
        }
        sort(d.begin(), d.end());
        for (int i = 0; i < n - 1; i++) {
            if (d[i] == d[i + 1]) {
                return true;
            }
        }
        return false;
    }

    ~Figure(){}
};

int main() {
    int n;
    cin >> n;
    Figure f = Figure();

    for (int i = 0; i < n; i++) {
        double x, y;
        cin >> x >> y;
        f.add_vertex(Point(x, y));
    }
    cout << f.perimeter() << endl;
    cout << f.side_count() << endl;
    cout << f.has_equal_sides();

}