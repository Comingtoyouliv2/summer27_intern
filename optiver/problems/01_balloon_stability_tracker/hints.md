# Balloon Stability Tracker — Progressive Hints

Read from the top, only as far as you need.

## Hint 1 — Separating state

Each balloon needs `airborne`, `altitude`, `stable`, and `safeSince`. The overall object needs the team names, balloons by name, wind anchors by altitude, and the last successful timestamp.

## Hint 2 — Shared order for every public method

```text
1. Validate all arguments and the current state first
2. Return immediately on failure
3. advanceRecovery(timestamp)
4. Apply the current event
5. Re-evaluate stability where needed
6. Commit the timestamp
```

Never advance time before you have checked for every possible failure.

## Hint 3 — Recovery state machine

Store `safeSince` as a `std::optional<double>`.

| Previous state | Current wind | Action |
|---|---|---|
| stable | safe | keep |
| stable | unsafe | mark unstable, clear marker |
| unstable | unsafe | clear marker |
| unstable | safe, no marker | marker = now |
| unstable | safe, marker set | keep |

Recover to stable once `now - safeSince >= 300`.

## Hint 4 — Extracting helpers

Finish `validTimestamp`, `windAt`, `advanceRecovery`, `reevaluateBalloon`, and `resetFlightStability` first, and the public methods become short.

## Hint 5 — Inspection

On the first scan, find the maximum altitude among stable competitors. If there are none, the result is empty. On the second scan, collect your team's qualifying names and sort them.

## Hint 6 — Edge cases

- Wind `== 15` is safe
- Recovery happens at exactly 300 seconds
- Equal timestamps are allowed
- Anchors are overwritten
- No stable competitor means an empty result
- A failed call does not advance the timestamp either
- A valid inspection does advance the timestamp

## Hint 7 — Optimization

First get a correct version that iterates over every balloon on wind changes and inspections. Afterwards, if needed, consider a recovery-deadline min-heap and a competitor-altitude multiset.
