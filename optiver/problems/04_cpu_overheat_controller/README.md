# Event-Driven CPU Overheat Controller — Description Only

Recommended time limit: 90 minutes  
Difficulty: upper range of Optiver SWE OA

This problem is based on the attached Optiver/PracHub problem, rewritten as a practice exercise with the physical model, event ordering, and shutdown/restart rules pinned down precisely enough to actually implement.

No class names, function signatures, data structures, or helper functions are provided. Read the description only and design both the interface and the implementation yourself.

## Background

Implement an OverheatPreventionController that simulates several processor cores in software. There are no real sensors; time advances inside the controller only through timestamped load-change requests and tick calls.

Each core has the following state.

- current temperature
- requested power load
- current execution status: RUNNING or SHUTDOWN

The controller has passive cooling shared across the whole processor, plus active cooling that applies to each running core.

## Initialization

The initialization inputs are as follows.

- a list of unique core IDs
- total passive cooling capacity P
- active cooling capacity A applied to a single running core
- initial temperature of every core, ambientTemperature
- overheat shutdown threshold shutdownThreshold
- maximum temperature at which a restart is allowed, restartThreshold
- maximum allowed load maxLoad

Initial conditions:

- Every core is RUNNING.
- Every core's requested load is 0.
- Every core's temperature is ambientTemperature.
- ambientTemperature < restartThreshold < shutdownThreshold.
- Core IDs are unique and non-empty.
- Cooling capacities and temperature-related values are finite and non-negative.
- maxLoad is positive.

## Required behavior

### Load-change request

Takes a timestamp, a core ID, and a new load, and changes that core's requested load.

Rules:

- The timestamp must be greater than or equal to the timestamp of every previously successful request.
- Timestamps are monotonic, but there can be large gaps between calls.
- Advance the controller to that timestamp before processing the load-change request.
- Compute the thermal state up to just before the timestamp using the previous load, then apply the new load.
- If the core ID does not exist or the load is out of range, the entire request fails.
- A failed request must not change time or any core state.
- Setting the same load on the same core again is an allowed no-op.

### Tick

Takes a timestamp and advances the controller to that time.

- Fails if the timestamp is less than the previous successful timestamp.
- Processes every thermal change and shutdown that occurs while time advances.
- Tick does not create background threads. All time advancement is computed lazily at call time.
- When a tick finishes, return the IDs of the cores whose externally visible status changed since the previous successful tick, in ascending order.
- Clear the record of changed IDs after returning.
- An externally visible status change is RUNNING -> SHUTDOWN or SHUTDOWN -> RUNNING.
- A core whose temperature changed but whose status did not change is not returned.
- Even if the same core changes several times within one interval, it appears in the returned list only once.

## Time advancement model

The time unit is seconds. When advancing from t0 to t1, dt = t1 - t0.

Passive cooling is split evenly across the total core count N.

~~~
passivePerCore = P / N
~~~

Passive cooling applies to both RUNNING and SHUTDOWN cores. Active cooling applies only to RUNNING cores.

### Temperature change for a RUNNING core

~~~
dT/dt = requestedLoad - activeCooling - passivePerCore
~~~

If the rate is positive the temperature rises; if it is negative the temperature falls.

### Temperature change for a SHUTDOWN core

A shutdown core is treated as having both load and active cooling equal to 0.

~~~
dT/dt = -passivePerCore
~~~

Temperature never falls below ambientTemperature.

## Overheat shutdown

If a RUNNING core's temperature reaches or exceeds shutdownThreshold, it transitions to SHUTDOWN immediately at that instant.

- Reaching the threshold exactly is also a shutdown.
- The requested load value is preserved on shutdown.
- A shutdown core's effective thermal load is 0.
- A shutdown transition is an externally visible status change, so that core goes into the changed set.
- If several cores reach the threshold at the same instant during a tick interval, they are all shut down at the same event boundary.
- Time keeps advancing after a core shuts down. From then on, only passive cooling applies to that core.

## Exact event-driven computation

The rate of temperature change is constant over any interval in which the load/cooling configuration does not change. You must not compute the temperature at the final timestamp by treating a long interval as a single step.

While advancing, you must consider all of the following boundaries.

1. the target timestamp
2. the time at which each running core reaches the shutdown threshold
3. the instant right after a shutdown triggered at a previous boundary

Advance to the next boundary, handle the earliest event, then keep advancing through the remaining time.

A RUNNING core whose rate is less than or equal to 0 will not cross the threshold in that interval. Compute a threshold-crossing time only when the rate is positive.

When a temperature sits near the threshold due to floating-point error, use a consistent epsilon policy. A core judged to have reached the threshold must be shut down at that same event boundary.

## Restart rules

A shutdown core never restarts automatically.

When a load-change request arrives for that core, it transitions to RUNNING immediately if all of the following hold.

- The core is currently SHUTDOWN.
- The new requested load is greater than 0.
- The temperature just before applying the request is less than or equal to restartThreshold.

On a successful restart:

- The new load takes effect immediately.
- Active cooling takes effect immediately.
- The core is added to the changed set as a SHUTDOWN -> RUNNING change.

In the following cases, store only the requested load and leave the core SHUTDOWN.

- The new load is 0.
- The current temperature is above restartThreshold.

The core does not restart automatically; it waits for another load-change request.

## Same-timestamp rules

When several requests arrive at the same timestamp, process them in call order.

Each request follows this order.

~~~
1. advance the previous state to the current timestamp
2. apply the current request
3. record a status transition if needed
~~~

If a core overheats and shuts down first at a given timestamp and then receives a load-change request at that same timestamp, the load-change request evaluates restart eligibility against the shutdown status and the updated temperature.

Shutdowns that happen at the same instant within a single tick (timestamp) are handled atomically, without exposing an intermediate state to the caller. The return value is the sorted list of IDs that ended up in the changed set.

## State preservation and validity

Cases that must fail:

- backward timestamp
- unknown core ID
- negative load
- load above maxLoad
- NaN or infinity timestamp/load
- invalid initialization values

A failed request must preserve all of the following.

- the controller's current timestamp
- every core temperature
- every requested load
- every core status
- the changed set

## Determinism of returned results

- A tick's changed-ID list must be in ascending ID order.
- Running the same input sequence twice must produce the same return values and final state.
- The iteration order of unordered containers must not affect results.

## Edge cases you must test

- every core has a rate of exactly 0
- a core reaches the shutdown threshold exactly
- one core shuts down before another
- two cores shut down at exactly the same time
- cooling all the way down to ambient temperature after a shutdown
- a temperature just barely above restartThreshold
- a new load that crosses the threshold again right after a restart
- overwriting the load several times at the same timestamp
- whether an invalid request contaminates the time of a following valid request
- calling only load changes, many times, with no ticks
- the same core being added to the changed set several times
- whether passive cooling is split evenly across all cores
- whether active cooling is not applied to shutdown cores

## Example setup

~~~
core IDs          = ["A", "B"]
P                 = 20
A                 = 10
ambient           = 25
shutdownThreshold = 100
restartThreshold  = 60
maxLoad           = 200
~~~

There are 2 cores, so passivePerCore = 10.

### Example 1 — one core shuts down

~~~
set load(A, t=0, watts=120)
tick(t=1)
~~~

A's rate is 120 - 10 - 10 = 100 degrees per second. It was 25 degrees at t=0, so it reaches 100 degrees at 0.75 seconds and A shuts down at that instant. For the remaining 0.25 seconds, A is shut down and receives only passive cooling.

The list returned by tick(1) must contain A.

### Example 2 — restart after shutdown

~~~
set load(A, t=0, watts=120)
tick(t=1)
set load(A, t=1, watts=20)
~~~

If A has not cooled down enough, the second request only stores the load and A stays SHUTDOWN. It will not restart automatically on a later tick. A transitions to RUNNING only when a positive load is set again at a time when A's temperature is at or below restartThreshold.

### Example 3 — simultaneous shutdown

If you set loads so that both cores have the same temperature and the same rate, they reach the threshold at the same time. Both cores shut down at the same event boundary, and the result of the next tick must be ["A", "B"], sorted by ID.

## Implementation goals

Write an implementation that lets you answer these questions yourself.

- Is time advancement handled in exactly one place?
- Are long intervals split exactly at event boundaries?
- Is the first instant of a threshold crossing never missed?
- Does one core's shutdown correctly affect the subsequent thermal model?
- Are same-timestamp and simultaneous-transition results deterministic?
- Do failed requests leave state uncontaminated?
- Does a restart distinguish between the requested load and the effective load?

This problem is not simply about writing a few classes. Event ordering, continuous-time simulation, state transitions, numeric boundaries, and determinism all have to be right.
