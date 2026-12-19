#pragma once
#include <bits/stdc++.h>
using namespace std;

class PaymentSystem;

class Order {
private:
    set<pair<string, double>> items;
    PaymentSystem* payment;
public:
    Order(PaymentSystem* payment);
    ~Order();

    void set_payment(PaymentSystem* payment);

    void add_item(string name, double price);

    string receipt();

    double subtotal();

    double total();
};