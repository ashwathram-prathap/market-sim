# market-sim

Market-making and options simulator. Ashwathram Prathap and Caleb Drapeau.

## Plan
- **v0:** C++ limit order book (price-time priority; limit, market, cancel) with tests.
- **v0.2:** Python bindings (pybind11) and a simulated order-flow generator.
- **v0.3:** Caleb's first market maker in Python against simulated flow; track PnL and inventory.
- **v1:** options: Black-Scholes pricing and Greeks, delta-hedging backtest.
- **later:** Monte Carlo pricer (CPU, then Metal), Heston, risk limits.

## Who owns what
- Ashwathram: order book, matching engine, bindings, backtester, pricer performance.
- Caleb: strategies, pricing models, hedging, risk.

## Build and test
```
cmake -S . -B build && cmake --build build && ./build/test_orderbook
```
