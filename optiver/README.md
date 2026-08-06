# Optiver Summer 2027 SWE OA

Research date: 2026-08-03 (KST)

- [2027 OA research notes](./oa_research_2027.md): assessment format, first-hand candidate reports, confirmed problems, historical problems, and how to prepare

Problems live under `problems/`, one folder per problem. Each folder's `README.md` holds the problem statement, and `starter.cpp` holds the C++20 code with `TODO`s and public tests.

- [Problem 1 — Balloon Stability Tracker](./problems/01_balloon_stability_tracker/): reconstruction of a problem confirmed to have appeared in the 2027 season. Includes [`starter.cpp`](./problems/01_balloon_stability_tracker/starter.cpp) (`TODO 1`–`TODO 8`) and [`hints.md`](./problems/01_balloon_stability_tracker/hints.md), to be opened only when stuck
- [Historical and related problem patterns](./problems/02_historical_and_related_patterns.md): Truck Positions, Lion Exhibition, and recent question-bank entries (reference material, not a single problem)
- [Problem 3 — Market Maker Game](./problems/03_market_maker_game/): a reconstruction based on the market-making LLD/OOD format described in public candidate reports. [`starter.cpp`](./problems/03_market_maker_game/starter.cpp) is fully implemented and passes all 18 public tests; [`description_only.md`](./problems/03_market_maker_game/description_only.md) is the version with no signatures, designed from scratch
- [Problem 4 — Event-Driven CPU Overheat Controller](./problems/04_cpu_overheat_controller/): a harder problem where you design the API yourself. No starter code
- [Problem 5 — Days Between Date Arithmetic](./problems/05_days_between/): an implementation problem covering date-string parsing, days per month, leap years, and reversed date order. [`daysbetween.cpp`](./problems/05_days_between/daysbetween.cpp) provides only the function declaration
- [Problem 6 — Subscriber / Truck-Position Tracker](./problems/06_truck_position_tracker/): a stateful design problem covering `S / U / R` commands and per-client pending update history. [`truck_position_tracker.cpp`](./problems/06_truck_position_tracker/truck_position_tracker.cpp) provides declarations only

The most important takeaway: based on the currently public invitation email and candidate reports, the 2027 US SWE Intern OA is **one 90-minute LLD/OOD implementation problem plus a short Zap-N game**. Preparing for the usual two-LeetCode-problem format is likely to miss the mark.
