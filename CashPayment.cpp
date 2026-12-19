#include <bits/stdc++.h>
#include "CashPayment.h"

#include <bits/stdc++.h>
#include "CardPayment.h"

CashPayment::CashPayment(string owner, string name): PaymentSystem(owner, name) {}

CashPayment::~CashPayment() = default;

string CashPayment::get_name() {
    return "cash";
}

double CashPayment::commission(double amount) {
    return 0;
}
