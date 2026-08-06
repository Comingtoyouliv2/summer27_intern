# Subscriber / Truck-Position Tracker — Description Only

Recommended time: **60–90 minutes**  
Difficulty: **Optiver SWE OA stateful-design problem**  
Language: C++20

This is a practice reconstruction of the publicly reported Optiver “Truck Positions” question. It is not an official Optiver statement or hidden-test replica. The declaration-only file gives the minimum API; it does not give an implementation, data structure, or algorithm.

## Scenario

A central server tracks the positions of a fixed set of trucks. 
Several clients are interested in different trucks. 
Your `Subscriber` object sits between the server and the clients:

- When a client subscribes to a truck, it immediately receives that truck's current absolute position.
- When the server later reports a truck movement, subscribed clients accumulate that movement as an update.
- When a client requests updates, it receives every movement for every truck it subscribed to since its previous request.
- Updates must be returned in the same global order in which the server delivered them.

The client receives movement **deltas**, not a newly recomputed absolute position for every update.
- How trade works 

## Operations

Implement the methods declared in `truck_position_tracker.cpp`.

### `subscribeToTruck(clientId, truckId)`

- Add the subscription from `clientId` to `truckId`.
- Return the truck's current absolute `(x, y)` position immediately.
- A subscription made after earlier movements sees the current position, not the old movement history.
- Subscribing to the same truck more than once must not cause future updates to be delivered twice.
- The operation must not erase pending updates for the client's other subscriptions.

### `processUpdate(truckId, deltaX, deltaY)`

- Apply the movement to the truck's current absolute position.
- If the truck was initially at `(x, y)`, a movement `(deltaX, deltaY)` changes it to:

```text
(x + deltaX, y + deltaY)
```

- Append this delta to every client currently subscribed to the truck.
- A client that is not subscribed to the truck must not receive the update.
- Preserve one global delivery order across updates to different trucks.
- The movement is still part of the global history even when no client is currently subscribed to that truck.

### `getUpdates(clientId)`

- Return all pending updates for that client across all trucks to which it is subscribed.
- Return them in the original order in which `processUpdate` received them.
- Each returned update contains the truck ID and its `(deltaX, deltaY)`.
- Clear only the updates returned for this client.
- A second request without a new relevant server update returns an empty list.
- Asking for updates must not change any truck's absolute position.

## Input model for the practice problem

The starter class is initialized with the initial positions of `N` trucks. Truck IDs are the zero-based indices of that initial position array.

The conceptual command stream is:

```text
S <ClientId> <TruckId>
U <TruckId> <deltaX> <deltaY>
R <ClientId>
```

The class API maps these commands as follows:

```text
S  -> subscribeToTruck(clientId, truckId)
U  -> processUpdate(truckId, deltaX, deltaY)
R  -> getUpdates(clientId)
```

The practice API uses numeric client and truck IDs. You do not need to write a 
command-line parser unless you choose to add one for local testing.

## Example

Initial truck position:

```text
truck 0 = (2, 3)
```

Operations:

```text
processUpdate(0, 1.5, 2.5)
subscribeToTruck(0, 0)  -> (3.5, 5.5)
processUpdate(0, 1, 2)
processUpdate(0, -0.5, -0.5)
getUpdates(0)            -> [(0, 1, 2), (0, -0.5, -0.5)]
getUpdates(0)            -> []
```

The first movement occurred before the subscription, so it is reflected in the absolute position returned by `subscribeToTruck` but is not returned by `getUpdates`.

With two clients:

```text
subscribeToTruck(1, 0)  -> (4, 7)
processUpdate(0, 1, 1)
getUpdates(1)            -> [(0, 1, 1)]
```

Client `1` receives only movements that happened after its subscription and before its next request.

## Constraints

```text
1 <= N <= 100000
0 <= clientId < 1000000000
0 <= truckId < N
all coordinates and deltas are finite doubles
up to 200000 operations
```

The implementation should support subscription, update delivery, and client polling without scanning every client for every update.

## Hidden-test targets

- An update arrives before the first subscription.
- A client subscribes to multiple trucks.
- One truck has many subscribers.
- One client subscribes to many trucks.
- Updates for different trucks must remain globally ordered.
- A client polls twice with no intervening relevant update.
- A client polls after another client polls; the two queues are independent.
- A client subscribes after several historical updates.
- Duplicate subscription does not duplicate future updates.
- Negative and fractional deltas.
- Large positive and negative coordinates.
- A truck moves while it has no subscribers.
- A client requests updates without subscribing to anything.

Do not solve this as a simple final-position lookup: the observable behavior depends on per-client delivery history.

