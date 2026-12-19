#include "PaymentSystem.h"
#include <bits/stdc++.h>

class CryptoPayment: public PaymentSystem {
private:
    string wallet;
public:
    CryptoPayment(string owner, string name, string wallet);

    ~CryptoPayment();

    string get_name() override;

    double commission(double amount) override;

    string get_wallet();
    void set_wallet(string wallet);
};