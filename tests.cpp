#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_NO_MULTITHREADING
#define DOCTEST_CONFIG_NO_POSIX_SIGNALS

#include "doctest.h"
#include <vector>
#include "Heap.h"

TEST_CASE("Heap: Создание пустой кучи") {
    Heap heap;
    CHECK_THROWS(heap.extract());
}

TEST_CASE("Heap: добавление и извлечние элментов") {
    Heap heap;
    heap.insert(5);
    heap.insert(3);
    heap.insert(8);
    heap.insert(1);
    heap.insert(4);

    CHECK(heap.extract() == 1);
    CHECK(heap.extract() == 3);
    CHECK(heap.extract() == 4);
    CHECK(heap.extract() == 5);
    CHECK(heap.extract() == 8);
    CHECK_THROWS(heap.extract());
}

TEST_CASE("Heap: Повторяющиеся элементы") {
    Heap heap;
    heap.insert(4);
    heap.insert(2);
    heap.insert(4);
    heap.insert(1);
    heap.insert(2);
    heap.insert(1);

    CHECK(heap.extract() == 1);
    CHECK(heap.extract() == 1);
    CHECK(heap.extract() == 2);
    CHECK(heap.extract() == 2);
    CHECK(heap.extract() == 4);
    CHECK(heap.extract() == 4);
    CHECK_THROWS(heap.extract());
}