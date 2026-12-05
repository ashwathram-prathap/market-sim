# strategy/ (owner: Caleb)

Python pricing, market-making, hedging and risk code.

Suggested layout (Caleb decides):

```
strategy/
  requirements.txt
  marketsim/
    pricing/      Black-Scholes, Greeks, implied vol, later Heston
    paths/        GBM and Heston price paths
    makers/       fixed-spread and Avellaneda-Stoikov market makers
    risk/         limits, VaR/ES
  tests/
```

First milestone: Black-Scholes price and Greeks matching the reference case in `docs/RESEARCH.txt` section 4.
