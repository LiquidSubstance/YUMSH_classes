#pragma once
#include "List.h"

using namespace std;

class PrimitiveMap {
private:
    List data;

public:
    PrimitiveMap();
    ~PrimitiveMap();

    void insert(int key, int value);

    int get(int key);
    
    void remove(int key);

    void update(int key, int value);

    bool contains(int key);

    void clear();

    int size();
};
