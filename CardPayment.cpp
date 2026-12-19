#include <bits/stdc++.h>
#include "CardPayment.h"

CardPayment::CardPayment(string owner, string name, string card_number): PaymentSystem(owner, name), card_number(card_number) {}

CardPayment::~CardPayment() = default;

string CardPayment::get_name() {
    return "card";
}

double CardPayment::commission(double amount) {
    return amount * 0.02;
}

string CardPayment::get_card_number() {
    return card_number;
}

void CardPayment::set_card_number(string num) {
    this->card_number = num;
}
