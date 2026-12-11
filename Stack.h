#pragma once

class StackNode {
private:
    int value;
    StackNode* next;
public:

    StackNode(int v);

    int get_value();

    void set_value(int v);

    StackNode* get_next();

    void set_next(StackNode* n);
};

class Stack {
private:
    StackNode* top;
    int sz;

    void set_top(StackNode* t);
public:

    Stack();

    bool empty();

    int size();

    StackNode* get_top();

    void push_front(int v);

    bool pop_front();

    void print();

    void clear();

    ~Stack();
};