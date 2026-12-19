#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_NO_MULTITHREADING
#define DOCTEST_CONFIG_NO_POSIX_SIGNALS

#include "doctest.h"

#include "Order.h"
#include "CardPayment.h"
#include "CryptoPayment.h"
#include "CashPayment.h"

TEST_CASE("CardPayment") {
    CardPayment* a = new CardPayment("A", "B", "C");
    CHECK(a->get_owner() == "A");
    CHECK(a->get_name() == "card");
    CHECK(a->get_card_number() == "C");
    CHECK(a->commission(100) == 2);
}

TEST_CASE("CashPayment") {
    CashPayment* a = new CashPayment("A", "B");
    CHECK(a->get_name() == "cash");
    CHECK(a->get_owner() == "A");
    CHECK(a->commission(100) == 0);
}

TEST_CASE("CryptoPayment") {
    CryptoPayment* a = new CryptoPayment("A", "B", "C");
    CHECK(a->get_name() == "crypto");
    CHECK(a->get_owner() == "A");
    CHECK(a->get_wallet() == "C");
    CHECK(a->commission(100) == 6);
}

TEST_CASE("Order") {
    PaymentSystem* pay1 = new CardPayment("Cd", "card", "2200 533 533");
    PaymentSystem* pay2 = new CashPayment("Cs", "cash");
    PaymentSystem* pay3 = new CryptoPayment("Cr", "crypto", "abcdef12012");
    Order a = Order(pay1);
    a.add_item("a", 10);
    a.add_item("b", 20);
    a.add_item("c", 30);
    CHECK_THROWS(a.add_item("a", 10));
    CHECK(a.subtotal() == 60);
    CHECK(a.total() == 61.2);
}