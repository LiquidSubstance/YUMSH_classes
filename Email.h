#pragma once
#include "Message.h"
#include <bits/stdc++.h>
using namespace std;

class User;

class Email: public Message {
private:
    string subject;
public:
    Email(User* sender, User* recipient, string text, string subject);

    string get_subject();
    void set_subject(string subject);

    string type() override;
    int cost() override;
    string preview();

    ~Email();
};