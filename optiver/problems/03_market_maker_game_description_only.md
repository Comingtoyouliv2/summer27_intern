# Market Maker Game — Description Only

권장 제한 시간: 90분  
언어: 자유 선택  

이 파일에는 문제 설명만 있다. 클래스 이름, 함수 시그니처, 내부 자료구조, helper 함수는 제공하지 않는다. 필요한 인터페이스와 구현을 스스로 설계하라.

## 배경

여러 명의 player가 하나의 상품을 거래하는 간단한 market-making 게임을 만든다. 각 player는 현금과 상품 inventory를 보유한다. 매 라운드가 시작되기 전에 player는 자신이 사고 싶은 가격과 팔고 싶은 가격을 quote로 제출한다. 라운드가 진행되면 실제 mid price가 공개되고, 각 player의 quote가 그 가격과 비교되어 거래가 실행된다.

당신의 프로그램은 게임 전체를 관리해야 한다.

## 초기 상태

- 게임은 하나의 `startingCash` 값을 가진다.
- player가 등록될 때마다 `startingCash`만큼의 현금과 0개의 inventory를 받는다.
- player 이름은 비어 있지 않은 문자열이다.
- 같은 이름의 player를 두 번 등록할 수 없다.
- 등록되지 않은 player는 quote를 제출하거나 거래할 수 없다.

## Player의 quote

각 player는 다음 세 값으로 구성된 quote를 한 번에 하나만 가질 수 있다.

- `bid`: 매수 의향 가격
- `ask`: 매도 의향 가격
- `size`: 거래 수량

quote 제출 규칙:

- `bid`, `ask`는 finite이고 양수여야 한다.
- `size`는 양의 정수여야 한다.
- 등록된 player만 quote를 제출할 수 있다.
- 같은 player가 라운드가 진행되기 전에 새 quote를 제출하면 이전 quote를 덮어쓴다.
- quote 제출은 즉시 거래를 발생시키지 않는다.
- 유효하지 않은 quote 제출은 게임 상태를 바꾸지 않는다.

`bid >= ask`인 crossed quote도 입력으로 허용한다. 이 경우에도 아래의 매수·매도 순서를 그대로 적용한다.

## 라운드 진행

라운드 진행 요청은 하나의 `midPrice`를 받는다.

- `midPrice`는 finite이고 양수여야 한다.
- 잘못된 `midPrice`라면 라운드는 실행되지 않고 모든 pending quote가 그대로 남아 있어야 한다.
- 유효한 라운드에서는 현재 pending quote를 가진 모든 player를 처리한다.
- 각 quote는 반드시 같은 라운드 안에서 한 번만 검사된다.
- 라운드가 끝나면 모든 pending quote를 삭제한다.
- quote가 없는 player는 해당 라운드에서 아무 거래도 하지 않는다.
- player 처리 순서는 결과에 영향을 주지 않아야 한다.

각 player의 quote는 다음 순서로 처리한다.

### 1. 매수 검사

`bid >= midPrice`이면 player는 `midPrice`에 `size`개를 사고 싶어 한다.

다음 조건을 모두 만족하면 매수가 실행된다.

- `bid >= midPrice`
- 현재 현금이 `midPrice * size` 이상

매수가 실행되면:

```text
cash      -= midPrice * size
inventory += size
```

현금이 부족하면 매수는 건너뛴다. 부분 매수는 허용하지 않는다.

### 2. 매도 검사

매수 검사가 끝난 뒤, 같은 quote에 대해 매도 검사를 한다.

`ask <= midPrice`이면 player는 `midPrice`에 `size`개를 팔고 싶어 한다.

다음 조건을 모두 만족하면 매도가 실행된다.

- `ask <= midPrice`
- 현재 inventory가 `size` 이상

매도가 실행되면:

```text
cash      += midPrice * size
inventory -= size
```

inventory가 부족하면 매도는 건너뛴다. 부분 매도는 허용하지 않는다.

매수와 매도는 독립적인 두 조건이지만, 반드시 **매수 검사를 먼저** 해야 한다. 따라서 crossed quote에서는 한 라운드 안에 매수 후 매도가 연속 실행될 수 있다.

## PnL 조회

어떤 player의 현재 손익을 조회할 때 `markPrice`라는 평가 가격을 함께 받는다.

평가 손익은 다음 공식으로 계산한다.

```text
PnL = current cash
    + current inventory * markPrice
    - startingCash
```

이 값은 mark-to-market 손익이다.

- inventory를 아직 팔지 않았더라도 `markPrice`가 변하면 PnL이 변한다.
- 조회는 거래를 발생시키거나 게임 상태를 변경하지 않는다.
- 등록되지 않은 player를 조회하면 결과가 없어야 한다.
- 잘못된 `markPrice`를 사용한 조회도 결과가 없어야 한다.
- `markPrice`는 마지막 라운드의 mid price와 반드시 같을 필요가 없다.

## Leaderboard

유효한 `markPrice`에서 모든 등록 player의 PnL을 계산하고 순위를 반환한다.

- PnL이 큰 player부터 정렬한다.
- PnL이 같으면 player 이름을 사전순으로 정렬한다.
- 등록된 player가 없으면 빈 결과를 반환한다.
- 잘못된 `markPrice`라면 빈 결과를 반환한다.
- leaderboard 조회는 게임 상태를 변경하지 않는다.

## 실패와 상태 보존

다음 요청은 실패해야 한다.

- 빈 이름 등록
- 중복 이름 등록
- 등록되지 않은 player의 quote 제출
- 양수가 아닌 가격
- finite가 아닌 가격
- 0 이하의 거래 수량
- 잘못된 mid price로 라운드 진행
- 등록되지 않은 player의 PnL 조회
- 잘못된 mark price 조회

실패한 요청은 관련 상태를 변경하면 안 된다. 특히 잘못된 라운드 진행은 pending quote를 삭제하면 안 된다.

## 제약

다음 규모를 처리할 수 있다고 가정한다.

```text
등록 player 수: 최대 100,000
라운드 수: 최대 100,000
player 이름 길이: 최대 100
거래 수량: 양의 32-bit 정수 범위
가격: double 범위 내 finite 양수
```

가능한 경우 다음 연산은 평균적으로 빠르게 처리되어야 한다.

- player 등록 여부 확인
- quote 등록 및 교체
- PnL 조회
- 라운드마다 pending quote 처리

## 예제 1 — 매수 후 평가손익

초기 현금이 1000이라고 하자.

```text
player Alice 등록
Alice quote: bid=101, ask=105, size=5
midPrice=100으로 라운드 진행
markPrice=110으로 PnL 조회
```

Alice의 매수는 실행된다.

```text
cash      = 500
inventory = 5
PnL       = 500 + 5 * 110 - 1000 = 50
```

## 예제 2 — 매도 후 실현손익

이어서 다음 quote를 제출한다.

```text
Alice quote: bid=105, ask=109, size=5
midPrice=110으로 라운드 진행
markPrice=110으로 PnL 조회
```

매도가 실행되고 결과는 다음과 같다.

```text
cash      = 1050
inventory = 0
PnL       = 1050 + 0 * 110 - 1000 = 50
```

## 예제 3 — Crossed quote

초기 현금이 1000이고 inventory가 0인 player가 다음 quote를 제출한다.

```text
bid=101, ask=99, size=5
midPrice=100
```

매수 조건이 먼저 실행되어 5개를 산 뒤, 매도 조건도 만족하므로 같은 라운드에 5개를 다시 판다. 최종 inventory는 0이고, 거래 가격이 모두 100이므로 PnL은 0이다.

## 구현 전에 스스로 결정할 것

문제 설명은 다음을 정하지 않는다. 일관되고 안전한 방식으로 직접 설계하라.

- 자료구조와 클래스 분리
- quote를 저장하는 방법
- pending quote를 순회하는 방법
- PnL 계산을 재사용할지 여부
- leaderboard 정렬 전략
- 가격 비교에서 부동소수점 오차를 어떻게 다룰지
- 테스트 코드 구조

완성 후에는 기존 [`marketmakerstarter.cpp`](./marketmakerstarter.cpp)와 비교해도 되지만, 처음 구현할 때는 이 description만 보고 작성하는 것을 권장한다.

