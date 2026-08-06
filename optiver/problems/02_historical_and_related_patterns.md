# Historical and Related Optiver OOD Problem Patterns

## 1. Truck Positions

Source: [LeetCode Discuss](https://leetcode.com/discuss/post/3816133/Optiver-or-OA-or-Truck-Positions/)

A central server sends each truck's initial absolute position followed by delta updates, and several clients subscribe to the trucks they care about. When a client requests updates, deliver the updates that occurred on its subscribed trucks **since that client's previous request**, in the original global order.

Practice points:

- Current position per truck
- client→trucks / truck→clients relationships
- Per-client unread cursor or pending log
- Excluding updates from before the subscription
- Preserving global ordering across updates to multiple trucks
- Handling duplicate subscriptions and empty updates

## 2. Lion Exhibition

Source: [LeetCode Discuss](https://leetcode.com/discuss/post/4129711/Optiver-or-OA-or-Lion-Exhibition/)

Your team's lions have a known entry/exit schedule, but competitors' names are unknown — you only observe their size at each event. Update the state of the room while querying which of your lions meet the criteria.

Practice points:

- Combining a known schedule with real-time anonymous events
- Handling multiple individuals of identical size via multiset/counts
- Matching entry and exit events
- Querying the current maximum / top-N condition among competitors
- Simulating events in timestamp order

## 3. Event-Driven CPU Overheat Controller

Source: [PracHub](https://prachub.com/interview-questions/design-an-event-driven-cpu-overheat-controller)

Advance the load and temperature of several CPU cores via timestamped events, managing shared/passive cooling, per-core active cooling, and shutdown/restart states.

Practice points:

- Per-core finite state machine
- A single time-advancement path through `advance_to(timestamp)`
- Atomic processing order at the same timestamp
- Pending event queue and deterministic changed-ID output
- Policy for cooling and preserving requested load on shutdown cores

Caveat: this is in the latest intern question bank, but its appearance on the actual 2027 OA has not been independently confirmed.

## Common patterns

Rather than "one algorithmic trick," all three problems test the following.

- Turning a long natural-language spec into state and transitions
- Separating per-entity state from global indexes/logs
- Handling event ordering and time boundaries
- Validation that keeps duplicate or invalid calls from corrupting state
- Choosing hash maps, heaps, multisets, and event logs for fast queries
- Completing an implementation where the whole API works together, not just part of the features
