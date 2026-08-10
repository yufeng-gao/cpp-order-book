#include <gtest/gtest.h>
#include "order_book.hpp"

using namespace trading;

TEST(OrderBookTest, SimpleMatch) {
    OrderBook book;

    book.add_order({1, Price::from_double(100.50), 30, false});
    book.add_order({2, Price::from_double(100.50), 20, false});
    book.add_order({3, Price::from_double(101.00), 50, false});

    Order aggressive{99, Price::from_double(100.50), 40, true};
    uint32_t remaining = book.match_order(aggressive);

    EXPECT_EQ(remaining, 0);
    EXPECT_EQ(book.total_ask_volume(), 60);
}

TEST(OrderBookTest, ProcessLimitOrderFullFill) {
    OrderBook book;
    book.add_order({1, Price::from_double(100.50), 40, false}); // sell 40

    Order buy{10, Price::from_double(100.50), 40, true};
    uint32_t remaining = book.process_limit_order(buy);

    EXPECT_EQ(remaining, 0);
    EXPECT_EQ(book.total_ask_volume(), 0);
    EXPECT_EQ(book.total_bid_volume(), 0);
}

TEST(OrderBookTest, ProcessLimitOrderPartialFillAndRest) {
    OrderBook book;
    book.add_order({1, Price::from_double(100.50), 40, false}); // sell 40

    Order buy{10, Price::from_double(100.50), 100, true}; // buy 100
    uint32_t remaining = book.process_limit_order(buy);

    EXPECT_EQ(remaining, 60);
    EXPECT_EQ(book.total_ask_volume(), 0);
    EXPECT_EQ(book.total_bid_volume(), 60);
    ASSERT_TRUE(book.best_bid().has_value());
    EXPECT_EQ(book.best_bid()->raw(), Price::from_double(100.50).raw());
}

TEST(OrderBookTest, ProcessLimitOrderSellPartialFillAndRest) {
    OrderBook book;

    // Resting buy liquidity
    book.add_order({1, Price::from_double(100.00), 40, true}); // buy 40 @ 100

    // Aggressive sell 100 @ 100
    Order sell{10, Price::from_double(100.00), 100, false};
    uint32_t remaining = book.process_limit_order(sell);

    EXPECT_EQ(remaining, 60);
    EXPECT_EQ(book.total_bid_volume(), 0);
    EXPECT_EQ(book.total_ask_volume(), 60);
    ASSERT_TRUE(book.best_ask().has_value());
    EXPECT_EQ(book.best_ask()->raw(), Price::from_double(100.00).raw());
}

TEST(OrderBookTest, ProcessLimitOrderNoLiquidityRestsFully) {
    OrderBook book;

    // Empty book, buy 50 @ 99.50
    Order buy{10, Price::from_double(99.50), 50, true};
    uint32_t remaining = book.process_limit_order(buy);

    EXPECT_EQ(remaining, 50);
    EXPECT_EQ(book.total_bid_volume(), 50);
    EXPECT_EQ(book.total_ask_volume(), 0);
    ASSERT_TRUE(book.best_bid().has_value());
    EXPECT_EQ(book.best_bid()->raw(), Price::from_double(99.50).raw());
}