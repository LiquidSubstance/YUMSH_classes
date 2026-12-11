#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_NO_MULTITHREADING
#define DOCTEST_CONFIG_NO_POSIX_SIGNALS

#include "doctest.h"

#include "Stack.h"

TEST_CASE("StackNode: создание узла") {
    StackNode node(3);

    CHECK(node.get_value() == 3);
    CHECK(node.get_next() == nullptr);
}

TEST_CASE("StackNode: изменение значения") {
    StackNode node(3);

    node.set_value(7);

    CHECK(node.get_value() == 7);
}

TEST_CASE("StackNode: изменение следующего узла") {
    StackNode first(1);
    StackNode second(2);

    first.set_next(&second);

    CHECK(first.get_next() == &second);
    CHECK(first.get_next()->get_value() == 2);
}

TEST_CASE("Stack: создание пустого стека") {
    Stack stack;

    CHECK(stack.empty());
    CHECK(stack.size() == 0);
}

TEST_CASE("Stack: получение вершины пустого стека") {
    Stack stack;

    CHECK_THROWS(stack.get_top());
}

TEST_CASE("Stack: добавление нескольких элементов") {
    Stack stack;

    stack.push_front(1);
    stack.push_front(2);
    stack.push_front(3);

    CHECK(stack.size() == 3);
    CHECK(stack.get_top()->get_value() == 3);
    CHECK(stack.get_top()->get_next()->get_value() == 2);
    CHECK(stack.get_top()->get_next()->get_next()->get_value() == 1);
}

TEST_CASE("Stack: удаление вершины") {
    Stack stack;

    stack.push_front(1);
    stack.push_front(2);

    CHECK(stack.pop_front());
    CHECK(stack.size() == 1);
    CHECK(stack.get_top()->get_value() == 1);
}

TEST_CASE("Stack: удаление последнего элемента") {
    Stack stack;

    stack.push_front(5);

    CHECK(stack.pop_front());
    CHECK(stack.empty());
    CHECK(stack.size() == 0);
    CHECK_THROWS(stack.get_top());
}

TEST_CASE("Stack: удаление из пустого стека") {
    Stack stack;

    CHECK_THROWS(stack.pop_front());
}

