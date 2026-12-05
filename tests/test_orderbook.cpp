// Tiny test runner, no dependencies. Each TEST is one rule of the book.
#include "orderbook.hpp"
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

static int failures = 0;
static std::vector<std::pair<std::string, std::function<void()>>>& tests() {
    static std::vector<std::pair<std::string, std::function<void()>>> t;
    return t;
}
struct Reg { Reg(const char* n, std::function<void()> f) { tests().push_back({n, f}); } };
#define TEST(name) static void name(); static Reg reg_##name(#name, name); static void name()
#define CHECK(cond) do { if (!(cond)) { std::printf("  FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); ++failures; } } while (0)

using T = std::vector<Trade>;

TEST(empty_book) {
    OrderBook b;
    CHECK(!b.best_bid());
    CHECK(!b.best_ask());
    CHECK(b.order_count() == 0);
}

TEST(resting_orders_set_best_prices) {
    OrderBook b;
    CHECK(b.add_limit(1, Side::Buy, 100, 10).empty());
    CHECK(b.add_limit(2, Side::Buy, 101, 5).empty());
    CHECK(b.add_limit(3, Side::Sell, 105, 7).empty());
    CHECK(b.add_limit(4, Side::Sell, 103, 2).empty());
    CHECK(b.best_bid() == 101);
    CHECK(b.best_ask() == 103);
    CHECK(b.order_count() == 4);
}

TEST(volume_aggregates_one_level) {
    OrderBook b;
    b.add_limit(1, Side::Buy, 100, 10);
    b.add_limit(2, Side::Buy, 100, 15);
    CHECK(b.volume_at(Side::Buy, 100) == 25);
    CHECK(b.volume_at(Side::Buy, 99) == 0);
    CHECK(b.volume_at(Side::Sell, 100) == 0);
}

TEST(crossing_limit_full_fill_at_resting_price) {
    OrderBook b;
    b.add_limit(1, Side::Sell, 100, 10);
    T t = b.add_limit(2, Side::Buy, 102, 10);  // willing to pay 102, trades at 100
    CHECK(t == (T{{2, 1, 100, 10}}));
    CHECK(b.order_count() == 0);
    CHECK(!b.best_ask());
    CHECK(!b.best_bid());
}

TEST(partial_fill_remainder_rests) {
    OrderBook b;
    b.add_limit(1, Side::Sell, 100, 4);
    T t = b.add_limit(2, Side::Buy, 100, 10);
    CHECK(t == (T{{2, 1, 100, 4}}));
    CHECK(b.best_bid() == 100);
    CHECK(b.volume_at(Side::Buy, 100) == 6);
    CHECK(!b.best_ask());
}

TEST(resting_order_partially_consumed) {
    OrderBook b;
    b.add_limit(1, Side::Buy, 100, 10);
    T t = b.add_limit(2, Side::Sell, 100, 3);
    CHECK(t == (T{{1, 2, 100, 3}}));
    CHECK(b.volume_at(Side::Buy, 100) == 7);
    CHECK(b.order_count() == 1);
}

TEST(non_crossing_limit_does_not_trade) {
    OrderBook b;
    b.add_limit(1, Side::Sell, 101, 5);
    CHECK(b.add_limit(2, Side::Buy, 100, 5).empty());
    CHECK(b.order_count() == 2);
}

TEST(price_priority) {
    OrderBook b;
    b.add_limit(1, Side::Sell, 102, 5);
    b.add_limit(2, Side::Sell, 101, 5);
    T t = b.add_limit(3, Side::Buy, 102, 5);
    CHECK(t == (T{{3, 2, 101, 5}}));  // cheaper ask goes first
    CHECK(b.best_ask() == 102);
}

TEST(time_priority_fifo) {
    OrderBook b;
    b.add_limit(1, Side::Buy, 100, 5);
    b.add_limit(2, Side::Buy, 100, 5);
    b.add_limit(3, Side::Buy, 100, 5);
    T t = b.add_limit(4, Side::Sell, 100, 7);
    CHECK(t == (T{{1, 4, 100, 5}, {2, 4, 100, 2}}));
    CHECK(b.volume_at(Side::Buy, 100) == 8);
}

TEST(sweep_multiple_levels) {
    OrderBook b;
    b.add_limit(1, Side::Sell, 100, 2);
    b.add_limit(2, Side::Sell, 101, 3);
    b.add_limit(3, Side::Sell, 102, 4);
    T t = b.add_limit(4, Side::Buy, 101, 10);  // stops at its limit, 101
    CHECK(t == (T{{4, 1, 100, 2}, {4, 2, 101, 3}}));
    CHECK(b.best_bid() == 101);
    CHECK(b.volume_at(Side::Buy, 101) == 5);
    CHECK(b.best_ask() == 102);
}

TEST(market_order_sweeps_and_never_rests) {
    OrderBook b;
    b.add_limit(1, Side::Buy, 100, 2);
    b.add_limit(2, Side::Buy, 99, 2);
    T t = b.add_market(3, Side::Sell, 10);
    CHECK(t == (T{{1, 3, 100, 2}, {2, 3, 99, 2}}));
    CHECK(b.order_count() == 0);
    CHECK(!b.best_ask());  // leftover 6 was dropped
}

TEST(market_order_into_empty_book) {
    OrderBook b;
    CHECK(b.add_market(1, Side::Buy, 5).empty());
    CHECK(b.order_count() == 0);
}

TEST(cancel_removes_order) {
    OrderBook b;
    b.add_limit(1, Side::Buy, 100, 5);
    b.add_limit(2, Side::Buy, 100, 5);
    CHECK(b.cancel(1));
    CHECK(b.volume_at(Side::Buy, 100) == 5);
    CHECK(b.order_count() == 1);
    T t = b.add_limit(3, Side::Sell, 100, 5);
    CHECK(t == (T{{2, 3, 100, 5}}));  // cancelled order 1 must not trade
}

TEST(cancel_last_order_clears_level) {
    OrderBook b;
    b.add_limit(1, Side::Sell, 105, 5);
    b.add_limit(2, Side::Sell, 106, 5);
    CHECK(b.cancel(1));
    CHECK(b.best_ask() == 106);
}

TEST(cancel_unknown_or_filled_returns_false) {
    OrderBook b;
    CHECK(!b.cancel(42));
    b.add_limit(1, Side::Sell, 100, 5);
    b.add_limit(2, Side::Buy, 100, 5);  // fills order 1 completely
    CHECK(!b.cancel(1));
    CHECK(!b.cancel(2));  // fully filled on arrival, never rested
}

TEST(cancel_twice) {
    OrderBook b;
    b.add_limit(1, Side::Buy, 100, 5);
    CHECK(b.cancel(1));
    CHECK(!b.cancel(1));
}

int main() {
    int passed = 0;
    for (auto& [name, fn] : tests()) {
        int before = failures;
        fn();
        if (failures == before) { ++passed; std::printf("PASS %s\n", name.c_str()); }
        else std::printf("FAIL %s\n", name.c_str());
    }
    std::printf("\n%d/%zu tests passed\n", passed, tests().size());
    return failures == 0 ? 0 : 1;
}
