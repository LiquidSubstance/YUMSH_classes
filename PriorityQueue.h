#pragma once
using namespace std;
#include <vector>

//Будем использовать кучу на векторе пар (элемент приоритет) (я использовал встроенный потому что писать свой мы не умеем,
//а реализация на списке не имеет никакого смысла из-за обращения к элементу за O(n) => вставка/удалению будут работатб за O(nlogn))


template<typename T>
class PriorityQueue {
private:
    vector<pair<T, int>> heap;

    void sift_up(int i);
    void sift_down(int i);

public:
    PriorityQueue();

    void insert(T data, int priority);

    T get_max();

    T extract();

    void delete_max();

    ~PriorityQueue();
};

#include "PriorityQueue_module.tpp"