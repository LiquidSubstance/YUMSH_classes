#include <bits/stdc++.h>
#include "CryptoPayment.h"

CryptoPayment::CryptoPayment(string owner, string name, string wallet): PaymentSystem(owner, name), wallet(wallet) {}

CryptoPayment::~CryptoPayment() = default;

string CryptoPayment::get_name() {
    return "crypto";
}

double CryptoPayment::commission(double amount) {
    return amount * 0.01 + 5;
}

string CryptoPayment::get_wallet() {
    return wallet;
}

void CryptoPayment::set_wallet(string wallet) {
    this->wallet = wallet;
}