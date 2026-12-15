#include "Letter.h"
#include <bits/stdc++.h>
using namespace std;

Letter::Letter(string sender, string recipient, string text, string address): Message(sender, recipient, text), address(address) {}

string Letter::get_address() {
    return address;
}

void Letter::set_address(string address) {
    this->address = address;
}

string Letter::type() {
    return "letter";
}

int Letter::cost() {
    return 100;
}
Letter::~Letter() = default;
