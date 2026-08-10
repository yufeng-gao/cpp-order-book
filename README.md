# C++ Order Book

## Overview
In-memory limit order book written in modern C++20.  
It supports order entry, cancellation, modification, price-time priority matching, and limit-order handling (match first, rest remaining quantity).

This project was built as hands-on practice for trading systems / performance-oriented C++ engineering.

## Features
- Add, cancel, and modify orders
- Price-time priority matching
- Aggressive matching for incoming orders
- Limit-order flow: match immediately, rest any remainder on the book
- Fixed-point `Price` type with 4 decimal places of precision
- GoogleTest suite

## Design Notes

### Price representation
Floating-point types are a poor fit for prices because of rounding and equality issues.  
This project uses a fixed-point `Price` backed by a 64-bit integer, with 4 digits reserved for fractional precision.

### Order book structure
- `orders_`: `unordered_map` from order ID to full order data for O(1) lookup
- `bids_` / `asks_`: price-level maps ordered for best bid / best ask access
- Each price level stores:
  - total quantity at that price
  - order IDs in time priority
- Running total bid/ask volume for O(1) volume queries

### Matching
Incoming aggressive orders are matched against the opposite side of the book:
1. Best price first
2. At the same price, earlier orders first (time priority)

Fully filled orders are removed. Partially filled orders remain with reduced quantity.

### Limit orders
`process_limit_order`:
1. Matches as much quantity as possible
2. Rests any remaining quantity on the book

## Limitations
- Not optimized for ultra-low-latency / HFT workloads
- Uses `std::map` for price levels (tree-based, node-allocated, less cache-friendly)
- Single-threaded
- No networking or exchange protocol support (e.g. FIX)

## Future Improvements
- Benchmarks (throughput / latency)
- Trade / fill reporting
- More cache-friendly data structures
- Concurrency support

## Requirements
- C++20
- CMake 3.20+
- GoogleTest (fetched automatically by CMake)

## Build
```bash
cmake -B build -S .
cmake --build build