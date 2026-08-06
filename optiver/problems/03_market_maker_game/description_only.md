# Market Maker Game — Description Only

Suggested time limit: 90 minutes  
Language: your choice  

This file contains only the problem statement. No class names, function signatures, internal data structures, or helper functions are provided. Design the interface and implementation yourself.

## Background

You are building a simple market-making game in which several players trade a single instrument. Each player holds cash and an inventory of the instrument. Before each round runs, players submit a quote with the price they want to buy at and the price they want to sell at. When the round runs, the actual mid price is revealed and each player's quote is compared against it to execute trades.

Your program has to manage the whole game.

## Initial state

- The game has a single `startingCash` value.
- Every registered player receives `startingCash` in cash and 0 inventory.
- Player names are non-empty strings.
- The same name cannot be registered twice.
- An unregistered player cannot submit quotes or trade.

## Player quotes

Each player can hold at most one quote at a time, made up of three values.

- `bid`: the price they are willing to buy at
- `ask`: the price they are willing to sell at
- `size`: the trade quantity

Quote submission rules:

- `bid` and `ask` must be finite and positive.
- `size` must be a positive integer.
- Only registered players can submit quotes.
- If the same player submits a new quote before the round runs, it overwrites the previous quote.
- Submitting a quote does not trigger a trade immediately.
- An invalid quote submission does not change game state.

Crossed quotes where `bid >= ask` are also accepted as input. The buy-then-sell order below still applies in that case.

## Running a round

A request to run a round takes a single `midPrice`.

- `midPrice` must be finite and positive.
- If `midPrice` is invalid, the round does not run and every pending quote must remain in place.
- In a valid round, process every player that currently has a pending quote.
- Each quote must be examined exactly once within the same round.
- When the round ends, clear all pending quotes.
- A player with no quote trades nothing that round.
- The order in which players are processed must not affect the outcome.

Process each player's quote in the following order.

### 1. Buy check

If `bid >= midPrice`, the player wants to buy `size` units at `midPrice`.

The buy executes when all of the following hold.

- `bid >= midPrice`
- Current cash is at least `midPrice * size`

When the buy executes:

```text
cash      -= midPrice * size
inventory += size
```

If cash is insufficient, the buy is skipped. Partial buys are not allowed.

### 2. Sell check

After the buy check, run the sell check on the same quote.

If `ask <= midPrice`, the player wants to sell `size` units at `midPrice`.

The sell executes when all of the following hold.

- `ask <= midPrice`
- Current inventory is at least `size`

When the sell executes:

```text
cash      += midPrice * size
inventory -= size
```

If inventory is insufficient, the sell is skipped. Partial sells are not allowed.

Buying and selling are two independent conditions, but the **buy check must run first**. As a result, a crossed quote can execute a buy followed by a sell within the same round.

## PnL query

A query for a player's current profit and loss also takes a valuation price, `markPrice`.

Valuation PnL is computed with the following formula.

```text
PnL = current cash
    + current inventory * markPrice
    - startingCash
```

This is a mark-to-market PnL.

- PnL changes when `markPrice` changes, even if the inventory has not been sold.
- A query does not trigger a trade or change game state.
- Querying an unregistered player must produce no result.
- A query using an invalid `markPrice` must also produce no result.
- `markPrice` does not have to equal the last round's mid price.

## Leaderboard

At a valid `markPrice`, compute the PnL of every registered player and return the ranking.

- Sort by PnL, highest first.
- Break PnL ties by player name in lexicographic order.
- Return an empty result if no players are registered.
- Return an empty result if `markPrice` is invalid.
- A leaderboard query does not change game state.

## Failures and state preservation

The following requests must fail.

- Registering an empty name
- Registering a duplicate name
- A quote submission from an unregistered player
- A non-positive price
- A non-finite price
- A trade quantity of 0 or less
- Running a round with an invalid mid price
- A PnL query for an unregistered player
- A query with an invalid mark price

A failed request must not change any related state. In particular, an invalid round must not clear pending quotes.

## Constraints

Assume you must handle the following scale.

```text
registered players: up to 100,000
rounds: up to 100,000
player name length: up to 100
trade quantity: within the positive 32-bit integer range
prices: finite positive values within the double range
```

Where possible, the following operations should be fast on average.

- Checking whether a player is registered
- Registering and replacing a quote
- Querying PnL
- Processing pending quotes each round

## Example 1 — Buy, then mark-to-market

Suppose starting cash is 1000.

```text
register player Alice
Alice quote: bid=101, ask=105, size=5
run a round with midPrice=100
query PnL with markPrice=110
```

Alice's buy executes.

```text
cash      = 500
inventory = 5
PnL       = 500 + 5 * 110 - 1000 = 50
```

## Example 2 — Sell, then realized PnL

Continuing, the following quote is submitted.

```text
Alice quote: bid=105, ask=109, size=5
run a round with midPrice=110
query PnL with markPrice=110
```

The sell executes and the result is:

```text
cash      = 1050
inventory = 0
PnL       = 1050 + 0 * 110 - 1000 = 50
```

## Example 3 — Crossed quote

A player with starting cash 1000 and 0 inventory submits the following quote.

```text
bid=101, ask=99, size=5
midPrice=100
```

The buy condition runs first and 5 units are bought; the sell condition is also satisfied, so the same 5 units are sold again in the same round. Final inventory is 0, and since both trades happened at 100, PnL is 0.

## Decide these yourself before implementing

The statement does not specify the following. Design them yourself in a consistent and safe way.

- Data structures and how to split up classes
- How to store quotes
- How to iterate over pending quotes
- Whether to reuse the PnL calculation
- The leaderboard sorting strategy
- How to handle floating-point error in price comparisons
- The structure of your test code

Once you are done you may compare against the existing [`starter.cpp`](./starter.cpp), but for a first implementation it is recommended to work from this description alone.
