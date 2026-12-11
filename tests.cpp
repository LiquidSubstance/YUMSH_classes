#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_NO_MULTITHREADING
#define DOCTEST_CONFIG_NO_POSIX_SIGNALS

#include "doctest.h"

#include "SegmentTree.h"

#include <vector>

TEST_CASE("Сумма на всём массиве") {
    vector<int> a = {1, 2, 3, 4, 5};
    SegmentTree tree(a);
    CHECK(tree.sum(0, 5) == 15);
}

TEST_CASE("Суммы на отдельных отрезках") {
    vector<int> a = {3, 1, 4, 1, 5, 9, 2};
    SegmentTree tree(a);

    CHECK(tree.sum(0, 1) == 3);
    CHECK(tree.sum(1, 3) == 5);
    CHECK(tree.sum(2, 5) == 10);
    CHECK(tree.sum(4, 7) == 16);
    CHECK(tree.sum(0, 7) == 25);
}

TEST_CASE("Сумма на отрезке из одного элемента") {
    vector<int> a = {8, -3, 12, 5};
    SegmentTree tree(a);

    CHECK(tree.sum(0, 1) == 8);
    CHECK(tree.sum(1, 2) == -3);
    CHECK(tree.sum(2, 3) == 12);
    CHECK(tree.sum(3, 4) == 5);
}

TEST_CASE("Сумма на пустом отрезке") {
    vector<int> a = {2, 4, 6, 8};
    SegmentTree tree(a);

    CHECK(tree.sum(0, 0) == 0);
    CHECK(tree.sum(2, 2) == 0);
    CHECK(tree.sum(4, 4) == 0);
}

TEST_CASE("Обновление элемента") {
    vector<int> a = {1, 2, 3, 4, 5};
    SegmentTree tree(a);

    tree.update(2, 100);
    CHECK(tree.sum(0, 5) == 112);
    CHECK(tree.sum(1, 4) == 106);
    CHECK(tree.sum(2, 3) == 100);
}
