# Optiver Summer 2027 SWE OA

조사 기준일: 2026-08-03 (KST)

- [2027 OA 조사 노트](./oa_research_2027.md): 전형 형식, 실제 응시 후기, 확인된 문제, 과거 문제와 준비 방향

문제는 `problems/` 밑에 문제별 폴더로 정리되어 있다. 각 폴더의 `README.md`가 문제 설명, `starter.cpp`가 `TODO`와 공개 테스트를 포함한 C++20 코드다.

- [문제 1 — Balloon Stability Tracker](./problems/01_balloon_stability_tracker/): 2027 시즌 실제 출제 확인 문제의 재구성. [`starter.cpp`](./problems/01_balloon_stability_tracker/starter.cpp) (`TODO 1~8`), 막혔을 때만 볼 [`hints.md`](./problems/01_balloon_stability_tracker/hints.md) 포함
- [과거·유사 문제 패턴](./problems/02_historical_and_related_patterns.md): Truck Positions, Lion Exhibition 및 최근 문제은행 항목 (단일 문제가 아닌 참고 자료)
- [문제 3 — Market Maker Game](./problems/03_market_maker_game/): 공개 후기의 market-making LLD/OOD 형식을 바탕으로 한 재구성. [`starter.cpp`](./problems/03_market_maker_game/starter.cpp)는 구현 완료 상태로 공개 테스트 18개를 통과하며, [`description_only.md`](./problems/03_market_maker_game/description_only.md)는 시그니처 없이 처음부터 설계하는 버전
- [문제 4 — Event-Driven CPU Overheat Controller](./problems/04_cpu_overheat_controller/): 시그니처 없이 설계까지 직접 하는 상위 난이도 문제. starter 코드 없음
- [문제 5 — Days Between Date Arithmetic](./problems/05_days_between/): 날짜 문자열 파싱, 월별 일수, 윤년, 날짜 순서 반전을 다루는 구현 문제. [`daysbetween.cpp`](./problems/05_days_between/daysbetween.cpp)는 함수 선언만 제공
- [문제 6 — Subscriber / Truck-Position Tracker](./problems/06_truck_position_tracker/): `S / U / R` 명령과 per-client pending update history를 다루는 상태ful 설계 문제. [`truck_position_tracker.cpp`](./problems/06_truck_position_tracker/truck_position_tracker.cpp)는 선언만 제공

가장 중요한 결론: 2027 미국 SWE Intern OA는 현재 공개된 초대 메일과 응시 후기를 기준으로 **90분짜리 LLD/OOD 구현 1문제 + 짧은 Zap-N 게임**이다. 일반적인 LeetCode 2문제 형식으로 준비하면 어긋날 가능성이 크다.
