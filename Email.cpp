#include "Email.h"
#include "User.h"
#include <bits/stdc++.h>
using namespace std;

Email::Email(User* sender, User* recipient, string text, string subject): Message(sender, recipient, text), subject(subject) {}

string Email::get_subject() {
    return subject;
}

void Email::set_subject(string subject) {
    this->subject = subject;
}

string Email::type() {
    return "email";
}

int Email::cost() {
    return 0;
}

string Email::preview() {
    string ans = subject + " ";
    string txt = get_text();
    for (int i = 0; i < min(20, int(txt.size())); i++) {
        ans += txt[i];
    }
    return ans + "...";
}

Email::~Email() = default;
