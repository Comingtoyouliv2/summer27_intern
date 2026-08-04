# Balloon Stability Tracker — 단계별 힌트

필요한 만큼만 위에서부터 확인한다.

## Hint 1 — 상태 분리

Balloon별로 `airborne`, `altitude`, `stable`, `safeSince`가 필요하다. 전체 객체에는 팀 이름, 이름별 balloon, 고도별 wind anchor, 마지막 성공 timestamp가 필요하다.

## Hint 2 — Public method 공통 순서

```text
1. 모든 인자와 현재 상태를 먼저 검증
2. 실패라면 즉시 반환
3. advanceRecovery(timestamp)
4. 현재 이벤트 적용
5. 필요한 stability 재평가
6. timestamp commit
```

실패 가능성을 확인하기 전에 시간을 진행시키지 않는다.

## Hint 3 — Recovery state machine

`safeSince`를 `std::optional<double>`로 둔다.

| 기존 상태 | 현재 wind | 처리 |
|---|---|---|
| stable | safe | 유지 |
| stable | unsafe | unstable, marker 제거 |
| unstable | unsafe | marker 제거 |
| unstable | safe, marker 없음 | marker = now |
| unstable | safe, marker 있음 | 유지 |

`now - safeSince >= 300`이면 stable로 회복한다.

## Hint 4 — Helper 분리

`validTimestamp`, `windAt`, `advanceRecovery`, `reevaluateBalloon`, `resetFlightStability`를 먼저 완성하면 public method가 짧아진다.

## Hint 5 — Inspection

첫 scan에서 stable competitor의 최고 고도를 찾는다. 없으면 빈 결과다. 두 번째 scan에서 조건을 만족하는 내 팀 이름을 모아 정렬한다.

## Hint 6 — Edge cases

- wind `== 15`는 safe
- 정확히 300초면 회복
- 같은 timestamp 허용
- anchor는 overwrite
- stable competitor가 없으면 빈 결과
- 실패한 호출은 timestamp도 진행시키지 않음
- 정상 inspection은 timestamp를 진행시킴

## Hint 7 — 최적화

먼저 wind 변경과 inspection에서 전체 balloon을 순회하는 정확한 버전을 완성한다. 이후 필요하면 recovery deadline min-heap과 competitor altitude multiset을 고려한다.
