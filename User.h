#pragma once
#include "Email.h"
#include <bits/stdc++.h>
using namespace std;


class User {
private:
    string name;
    vector<Email> inbox;
public:
    string get_name();
    void set_name(string name);

    void send_email(Email email);
    void receive(Email message);

};