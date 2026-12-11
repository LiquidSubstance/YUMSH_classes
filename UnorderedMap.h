#pragma once
#include "List.h"
#include "BST.h"

using namespace std;

class Bucket {
private:
    List *list;
    BST *tree;
    void convert_to_tree();
    void convert_to_list();
public:
    Bucket();
    ~Bucket();

    int size();

    bool contains(int key);

    int get(int key);

    void insert(int key, int value);

    void update(int key, int value);

    void remove(int key);

    void clear();

    void copy_to_list(List *a);

};

class UnorderedMap {
private:
    Bucket *buckets;
    int bucket_count;
    int sz;
    double load_factor;

    int hash_index(int key, int count);
    void rehash();

public:
    UnorderedMap();
    ~UnorderedMap();

    int get(int key);

    bool contains(int key);

    void insert(int key, int value);

    void update(int key, int value);

    void remove(int key);

    int size();

    void clear();

};
