#pragma once
#include <bits/stdc++.h>
#include "PaymentSystem.h"

class CardPayment: public PaymentSystem {
private:
    string card_number;
public:
    CardPayment(string owner, string name, string card_number);

    ~CardPayment();

    string get_name() override;

    string get_card_number();
    void set_card_number(string num);

    double commission(double amount) override;
};