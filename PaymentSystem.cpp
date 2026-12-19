#include "PaymentSystem.h"
#include <bits/stdc++.h>

PaymentSystem::PaymentSystem(string owner, string name): owner(owner), name(name) {}

string PaymentSystem::get_owner() {
    return owner;
}

void PaymentSystem::set_name(string name) {
    this->name = name;
}

void PaymentSystem::set_owner(string owner) {
    this->owner = owner;
}