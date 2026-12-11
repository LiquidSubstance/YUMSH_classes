#pragma once
#include "List.h"


class BST_node {
private:
    int key;
    int value;
    BST_node *left;
    BST_node *right;

public:
    BST_node(int key, int value);

    int get_key();
    void set_key(int key);

    int get_value();
    void set_value(int value);

    BST_node *get_left();
    void set_left(BST_node *l);

    BST_node *get_right();
    void set_right(BST_node *r);
};

class BST {
private:
    BST_node *root;

public:
    BST();

    BST_node *get_root();
    BST_node *contains(int key);

    int get(int key);
    void insert(int key, int value);
    void remove(int key);

    bool empty();
    int size(BST_node *cur);
    void clear(BST_node *cur);
    void copy_to_list(BST_node *cur, List *destination);

    ~BST();
};