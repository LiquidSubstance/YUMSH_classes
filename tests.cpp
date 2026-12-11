#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_NO_MULTITHREADING
#define DOCTEST_CONFIG_NO_POSIX_SIGNALS

#include "doctest.h"

#include "Trie.h"

TEST_CASE("Trie: Создание пустого Trie") {
    Trie trie;
    CHECK(trie.get_root() != nullptr);
    CHECK(trie.get_root()->get_symbol() == '\0');
    CHECK(trie.get_root()->get_ends_with() == 0);
    CHECK(trie.get_root()->get_h() == -1);
}

TEST_CASE("Trie: Вставка одного слова") {
    Trie trie;
    trie.insert("abc");
    CHECK(trie.contains("abc"));
    CHECK_FALSE(trie.contains("ab"));
    CHECK_FALSE(trie.contains("abcd"));
    CHECK_FALSE(trie.contains("defg"));
}

TEST_CASE("Trie: Поиск несуществующего слова") {
    Trie trie;
    trie.insert("abcd");
    CHECK_FALSE(trie.contains("abc"));
    CHECK_FALSE(trie.contains("abcde"));
    CHECK_FALSE(trie.contains("defg"));
}

TEST_CASE("Trie: Поиск существующих и несуществующих префиксов") {
    Trie trie;
    trie.insert("abcdedgh");

    CHECK(trie.find_root_for_prefix("") == trie.get_root());
    CHECK(trie.find_root_for_prefix("a") != nullptr);
    CHECK(trie.find_root_for_prefix("abc") != nullptr);
    CHECK(trie.find_root_for_prefix("abcde") != nullptr);
    CHECK(trie.find_root_for_prefix("abcdedgh") != nullptr);
    CHECK(trie.find_root_for_prefix("abx") == nullptr);
    CHECK(trie.find_root_for_prefix("abcdedghx") == nullptr);
}

TEST_CASE("Trie: Несколько слов с общими префиксами") {
    Trie trie;
    trie.insert("abcd");
    trie.insert("abce");
    trie.insert("abcgt");
    trie.insert("abcxz");

    CHECK(trie.contains("abcd"));
    CHECK(trie.contains("abce"));
    CHECK(trie.contains("abcgt"));
    CHECK(trie.contains("abcxz"));
    CHECK_FALSE(trie.contains("ab"));
    CHECK_FALSE(trie.contains("abcx"));
}

TEST_CASE("Trie: Слово является префиксом другого слова") {
    Trie trie;
    trie.insert("abc");
    trie.insert("abcde");

    CHECK(trie.contains("abc"));
    CHECK(trie.contains("abcde"));
    CHECK_FALSE(trie.contains("ab"));
}

TEST_CASE("Trie: Повторная вставка одного слова") {
    Trie trie;
    trie.insert("abcde");
    trie.insert("abcde");
    trie.insert("abcde");

    CHECK(trie.contains("abcde"));
    TrieNode* node = trie.find_root_for_prefix("abcde");
    REQUIRE(node != nullptr);
    CHECK(node->get_ends_with() == 3);
}

TEST_CASE("Trie: Несколько слов с разными начальными буквами") {
    Trie trie;
    trie.insert("abcde");
    trie.insert("bbcde");
    trie.insert("cbcde");
    trie.insert("dbcde");

    CHECK(trie.contains("abcde"));
    CHECK(trie.contains("bbcde"));
    CHECK(trie.contains("cbcde"));
    CHECK(trie.contains("dbcde"));
    CHECK_FALSE(trie.contains("ab"));
    CHECK_FALSE(trie.contains("bb"));
    CHECK_FALSE(trie.contains("cb"));
}
