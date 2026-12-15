#pragma once
#include <bits/stdc++.h>
#include "Message.h"
using namespace std;

class Letter: public Message {
private:
    string address;
public:
    Letter(string sender, string recipient, string text, string address);

    string get_address();
    void set_address(string address);

    string type() override;
    int cost() override;

    ~Letter();
};