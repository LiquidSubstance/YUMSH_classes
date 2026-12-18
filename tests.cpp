#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_NO_MULTITHREADING
#define DOCTEST_CONFIG_NO_POSIX_SIGNALS

#include "doctest.h"

#include "Message.h"
#include "Email.h"
#include "Letter.h"
#include "User.h"
#include "MessageService.h"

TEST_CASE("Email: геттеры и сеттеры, тип и стоимость") {
    User* s = new User("S");
    User* r = new User("R");
    Email* a = new Email(s, r, "hello", "subject");
    CHECK(a->get_subject() == "subject");
    CHECK(a->get_text() == "hello");
    CHECK(a->get_sender()->get_name() == "S");
    CHECK(a->get_recipient()->get_name() == "R");
    CHECK(a->type() == "email");
    CHECK(a->cost() == 0);
    a->set_text("new text");
    a->set_subject("new subject");
    CHECK(a->get_subject() == "new subject");
    CHECK(a->get_text() == "new text");
    User* s1 = new User("S1");
    User* r1 = new User("R1");
    a->set_recipient(r1);
    a->set_sender(s1);
    CHECK(a->get_sender()->get_name() == "S1");
    CHECK(a->get_recipient()->get_name() == "R1");
}

TEST_CASE("Email: preview") {
    User* s = new User("S");
    User* r = new User("R");
    Email* a = new Email(s, r, "ifgiohgofihigohdsoihgioahfg", "subject");
    CHECK(a->preview() == "subject ifgiohgofihigohdsoih...");
}

TEST_CASE("Email: preview меньше 20 символов") {
    User* s = new User("S");
    User* r = new User("R");
    Email* a = new Email(s, r, "hello", "subject");
    CHECK(a->preview() == "subject hello...");
}

TEST_CASE("Letter: геттеры и сеттеры, тип и стоимость") {
    User* s = new User("S");
    User* r = new User("R");
    Letter* a = new Letter(s, r, "hello", "address");
    CHECK(a->get_address() == "address");
    CHECK(a->get_text() == "hello");
    CHECK(a->get_sender()->get_name() == "S");
    CHECK(a->get_recipient()->get_name() == "R");
    CHECK(a->type() == "letter");
    CHECK(a->cost() == 100);
    a->set_text("new text");
    a->set_address("new address");
    CHECK(a->get_address() == "new address");
    CHECK(a->get_text() == "new text");
    User* s1 = new User("S1");
    User* r1 = new User("R1");
    a->set_recipient(r1);
    a->set_sender(s1);
    CHECK(a->get_sender()->get_name() == "S1");
    CHECK(a->get_recipient()->get_name() == "R1");
}

TEST_CASE("User: гетеры и сеттеры, получение сообщения") {
    User* r = new User("R");
    CHECK(r->get_name() == "R");
    r->set_name("new name");
    CHECK(r->get_name() == "new name");
    User* s = new User("S");
    Email* m = new Email(s, r, "hello", "subject");
    r->receive(m);
    CHECK(r->get_inbox().size() == 1);
    CHECK(r->get_inbox()[0] == m);
}

TEST_CASE("MessageService: количчество и общая стоимость писем в очереди") {
    User* s = new User("S");
    User* r1 = new User("R1");
    User* r2 = new User("R2");
    Email* a = new Email(s, r1, "hello", "subject");
    Letter* b = new Letter(s, r2, "hello", "address");
    MessageService* m = new MessageService();
    m->enqueue(a);
    m->enqueue(b);
    CHECK(m->pending_count() == 2);
    CHECK(m->total_cost() == 100);
    m->deliver_next();
    CHECK(m->pending_count() == 1);
    CHECK(m->total_cost() == 100);
    m->deliver_next();
    CHECK(m->pending_count() == 0);
    CHECK(m->total_cost() == 0);
    CHECK_THROWS(m->deliver_next());
}

TEST_CASE("MessageService: добавка в очередь пустого или неполного письма") {
    User* s = new User("S");
    Email* a = nullptr;
    Letter* b = new Letter(s, nullptr, "hello", "address");
    MessageService* m = new MessageService();
    CHECK_THROWS(m->enqueue(a));
    CHECK_THROWS(m->enqueue(b));
}

TEST_CASE("Взаимодействие User и MessageService") {
    User* s1 = new User("S1");
    User* r1 = new User("R1");
    User* r2 = new User("R2");
    User* r3 = new User("R3");
    User* s2 = new User("S2");
    MessageService* a = new MessageService();
    MessageService* b = new MessageService();
    Email* m1 = new Email(s1, r1, "hello", "address");
    Email* m2 = new Email(s1, r2, "hello", "address");
    Email* m3 = new Email(s2, r3, "hello", "address");
    Email* m4 = new Email(s2, r2, "hello", "address");
    Email* m5 = new Email(s2, r1, "hello", "address");
    s1->send_message(m1, *a);
    s1->send_message(m2, *b);
    s2->send_message(m3, *a);
    s2->send_message(m4, *a);
    s2->send_message(m5, *b);
    CHECK(r1->get_inbox().size() == 0);
    CHECK(r2->get_inbox().size() == 0);
    CHECK(r3->get_inbox().size() == 0);
    a->deliver_next();
    CHECK(r1->get_inbox().size() == 1);
    CHECK(r2->get_inbox().size() == 0);
    CHECK(r3->get_inbox().size() == 0);
    a->deliver_next();
    CHECK(r1->get_inbox().size() == 1);
    CHECK(r2->get_inbox().size() == 0);
    CHECK(r3->get_inbox().size() == 1);
    a->deliver_next();
    CHECK(r1->get_inbox().size() == 1);
    CHECK(r2->get_inbox().size() == 1);
    CHECK(r3->get_inbox().size() == 1);
    b->deliver_next();
    CHECK(r1->get_inbox().size() == 1);
    CHECK(r2->get_inbox().size() == 2);
    CHECK(r3->get_inbox().size() == 1);
    b->deliver_next();
    CHECK(r1->get_inbox().size() == 2);
    CHECK(r2->get_inbox().size() == 2);
    CHECK(r3->get_inbox().size() == 1);
}

