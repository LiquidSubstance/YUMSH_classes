#pragma once
#include <bits/stdc++.h>
using namespace std;

class Message;
class MessageService;

class User {
private:
    string name;
    vector<Message*> inbox;
public:
    User(string name);
    vector<Message*>& get_inbox();
    string get_name();
    void set_name(string name);

    void send_message(Message* message, MessageService &service);
    void receive(Message* message);

    ~User();
};