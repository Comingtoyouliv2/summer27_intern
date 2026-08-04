# Optiver Summer 2027 Software Engineer Intern OA 조사

조사 기준일: 2026-08-03 (KST)
주요 대상: 미국 Chicago/Austin Summer 2027 Software Engineer Intern

## 요약

2027 시즌의 공개 초대 메일과 여러 응시 후기는 아래 형식에 일치한다.

| 구성 | 2027 미국 SWE Intern에서 확인된 내용 |
|---|---|
| Coding | HackerRank Desktop, **1문제, 90분** |
| 언어 | C++, Java, Python |
| 문제 성격 | 긴 명세를 읽고 상태를 유지하는 클래스를 구현하는 LLD/OOD·이벤트 시뮬레이션 |
| 감독 | Desktop 앱 설치, webcam/microphone, 화면 및 실행 프로세스 모니터링이 있었다는 응시자 보고 |
| Zap-N | 1개 이상의 짧은 neuro-assessment game, 각 2~15분 |
| 총 예상 시간 | 약 **1시간 42분**, 섹션 사이에는 휴식 가능 |

2025 시즌 후기의 `2 coding + Coding Knowledge + Zap-N`과 달리, 현재 공개된 2027 미국 SWE 초대 메일에는 **Coding 1문제와 Zap-N만** 적혀 있다. 지역·포지션별로 형식이 다를 수 있으므로 Amsterdam/Graduate/Trading 후기를 미국 Intern 형식과 섞어 보면 안 된다.

## 어떤 방식으로 나왔나

현재 응시자들이 반복해서 언급한 특징은 다음과 같다.

- 전형적인 LeetCode 문제가 아니라, 여러 메서드와 상태 전이를 가진 클래스를 완성하는 문제다.
- 명세가 길고 자체 용어와 예외 규칙이 많다. 한 후기는 문제 이해에만 상당한 시간을 썼다고 했다.
- starter code와 공개 test case가 적고, 필요한 클래스·상태·추상화를 응시자가 직접 만들어야 한다.
- 단순히 “깔끔한 OOP”만 보는 것이 아니라, 주어진 연산을 올바른 시간복잡도로 처리해야 한다는 응시자 설명이 있다.
- hidden test가 전체 기능을 통합해서 검사하는 형태라, 코드가 80% 완성됐더라도 핵심 메서드 하나가 미완성이면 공개된 두 test 모두 실패했다는 후기가 있다.
- 90분이 매우 빠듯하다는 평가가 다수다. CodeSignal ICA 만점을 받은 지원자도 이 OA는 망쳤다고 회고했다.

근거:

- [2027 초대 메일 전문과 최근 응시자 댓글 — Reddit r/quantfinance](https://www.reddit.com/r/quantfinance/comments/1v5x211/optiver_software_engineering_internship_oa/)
- [2027 응시 후기 모음 — Reddit r/csMajors](https://www.reddit.com/r/csMajors/comments/1uo9ai8/optiver_oa_for_27_swe_internship/)
- [최근 “class design + 제한 조건 + 효율성” 후기 — Reddit r/quantfinance](https://www.reddit.com/r/quantfinance/comments/1uwx8zf/optiver_swe_oa/)
- [2027 시즌 OA 난이도·감독 방식 후기 — Reddit r/csMajors](https://www.reddit.com/r/csMajors/comments/1uliv37/optiver_swe_intern_summer_2027_interview/)

## 2027 시즌에서 확인된 문제

### 1. Balloon Stability Tracker — 신뢰도 높음

2027 후기에서 한 지원자의 여자친구가 받은 문제로 직접 링크되었고, 다른 댓글 작성자도 자신이 전년도에 **동일한 문제를 그대로** 받았다고 확인했다.

핵심은 `BalloonFestival` 같은 상태 관리 클래스를 구현하는 것이다.

- 내 팀의 balloon 이름 집합을 초기화한다.
- timestamp와 함께 balloon 상승, 하강, 특정 고도의 바람 설정, inspection 이벤트를 처리한다.
- 여러 고도의 wind anchor가 만드는 합산 풍속을 계산한다.
- 풍속 임계값을 넘으면 balloon이 unstable이 된다.
- 안전한 상태가 일정 시간 연속 유지되어야 다시 stable이 된다. 고도 변경이나 다시 강해진 바람은 recovery timer를 초기화한다.
- inspection 때 공중에 있고 stable이며, stable한 모든 경쟁자 중 최고 고도 이상인 내 팀 balloon 이름을 정렬해 반환한다.
- timestamp 역행, 범위 밖 값, 중복/no-op 이벤트 등은 상태를 바꾸지 않고 실패 처리한다.

필요한 핵심 역량은 `dict/hash map` 기반 상태 저장, balloon별 finite-state machine, timestamp 검증, 이벤트에 따른 전체 상태 재평가, recovery deadline 관리, 정렬된 출력, 꼼꼼한 edge case 처리다.

- [공개된 문제 설명/연습 페이지 — PracHub](https://prachub.com/coding-questions/design-a-balloon-stability-tracker)
- [실제 2027 응시자의 동일 문제 확인 댓글이 포함된 스레드](https://www.reddit.com/r/csMajors/comments/1uo9ai8/optiver_oa_for_27_swe_internship/)
- 자세한 재구성은 [문제 노트](./problems/01_balloon_stability_tracker/README.md) 참고.

### 2. “Researchers” 관련 클래스 설계 문제 — 신뢰도 중간, 세부 미공개

같은 2027 스레드에서 다른 응시자가 자신은 “researchers에 관한 문제”를 받았다고 밝혔다. 공개 댓글에는 정확한 API·조건이 없으므로 문제 내용을 추측해서 확정하지 않았다. 다만 한 문제만 고정된 것이 아니라 **동일한 LLD/OOD 패턴의 여러 variant**가 배정된다는 근거가 된다.

### 3. Event-Driven CPU Overheat Controller — 현재형 유사 문제, OA 출제 확인은 낮음

최근 Optiver Intern 문제은행에는 여러 CPU core의 load·temperature·cooling·shutdown/restart를 timestamp event로 관리하는 `OverheatPreventionController` 문제가 올라와 있다. per-core state machine, monotonic time, atomic event ordering, deterministic output이라는 점에서 2027 OA 패턴과 매우 가깝다.

다만 해당 페이지는 round를 Take-home Project로 분류하고 있고, 2027 OA 응시자가 받았다는 독립적인 공개 후기는 찾지 못했다. 따라서 **실제 2027 OA 기출이라고 단정하지 말고 유사 연습문제**로만 사용해야 한다.

- [Event-Driven CPU Overheat Controller](https://prachub.com/interview-questions/design-an-event-driven-cpu-overheat-controller)

## 과거에 실제로 공개된 OOD 문제

아래 문제들은 2027 기출은 아니지만 현재 형식과 매우 유사하다.

### Truck Positions (2023 공개)

중앙 서버가 truck의 현재 위치와 이후 delta update를 보내고, local subscriber가 client별 구독과 마지막 조회 이후의 update를 원래 순서대로 전달한다. 핵심은 client/truck 구독 관계, 현재 위치, client별 unread update, 전역 event ordering이다.

- [LeetCode Discuss — Truck Positions](https://leetcode.com/discuss/post/3816133/Optiver-or-OA-or-Truck-Positions/)

### Lion Exhibition (2024 Intern OA 공개)

우리 팀 lion의 입·퇴장 schedule은 미리 알고, 다른 팀 lion은 실시간으로 관찰한다. 현재 room에 있는 lion들 가운데 특정 크기 조건을 만족하는 우리 팀 lion을 보고하는 event-driven simulation이다. identity가 완전히 보이지 않는 경쟁 lion을 크기와 이벤트로 추적하는 자료구조 설계가 핵심이다.

- [LeetCode Discuss — Lion Exhibition](https://leetcode.com/discuss/post/4129711/Optiver-or-OA-or-Lion-Exhibition/)

2025 미국 Intern 후기 역시 두 문제 모두 긴 OOP design이었고, hash map·doubly linked list·heap을 함께 사용했다고 보고했다. 하지만 2027에는 coding 문항 수가 1개로 바뀐 것으로 보인다.

- [Summer 2025 Intern OA 후기](https://www.reddit.com/r/csMajors/comments/1e954ig/optiver_summer_2025_intern_oa_part_1/)

## Zap-N은 무엇이 나왔나

2027 미국 SWE 초대 메일에서 확실히 알 수 있는 것은 `1개 이상의 짧은 게임`, 게임당 `2~15분`, Coding과 합쳐 총 약 `1시간 42분`이라는 점뿐이다. 현재 2027 SWE 응시자는 Zap-N이 있었다거나 재미있었다는 정도만 공개했고, 어느 게임 variant였는지는 신뢰할 만하게 특정되지 않았다.

과거 Optiver Zap-N 자료에는 다음 유형이 반복적으로 등장한다. **2027 SWE에 전부 나온다는 뜻은 아니다.**

- 짧은 문자열/코드 일치 비교
- 숫자 digit 기억 및 역순 회상
- 시각 과제와 홀짝/산술 과제를 번갈아 수행하는 task switching
- balloon을 더 부풀릴지 멈추고 보상을 확정할지 고르는 risk calibration
- 여러 작업물의 완료 시점을 동시에 추적하는 grill/barbecue 게임
- tower/block 재배치, 숨은 도형 추론, 반응속도 과제

현재 초대 메일의 총 시간이 102분이고 coding이 90분이므로, 이번 SWE variant는 과거의 1시간짜리 9게임 묶음보다 훨씬 짧을 가능성이 높다. 이는 시간 합계에서 한 추론이며, 게임 수는 공개되지 않았다.

## 준비 우선순위

1. **90분짜리 단일 LLD 구현을 실제처럼 연습한다.** LeetCode class-design 문제를 읽는 수준이 아니라, 긴 명세에서 API·state·invariant를 직접 뽑고 처음부터 구현한다.
2. 시작 10~15분에 entity, per-entity state, global state, event별 transition, invalid operation, output ordering을 종이에 표로 만든다.
3. 모든 public method가 공통 timestamp validation과 시간 진행 로직을 거치게 한다. 상태 갱신 경로가 여러 곳으로 갈라지지 않게 한다.
4. happy path를 먼저 end-to-end로 통과시키고, 그 다음 역행 timestamp, 같은 timestamp, overwrite, duplicate/no-op, 경계값, empty competitor 같은 edge case를 넣는다.
5. `dict/hash map`, `set`, heap/deadline queue, ordered event log를 시간복잡도까지 설명할 수 있게 준비한다.
6. 디버깅 시간이 부족하다는 후기가 많으므로 60~65분 안에 실행 가능한 전체 골격을 만들고 마지막 25~30분을 테스트와 수정에 남긴다.
7. 시험 전 HackerRank Desktop, webcam, microphone 권한과 조용한 환경을 미리 확인한다.

## 출처 신뢰도와 주의점

- **높음:** Optiver 공식 채용 페이지, 실제 초대 메일을 그대로 올린 최신 게시물, 같은 시기 여러 응시자가 일치해서 말한 형식.
- **중간:** Reddit의 개별 문제 후기. 익명·자가 보고이므로 세부사항 오류 가능성이 있다.
- **낮음/연습용:** 인터뷰 문제은행에서만 보이고 현재 응시자 교차 확인이 없는 문제.
- Optiver 공식 페이지는 미국 Chicago/Austin Summer 2027 채용이 열려 있음을 확인하며, 최근 8개월 안에 technology intern/graduate OA 또는 interview를 했다면 재지원할 수 없다는 global cool-off 정책도 명시한다.

공식 링크:

- [Optiver Technology Internships](https://www.optiver.com/join-us/students/internships/technology/)
- [Software Engineer Intern — Summer 2027 Chicago](https://www.optiver.com/join-us/jobs/technology/chicago/software-engineer-intern-summer-2027-chicago/)
- [Optiver의 SWE interview tips](https://www.optiver.com/join-us/stories/optiver-interview-tips-for-software-engineers/)
