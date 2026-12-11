#pragma once

using namespace std;

class ListNode {
private:
    int key;
    int value;
    ListNode *next;
public:
    ListNode(int key, int value, ListNode *next);

    ~ListNode();

    int get_key();

    void set_key(int key);

    int get_value();

    void set_value(int value);

    ListNode *get_next();

    void set_next(ListNode *next);
};

class List {
private:
    ListNode *head;
    int sz;
public:
    List();
    ~List();

    ListNode *get_head();

    int size();

    bool empty();

    bool contains(int key);

    int get(int key);

    void insert(int key, int value);

    void remove(int key);

    void update(int key, int value);

    void clear();

};