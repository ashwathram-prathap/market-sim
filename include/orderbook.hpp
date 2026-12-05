#pragma once
#include <cstdint>
#include <optional>
#include <vector>

// Prices are integer ticks (e.g. 10050 = $100.50) so there is no floating-point error.
using OrderId = std::uint64_t;
using Price = std::int64_t;
using Qty = std::int64_t;

enum class Side { Buy, Sell };

struct Trade {
    OrderId buy_id;
    OrderId sell_id;
    Price price;  // always the RESTING order's price
    Qty qty;
    bool operator==(const Trade&) const = default;
};

// Limit order book with price-time priority.
// Rules:
//  - Better price matches first (highest bid, lowest ask).
//  - At the same price, the order that arrived first matches first (FIFO).
//  - An incoming order trades at the resting order's price.
//  - A limit order's unfilled remainder rests in the book.
//  - A market order's unfilled remainder is dropped (it never rests).
class OrderBook {
public:
    std::vector<Trade> add_limit(OrderId id, Side side, Price price, Qty qty);
    std::vector<Trade> add_market(OrderId id, Side side, Qty qty);
    bool cancel(OrderId id);  // false if the id is not resting in the book

    std::optional<Price> best_bid() const;
    std::optional<Price> best_ask() const;
    Qty volume_at(Side side, Price price) const;  // total resting qty at one level
    std::size_t order_count() const;              // number of resting orders

private:
    // TODO(Ashwathram): choose the data structures. Things to decide:
    //  1. How do you find the best price fast?
    //  2. How do you keep FIFO order inside one price level?
    //  3. How does cancel(id) find an order without scanning the whole book?
};
