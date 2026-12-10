#include "PrimitiveMap.h"

using namespace std;

PrimitiveMap::PrimitiveMap() {}
PrimitiveMap::~PrimitiveMap() {}

void PrimitiveMap::insert(int key, int value) {
    data.insert(key, value);
}

int PrimitiveMap::size() {
    return data.size();
}

bool PrimitiveMap::contains(int key) {
    return data.contains(key);
}

int PrimitiveMap::get(int key) {
    return data.get(key);
}

void PrimitiveMap::remove(int key) {
    data.remove(key);
}

void PrimitiveMap::update(int key, int value) {
    data.update(key, value);
}

void PrimitiveMap::clear() {
    data.clear();
}
