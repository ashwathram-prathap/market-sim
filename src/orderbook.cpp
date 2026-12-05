#include "orderbook.hpp"

// TODO(Ashwathram): implement. Every function below is a stub so the project builds.
// Run the tests after each function; they are the spec.

std::vector<Trade> OrderBook::add_limit(OrderId, Side, Price, Qty) { return {}; }

std::vector<Trade> OrderBook::add_market(OrderId, Side, Qty) { return {}; }

bool OrderBook::cancel(OrderId) { return false; }

std::optional<Price> OrderBook::best_bid() const { return std::nullopt; }

std::optional<Price> OrderBook::best_ask() const { return std::nullopt; }

Qty OrderBook::volume_at(Side, Price) const { return 0; }

std::size_t OrderBook::order_count() const { return 0; }
