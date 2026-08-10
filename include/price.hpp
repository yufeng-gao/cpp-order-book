#pragma once
#include <cstdint>
#include <iostream>
#include <iomanip>
#include <sstream>

class Price {
public:
    static constexpr int64_t SCALE = 10'000; // 4 decimal places of precision

    constexpr Price() : raw_value_(0) {}
    constexpr explicit Price(int64_t raw) : raw_value_(raw) {}

    // Factory method from units & fractional cents
    static constexpr Price from_double(double d) {
        return Price(static_cast<int64_t>(d * SCALE + (d >= 0 ? 0.5 : -0.5)));
    }

    constexpr int64_t raw() const { return raw_value_; }

    // Fast integer comparisons
    constexpr auto operator<=>(const Price& other) const = default;
    
    Price operator+(Price other) const { return Price(raw_value_ + other.raw_value_); }
    Price operator-(Price other) const { return Price(raw_value_ - other.raw_value_); }

    std::string to_string() const {
        int64_t whole = raw_value_ / SCALE;
        int64_t frac  = std::abs(raw_value_ % SCALE);

        std::ostringstream oss;
        oss << whole << '.' 
            << std::setw(4) << std::setfill('0') << frac;
        return oss.str();
    }
private:
    int64_t raw_value_; // e.g. 10050 = $1.0050
};