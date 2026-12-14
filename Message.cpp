#include <bits/stdc++.h>
using namespace std;

#include "Message.h"

Message::Message(string sender, string recipient, string text): sender(sender), recipient(recipient), text(text) {}

Message::~Message() = default;

string Message::get_sender() {
    return sender;
}

string Message::get_recipient() {
    return recipient;
}

string Message::get_text() {
    return text;
}

void Message::set_sender(string sender) {
    this->sender = sender;
}

void Message::set_recipient(string recipient) {
    this->recipient = recipient;
}

void Message::set_text(string text) {
    this->text = text;
}