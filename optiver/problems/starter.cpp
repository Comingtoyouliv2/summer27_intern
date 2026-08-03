#include <algorithm>
#include <cmath>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class BalloonFestival {
public:
    explicit BalloonFestival(const std::vector<std::string>& yourBalloonNames)
        : myTeam_(yourBalloonNames.begin(), yourBalloonNames.end()) {}

    bool balloonAscended(double timestamp,
                         const std::string& balloonName,
                         double altitude) {
        // TODO 5: 검증 -> 시간 진행 -> 상태 생성/갱신
        // -> 새 비행 stability 적용 -> timestamp commit.
        (void)timestamp;
        (void)balloonName;
        (void)altitude;
        return false;
    }

    bool balloonDescended(double timestamp,
                          const std::string& balloonName) {
        // TODO 6: 존재하며 airborne인 balloon만 착륙시킨다.
        // 실패 여부를 전부 확인한 뒤에만 시간을 진행한다.
        (void)timestamp;
        (void)balloonName;
        return false;
    }

    bool setWindSpeed(double timestamp,
                      double altitude,
                      double windSpeed) {
        // TODO 7: 시간 진행 -> anchor overwrite
        // -> 모든 airborne balloon 재평가 -> timestamp commit.
        (void)timestamp;
        (void)altitude;
        (void)windSpeed;
        return false;
    }

    std::vector<std::string> inspectBalloons(double timestamp) {
        // TODO 8: recovery와 시간을 갱신하고 stable competitor의
        // 최고 고도 이상인 내 팀 이름을 정렬해 반환한다.
        (void)timestamp;
        return {};
    }

private:
    static constexpr double kWindThreshold = 15.0;
    static constexpr double kRecoverySeconds = 300.0;
    static constexpr double kMaxAltitude = static_cast<double>(1u << 15);
    static constexpr double kMaxWindSpeed = static_cast<double>(1u << 5);

    struct BalloonState {
        bool airborne = false;
        double altitude = 0.0;
        bool stable = true;
        std::optional<double> safeSince;
    };

    std::unordered_set<std::string> myTeam_;
    std::unordered_map<std::string, BalloonState> balloons_;
    std::unordered_map<double, double> windAnchors_;
    std::optional<double> lastTimestamp_;

    bool validTimestamp(double timestamp) const {
        // TODO 1: finite, non-negative, nondecreasing.
        (void)timestamp;
        return false;
    }

    static bool validAltitude(double altitude) {
        return std::isfinite(altitude) &&
               altitude > 0.0 && altitude < kMaxAltitude;
    }

    static bool validWindSpeed(double windSpeed) {
        return std::isfinite(windSpeed) &&
               windSpeed >= 0.0 && windSpeed < kMaxWindSpeed;
    }

    double windAt(double altitude) const {
        // TODO 2: 모든 anchor의 기여를 공식대로 합산한다.
        (void)altitude;
        return 0.0;
    }

    bool isSafeAt(double altitude) const {
        return windAt(altitude) <= kWindThreshold;
    }

    void advanceRecovery(double timestamp) {
        // TODO 3: recovery가 완료된 airborne balloon을 stable로 만든다.
        (void)timestamp;
    }

    void reevaluateBalloon(BalloonState& balloon, double timestamp) {
        // TODO 4-A: wind field 변경 후 기존 상태를 재평가한다.
        (void)balloon;
        (void)timestamp;
    }

    void resetFlightStability(BalloonState& balloon, double timestamp) {
        // TODO 4-B: 상승/고도 변경 직후 stable reset + wind check.
        (void)balloon;
        (void)timestamp;
    }

    void commitTimestamp(double timestamp) {
        lastTimestamp_ = timestamp;
    }
};

namespace {

template <typename T>
void expectEqual(const T& actual, const T& expected,
                 const std::string& name, int& failures) {
    if (actual == expected) {
        std::cout << "[PASS] " << name << '\n';
    } else {
        std::cout << "[FAIL] " << name << '\n';
        ++failures;
    }
}
void expectNames(const std::vector<std::string>& actual,
                 const std::vector<std::string>& expected,
                 const std::string& name, int& failures) {
    if (actual == expected) {
        std::cout << "[PASS] " << name << '\n';
        return;
    }
    std::cout << "[FAIL] " << name << "\n  expected:";
    for (const auto& value : expected) std::cout << ' ' << value;
    std::cout << "\n  actual:  ";
    for (const auto& value : actual) std::cout << ' ' << value;
    std::cout << '\n';
    ++failures;
}

void exampleOne(int& failures) {
    BalloonFestival f({"A", "B"});
    expectEqual(f.setWindSpeed(0, 1000, 10), true, "ex1/wind", failures);
    expectEqual(f.balloonAscended(0, "A", 1000), true, "ex1/team", failures);
    expectEqual(f.balloonAscended(0, "X", 1000), true, "ex1/rival", failures);
    expectNames(f.inspectBalloons(0), {"A"}, "ex1/inspect", failures);
    expectEqual(f.setWindSpeed(10, 1000, 20), true, "ex1/unsafe", failures);
    expectNames(f.inspectBalloons(10), {}, "ex1/unstable", failures);
    expectEqual(f.setWindSpeed(20, 1000, 10), true, "ex1/safe", failures);
    expectNames(f.inspectBalloons(319), {}, "ex1/299 sec", failures);
    expectNames(f.inspectBalloons(320), {"A"}, "ex1/300 sec", failures);
}

void exampleTwo(int& failures) {
    BalloonFestival f({"T"});
    expectEqual(f.setWindSpeed(0, 1000, 16), true, "ex2/wind", failures);
    expectEqual(f.balloonAscended(0, "T", 1000), true, "ex2/team", failures);
    expectEqual(f.setWindSpeed(1, 1000, 0), true, "ex2/recovery", failures);
    expectNames(f.inspectBalloons(301), {}, "ex2/no rival", failures);
    expectEqual(f.balloonAscended(301, "C", 1000), true, "ex2/rival", failures);
    expectNames(f.inspectBalloons(301), {"T"}, "ex2/qualifies", failures);
    expectEqual(f.balloonAscended(302, "C", 1200), true, "ex2/move", failures);
    expectNames(f.inspectBalloons(302), {}, "ex2/higher rival", failures);
}

void validationTests(int& failures) {
    BalloonFestival f({"Mine"});
    expectEqual(f.balloonAscended(5, "Mine", 500), true, "valid/first", failures);
    expectEqual(f.balloonAscended(5, "Mine", 500), false, "valid/no-op", failures);
    expectEqual(f.setWindSpeed(4, 500, 10), false, "valid/backward", failures);
    expectEqual(f.setWindSpeed(5, 500, 10), true, "valid/time unchanged", failures);
    expectEqual(f.balloonDescended(6, "Unknown"), false, "valid/unknown", failures);
    expectEqual(f.balloonDescended(6, "Mine"), true, "valid/descent", failures);
}

}  // namespace

int main() {
    int failures = 0;
    exampleOne(failures);
    exampleTwo(failures);
    validationTests(failures);

    if (failures == 0) {
        std::cout << "\nAll public tests passed. Add your own edge cases.\n";
        return 0;
    }
    std::cout << "\n" << failures << " public test(s) failed.\n";
    return 1;
}
