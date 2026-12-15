#include "Email.h"
#include <bits/stdc++.h>
using namespace std;

Email::Email(string sender, string recipient, string text, string subject): Message(sender, recipient, text), subject(subject) {}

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
    for (int i = 0; i < 20; i++) {
        ans += get_text()[min(i, int(get_text().size()))];
    }
    return ans;
}

Email::~Email() = default;
