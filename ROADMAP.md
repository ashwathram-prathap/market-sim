# Roadmap

Plain-language plan. The exchange (C++, Ashwathram) and the strategy (Python, Caleb) are built separately and meet at one interface.

## Phases

| Phase | When | Exchange (Ashwathram) | Strategy (Caleb) | Done when |
|---|---|---|---|---|
| 1. Order book | Dec 4 to 11, 2026 | Store orders, match trades, cancel orders | Black-Scholes price and Greeks in Python | 16 exchange tests pass; pricer matches the reference values in `docs/RESEARCH.txt` section 4 |
| Finals | Dec 12 to 19 | Paused | Paused | |
| 2. Real exchange | Dec 20 to 26 | Timestamps, latency, fees, order states; speed benchmark | Random stock price paths (GBM); discrete delta hedge | Exchange processes 1M orders and reports throughput and p50/p99 latency |
| 3. Connect | Dec 27 to Jan 2, 2027 | Python bindings (pybind11); simulated noise and informed traders | Fixed-spread vs Avellaneda-Stoikov market maker | Interface agreed in `interface/`; one full run produces a PnL chart |
| 4. Ship | Jan 3 to 4 | README with benchmark numbers | Results write-up in `docs/` | Public post with real numbers |
| 5. Later | Winter 2027 term | Metal GPU Monte Carlo pricer | Heston, calibration, risk limits (RESEARCH.txt M4 to M6) | Second post |

## Rules we agreed

- The exchange's order book and matching logic are written by hand, not generated. Coding agents may help with build files, CI, bindings and plotting.
- Each owner must be able to explain every line in their folder without notes.
- Synthetic data only to start. A hidden "true value" moves randomly; noise traders trade randomly; informed traders trade toward the true value. Strategies never see the true value.
- Realism (latency, fees, informed traders) is added in stages, after the basic book is correct.
