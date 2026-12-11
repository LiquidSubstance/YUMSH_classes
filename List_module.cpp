#include "List.h"
using namespace std;

ListNode:: ListNode(int key, int value, ListNode *next): key(key), value(value), next(next) {}

ListNode::~ListNode() {}

ListNode *ListNode::get_next() {
    return next;
}

void ListNode::set_next(ListNode *next) {
    this->next = next;
}

int ListNode::get_key() {
    return key;
}
void ListNode::set_key(int key) {
    this->key = key;
}

int ListNode::get_value() {
    return value;
}

void ListNode::set_value(int value) {
    this->value = value;
}

List:: List(): head(nullptr), sz(0) {}
List:: ~List() {
    clear();
}

ListNode *List::get_head() {
    return head;
}

void List:: clear() {
    ListNode *cur = head;
    while (cur != nullptr) {
        ListNode *next = cur->get_next();
        delete cur;
        cur = next;
    }
    head = nullptr;
    sz = 0;
}

int List::size() {
    return sz;
}

bool List::empty() {
    return sz == 0;
}

bool List::contains(int key) {
    for (ListNode *cur = head ; cur != nullptr ; cur = cur->get_next()) {
        if (cur->get_key() == key) {
            return true;
        }
    }
    return false;
}

void List::insert(int key, int value) {
    if (head == nullptr) {
        head = new ListNode(key, value, nullptr);
        sz++;
        return;
    }
    if (contains(key)) {
        throw "Key already exists";
    }
    ListNode *cur = head;
    while (cur->get_next() != nullptr) {
        cur = cur->get_next();
    }
    cur->set_next(new ListNode(key, value, nullptr));
    sz++;
}

int List::get(int key) {
    if (!contains(key)) {
        throw "Key not found";
    }
    for (ListNode *cur = head ; cur != nullptr ; cur = cur->get_next()) {
        if (cur->get_key() == key) {
            return cur->get_value();
        }
    }
}

void List::remove(int key) {
    if (!contains(key)) {
        throw "Key not found";
    }
    ListNode *prev = nullptr;
    for (ListNode *cur = head ; cur != nullptr ; cur = cur->get_next()) {
        if (cur->get_key() == key) {
            if (prev == nullptr) {
                head = cur->get_next();
            } else {
                prev->set_next(cur->get_next());
            }
            delete cur;
            sz--;
            return;
        }
        prev = cur;
    }
}

void List::update(int key, int value) {
    if (!contains(key)) {
        throw "Key not found";
    }
    for (ListNode *cur = head ; cur != nullptr ; cur = cur->get_next()) {
        if (cur->get_key() == key) {
            cur->set_value(value);
            return;
        }
    }
}

