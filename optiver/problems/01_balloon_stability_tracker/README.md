# Balloon Stability Tracker — 90-Minute OA Practice

Implementation file: [`starter.cpp`](./starter.cpp)
Open only when stuck: [`hints.md`](./hints.md)

This is a practice problem reconstructed from the public problem information below plus 2027 candidate reports. As in the real OA, the goal is to turn a long spec into state and transitions and complete a single class.

## API

```cpp
class BalloonFestival {
public:
    explicit BalloonFestival(const std::vector<std::string>& yourBalloonNames);
    bool balloonAscended(double timestamp, const std::string& name, double altitude);
    bool balloonDescended(double timestamp, const std::string& name);
    bool setWindSpeed(double timestamp, double altitude, double windSpeed);
    std::vector<std::string> inspectBalloons(double timestamp);
};
```

The names passed to the constructor are your team's. Any balloon that first appears under a different name is treated as a competitor's.

## Shared time rules

- Timestamps of successful calls must be nondecreasing.
- Calls with the same timestamp are allowed and processed in call order.
- Timestamps must be finite and at least 0.
- A failed call must not change any state, including `lastTimestamp`.
- A successful call first advances time to the requested timestamp using the existing state so that recovery is applied, and only then applies the current event.

## BalloonAscended

- If the name has not been seen before, create new balloon state.
- Moves a grounded balloon to airborne, or changes the altitude of an airborne balloon.
- On ascent or altitude change, reset stability to stable and then immediately apply the current wind.
- Fails if the balloon is already airborne and the request uses the same altitude.
- Fails if the altitude is out of range.

## BalloonDescended

- Only an existing, airborne balloon can land.
- Once landed, the balloon is excluded from inspections and its stability/recovery is reset.
- Fails if the balloon does not exist or is already grounded.

## SetWindSpeed

- Sets a wind anchor at the given altitude.
- An existing anchor at the same altitude is overwritten, not added to.
- Immediately after setting, re-evaluate every airborne balloon against the new wind field.

Total wind speed at altitude `h`:

```text
wind(h) = Σ s / (1 + ((h - A) / 100)^2)
```

where `(A, s)` is each wind anchor's altitude and base speed.

## Stability

```text
WIND_THRESHOLD = 15.0
RECOVERY_SECONDS = 300.0
```

- If wind is greater than 15, a stable balloon becomes unstable immediately.
- Wind of exactly 15 is safe.
- An unstable balloon becomes stable again after staying at a safe altitude for 300 continuous seconds.
- Recovery happens at exactly the 300-second mark.
- If wind becomes unsafe again during recovery, clear the recovery clock.
- Recovery is counted from the moment an unstable balloon becomes safe.
- An altitude change is treated as a new ascent: reset to stable, then re-apply the wind.
- Grounded balloons do not recover.

## InspectBalloons

Advance time first, then return, in lexicographic order, the names of your team's balloons satisfying all of the following.

1. Airborne
2. Stable
3. At or above the maximum altitude of every stable competitor balloon

If there is no stable competitor at all, return an empty vector. An invalid timestamp also returns an empty vector and leaves state unchanged.

## Constraints

```text
1 <= total number of calls < 2^20
0 < altitude < 2^15
0 <= windSpeed < 2^5
team names are unique
```

## Example 1

```text
team = ["A", "B"]

setWindSpeed(0, 1000, 10)        -> true
balloonAscended(0, "A", 1000)   -> true
balloonAscended(0, "X", 1000)   -> true
inspectBalloons(0)               -> ["A"]
setWindSpeed(10, 1000, 20)       -> true
inspectBalloons(10)              -> []
setWindSpeed(20, 1000, 10)       -> true
inspectBalloons(319)             -> []
inspectBalloons(320)             -> ["A"]
```

## Example 2

```text
team = ["T"]

setWindSpeed(0, 1000, 16)        -> true
balloonAscended(0, "T", 1000)   -> true
setWindSpeed(1, 1000, 0)         -> true
inspectBalloons(301)             -> []
balloonAscended(301, "C", 1000) -> true
inspectBalloons(301)             -> ["T"]
balloonAscended(302, "C", 1200) -> true
inspectBalloons(302)             -> []
```

## Running

```bash
cd /Users/wchoi/Desktop/2027_Interview_prep/optiver/problems
clang++ -std=c++20 -O2 -Wall -Wextra -pedantic starter.cpp -o balloon_test
./balloon_test
```

The starter deliberately compiles but fails its tests. Fill in `TODO 1` through `TODO 8`.
