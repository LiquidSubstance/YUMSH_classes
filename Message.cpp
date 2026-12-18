#include <bits/stdc++.h>
using namespace std;
#include "User.h"
#include "Message.h"

Message::Message(User* sender, User* recipient, string text): sender(sender), recipient(recipient), text(text) {}

Message::~Message() = default;

User* Message::get_sender() {
    return sender;
}

User* Message::get_recipient() {
    return recipient;
}

string Message::get_text() {
    return text;
}

void Message::set_sender(User* sender) {
    this->sender = sender;
}

void Message::set_recipient(User* recipient) {
    this->recipient = recipient;
}

void Message::set_text(string text) {
    this->text = text;
}