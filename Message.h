#pragma once
#include <bits/stdc++.h>

using namespace std;

class Message {
private:
    string sender;
    string recipient;
    string text;
public:
    Message(string sender, string recipient, string text);

    string get_sender();
    string get_recipient();
    string get_text();
    void set_sender(string sender);
    void set_recipient(string recipient);
    void set_text(string text);

    virtual string type() = 0;
    virtual int cost() = 0;

    virtual ~Message();
};