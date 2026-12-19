#pragma once
#include <bits/stdc++.h>

using namespace std;

class PaymentSystem {
private:
    string owner;
    string name;
public:
    virtual ~PaymentSystem() = default;

    PaymentSystem(string owner, string name);
    string get_owner();
    virtual string get_name() = 0;

    void set_owner(string owner);
    void set_name(string name);

    virtual double commission(double amount) = 0;
};
