#pragma once
#include <bits/stdc++.h>

using namespace std;

class User;

class Message {
private:
    User* sender;
    User* recipient;
    string text;
public:
    Message(User* sender, User* recipient, string text);

    User* get_sender();
    User* get_recipient();
    string get_text();
    void set_sender(User* sender);
    void set_recipient(User* recipient);
    void set_text(string text);

    virtual string type() = 0;
    virtual int cost() = 0;

    virtual ~Message();
};