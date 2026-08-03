# 과거·유사 Optiver OOD 문제 패턴

## 1. Truck Positions

출처: [LeetCode Discuss](https://leetcode.com/discuss/post/3816133/Optiver-or-OA-or-Truck-Positions/)

중앙 server에서 truck의 최초 절대 위치와 이후 delta update를 받고, 여러 client가 관심 truck을 구독한다. client가 update를 요청하면 **그 client의 지난 요청 이후** 구독 truck에 발생한 update를 원래 전역 순서대로 전달한다.

연습 포인트:

- truck별 현재 위치
- client→trucks / truck→clients 관계
- client별 unread cursor 또는 pending log
- subscribe 시점 이전 update 제외
- 여러 truck의 update 전역 순서 보존
- 중복 구독과 빈 update 처리

## 2. Lion Exhibition

출처: [LeetCode Discuss](https://leetcode.com/discuss/post/4129711/Optiver-or-OA-or-Lion-Exhibition/)

우리 팀 lion의 입·퇴장 schedule은 미리 알고 있지만 경쟁 팀은 이름을 알 수 없고 event 때 크기만 관찰한다. room의 상태를 갱신하면서 기준을 만족하는 우리 lion을 질의한다.

연습 포인트:

- 사전 schedule과 실시간 anonymous event 결합
- 동일한 크기의 여러 개체를 multiset/count로 처리
- 입·퇴장 event matching
- 현재 경쟁자의 최대값/상위 조건 질의
- timestamp 순 이벤트 시뮬레이션

## 3. Event-Driven CPU Overheat Controller

출처: [PracHub](https://prachub.com/interview-questions/design-an-event-driven-cpu-overheat-controller)

여러 CPU core의 load와 temperature를 timestamp event로 진행시키고, shared/passive cooling과 per-core active cooling, shutdown/restart 상태를 관리한다.

연습 포인트:

- core별 finite-state machine
- `advance_to(timestamp)`를 통한 단일 시간 진행 경로
- 같은 timestamp에서의 원자적 처리 순서
- pending event queue와 deterministic changed-ID 출력
- shutdown된 core의 cooling 및 requested load 보존 정책

주의: 최신 Intern 문제은행에 있지만 2027 OA 실제 출제는 독립적으로 확인되지 않았다.

## 공통 패턴

세 문제 모두 “알고리즘 트릭 하나”보다 다음을 본다.

- 긴 자연어 명세를 state와 transition으로 바꾸는 능력
- entity별 state와 global index/log를 분리하는 능력
- 이벤트 순서와 시간 경계 처리
- 중복·잘못된 호출에서 state를 오염시키지 않는 validation
- 빠른 query를 위한 hash map, heap, multiset, event log 선택
- 부분 기능이 아니라 전체 API가 함께 동작하는 구현 완성도
