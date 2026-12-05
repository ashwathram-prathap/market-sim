# market-sim

A market-making and options simulator, built by Ashwathram Prathap and Caleb Drapeau.

A C++ exchange (order book, matching engine, simulated traders) runs a market. Python strategies (market makers, option pricing, hedging, risk) trade on it. We measure what works over thousands of simulated runs.

## Repository layout

| Folder | Owner | What lives here |
|---|---|---|
| `exchange/` | Ashwathram | C++ order book, matching engine, event loop, simulated order flow, benchmarks |
| `strategy/` | Caleb | Python pricing models, Greeks, market-making strategies, hedging, risk |
| `interface/` | Both | The contract between the two: how Python sends orders and receives fills |
| `docs/` | Both | Research notes (`docs/RESEARCH.txt`, Caleb) and write-ups |

Plan and milestones: [`ROADMAP.md`](ROADMAP.md). Rules for contributing (people and coding agents): [`AGENTS.md`](AGENTS.md).

## Build and test the exchange

```
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```

Status: the order book interface and its 16 tests exist; the implementation is in progress, so most tests fail for now.

## Test the strategy code

```
python -m pytest strategy
```
