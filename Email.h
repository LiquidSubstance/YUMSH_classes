#pragma once
#include <bits/stdc++.h>
#include "Message.h"
using namespace std;

class Email: public Message {
private:
    string subject;
public:
    Email(string sender, string recipient, string text, string subject);

    string get_subject();
    void set_subject(string subject);

    string type() override;
    int cost() override;
    string preview();

    ~Email();
};