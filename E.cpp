#include <bits/stdc++.h>

using namespace std;

//Лучше всего использовать очередь, так как там соблюдается FIFO, в отличие от хипы (удаление  поиском максимума - O(n), добавление - O(1)
//Альтерниативы: Список (удаление  поиском максимума - O(n), добавление - O(1))
//Хипа: (удаление - O(log(n)), добавление - O(log(n)), но нет FIFO

class Node {
public:
    string title;
    int likes;
    Node* next;

    Node(string title, int likes,Node* next): title(title), likes(likes), next(next) {}

    ~Node() = default;
};

class Feed {
public:
    Node* head;
    Node* tail;
    Feed(): head(nullptr), tail(nullptr) {}

    void post(string title, int likes) {
        Node* n = new Node(title, likes, nullptr);
        if (head == nullptr) {
            head = n;
            tail = n;
            return;
        }
        tail->next = n;
        tail = n;
    }

    void show_top() {
        int mx = -1;
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            mx = max(cur->likes, mx);
        }
        cout << mx << endl;
        Node* p = nullptr;
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            if (cur->likes == mx) {
                cout << cur->title << endl;
                if (cur == head) {
                    head = cur->next;
                    delete cur;
                    if (head == nullptr) {
                        tail = nullptr;
                    }
                    return;
                }
                if (cur == tail) {
                    tail = p;
                    p->next = nullptr;
                    delete cur;
                    return;
                }
                Node* a = cur->next;
                p->next = a;
                delete cur;
                return;
            }
            p = cur;
        }
    }

    int size() {
        int s = 0;
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            s++;
        }
        return s;
    }

    void print() {
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            cout << cur->title << " ";
        }
        cout << endl;
    }

    ~Feed() {
        Node* i = head;
        while (i != nullptr) {
            Node* p = i;
            i = i->next;
            delete p;
        }
    }
};

int main() {
    int q;
    cin >> q;
    Feed f = Feed();
    for (int i = 0; i < q; i++) {
        string a;
        int b;
        cin >> a >> b;
        f.post(a, b);
    }
    cout << f.size() << endl;
    for (int i = 0; i < q; i++) {
        f.show_top();
    }
    cout << f.size() << endl;
}