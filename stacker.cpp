//
// Created by 11135 on 2020/8/7.
//

#include <cctype>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include "stack.h"

int main()
{
    using namespace std;
    Stack orders;
    while (true) {
        cout << "Please enter A to add a purchase order, \n" << "P to process a PO, or Q to quit.\n";
        char command;
        if (!(cin >> command))
            break;

        const int action = toupper(static_cast<unsigned char>(command));
        if (action == 'Q')
            break;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (action == 'A') {
            cout << "Enter a PO number to add: ";
            string line;
            if (!getline(cin, line))
                break;

            istringstream input(line);
            input >> ws;
            Item order;
            if (input.peek() == '-' || !(input >> order) || !(input >> ws).eof()) {
                cout << "Invalid PO number.\n";
                continue;
            }
            if (!orders.push(order))
                cout << "stack already full\n";
        } else if (action == 'P') {
            Item order;
            if (orders.pop(order))
                cout << "PO #" << order << " popped\n";
            else
                cout << "stack already empty\n";
        } else if (!isalpha(static_cast<unsigned char>(command))) {
            cout << '\a';
        }
    }
    cout << "Bye\n";
    return 0;
}
