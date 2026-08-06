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

    /*
        timestamp = when the ascent event occurs
        altitude: the target altitude the balloon ascends to
    */
    // Attempts to move the specified balloon to the given 
    // altitude at the given time.

    // The operation validates all inputs and 
    // rejects invalid timestamps, altitudes,
    // or no-op altitude changes without modifying state.

    // On success, it advances recovery, creates or 
    // updates the balloon state,
    // resets the balloon's stability for the new flight,
    // commits the timestamp,
    // and returns true.
    bool balloonAscended(double timestamp, const std::string& balloonName,
                         double altitude) {
        // TODO 5: validate -> advance time -> create/update state -> apply
                // stability for the new flight -> timestamp commit.
        
        if (!validTimestamp(timestamp) || !validAltitude(altitude)) {
            return false;
        } 

        auto it = balloons_.find(balloonName); // it has BalloonState

        if (it != balloons_.end() && it->second.airborne && it->second.currentAltitude == altitude) {
            return false;
        }

        advanceRecovery(timestamp);

        BalloonState& balloon = balloons_[balloonName];
        balloon.airborne = true;
        balloon.currentAltitude = altitude;

        resetFlightStability(balloon, timestamp);
        commitTimestamp(timestamp);
        
        return true;
    }

    bool balloonDescended(double timestamp,
                          const std::string& balloonName) {
        // TODO 6: only land a balloon that exists and is airborne.
        // Advance time only after checking every failure case.
        
        if (!validTimestamp(timestamp)) {return false;} 

        if (balloons_.find(balloonName) == balloons_.end()) {
            return false; 
        }

        BalloonState& balloon = balloons_[balloonName];

        if(!balloon.airborne) {return false;}

        advanceRecovery(timestamp);

        balloon.airborne = false;
        balloon.currentAltitude = 0.0;
        balloon.stable = true;
        balloon.safeSince.reset();

        commitTimestamp(timestamp);
        return true;
    }

    // Sets or overwrites the wind anchor at the specified altitude.
    // The operation validates all arguments before changing any state.

    // On success, it advances recovery to the given timestamp, updates the
    // wind field, reevaluates every airborne balloon, commits the timestamp,
    // and returns true. A failed operation leaves the state unchanged.
    bool setWindSpeed(double timestamp,
                      double altitude,
                      double windSpeed) {
        // TODO 7: advance time -> overwrite the anchor
        // -> reevaluate every airborne balloon -> timestamp commit
        if (!validAltitude(altitude) || !validTimestamp(timestamp) 
            || !validWindSpeed(windSpeed)) {
                return false;
        }

        advanceRecovery(timestamp);
        windAnchors_[altitude] = windSpeed;
        
        for(auto& [name, balloon] : balloons_) {
            if(balloon.airborne) {
                reevaluateBalloon(balloon, timestamp);
            }
        }

        commitTimestamp(timestamp);
        
        return true;
    }

    // Advances the system to the given timestamp and applies any completed recovery periods.

    // Finds the highest altitude among all airborne, stable competitor balloons.

    // Returns the sorted names of airborne, stable balloons belonging to myTeam_
    // whose altitude is at least that competitor altitude.

    // Returns an empty vector if the timestamp is invalid or there are no stable
    // competitor balloons.
    std::vector<std::string> inspectBalloons(double timestamp) {
        std::vector<std::string> answer = {};

        if(!validTimestamp(timestamp)) return;

        advanceRecovery(timestamp);

        double maxAltitude = INT_MIN;
        bool hasStableCompetitor = false; 

        for(auto& [name, balloon] : balloons_) {
            //if (balloon.airborne == true && balloon.stable == true) {
              //  if (balloon.currentAltitude >= maxAltitude) {
                //    maxAltitude = balloon.currentAltitude;
                //}
            //}
            if(!myTeam_.contains(name) && balloon.airborne && balloon.stable) {
                hasStableCompetitor = true;
                maxAltitude = std::max(maxAltitude, balloon.currentAltitude);
            }
        }

        if (hasStableCompetitor) {
            for(auto& [name, balloon] : balloons_) {
                if(myTeam_.contains(name) && balloon.airborne && balloon.stable && balloon.currentAltitude >= maxAltitude) {
                    answer.push_back(name);
                }
            }

            std::sort(answer.begin(), answer.end());
        }

        commitTimestamp(timestamp);
        return answer;
    }

private:
    static constexpr double kWindThreshold = 15.0;
    static constexpr double kRecoverySeconds = 300.0;
    static constexpr double kMaxAltitude = static_cast<double>(1u << 15);
    static constexpr double kMaxWindSpeed = static_cast<double>(1u << 5);

    struct BalloonState {
        bool airborne = false;
        double currentAltitude = 0.0;
        bool stable = true;
        std::optional<double> safeSince;
    };

    std::unordered_set<std::string> myTeam_;
    std::unordered_map<std::string, BalloonState> balloons_; // 
    std::unordered_map<double, double> windAnchors_; // wind strength per altitude <altitude, speed> -> stores the speed at that altitude
    std::optional<double> lastTimestamp_; // if empty, !lastTimestamp_ == true. So use !lastTimestamp_ to allow any value when nothing has been set yet.

    // Returns true if timestamp is finite, non-negative, and not earlier
    // than the timestamp of the most recent successful operation.
    // Equal timestamps are allowed. This function must not modify state.
    bool validTimestamp(double timestamp) const {
        // TODO 1: finite, non-negative, nondecreasing.
        return timestamp >= 0 && std::isfinite(timestamp) && (!lastTimestamp_ || timestamp >= *lastTimestamp_);
    }

    static bool validAltitude(double altitude) {
        return std::isfinite(altitude) && altitude > 0.0 && altitude < kMaxAltitude;
    }

    static bool validWindSpeed(double windSpeed) {
        return std::isfinite(windSpeed) && windSpeed >= 0.0 && windSpeed < kMaxWindSpeed;
    }

    // Returns the total wind speed at the given altitude.
    // Each wind anchor contributes according to: speed / (1 + ((altitude - anchorAltitude) / 100)^2).
    // The contributions from all anchors are summed.
    // This function does not modify any state.

    // std::unordered_map<double, double> windAnchors_; 
    // altitude: the altitude at which to compute the wind speed.
    double windAt(double altitude) const {
        // TODO 2: sum every anchor's contribution using the formula.
        double windSpeedSum = 0.0;

        // Do we have to iterate over all of them to find it?
        for(auto& [currentAltitude, speed] : windAnchors_) {
            double diff = (altitude - currentAltitude) / 100.0;
            windSpeedSum += speed / (1 + (diff * diff));
        }

        return windSpeedSum;
    }

    bool isSafeAt(double altitude) const {
        return windAt(altitude) <= kWindThreshold;
    }

    // Marks airborne unstable balloons as stable once they have remained in safe conditions for at least 300 seconds.
    // Ground balloons, stable balloons, and balloons without an active recovery timer are ignored.
    // This function does not update lastTimestamp_.
    void advanceRecovery(double timestamp) {
        // TODO 3: mark airborne balloons that finished recovery as stable.
        for(auto& [name, balloon] : balloons_) {
            if (!balloon.airborne || balloon.stable ||!balloon.safeSince) {
                continue;
            }

            if(timestamp - *balloon.safeSince >= kRecoverySeconds) {
                balloon.stable = true;
                balloon.safeSince.reset();
            }
        }
    }

    void reevaluateBalloon(BalloonState& balloon, double timestamp) {
        // TODO 4-A: reevaluate the existing state after the wind field changes.
        
        if (!balloon.airborne) {return;} 

        if (isSafeAt(balloon.currentAltitude)) {
            if (!balloon.stable && !balloon.safeSince) {
                balloon.safeSince = timestamp;
            }
        } else {
            balloon.stable = false; 
            balloon.safeSince.reset();
        }
    }

    void resetFlightStability(BalloonState& balloon, double timestamp) {
        // TODO 4-B: right after an ascent/altitude change, reset to stable + wind check.
        /*

        */
        // Did the balloon ascend / change altitude?

        if (!balloon.airborne) {return;}

        balloon.stable = true;
        balloon.safeSince.reset(); 

        if (isSafeAt(balloon.currentAltitude)) {
            balloon.stable = false; 
        }
    }

    void commitTimestamp(double timestamp) {
        lastTimestamp_ = timestamp;
    }
};



/*
======================= Test =========================
*/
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
