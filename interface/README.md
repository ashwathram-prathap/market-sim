# interface/ (owners: both)

The contract between the C++ exchange and Python strategies. Not agreed yet; target is phase 3 (around Dec 27, 2026).

Starting point for the discussion: the logical API in `docs/RESEARCH.txt` section 11 (`Strategy.on_market`, `Strategy.on_fill`, `Exchange.submit/cancel`, `RiskEngine.check`).

To decide together:
- What a strategy sees on each update (top of book only, or full depth)
- How orders and cancels are sent, and how fills come back
- Units at the boundary (integer ticks and lots inside the exchange, dollars in Python)
- Time: how simulated time and latency are exposed

Changes to this folder need a pull request approved by both owners.
