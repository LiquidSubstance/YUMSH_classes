#include "MessageService.h"
#include "Message.h"
#include "User.h"
#include "bits/stdc++.h"
using namespace std;

MessageService::MessageService() = default;

void MessageService::enqueue(Message *message) {
    if (message == nullptr) {
        throw "Empty message";
    }
    if (message->get_recipient() == nullptr || message->get_sender() == nullptr) {
        throw "No sender or recipient";
    }
    users.insert(message->get_recipient());
    users.insert(message->get_sender());
    message_queue.push_back(message);
}

int MessageService::pending_count() {
    return message_queue.size();
}

int MessageService::total_cost() {
    int s = 0;
    for (auto x : message_queue) {
        s += x->cost();
    }
    return s;
}

void MessageService::deliver_next() {
    if (message_queue.empty()) {
        throw "Empty message queue";
    }
    Message* message = message_queue.front();
    User* recipient = message->get_recipient();
    recipient->receive(message);
    message_queue.pop_front();
}

MessageService::~MessageService() {
    for (auto x : message_queue) {
        delete x;
    }
}