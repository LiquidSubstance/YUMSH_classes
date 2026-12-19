#include "Order.h"
#include "PaymentSystem.h"

Order::Order(PaymentSystem *payment): payment(payment) {}

Order::~Order() = default;

set<pair<string, double>> Order::get_items() {
    return items;
}

void Order::set_payment(PaymentSystem *payment) {
    this->payment = payment;
}

void Order::add_item(string name, double price) {
    pair<string, double> item = {name, price};
    if (items.find(item) != items.end()) {
        throw "Товар уже есть в корзине";
    }
    items.insert(item);
}

double Order::subtotal() {
    double s = 0;
    for (auto x : items) {
        s += x.second;
    }
    return s;
}

double Order::total() {
    if (payment == nullptr) {
        throw "Не выбрана система оплаты";
    }
    double s = 0;
    for (auto x : items) {
        s += x.second + payment->commission(x.second);
    }
    return s;
}

string Order::receipt() {
    if (payment == nullptr) {
        cout << "error" << endl;
        throw "Не выбрана система оплаты";
    }
    return "Покупатель: " + payment->get_owner() + ", метод оплаты: " + payment->get_name() + ", стоимость покупки: " + to_string(subtotal()) + ", тоговая сумма покупки: " + to_string(total());
}

