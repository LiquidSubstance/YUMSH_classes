#pragma once
#include <bits/stdc++.h>
#include "PaymentSystem.h"

class CashPayment: public PaymentSystem {
public:
    CashPayment(string owner, string name);

    ~CashPayment();

    string get_name() override;

    double commission(double amount) override;
};