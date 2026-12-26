#include <bits/stdc++.h>

using namespace std;

class Node {
private:
    int l, r, value;
    Node *left;
    Node *right;
public:
    Node(int l, int r, int value, Node *left, Node *right): l(l), r(r), value(value), left(left), right(right) {}

    int get_l() {
        return l;
    }
    int get_r() {
        return r;
    }
    void set_l(int nl) {
        l = nl;
    }
    void set_r(int nr) {
        r = nr;
    }
    int get_value() {
        return value;
    }
    void set_value(int nvalue) {
        value = nvalue;
    }
    Node *get_left() {
        return left;
    }
    void set_left(Node *nleft) {
        left = nleft;
    }
    Node *get_right() {
        return right;
    }
    void set_right(Node *nright) {
        right = nright;
    }
    ~Node() {
        delete left;
        delete right;
    }
};

class SegmentTree {
private:
    Node *root;

    Node* build(int l, int r, const vector<int> &a) {
        if (r - l == 1) {
            string nm = to_string(a[l]);
            int s = 0;
            for (char c : nm) {
                s += (c - '0');
            }
            int v = 0;
            if (pow(s, int(nm.size())) == a[l]) {
                v = 1;
            }
            return new Node(l, r, v, nullptr, nullptr);
        }
        int mid = (l + r) / 2;
        Node *left = build(l, mid, a);
        Node *right = build(mid, r, a);
        return new Node(l, r, (left->get_value() + right->get_value()), left, right);
    }

public:
    SegmentTree(const vector<int> &a) {
        root = build(0, a.size(), a);
    }

    Node *get_root() {
        return root;
    }

    int get_sum(Node *cur, int l, int r, int ql , int qr) {
        if (ql <= l && r <= qr) {
            return cur->get_value();
        }
        if (ql >= r || qr <= l) {
            return -1e9;
        }
        int mid = (l + r) / 2;
        return (get_sum(cur->get_left(), l, mid, ql, qr) + get_sum(cur->get_right(), mid, r, ql, qr));
    }

    ~SegmentTree() {
        delete root;
    }
};

int main() {

}