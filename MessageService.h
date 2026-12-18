#pragma once
#include <bits/stdc++.h>
using namespace std;

class Message;
class User;

class MessageService {
private:
    deque<Message*> message_queue;
    unordered_set<User*> users;
public:
    MessageService();
    ~MessageService();

    void enqueue(Message* message);
    int pending_count();
    int total_cost();
    void deliver_next();
};
