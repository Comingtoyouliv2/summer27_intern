# Optiver Summer 2027 Software Engineer Intern OA Research

Research date: 2026-08-03 (KST)
Primary target: US Chicago/Austin Summer 2027 Software Engineer Intern

## Summary

The public 2027-season invitation email and multiple candidate reports agree on the following format.

| Component | What is confirmed for the 2027 US SWE Intern |
|---|---|
| Coding | HackerRank Desktop, **1 problem, 90 minutes** |
| Languages | C++, Java, Python |
| Problem type | LLD/OOD and event simulation: read a long spec and implement a stateful class |
| Proctoring | Candidates report a required desktop app install, webcam/microphone, and monitoring of the screen and running processes |
| Zap-N | One or more short neuro-assessment games, 2–15 minutes each |
| Total expected time | About **1 hour 42 minutes**, with breaks allowed between sections |

Unlike the `2 coding + Coding Knowledge + Zap-N` format described in 2025-season reports, the currently public 2027 US SWE invitation email lists **only 1 coding problem and Zap-N**. The format can differ by region and role, so do not mix Amsterdam/Graduate/Trading reports with the US Intern format.

## What the problems looked like

Current candidates repeatedly mention the following characteristics.

- Not a typical LeetCode problem — you complete a class with several methods and state transitions.
- The spec is long, with a lot of custom terminology and exception rules. One candidate said a substantial fraction of their time went into just understanding the problem.
- There is little starter code and few public test cases; you have to invent the classes, state, and abstractions yourself.
- One candidate explained that it is not only about "clean OOP" — the given operations must also run at the right time complexity.
- Hidden tests exercise the whole feature set together, so one candidate reported failing both public tests despite the code being ~80% complete, because a single core method was unfinished.
- Many candidates describe 90 minutes as very tight. Even an applicant with a perfect CodeSignal ICA score said they bombed this OA.

Sources:

- [Full text of the 2027 invitation email plus recent candidate comments — Reddit r/quantfinance](https://www.reddit.com/r/quantfinance/comments/1v5x211/optiver_software_engineering_internship_oa/)
- [Collected 2027 candidate reports — Reddit r/csMajors](https://www.reddit.com/r/csMajors/comments/1uo9ai8/optiver_oa_for_27_swe_internship/)
- [Recent "class design + constraints + efficiency" report — Reddit r/quantfinance](https://www.reddit.com/r/quantfinance/comments/1uwx8zf/optiver_swe_oa/)
- [2027-season report on OA difficulty and proctoring — Reddit r/csMajors](https://www.reddit.com/r/csMajors/comments/1uliv37/optiver_swe_intern_summer_2027_interview/)

## Problems confirmed in the 2027 season

### 1. Balloon Stability Tracker — high confidence

A 2027 report linked directly to this as the problem one applicant's girlfriend received, and another commenter confirmed they had gotten **the exact same problem** the previous year.

The core task is implementing a state-management class along the lines of `BalloonFestival`.

- Initialize the set of balloon names belonging to your team.
- Handle timestamped events: balloon ascent, descent, setting the wind at a given altitude, and inspections.
- Compute the combined wind speed produced by wind anchors at multiple altitudes.
- A balloon becomes unstable once the wind speed exceeds a threshold.
- It becomes stable again only after staying safe continuously for a fixed duration. Altitude changes or wind turning strong again reset the recovery timer.
- On inspection, return the sorted names of your team's balloons that are airborne, stable, and at or above the highest altitude of any stable competitor.
- Backwards timestamps, out-of-range values, and duplicate/no-op events fail without changing state.

The key skills required are `dict`/hash-map-backed state, a per-balloon finite state machine, timestamp validation, whole-state re-evaluation on events, recovery deadline management, sorted output, and meticulous edge-case handling.

- [Public problem statement / practice page — PracHub](https://prachub.com/coding-questions/design-a-balloon-stability-tracker)
- [Thread containing an actual 2027 candidate confirming the same problem](https://www.reddit.com/r/csMajors/comments/1uo9ai8/optiver_oa_for_27_swe_internship/)
- See the [problem notes](./problems/01_balloon_stability_tracker/README.md) for the detailed reconstruction.

### 2. A "researchers" class-design problem — medium confidence, details not public

In the same 2027 thread, another candidate said they got "a problem about researchers." The public comments contain no exact API or conditions, so the contents have not been pinned down by guesswork. It does, however, support the idea that a single problem is not fixed — **several variants of the same LLD/OOD pattern** are assigned.

### 3. Event-Driven CPU Overheat Controller — a current, similar problem; low confidence it appeared on the OA

A recent Optiver intern question bank contains an `OverheatPreventionController` problem that manages load, temperature, cooling, and shutdown/restart across multiple CPU cores via timestamped events. Per-core state machines, monotonic time, atomic event ordering, and deterministic output make it very close to the 2027 OA pattern.

That said, the page classifies the round as a take-home project, and no independent public report from a 2027 OA candidate could be found. So treat it as **a similar practice problem, not a confirmed 2027 OA question**.

- [Event-Driven CPU Overheat Controller](https://prachub.com/interview-questions/design-an-event-driven-cpu-overheat-controller)

## OOD problems publicly disclosed in past years

These are not 2027 questions, but they are very close to the current format.

### Truck Positions (disclosed 2023)

A central server sends a truck's current position followed by delta updates, and a local subscriber delivers, per client, the updates that occurred since that client's last query, in original order. The core concerns are client/truck subscription relationships, current positions, per-client unread updates, and global event ordering.

- [LeetCode Discuss — Truck Positions](https://leetcode.com/discuss/post/3816133/Optiver-or-OA-or-Truck-Positions/)

### Lion Exhibition (disclosed in a 2024 intern OA)

Your team's lions have a known entry/exit schedule, while other teams' lions are observed in real time. It is an event-driven simulation that reports which of your team's lions currently in the room satisfy a given size condition. The crux is designing a data structure that tracks competitor lions — whose identities are never fully visible — by size and event.

- [LeetCode Discuss — Lion Exhibition](https://leetcode.com/discuss/post/4129711/Optiver-or-OA-or-Lion-Exhibition/)

2025 US intern reports likewise described both problems as long OOP designs requiring hash maps, doubly linked lists, and heaps together. For 2027, though, the number of coding questions appears to have dropped to one.

- [Summer 2025 Intern OA report](https://www.reddit.com/r/csMajors/comments/1e954ig/optiver_summer_2025_intern_oa_part_1/)

## What showed up in Zap-N

All that the 2027 US SWE invitation email states for certain is `one or more short games`, `2–15 minutes` each, and a combined total with Coding of roughly `1 hour 42 minutes`. Current 2027 SWE candidates have only said that Zap-N existed and that it was fun; which game variants appeared has not been reliably identified.

The following types recur in past Optiver Zap-N material. **This does not mean all of them appear in the 2027 SWE version.**

- Short string/code matching comparisons
- Memorizing digit sequences and recalling them in reverse
- Task switching between a visual task and a parity/arithmetic task
- Risk calibration: choosing whether to inflate a balloon further or stop and bank the reward
- A grill/barbecue game tracking the completion times of several items at once
- Tower/block rearrangement, hidden-shape reasoning, and reaction-time tasks

Since the invitation email's total is 102 minutes and coding takes 90, this SWE variant is likely far shorter than the older 9-game, 1-hour bundle. That is an inference from the time arithmetic; the number of games has not been disclosed.

## Preparation priorities

1. **Practice a single 90-minute LLD implementation under realistic conditions.** Not at the level of reading a LeetCode class-design problem — extract the API, state, and invariants from a long spec yourself and implement from scratch.
2. In the first 10–15 minutes, write out a table on paper: entities, per-entity state, global state, per-event transitions, invalid operations, and output ordering.
3. Route every public method through shared timestamp validation and time-advancement logic. Don't let state updates fork into multiple paths.
4. Get the happy path passing end to end first, then add edge cases: backwards timestamps, equal timestamps, overwrites, duplicates/no-ops, boundary values, and an empty competitor set.
5. Be ready to explain `dict`/hash map, `set`, heap/deadline queue, and ordered event log choices down to their time complexity.
6. Many reports cite a shortage of debugging time, so build a runnable end-to-end skeleton within 60–65 minutes and leave the last 25–30 for testing and fixes.
7. Before the test, verify HackerRank Desktop, webcam and microphone permissions, and a quiet environment ahead of time.

## Source reliability and caveats

- **High:** Optiver's official careers pages, recent posts reproducing the actual invitation email verbatim, and format details multiple candidates from the same period agree on.
- **Medium:** Individual problem reports on Reddit. These are anonymous and self-reported, so details may be wrong.
- **Low / practice only:** Problems that appear only in interview question banks with no cross-confirmation from current candidates.
- Optiver's official pages confirm that US Chicago/Austin Summer 2027 hiring is open, and also state a global cool-off policy: you cannot reapply if you have taken a technology intern/graduate OA or interview within the last 8 months.

Official links:

- [Optiver Technology Internships](https://www.optiver.com/join-us/students/internships/technology/)
- [Software Engineer Intern — Summer 2027 Chicago](https://www.optiver.com/join-us/jobs/technology/chicago/software-engineer-intern-summer-2027-chicago/)
- [Optiver's SWE interview tips](https://www.optiver.com/join-us/stories/optiver-interview-tips-for-software-engineers/)
