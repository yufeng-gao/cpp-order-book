#pragma once
#include "price.hpp"
#include <cstdint>
#include <map>
#include <unordered_map>
#include <vector>
#include <optional>

namespace trading {

struct Order {
    uint64_t order_id;
    Price   price;
    uint32_t quantity;
    bool     is_buy;          // true = bid, false = ask
};

struct PriceLevel {
    uint32_t total_quantity = 0;
    std::vector<uint64_t> order_ids;   // orders at this price (time priority)
};

class OrderBook {
public:
    // Add a new order. Returns true if successful.
    bool add_order(const Order& order);

    // Cancel an existing order by id.
    bool cancel_order(uint64_t order_id);

    // Get best bid / best ask
    std::optional<Price> best_bid() const;
    std::optional<Price> best_ask() const;

    // Simple snapshot for debugging
    void print_book() const;

    uint64_t total_bid_volume() const;
    uint64_t total_ask_volume() const;

    bool modify_order(uint64_t order_id, uint32_t new_quantity);

    // Returns the remaining unmatched quantity
    uint32_t match_order(Order& aggressive_order);

    // Match first. If quantity remains, rest it on the book as a limit order.
    // Returns quantity remaining AFTER matching (0 if fully filled).
    // If remainder is rested successfully, that quantity is now on the book.
    uint32_t process_limit_order(Order& order);

private:
    uint64_t total_bid_volume_ = 0;
    uint64_t total_ask_volume_ = 0;

    std::map<Price, PriceLevel, std::greater<Price>> bids_;   // best bid first
    std::map<Price, PriceLevel, std::less<Price>>    asks_;   // best ask first

    // order_id → Order
    std::unordered_map<uint64_t, Order> orders_;
    

    template<typename Book, typename Compare>
    void match_against_book(
        Order& aggressive_order,
        Book& book,
        uint64_t& total_volume,
        Compare price_crosses) {
            auto& qty = aggressive_order.quantity;
            const Price& aggro_price = aggressive_order.price;

            while (qty > 0 
                && !book.empty()
                && price_crosses(book.begin()->first, aggro_price)) {
                    auto level_it = book.begin();
                    auto& best_level = level_it->second;
                    uint64_t resting_order_id = best_level.order_ids.front();
                    auto& resting_order = orders_.at(resting_order_id);
                    uint32_t matched_quantity = std::min(qty, resting_order.quantity);
                    // Update quantities
                    qty -= matched_quantity;
                    resting_order.quantity -= matched_quantity;
                    best_level.total_quantity -= matched_quantity;
                    total_volume -= matched_quantity;
                    if (resting_order.quantity == 0) {
                        best_level.order_ids.erase(best_level.order_ids.begin());
                        orders_.erase(resting_order_id);
                        if (best_level.total_quantity == 0) {
                            book.erase(level_it);
                        }
                    }
                }
    }
};

} // namespace trading