#include <fstream>
#include <iostream>
#include <string>
#include <sstream>

#include "util/event_type.hpp"

using namespace std;

int main() {
    const string prefix =
        "../data/sample/AMZN_2012-06-21_34200000_57600000";

    ifstream messages(prefix + "_message_10.csv");
    ifstream book(prefix + "_orderbook_10.csv");

    if (!messages || !book) {
        cerr << "Could not open both CSVs. Run from the src folder.\n";
        return 1;
    }

    string message_row;
    string book_row;
    for (int i = 0; i < 3; ++i) {
        if (!getline(messages, message_row) ||
            !getline(book, book_row)) {
            cerr << "Expected at least three rows in each file.\n";
            return 1;
        }

        cout << "Message: " << message_row << '\n'
                  << "Book:    " << book_row << "\n\n";
        istringstream fields(book_row);
        string ask_price, ask_size, bid_price;

        if (!getline(fields, ask_price, ',') ||
            !getline(fields, ask_size, ',') ||
            !getline(fields, bid_price, ',')) {
            cerr << "Incomplete order-book row.\n";
            return 1;
        }

        const auto spread = stoll(ask_price) - stoll(bid_price);

        istringstream message_fields(message_row);
        string timestamp, event_type;
        if(!getline(message_fields, timestamp, ',') ||
            !getline(message_fields, event_type, ',')) {
            cerr << "Incomplete message row.\n";
            return 1;
        }
        const EventType type = static_cast<EventType>(stoi(event_type));

        cout << "Timestamp: " << timestamp << ' '
            << "Event type: " << event_type_name(type) << ' '
            << "Spread: $" << spread / 10000.0 << '\n';
    }
}
