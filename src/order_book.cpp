#include "order_book.hpp"
#include <iostream>
#include <vector>

namespace trading {

    bool OrderBook::add_order(const Order& order) {
        if (orders_.contains(order.order_id)) {
            return false;
        }

        orders_.emplace(order.order_id, order);

        if (order.is_buy) {
            auto& level = bids_[order.price];
            level.total_quantity += order.quantity;
            level.order_ids.push_back(order.order_id);
            total_bid_volume_ += order.quantity;
        } else {
            auto& level = asks_[order.price];
            level.total_quantity += order.quantity;
            level.order_ids.push_back(order.order_id);
            total_ask_volume_ += order.quantity;
        }

        return true;
    }

    bool OrderBook::cancel_order(uint64_t order_id) {
        if (!orders_.contains(order_id)) {
            // Order ID does not exist
            return false;
        }
        const auto& order = orders_.at(order_id);

        if (order.is_buy) {
            auto level_it = bids_.find(order.price);
            if (level_it != bids_.end()) {
                auto& level = level_it->second;
                level.total_quantity -= order.quantity;
                std::erase(level.order_ids, order_id);
                total_bid_volume_ -= order.quantity;

                if (level.total_quantity == 0) {
                    bids_.erase(level_it);
                }
            }
        } else {
            auto level_it = asks_.find(order.price);
            if (level_it != asks_.end()) {
                auto& level = level_it->second;
                level.total_quantity -= order.quantity;
                std::erase(level.order_ids, order_id);
                total_ask_volume_ -= order.quantity;

                if (level.total_quantity == 0) {
                    asks_.erase(level_it);
                }
            }
        }
        orders_.erase(order_id);

        return true;
    }

    std::optional<Price> OrderBook::best_bid() const {
        if (bids_.empty()) return std::nullopt;
        return bids_.begin()->first;
    }

    std::optional<Price> OrderBook::best_ask() const {
        if (asks_.empty()) return std::nullopt;
        return asks_.begin()->first;
    }

    void OrderBook::print_book() const {
        std::cout << "=== Order Book ===\n";
        std::cout << "Asks:\n";
        for (const auto& [price, price_level] : asks_) {
            std::cout << "  " << price.to_string() << " : " << price_level.total_quantity << "\n";
        }
        std::cout << "Bids:\n";
        for (const auto& [price, price_level] : bids_) {
            std::cout << "  " << price.to_string() << " : " << price_level.total_quantity << "\n";
        }
    }

    uint64_t OrderBook::total_bid_volume() const {
        return total_bid_volume_;
    }

    uint64_t OrderBook::total_ask_volume() const {
        return total_ask_volume_;
    }

    bool OrderBook::modify_order(uint64_t order_id, uint32_t new_quantity){
        if (!orders_.contains(order_id)) {
            // Order ID does not exist
            return false;
        }
        if (new_quantity == 0) {
            return cancel_order(order_id);
        }
        auto& order = orders_.at(order_id);
        const int64_t delta = static_cast<int64_t>(new_quantity) - static_cast<int64_t>(order.quantity);
        if (order.is_buy) {
            auto price_level_it = bids_.find(order.price);
            if (price_level_it == bids_.end()) {
                return false;
            }
            auto& price_level = price_level_it->second;
            price_level.total_quantity += delta;
            total_bid_volume_ += delta;
        } else {
            auto price_level_it = asks_.find(order.price);
            if (price_level_it == asks_.end()) {
                return false;
            }
            auto& price_level = price_level_it->second;
            price_level.total_quantity += delta;
            total_ask_volume_ += delta;
        }
        order.quantity = new_quantity;
        return true;
    }

    uint32_t OrderBook::match_order(Order& aggressive_order) {
        if (aggressive_order.is_buy) {
            match_against_book(aggressive_order, asks_, total_ask_volume_,
            [](const Price& ask, const Price& buy) {
                return ask <= buy;
            });
        } else {
           match_against_book(aggressive_order, bids_, total_bid_volume_,
            [](const Price& bid, const Price& sell) {
                return bid >= sell;
            });
        }
        return aggressive_order.quantity; // remaining unmatched quantity
    }

    uint32_t OrderBook::process_limit_order(Order& order) {
        if (order.quantity <= 0) {
            return 0; // Nothing to process
        }
        auto remaining = match_order(order);
        order.quantity = remaining;
        if (remaining > 0) {
            add_order(order);
        }
        return remaining;
    }

} // namespace trading