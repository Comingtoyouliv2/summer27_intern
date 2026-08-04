// Event-Driven CPU Overheat Controller — tests only
//
// This file contains no implementation.
// Implement an interface like the one below, then compile this file together with your solution.
//
// using Controller = OverheatPreventionController;
// Controller({
//     "A", "B"             // core IDs
// }, 20.0,                 // total passive cooling P
//    10.0,                 // active cooling per running core A
//    25.0,                 // ambient temperature
//    100.0,                // shutdown threshold
//    60.0,                 // restart threshold
//    200.0);               // max load
//
// bool setCoreLoad(double timestamp, std::string coreId, double watts);
// std::vector<std::string> tick(double timestamp);
//
// If you designed different method names or a different constructor shape, just adjust the call sites below to match.

#include "cpu_overheat_controller.hpp"

#include <iostream>
#include <string>
#include <vector>


class {};


class {};

namespace {

using Controller = OverheatPreventionController;

Controller makeController() {
    return Controller({"A", "B"},
                      20.0,   // passive cooling P
                      10.0,   // active cooling A
                      25.0,   // ambient temperature
                      100.0,  // shutdown threshold
                      60.0,   // restart threshold
                      200.0); // max load
}

int failures = 0;

void expectTrue(bool actual, const std::string& name) {
    if (actual) {
        std::cout << "[PASS] " << name << '\n';
    } else {
        std::cout << "[FAIL] " << name << " (expected true)\n";
        ++failures;
    }
}

void expectFalse(bool actual, const std::string& name) {
    if (!actual) {
        std::cout << "[PASS] " << name << '\n';
    } else {
        std::cout << "[FAIL] " << name << " (expected false)\n";
        ++failures;
    }
}

void expectChanged(const std::vector<std::string>& actual,
                   const std::vector<std::string>& expected,
                   const std::string& name) {
    if (actual == expected) {
        std::cout << "[PASS] " << name << '\n';
        return;
    }

    std::cout << "[FAIL] " << name << "\n  expected:";
    for (const auto& id : expected) std::cout << ' ' << id;
    std::cout << "\n  actual:  ";
    for (const auto& id : actual) std::cout << ' ' << id;
    std::cout << '\n';
    ++failures;
}

// In a steady state there must be no status transition.
void testInitialAndStableCore() {
    auto controller = makeController();

    expectChanged(controller.tick(0.0), {},
                  "initial/tick-at-zero-has-no-change");

    // load 20, passivePerCore 10, active 10 => dT/dt = 0
    expectTrue(controller.setCoreLoad(0.0, "A", 20.0),
               "stable/set-zero-rate-load");
    expectChanged(controller.tick(1000.0), {},
                  "stable/zero-net-heat-never-shuts-down");
}

// A has dT/dt = 120 - 10 - 10 = 100.
// It goes from 25 to 100 degrees in 0.75 seconds, so it shuts down within tick(1).
void testSingleShutdownAtCrossing() {
    auto controller = makeController();

    expectTrue(controller.setCoreLoad(0.0, "A", 120.0),
               "single/set-high-load");
    expectChanged(controller.tick(0.74), {},
                  "single/before-threshold");
    expectChanged(controller.tick(1.0), {"A"},
                  "single/shutdown-detected");
    expectChanged(controller.tick(2.0), {},
                  "single/already-shutdown-not-repeated");
}

// With the same rate, both cores must shut down at the same event boundary.
void testSimultaneousShutdownAndSortedOutput() {
    auto controller = makeController();

    expectTrue(controller.setCoreLoad(0.0, "B", 120.0),
               "simultaneous/set-B");
    expectTrue(controller.setCoreLoad(0.0, "A", 120.0),
               "simultaneous/set-A");

    expectChanged(controller.tick(1.0), {"A", "B"},
                  "simultaneous/all-crossings-and-sorted");
    expectChanged(controller.tick(2.0), {},
                  "simultaneous/no-duplicate-status-change");
}

// A shuts down at 100 degrees at t=0.75.
// While shut down it cools at the passive rate of 10 degrees/second, so it hits exactly 60 degrees at t=4.75.
// A restart happens only at the moment setCoreLoad is called.
void testCoolingAndRestartBoundary() {
    auto controller = makeController();

    expectTrue(controller.setCoreLoad(0.0, "A", 120.0),
               "restart/set-high-load");
    expectChanged(controller.tick(1.0), {"A"},
                  "restart/shutdown");

    expectTrue(controller.setCoreLoad(1.0, "A", 20.0),
               "restart/store-requested-load-while-hot");
    expectChanged(controller.tick(4.0), {},
                  "restart/still-too-hot");

    // At t=4.75 the temperature reaches restartThreshold 60 exactly.
    expectChanged(controller.tick(4.75), {},
                  "restart/reaches-restart-temperature");

    // positive load + temperature <= restartThreshold => immediate restart.
    expectTrue(controller.setCoreLoad(4.75, "A", 20.0),
               "restart/request-at-boundary");
    expectChanged(controller.tick(4.75), {"A"},
                  "restart/running-transition-reported");
}

// At a temperature slightly above restartThreshold, the load is only stored and no restart happens.
void testRestartBlockedAboveThreshold() {
    auto controller = makeController();

    expectTrue(controller.setCoreLoad(0.0, "A", 120.0),
               "blocked/set-high-load");
    expectChanged(controller.tick(1.0), {"A"},
                  "blocked/shutdown");

    // At t=4.0, A's temperature is 67.5, which is above 60.
    expectTrue(controller.setCoreLoad(4.0, "A", 30.0),
               "blocked/accept-load-but-stay-shutdown");
    expectChanged(controller.tick(4.0), {},
                  "blocked/no-premature-restart");
}

// setCoreLoad overwrites at the same timestamp instead of waiting for the next tick.
// The last request, 0, takes effect, so the core must not overheat.
void testSameTimestampOverwrite() {
    auto controller = makeController();

    expectTrue(controller.setCoreLoad(0.0, "A", 120.0),
               "overwrite/first-load");
    expectTrue(controller.setCoreLoad(0.0, "A", 0.0),
               "overwrite/second-load");
    expectChanged(controller.tick(1.0), {},
                  "overwrite/last-request-wins");
}

// A failed request must not contaminate the timestamp or the state.
void testInvalidRequestsPreserveState() {
    auto controller = makeController();

    expectFalse(controller.setCoreLoad(0.0, "unknown", 10.0),
                "invalid/unknown-core");
    expectFalse(controller.setCoreLoad(0.0, "A", -1.0),
                "invalid/negative-load");
    expectFalse(controller.setCoreLoad(0.0, "A", 201.0),
                "invalid/over-max-load");
    expectFalse(controller.setCoreLoad(0.0, "A", 0.0 / 0.0),
                "invalid/nan-load");

    // The invalid calls did not advance time, so a request at t=0 is still valid.
    expectTrue(controller.setCoreLoad(0.0, "A", 120.0),
               "invalid/state-preserved-after-failures");
    expectChanged(controller.tick(1.0), {"A"},
                  "invalid/thermal-state-still-correct");

    // A backward timestamp must fail, and a later valid timestamp must still be processed.
    expectFalse(controller.setCoreLoad(0.5, "A", 20.0),
                "invalid/backward-time");
    expectTrue(controller.setCoreLoad(1.0, "A", 20.0),
               "invalid/later-time-still-accepted");
}

// Even if the same core is added to the changed set several times, it must appear only once in the result.
void testChangedSetDeduplication() {
    auto controller = makeController();

    expectTrue(controller.setCoreLoad(0.0, "A", 120.0),
               "dedup/set-A");
    expectTrue(controller.setCoreLoad(0.0, "B", 120.0),
               "dedup/set-B");
    expectChanged(controller.tick(1.0), {"A", "B"},
                  "dedup/first-report");

    // After cooling enough that A can restart at the same timestamp,
    // the restart transition must appear exactly once in the next tick's result.
    expectChanged(controller.tick(40.75), {},
                  "dedup/cool-down");
    expectTrue(controller.setCoreLoad(40.75, "A", 10.0),
               "dedup/restart-A");
    expectChanged(controller.tick(40.75), {"A"},
                  "dedup/one-ID-only");
    expectChanged(controller.tick(41.0), {},
                  "dedup/cleared-after-report");
}

}  // namespace

int main() {
    testInitialAndStableCore();
    testSingleShutdownAtCrossing();
    testSimultaneousShutdownAndSortedOutput();
    testCoolingAndRestartBoundary();
    testRestartBlockedAboveThreshold();
    testSameTimestampOverwrite();
    testInvalidRequestsPreserveState();
    testChangedSetDeduplication();

    if (failures == 0) {
        std::cout << "\nAll CPU controller tests passed.\n";
        return 0;
    }

    std::cout << "\n" << failures << " test(s) failed.\n";
    return 1;
}

