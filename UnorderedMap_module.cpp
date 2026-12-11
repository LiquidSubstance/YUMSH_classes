#include "UnorderedMap.h"

using namespace std;

Bucket::Bucket() {
    list = new List();
    tree = nullptr;
}

Bucket::~Bucket() {
    delete list;
    delete tree;
}

void Bucket::convert_to_tree() {
    BST *new_tree = new BST();
    ListNode *cur = list->get_head();

    while (cur != nullptr) {
        new_tree->insert(cur->get_key(), cur->get_value());
        cur = cur->get_next();
    }
    delete list;
    list = nullptr;
    tree = new_tree;
}

void Bucket::convert_to_list() {
    List *new_list = new List();
    tree->copy_to_list(tree->get_root(), new_list);

    delete tree;
    tree = nullptr;
    list = new_list;
}

int Bucket::size() {
    if (tree != nullptr) {
        return tree->size(tree->get_root());
    }

    return list->size();
}

bool Bucket::contains(int key) {
    if (tree != nullptr) {
        return tree->contains(key) != nullptr;
    }
    return list->contains(key);
}

int Bucket::get(int key) {
    if (tree != nullptr) {
        return tree->get(key);
    }
    return list->get(key);
}

void Bucket::insert(int key, int value) {
    if (tree != nullptr) {
        tree->insert(key, value);
        return;
    }

    list->insert(key, value);

    if (list->size() > 8) {
        convert_to_tree();
    }
}

void Bucket::update(int key, int value) {
    if (tree != nullptr) {
        BST_node *node = tree->contains(key);
        if (node == nullptr) {
            throw "Key does not exist in bucket";
        }
        node->set_value(value);
    } else {
        list->update(key, value);
    }
}

void Bucket::remove(int key) {
    if (tree == nullptr) {
        list->remove(key);
        return;
    }

    tree->remove(key);

    if (tree->size(tree->get_root()) < 6) {
        convert_to_list();
    }
}

void Bucket::clear() {
    if (tree != nullptr) {
        delete tree;
        tree = nullptr;
        delete list;
        list = new List();
    } else {
        list->clear();
    }
}

void Bucket::copy_to_list(List *a) {
    if (tree == nullptr) {
        ListNode *cur = list->get_head();

        while (cur != nullptr) {
            a->insert(cur->get_key(), cur->get_value());
            cur = cur->get_next();
        }
        return;
    }

    tree->copy_to_list(tree->get_root(), a);
}

UnorderedMap::UnorderedMap() {
    bucket_count = 8;
    sz = 0;
    load_factor = 0.0;
    buckets = new Bucket[bucket_count];
}

int UnorderedMap::hash_index(int key, int count) {
    int index = key % count;

    if (index < 0) {
        index += count;
    }
    return index;
}

void UnorderedMap::rehash() {
    int new_bucket_count = bucket_count * 2;
    Bucket *new_buckets = new Bucket[new_bucket_count];

    int i = 0;
    while (i < bucket_count) {
        List *elements = new List();
        buckets[i].copy_to_list(elements);

        ListNode *cur = elements->get_head();
        while (cur != nullptr) {
            int index = hash_index(cur->get_key(), new_bucket_count);
            new_buckets[index].insert(cur->get_key(), cur->get_value());
            cur = cur->get_next();
        }
        delete elements;
        i++;
    }

    delete [] buckets;
    buckets = new_buckets;
    bucket_count = new_bucket_count;
    load_factor = double(sz) / bucket_count;
}

void UnorderedMap::insert(int key, int value) {
    int index = hash_index(key, bucket_count);

    if (buckets[index].contains(key)) {
        throw "Key already exists";
    }

    buckets[index].insert(key, value);
    sz++;
    load_factor = double(sz) / bucket_count;
    if (load_factor > 1) {
        rehash();
    }
}

int UnorderedMap::get(int key) {
    int index = hash_index(key, bucket_count);
    return buckets[index].get(key);
}

void UnorderedMap::update(int key, int value) {
    int index = hash_index(key, bucket_count);
    buckets[index].update(key, value);
}

void UnorderedMap::remove(int key) {
    int index = hash_index(key, bucket_count);
    buckets[index].remove(key);
    sz--;
    load_factor = double(sz) / bucket_count;
}

bool UnorderedMap::contains(int key) {
    int index = hash_index(key, bucket_count);
    return buckets[index].contains(key);
}

void UnorderedMap::clear() {
    int i = 0;
    while (i < bucket_count) {
        buckets[i].clear();
        i++;
    }
    sz = 0;
    load_factor = 0.0;
}

int UnorderedMap::size() {
    return sz;
}

UnorderedMap::~UnorderedMap() {
    delete[] buckets;
}