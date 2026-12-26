#include <bits/stdc++.h>

using namespace std;

class ItemStats {
public:
    string name;
    int x;
    ItemStats* next;

    ItemStats(string name, int x, ItemStats* next): name(name), x(x), next(next) {}

    ~ItemStats() = default;
};

class Shop {
private:
    ItemStats* head;
public:
    Shop() = default;

    ItemStats* find_item(string name) {
        for (ItemStats* cur = head; cur != nullptr; cur = cur->next) {
            if (cur->name == name) {
                return cur;
            }
        }
        return nullptr;
    }

    void operation(string name, int x) {
        ItemStats* item = find_item(name);
        if (item == nullptr) {
            if (x < 0) {
                throw invalid_argument("едостаточно товаров на складе");
            }
            ItemStats* p = nullptr;
            for (ItemStats* cur = head; cur != nullptr; cur = cur->next) {
                p = cur;
            }
            if (p == nullptr) {
                head->next = new ItemStats(name, x, nullptr);
            } else {
                p->next = new ItemStats(name, x, nullptr);
            }
        } else {
            if (item->x + x < 0) {
                throw invalid_argument("едостаточно товаров на складе");
            } else {
                item->x += x;
            }
        }
    }

    void stock(string name) {
        ItemStats* item = find_item(name);
        if (item == nullptr) {
            throw invalid_argument("Несуществющий товар");
        }
        cout << item->x << endl;
    }

    void max_stock() {
        int mx = -1;
        for (ItemStats* cur = head; cur != nullptr; cur = cur->next) {
            if (cur->x > mx) {
                mx = cur->x;
            }
        }
        if (mx == -1) {
            throw out_of_range("На складе нет товаров");
        }
        for (ItemStats* cur = head; cur != nullptr; cur = cur->next) {
            if (cur->x == mx) {
                cout << cur->name << " ";
            }
        }
        cout << endl;
    }

    void total() {
        int t = 0;
        for (ItemStats* cur = head; cur != nullptr; cur = cur->next) {
            t += cur->x;
        }
        cout << t << endl;
    }

    ~Shop() {
        ItemStats* i = head;
        while (i != nullptr) {
            ItemStats* p = i;
            i = i->next;
            delete p;
        }
    }
};

int main() {

}