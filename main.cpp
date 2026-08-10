#include "order_book.hpp"
#include <iostream>
#include <cassert>

using namespace trading;

void test_simple_match() {
    OrderBook book;

    // Add resting sell orders
    book.add_order({1, Price::from_double(100.50), 30, false}); // Sell 30 @ 100.50
    book.add_order({2, Price::from_double(100.50), 20, false}); // Sell 20 @ 100.50
    book.add_order({3, Price::from_double(101.00), 50, false}); // Sell 50 @ 101.00

    std::cout << "Before matching:\n";
    book.print_book();

    // Aggressive buy order: Buy 40 @ 100.50
    Order aggressive{99, Price::from_double(100.50), 40, true};
    uint32_t remaining = book.match_order(aggressive);

    std::cout << "\nAfter matching:\n";
    book.print_book();

    std::cout << "Remaining quantity: " << remaining << "\n";
    std::cout << "Total ask volume: " << book.total_ask_volume() << "\n";

    // Simple checks
    assert(remaining == 0);
    assert(book.total_ask_volume() == 60); // 50 left at 101.00 + 10 left at 100.50
}

int main() {
    test_simple_match();
    std::cout << "\nAll tests passed!\n";
    return 0;
}