#include <bits/stdc++.h>
#include "Order.h"
#include "CardPayment.h"
#include "CryptoPayment.h"
#include "CashPayment.h"

using namespace std;

int main() {
    PaymentSystem* pay1 = new CardPayment("Cd", "card", "2200 533 533");
    PaymentSystem* pay2 = new CashPayment("Cs", "cash");
    PaymentSystem* pay3 = new CryptoPayment("Cr", "crypto", "abcdef12012");
    Order a = Order(pay1);
    a.add_item("a", 10);
    a.add_item("b", 20);
    a.add_item("c", 30);
    cout << a.receipt() << endl;
    a.set_payment(pay2);
    cout << a.receipt() << endl;
    a.set_payment(pay3);
    cout << a.receipt() << endl;
}