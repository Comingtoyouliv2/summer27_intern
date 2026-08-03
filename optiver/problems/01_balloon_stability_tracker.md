# Balloon Stability Tracker — 90분 OA 연습

구현 파일: [`starter.cpp`](./starter.cpp)
막혔을 때만 확인: [`balloon_stability_tracker_hints.md`](./balloon_stability_tracker_hints.md)

아래 공개된 문제 정보와 2027 응시 후기를 토대로 재구성한 연습 문제다. 실제 OA와 마찬가지로 긴 명세를 상태와 전이로 바꿔 한 클래스를 완성하는 것이 목표다.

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

생성자에 전달된 이름은 내 팀이다. 그 외의 이름으로 처음 등장하는 balloon은 경쟁 팀으로 취급한다.

## 공통 시간 규칙

- 성공한 호출들의 timestamp는 nondecreasing이어야 한다.
- 같은 timestamp 호출은 허용하며 호출 순서대로 처리한다.
- timestamp는 finite이며 0 이상이어야 한다.
- 실패한 호출은 `lastTimestamp`를 포함해 어떤 상태도 바꾸면 안 된다.
- 성공 호출은 먼저 기존 상태로 시간을 요청 timestamp까지 진행해 recovery를 반영하고, 그다음 현재 이벤트를 적용한다.

## BalloonAscended

- 처음 보는 이름이면 새 balloon state를 생성한다.
- ground balloon을 airborne으로 만들거나, airborne balloon의 고도를 변경한다.
- 상승/고도 변경 시 stability를 stable로 reset한 후 현재 wind를 즉시 적용한다.
- 이미 airborne이고 같은 고도로 요청하면 실패한다.
- altitude가 범위 밖이면 실패한다.

## BalloonDescended

- 존재하며 airborne인 balloon만 착륙시킬 수 있다.
- 착륙하면 inspection 대상에서 제외되고 stability/recovery는 초기화된다.
- 존재하지 않거나 이미 ground라면 실패한다.

## SetWindSpeed

- 지정 고도에 wind anchor를 설정한다.
- 같은 고도의 기존 anchor는 더하는 것이 아니라 overwrite한다.
- 설정 직후 모든 airborne balloon을 새 wind field로 재평가한다.

고도 `h`의 전체 풍속:

```text
wind(h) = Σ s / (1 + ((h - A) / 100)^2)
```

여기서 `(A, s)`는 각 wind anchor의 고도와 base speed다.

## Stability

```text
WIND_THRESHOLD = 15.0
RECOVERY_SECONDS = 300.0
```

- wind가 15보다 크면 stable balloon은 즉시 unstable이 된다.
- wind가 정확히 15이면 safe하다.
- unstable balloon이 safe한 고도에 연속 300초 머물면 다시 stable이 된다.
- 정확히 300초인 시점에 회복한다.
- recovery 도중 wind가 다시 unsafe가 되면 recovery clock을 제거한다.
- unstable 상태에서 safe가 된 순간부터 recovery를 센다.
- 고도 변경은 새 상승으로 취급하여 stable reset 후 wind를 다시 적용한다.
- ground balloon은 recovery하지 않는다.

## InspectBalloons

시간을 먼저 진행시킨 다음 아래 조건을 모두 만족하는 내 팀 balloon 이름을 사전순으로 반환한다.

1. airborne
2. stable
3. stable한 모든 경쟁 balloon의 최대 고도 이상

stable competitor가 하나도 없으면 빈 vector를 반환한다. 잘못된 timestamp도 빈 vector를 반환하며 상태는 바뀌지 않는다.

## Constraints

```text
1 <= 전체 호출 수 < 2^20
0 < altitude < 2^15
0 <= windSpeed < 2^5
팀 이름은 중복되지 않음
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

## 실행

```bash
cd /Users/wchoi/Desktop/2027_Interview_prep/optiver/problems
clang++ -std=c++20 -O2 -Wall -Wextra -pedantic starter.cpp -o balloon_test
./balloon_test
```

Starter는 의도적으로 컴파일은 되지만 테스트는 실패하는 상태다. `TODO 1`부터 `TODO 8`까지 채운다.
