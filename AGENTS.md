# AGENTS.md: rules for anyone changing this repo (people and coding agents)

Coding agents (Codex, Claude, Copilot): read this whole file before making any change, and follow it exactly. If a request conflicts with these rules, stop and ask the human.

## 1. Folder ownership

| Folder | Owner (GitHub) | Who may change it |
|---|---|---|
| `exchange/` | Ashwathram (`ashwathram-prathap`) | Ashwathram only |
| `strategy/` | Caleb (`Kaldra-fin`) | Caleb only |
| `interface/` | Both | Only through a pull request approved by both |
| `docs/RESEARCH.txt` | Caleb | Caleb only |
| `ROADMAP.md`, `AGENTS.md`, `README.md`, root `CMakeLists.txt`, `.github/` | Both | Only through a pull request approved by both |

An agent working for Caleb must never edit `exchange/`. An agent working for Ashwathram must never edit `strategy/`. If a task seems to need a change in the other person's folder, stop and tell the human to ask the other owner.

## 2. Branches and pull requests

- Never commit or push directly to `main`.
- Before starting: `git checkout main && git pull --rebase origin main`.
- One topic per branch, named `<owner>/<topic>`, for example `caleb/bs-pricer` or `ashwathram/order-book-cancel`.
- Push the branch and open a pull request into `main`. Use the PR template.
- A PR touches only the owner's folder, unless it is an `interface/` or root-file change approved by both.
- Merge with "Squash and merge". Delete the branch after merging.
- If `main` moved while you worked: `git pull --rebase origin main` on your branch, re-run the tests, then push. Never force-push to `main`.

## 3. Before every push

Run the tests for the folder you changed. They must pass, except tests that are explicitly marked as not implemented yet.

- Exchange: `cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure`
- Strategy: `python -m pytest strategy`

## 4. Commits

- Small and focused. Message format: `<area>: <what changed, imperative>`, for example `strategy: add Black-Scholes price and Greeks with reference tests`.
- Areas: `exchange`, `strategy`, `interface`, `docs`, `repo`.
- Never commit: build output, virtual environments, `__pycache__`, notebook outputs, secrets or API keys, raw result dumps, or files over 5 MB.

## 5. Strategy folder conventions (Python)

- Python 3.11 or newer. Dependencies go in `strategy/requirements.txt` (numpy, scipy, pytest to start).
- Code in `strategy/marketsim/` as a package (for example `pricing/`, `paths/`, `makers/`, `risk/`); tests in `strategy/tests/`, one test file per module.
- Every pricer is tested against known reference values (`docs/RESEARCH.txt` sections 4 and 12) and against no-arbitrage checks (put-call parity, bounds).
- Any random simulation takes an explicit seed so results can be reproduced.
- Units in names or docstrings: prices per share, volatility in decimal per year, time in years.

## 6. Exchange folder conventions (C++)

- C++20, CMake. Prices are integer ticks, quantities integer lots.
- The order book and matching engine are hand-written by Ashwathram. Agents must not write or rewrite `exchange/src/orderbook.cpp` or the private members of `exchange/include/orderbook.hpp`. Agents may help with CMake, CI, benchmarks and bindings, when asked.

## 7. Honesty

- Every line in a folder must be explainable by its owner. Agents explain what they wrote, in the PR description, in plain language.
- Never claim results that were not produced by code in this repo. Benchmarks and PnL numbers in docs must state the commit, seed and machine.
