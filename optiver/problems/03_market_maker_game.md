# Market Maker Game — Optiver OA Practice

This is a reconstructed practice problem based on public reports about the Summer 2027 Optiver SWE assessment. It is not an official Optiver statement.

Implement a small turn-based market-making simulator. Players register with the game, submit a quote for the next round, and trade against the realized mid price.

```cpp
class MarketMakerGame {
public:
    explicit MarketMakerGame(double startingCash = 1000.0);

    bool addPlayer(const std::string& name);
    bool submitQuote(const std::string& name,
                     double bid,
                     double ask,
                     int size);
    bool tick(double midPrice);

    std::optional<double> playerPnL(
        const std::string& name,
        double markPrice) const;

    std::vector<std::string> leaderboard(
        double markPrice) const;
};
```

Each player starts with `startingCash` and zero inventory.

For a round, a player’s quote is `(bid, ask, size)`:

- If `bid >= midPrice`, the player buys `size` units at `midPrice`, provided they have enough cash.
- If `ask <= midPrice`, the player sells `size` units at `midPrice`, provided they have enough inventory.
- The buy check happens before the sell check.
- A quote is used only for the next `tick` and is then discarded.
- Submitting another quote before `tick` overwrites the player’s pending quote.

`playerPnL(name, markPrice)` is:

```text
cash + inventory * markPrice - startingCash
```

It returns an empty optional for an unknown player or invalid mark price.

`leaderboard(markPrice)` returns all registered player names ordered by descending P&L. Break ties lexicographically. Return an empty vector for an invalid mark price.

Rules:

- Player names are non-empty.
- A player cannot be registered twice.
- `bid`, `ask`, `midPrice`, and `markPrice` must be finite and positive.
- `size` must be positive.
- A failed operation must not modify game state.
- `tick` processes every pending quote once, then clears all pending quotes.

The public tests in `marketmakerstarter.cpp` are examples only. Hidden tests may exercise duplicate players, missing quotes, insufficient cash or inventory, crossed quotes, invalid values, and leaderboard ties.

Compile with:

```bash
clang++ -std=c++20 -O2 -Wall -Wextra -pedantic marketmakerstarter.cpp -o market_maker_test
./market_maker_test
```
