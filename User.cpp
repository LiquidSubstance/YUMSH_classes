#include <bits/stdc++.h>
using namespace std;
#include "User.h"
#include "Message.h"
#include "MessageService.h"


User::User(string name): name(name), inbox({}) {}

string User::get_name() {
    return name;
}

vector<Message*>& User::get_inbox() {
    return inbox;
}

void User::set_name(string name) {
    this->name = name;
}

void User::receive(Message* message) {
    inbox.push_back(message);
}

void User::send_message(Message* message, MessageService &service) {
    service.enqueue(message);
}

User::~User() {
    for (auto x : inbox) {
        delete x;
    }
}