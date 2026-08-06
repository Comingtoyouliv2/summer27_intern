# Market Maker Game — Description Only

Recommended time: **90 minutes**  
Difficulty: **Upper-end Optiver SWE OA**  
Language: C++20

This is a practice reconstruction based on public candidate reports about an Optiver-style software engineering assessment. It is not the private Optiver prompt or its hidden tests. A declaration-only C++ file contains the minimum public API; it provides no implementation, data structures, or logic hints. Design the internals and validation rules yourself from the contract below.

## Problem

Implement a class that simulates a turn-based market-making game.

Several players can register with the game. 
Each player starts with the same configured amount of cash and zero inventory. 
In each round, the market provides a realized `mid price`, and players submit a price at which they are willing to buy (`bid`),
a price at which they are willing to sell (`ask`), and a quantity (`size`).

A player's quote is executed as follows:

- If `bid >= mid price`, the player attempts to buy `size` units at the `mid price`.
- If `ask <= mid price`, the player attempts to sell `size` units at the `mid price`.
- The buy leg is always processed before the sell leg.
- A buy fails when the player does not have enough cash.
- A sell fails when the player does not have enough inventory.
- The two legs succeed or fail independently; do not split a quantity or partially apply a failed leg.

After a round finishes, every pending quote used by that round is removed. A quote that was not newly submitted does not carry over to the next round.

## Required behavior

Choose the exact function names and return types yourself. Your public API must make the following operations possible and observable.

### Register a player -- Done!

- Register a player by name using the game's common `startingCash`.
- The name must be non-empty; duplicate registration fails.
- A new player starts with `cash = startingCash` and `inventory = 0`.
- A failed registration must not change any existing state.

### Submit a quote 

A registered player submits a quote for the next unexecuted round.

- Store `bid`, `ask`, and `size`. - Done
- If the same player submits again before the round runs, replace the previous pending quote. - how do I express this??
- An unknown player causes the operation to fail. - Done
- Prices and quantity must be finite. - Done
- `bid >= 0`, `ask >= 0`, and `size > 0` are required. - Done 


- A crossed quote with `bid > ask` is valid. In that case, both the buy and sell legs may execute.
- An invalid quote preserves the previous pending quote and every portfolio state.

### Run a round

Run the current pending quotes against a supplied `mid price`.

- The `mid price` must be finite and non-negative. - Done
- Read all pending quotes from a fixed snapshot for the round.
 
- A registered player without a quote is a no-op for that round. - Done
  
- For each player, evaluate and execute the buy leg first, then the sell leg.- Done
- A player's buy and sell affect only that player's cash and inventory. - Done
- Remove all pending quotes after the round completes. - Done
- If the `mid price` is invalid, preserve the round, all quotes, and every portfolio.- Done

========================================================================

The result must not depend on the iteration order of an unordered container. If an operation returns a list, use a deterministic order such as ascending player name.

### Inspect portfolios

Expose the following state for every registered player:

- current cash
- current inventory
- PnL at a supplied `mark price`

Define PnL as:

```text
PnL = cash + inventory * markPrice - startingCash
```

An unknown player or invalid `mark price` must be represented as a clear failure. You may choose `std::optional`, an exception, or another result type, but use the choice consistently.

### Query the leaderboard

At a supplied `mark price`, calculate PnL for every player and return the ranking.

- Sort by descending PnL.
- Break equal-PnL ties by ascending player name.
- Do not include unknown players.
- Never let `unordered_map` iteration order determine the result.

## State-transition examples

Assume `startingCash = 1,000`.

```text
register("alice")
submitQuote("alice", bid=105, ask=110, size=4)
runRound(mid=100)
```

Alice's bid is at or above the mid price, so she buys 4 units at 100.

```text
cash      = 600
inventory = 4
PnL(100)  = 0
PnL(110)  = 40
```

Now submit another quote:

```text
submitQuote("alice", bid=90, ask=95, size=4)
runRound(mid=100)
```

This time the ask is at or below the mid price, so Alice sells 4 units at 100.

```text
cash      = 1000
inventory = 0
PnL(100)  = 0
```

Here is an insufficient-cash example:

```text
startingCash = 100
submitQuote("bob", bid=60, ask=70, size=2)
runRound(mid=60)
```

The buy costs 120, so Bob's buy fails. Bob has no inventory, so the sell also fails even though its price condition is satisfied. Bob's portfolio remains unchanged.





---------------------------------------------------------------------------------------------------

## What hidden tests are likely to target

- Buy cost exactly equals available cash.
- Sell quantity exactly equals current inventory.
- `bid == mid` or `ask == mid`.
- A crossed quote where both legs satisfy their price conditions.
- Replacing a quote before the round runs.
- Ensuring a quote is not carried into the next round.
- Preventing negative cash or inventory after insufficient-resource failures.
- `NaN`, positive/negative infinity, negative prices, and non-positive quantities.
- Ensuring an invalid request cannot corrupt a later valid request.
- Deterministic name ordering when PnL values tie.
- Avoiding unnecessary full-state copies when there are many players.
- Ensuring read-only queries do not mutate the portfolio.

## Recommended self-review questions

Before coding, make each of these policies explicit in your design:

1. How is a quote handled when both the buy and sell conditions are true?
2. Which quote executes after a player replaces a quote in the same round?
3. Does invalid input preserve the pending quote?
4. Could execution order accidentally depend on the underlying container?
5. How does a failed PnL lookup communicate failure?

Work like the real OA: finish the normal flow first, then add the boundary cases above.
