#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_NO_MULTITHREADING
#define DOCTEST_CONFIG_NO_POSIX_SIGNALS

#include "doctest.h"

#include "PrimitiveMap.h"
TEST_CASE("PrimitiveMap: Пустая мапа") {
    PrimitiveMap map;

    CHECK(map.size() == 0);
    CHECK_FALSE(map.contains(10));
    CHECK_THROWS(map.get(10));
}

TEST_CASE("PrimitiveMap: Добавление, получение и поиск элементов") {
    PrimitiveMap map;

    map.insert(10, 100);
    map.insert(20, 200);
    map.insert(30, 300);

    CHECK(map.size() == 3);
    CHECK(map.contains(10));
    CHECK(map.contains(20));
    CHECK(map.contains(30));
    CHECK_FALSE(map.contains(40));

    CHECK(map.get(10) == 100);
    CHECK(map.get(20) == 200);
    CHECK(map.get(30) == 300);
}

TEST_CASE("PrimitiveMap: Добавление существующего ключа") {
    PrimitiveMap map;
    map.insert(10, 100);

    CHECK_THROWS(map.insert(10, 200));
    CHECK(map.size() == 1);
    CHECK(map.get(10) == 100);
}

TEST_CASE("PrimitiveMap: Изменение элемента") {
    PrimitiveMap map;
    map.insert(10, 100);
    map.insert(20, 200);

    map.update(10, 150);

    CHECK(map.get(10) == 150);
    CHECK(map.get(20) == 200);
    CHECK(map.size() == 2);
}

TEST_CASE("PrimitiveMap: Изменение несуществующего ключа") {
    PrimitiveMap map;

    CHECK_THROWS(map.update(10, 100));
    CHECK(map.size() == 0);
}

TEST_CASE("PrimitiveMap: Удаление элемента") {
    PrimitiveMap map;
    map.insert(10, 100);
    map.insert(20, 200);
    map.insert(30, 300);

    map.remove(20);

    CHECK(map.size() == 2);
    CHECK_FALSE(map.contains(20));
    CHECK(map.get(10) == 100);
    CHECK(map.get(30) == 300);
}

TEST_CASE("PrimitiveMap: Удаление несуществующего ключа") {
    PrimitiveMap map;
    map.insert(10, 100);

    CHECK_THROWS(map.remove(20));
    CHECK(map.size() == 1);
}
