#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_NO_MULTITHREADING

#include "doctest.h"

#include "List.h"
#include "BST.h"
#include "UnorderedMap.h"
#include <mutex>
using namespace std;

TEST_CASE("ListNode: Конструктор и геттеры") {
    ListNode node(10, 100, nullptr);

    CHECK(node.get_key() == 10);
    CHECK(node.get_value() == 100);
    CHECK(node.get_next() == nullptr);
}

TEST_CASE("ListNode: Сеттеры") {
    ListNode first(1, 10, nullptr);
    ListNode second(2, 20, nullptr);

    first.set_key(5);
    first.set_value(50);
    first.set_next(&second);

    CHECK(first.get_key() == 5);
    CHECK(first.get_value() == 50);
    CHECK(first.get_next() == &second);
    first.set_next(nullptr);
}

TEST_CASE("List: Пустой список") {
    List list;

    CHECK(list.empty());
    CHECK(list.size() == 0);
    CHECK(list.get_head() == nullptr);
    CHECK_FALSE(list.contains(10));
}

TEST_CASE("List: Добавление и получение элементов") {
    List list;

    list.insert(10, 100);
    list.insert(20, 200);
    list.insert(30, 300);

    CHECK_FALSE(list.empty());
    CHECK(list.size() == 3);
    CHECK(list.get_head() != nullptr);
    CHECK(list.get_head()->get_key() == 10);

    CHECK(list.contains(10));
    CHECK(list.contains(20));
    CHECK(list.contains(30));
    CHECK_FALSE(list.contains(40));

    CHECK(list.get(10) == 100);
    CHECK(list.get(20) == 200);
    CHECK(list.get(30) == 300);
}

TEST_CASE("List: Добавление существующего ключа") {
    List list;
    list.insert(10, 100);

    CHECK_THROWS(list.insert(10, 200));
    CHECK(list.size() == 1);
    CHECK(list.get(10) == 100);
}

TEST_CASE("List: Получение несуществующего ключа") {
    List list;

    CHECK_THROWS(list.get(100));
}

TEST_CASE("List: Изменение элемента") {
    List list;
    list.insert(10, 100);
    list.insert(20, 200);

    list.update(10, 150);

    CHECK(list.get(10) == 150);
    CHECK(list.get(20) == 200);
    CHECK(list.size() == 2);
}

TEST_CASE("List: Изменение несуществующего ключа") {
    List list;
    list.insert(10, 100);

    CHECK_THROWS(list.update(20, 200));
    CHECK(list.size() == 1);
}

TEST_CASE("List: Удаление первого элемента") {
    List list;
    list.insert(10, 100);
    list.insert(20, 200);
    list.insert(30, 300);

    list.remove(10);

    CHECK_FALSE(list.contains(10));
    CHECK(list.contains(20));
    CHECK(list.contains(30));
    CHECK(list.get_head()->get_key() == 20);
    CHECK(list.size() == 2);
}

TEST_CASE("List: Удаление среднего элемента") {
    List list;
    list.insert(10, 100);
    list.insert(20, 200);
    list.insert(30, 300);

    list.remove(20);

    CHECK(list.contains(10));
    CHECK_FALSE(list.contains(20));
    CHECK(list.contains(30));
    CHECK(list.size() == 2);
}

TEST_CASE("List: Удаление последнего элемента") {
    List list;
    list.insert(10, 100);
    list.insert(20, 200);
    list.insert(30, 300);

    list.remove(30);

    CHECK(list.contains(10));
    CHECK(list.contains(20));
    CHECK_FALSE(list.contains(30));
    CHECK(list.size() == 2);
}

TEST_CASE("List: Удаление единственного элемента") {
    List list;
    list.insert(10, 100);

    list.remove(10);

    CHECK(list.empty());
    CHECK(list.size() == 0);
    CHECK(list.get_head() == nullptr);
}

TEST_CASE("List: Удаление несуществующего ключа") {
    List list;
    list.insert(10, 100);

    CHECK_THROWS(list.remove(20));
    CHECK(list.size() == 1);
}

TEST_CASE("List: Очистка и повторное использование") {
    List list;
    list.insert(10, 100);
    list.insert(20, 200);
    list.insert(30, 300);

    list.clear();

    CHECK(list.empty());
    CHECK(list.size() == 0);
    CHECK(list.get_head() == nullptr);
    CHECK_FALSE(list.contains(10));

    list.insert(40, 400);
    CHECK(list.size() == 1);
    CHECK(list.get(40) == 400);
}

TEST_CASE("List: Деструктор") {
    CHECK_NOTHROW({
        List *list = new List();
        list->insert(1, 10);
        list->insert(2, 20);
        list->insert(3, 30);
        delete list;
    });
}

TEST_CASE("BST_node: Конструктор и геттеры") {
    BST_node node(10, 100);

    CHECK(node.get_key() == 10);
    CHECK(node.get_value() == 100);
    CHECK(node.get_left() == nullptr);
    CHECK(node.get_right() == nullptr);
}

TEST_CASE("BST_node: Сеттеры") {
    BST_node node(10, 100);
    BST_node left(5, 50);
    BST_node right(15, 150);

    node.set_key(20);
    node.set_value(200);
    node.set_left(&left);
    node.set_right(&right);

    CHECK(node.get_key() == 20);
    CHECK(node.get_value() == 200);
    CHECK(node.get_left() == &left);
    CHECK(node.get_right() == &right);
}

TEST_CASE("BST: Пустое дерево") {
    BST tree;

    CHECK(tree.empty());
    CHECK(tree.get_root() == nullptr);
    CHECK(tree.size(tree.get_root()) == 0);
    CHECK(tree.contains(10) == nullptr);
}

TEST_CASE("BST: Добавление, поиск, получение и размер") {
    BST tree;

    tree.insert(10, 100);
    tree.insert(5, 50);
    tree.insert(15, 150);
    tree.insert(3, 30);
    tree.insert(7, 70);

    CHECK_FALSE(tree.empty());
    CHECK(tree.get_root() != nullptr);
    CHECK(tree.get_root()->get_key() == 10);
    CHECK(tree.size(tree.get_root()) == 5);

    CHECK(tree.contains(5) != nullptr);
    CHECK(tree.contains(7) != nullptr);
    CHECK(tree.contains(100) == nullptr);

    CHECK(tree.get(10) == 100);
    CHECK(tree.get(3) == 30);
    CHECK(tree.get(15) == 150);
}

TEST_CASE("BST: Добавление существующего ключа") {
    BST tree;
    tree.insert(10, 100);

    CHECK_THROWS(tree.insert(10, 200));
    CHECK(tree.size(tree.get_root()) == 1);
    CHECK(tree.get(10) == 100);
}

TEST_CASE("BST: Получение несуществующего ключа") {
    BST tree;

    CHECK_THROWS(tree.get(10));
}

TEST_CASE("BST: Удаление листа") {
    BST tree;
    tree.insert(10, 100);
    tree.insert(5, 50);
    tree.insert(15, 150);

    tree.remove(5);

    CHECK(tree.contains(5) == nullptr);
    CHECK(tree.contains(10) != nullptr);
    CHECK(tree.contains(15) != nullptr);
    CHECK(tree.size(tree.get_root()) == 2);
}

TEST_CASE("BST: Удаление узла с одним потомком") {
    BST tree;
    tree.insert(10, 100);
    tree.insert(5, 50);
    tree.insert(3, 30);

    tree.remove(5);

    CHECK(tree.contains(5) == nullptr);
    CHECK(tree.contains(3) != nullptr);
    CHECK(tree.size(tree.get_root()) == 2);
}

TEST_CASE("BST: Удаление корня с одним потомком") {
    BST tree;
    tree.insert(10, 100);
    tree.insert(5, 50);

    tree.remove(10);

    CHECK(tree.get_root() != nullptr);
    CHECK(tree.get_root()->get_key() == 5);
    CHECK(tree.get(5) == 50);
    CHECK(tree.size(tree.get_root()) == 1);
}

TEST_CASE("BST: Удаление узла с двумя потомками") {
    BST tree;
    tree.insert(10, 100);
    tree.insert(5, 50);
    tree.insert(15, 150);
    tree.insert(12, 120);
    tree.insert(20, 200);

    tree.remove(10);

    CHECK(tree.contains(10) == nullptr);
    CHECK(tree.get(12) == 120);
    CHECK(tree.get(5) == 50);
    CHECK(tree.get(15) == 150);
    CHECK(tree.get(20) == 200);
    CHECK(tree.size(tree.get_root()) == 4);
}

TEST_CASE("BST: Удаление несуществующего ключа") {
    BST tree;
    tree.insert(10, 100);

    CHECK_THROWS(tree.remove(20));
    CHECK(tree.size(tree.get_root()) == 1);
}

TEST_CASE("BST: Очистка отдельного поддерева") {
    BST tree;
    tree.insert(10, 100);
    tree.insert(5, 50);
    tree.insert(3, 30);
    tree.insert(7, 70);

    BST_node *subtree = tree.get_root()->get_left();
    tree.get_root()->set_left(nullptr);

    tree.clear(subtree);

    CHECK(tree.size(tree.get_root()) == 1);
    CHECK(tree.get_root()->get_key() == 10);
}

TEST_CASE("BST: Копирование элементов в List") {
    BST tree;
    tree.insert(20, 200);
    tree.insert(10, 100);
    tree.insert(30, 300);

    List destination;
    tree.copy_to_list(tree.get_root(), &destination);

    CHECK(destination.size() == 3);
    CHECK(destination.contains(10));
    CHECK(destination.contains(20));
    CHECK(destination.contains(30));
    CHECK(destination.get(10) == 100);
    CHECK(destination.get(20) == 200);
    CHECK(destination.get(30) == 300);
}

TEST_CASE("BST: Деструктор") {
    CHECK_NOTHROW({
        BST *tree = new BST();
        tree->insert(10, 100);
        tree->insert(5, 50);
        tree->insert(15, 150);
        delete tree;
    });
}

TEST_CASE("Bucket: Пустой бакет") {
    Bucket bucket;

    CHECK(bucket.size() == 0);
    CHECK_FALSE(bucket.contains(10));
    CHECK_THROWS(bucket.get(10));
}

TEST_CASE("Bucket: Добавление, получение, поиск и изменение в режиме List") {
    Bucket bucket;

    bucket.insert(10, 100);
    bucket.insert(20, 200);

    CHECK(bucket.size() == 2);
    CHECK(bucket.contains(10));
    CHECK(bucket.contains(20));
    CHECK(bucket.get(10) == 100);

    bucket.update(10, 150);
    CHECK(bucket.get(10) == 150);
}

TEST_CASE("Bucket: Повторяющиеся и отсутствующие ключи") {
    Bucket bucket;
    bucket.insert(10, 100);

    CHECK_THROWS(bucket.insert(10, 200));
    CHECK_THROWS(bucket.update(20, 200));
    CHECK_THROWS(bucket.remove(20));
    CHECK(bucket.size() == 1);
}

TEST_CASE("Bucket: Удаление элемента в режиме List") {
    Bucket bucket;
    bucket.insert(10, 100);
    bucket.insert(20, 200);
    bucket.insert(30, 300);

    bucket.remove(20);

    CHECK(bucket.size() == 2);
    CHECK(bucket.contains(10));
    CHECK_FALSE(bucket.contains(20));
    CHECK(bucket.contains(30));
}

TEST_CASE("Bucket: Переход от List к BST после девятого элемента") {
    Bucket bucket;

    for (int i = 0; i < 9; i++) {
        bucket.insert(i, i * 10);
    }

    CHECK(bucket.size() == 9);

    for (int i = 0; i < 9; i++) {
        CHECK(bucket.contains(i));
        CHECK(bucket.get(i) == i * 10);
    }

    bucket.update(4, 444);
    CHECK(bucket.get(4) == 444);
}

TEST_CASE("Bucket: Переход от BST к List при количестве меньше шести элементов") {
    Bucket bucket;

    for (int i = 0; i < 9; i++) {
        bucket.insert(i, i * 10);
    }

    bucket.remove(0);
    bucket.remove(1);
    bucket.remove(2);
    bucket.remove(3);

    CHECK(bucket.size() == 5);

    for (int i = 4; i < 9; i++) {
        CHECK(bucket.contains(i));
        CHECK(bucket.get(i) == i * 10);
    }
}

TEST_CASE("Bucket: Копирование элементов List в другой List") {
    Bucket bucket;
    bucket.insert(1, 10);
    bucket.insert(2, 20);

    List destination;
    bucket.copy_to_list(&destination);

    CHECK(destination.size() == 2);
    CHECK(destination.get(1) == 10);
    CHECK(destination.get(2) == 20);
}

TEST_CASE("Bucket: Копирование элементов BST в List") {
    Bucket bucket;

    for (int i = 0; i < 9; i++) {
        bucket.insert(i, i * 100);
    }

    List destination;
    bucket.copy_to_list(&destination);

    CHECK(destination.size() == 9);

    for (int i = 0; i < 9; i++) {
        CHECK(destination.get(i) == i * 100);
    }
}

TEST_CASE("Bucket: Очистка и повторное использование") {
    Bucket bucket;

    for (int i = 0; i < 9; i++) {
        bucket.insert(i, i * 10);
    }

    bucket.clear();

    CHECK(bucket.size() == 0);
    CHECK_FALSE(bucket.contains(1));

    bucket.insert(100, 1000);
    CHECK(bucket.size() == 1);
    CHECK(bucket.get(100) == 1000);
}

TEST_CASE("UnorderedMap: Пустая мапа") {
    UnorderedMap map;

    CHECK(map.size() == 0);
    CHECK_FALSE(map.contains(10));
    CHECK_THROWS(map.get(10));
}

TEST_CASE("UnorderedMap: Добавление, получение и поиск элементов") {
    UnorderedMap map;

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

TEST_CASE("UnorderedMap: Добавление существующего ключа") {
    UnorderedMap map;
    map.insert(10, 100);

    CHECK_THROWS(map.insert(10, 200));
    CHECK(map.size() == 1);
    CHECK(map.get(10) == 100);
}

TEST_CASE("UnorderedMap: Изменение элемента") {
    UnorderedMap map;
    map.insert(10, 100);
    map.insert(20, 200);

    map.update(10, 150);

    CHECK(map.get(10) == 150);
    CHECK(map.get(20) == 200);
    CHECK(map.size() == 2);
}

TEST_CASE("UnorderedMap: Изменение несуществующего ключа") {
    UnorderedMap map;

    CHECK_THROWS(map.update(10, 100));
    CHECK(map.size() == 0);
}

TEST_CASE("UnorderedMap: Удаление элемента") {
    UnorderedMap map;
    map.insert(10, 100);
    map.insert(20, 200);
    map.insert(30, 300);

    map.remove(20);

    CHECK(map.size() == 2);
    CHECK_FALSE(map.contains(20));
    CHECK(map.get(10) == 100);
    CHECK(map.get(30) == 300);
}

TEST_CASE("UnorderedMap: Удаление несуществующего ключа") {
    UnorderedMap map;
    map.insert(10, 100);

    CHECK_THROWS(map.remove(20));
    CHECK(map.size() == 1);
}

TEST_CASE("UnorderedMap: Коллизии в одном бакете") {
    UnorderedMap map;
    map.insert(1, 10);
    map.insert(9, 90);
    map.insert(17, 170);
    map.insert(25, 250);

    CHECK(map.size() == 4);
    CHECK(map.get(1) == 10);
    CHECK(map.get(9) == 90);
    CHECK(map.get(17) == 170);
    CHECK(map.get(25) == 250);
}

TEST_CASE("UnorderedMap: Сохранение всех элементов при рехешировании") {
    UnorderedMap map;
    for (int i = 0; i < 9; i++) {
        map.insert(i, i * 100);
    }

    CHECK(map.size() == 9);

    for (int i = 0; i < 9; i++) {
        CHECK(map.contains(i));
        CHECK(map.get(i) == i * 100);
    }
    for (int i = 9; i < 20; i++) {
        map.insert(i, i * 100);
    }

    CHECK(map.size() == 20);

    for (int i = 0; i < 20; i++) {
        CHECK(map.get(i) == i * 100);
    }
}

TEST_CASE("UnorderedMap: Дерево в бакете после рехеширования и обратное преобразование") {
    UnorderedMap map;
    for (int i = 0; i < 9; i++) {
        map.insert(i * 16, i * 100);
    }

    CHECK(map.size() == 9);

    for (int i = 0; i < 9; i++) {
        CHECK(map.get(i * 16) == i * 100);
    }
    map.remove(0);
    map.remove(16);
    map.remove(32);
    map.remove(48);

    CHECK(map.size() == 5);

    for (int i = 4; i < 9; i++) {
        CHECK(map.contains(i * 16));
        CHECK(map.get(i * 16) == i * 100);
    }
}

TEST_CASE("UnorderedMap: Отрицательные ключи") {
    UnorderedMap map;

    map.insert(-1, 10);
    map.insert(-9, 90);
    map.insert(-17, 170);

    CHECK(map.contains(-1));
    CHECK(map.contains(-9));
    CHECK(map.contains(-17));
    CHECK(map.get(-1) == 10);
    CHECK(map.get(-9) == 90);
    CHECK(map.get(-17) == 170);
}

TEST_CASE("UnorderedMap: Очистка и повторное использование") {
    UnorderedMap map;

    for (int i = 0; i < 12; i++) {
        map.insert(i, i * 10);
    }

    map.clear();

    CHECK(map.size() == 0);
    CHECK_FALSE(map.contains(1));

    map.insert(100, 1000);
    CHECK(map.size() == 1);
    CHECK(map.get(100) == 1000);
}

TEST_CASE("UnorderedMap: Деструктор") {
    CHECK_NOTHROW({
        UnorderedMap *map = new UnorderedMap();

        for (int i = 0; i < 20; i++) {
            map->insert(i, i * 10);
        }

        delete map;
    });
}
