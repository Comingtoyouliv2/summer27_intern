#include <algorithm>
#include <cmath>
#include <limits>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class OverheatPreventionController {
public:
    enum class Status {
        Running,
        Shutdown,
    };

    using CoreId = std::string; 

    OverheatPreventionController(
        const std::vector<CoreId>& coreIds,
        double passiveCooling,
        double activeCoolingPerCore,
        double ambientTemperature,
        double shutdownThreshold,
        double restartThreshold,
        double maxLoad)
        : passiveCooling_(passiveCooling),
          activeCoolingPerCore_(activeCoolingPerCore),
          ambientTemperature_(ambientTemperature),
          shutdownThreshold_(shutdownThreshold),
          restartThreshold_(restartThreshold),
          maxLoad_(maxLoad),
          currentTime_(0.0) {
        // TODO 1:
        // - Validate that coreIds is valid.
        // - Create each core at ambientTemperature in the RUNNING state.
        // - Decide the policy for handling duplicate IDs.

        /*
        bool validCoreId(const CoreId& coreId) const {
            return cores_.find(coreId) != cores_.end();
        }
        const std::vector<CoreIds>& coreIds
        */

        for (const CoreId& id : coreIds) {
            if (validCoreId(id)) continue; // if not empty not doing sth 
            if (cores_.find(id) != cores_.end()) {
                throw new std::invalid_argument("Duplicated ID found"); 
            }
            cores_.emplace(id, Core{}); // std::unordered_map<CoreId, Core> cores_;
            cores_[id].temperature = ambientTemperature;
            cores_[id].status = Status::Running;
        }

    }

    bool setCoreLoad(double timestamp,
                     const CoreId& coreId,
                     double watts) {
        // TODO 2:
        // 1. Validate timestamp/coreId/watts first.
        // 2. Call advanceTo(timestamp).
        // 3. Update requestedLoad.
        // 4. Check the restart condition for shutdown cores.
        // 5. Make sure a failed request changes no state at all.
        (void)timestamp;
        (void)coreId;
        (void)watts;
        return false;
    }

    std::vector<CoreId> tick(double timestamp) {
        // TODO 3:
        // 1. Validate the timestamp.
        // 2. Call advanceTo(timestamp).
        // 3. Return changedSinceLastTick_ in sorted order.
        // 4. Clear the changed set after returning.
        (void)timestamp;
        return {};
    }

private:
    struct Core {
        double requestedLoad = 0.0;
        double temperature = 0.0;
        Status status = Status::Running;
    };

    std::unordered_map<CoreId, Core> cores_;
    std::unordered_set<CoreId> changedSinceLastTick_;

    double passiveCooling_;
    double activeCoolingPerCore_;
    double ambientTemperature_;
    double shutdownThreshold_;
    double restartThreshold_;
    double maxLoad_;
    double currentTime_;

    static constexpr double kEpsilon = 1e-9;

    bool validTimestamp(double timestamp) const {
        // TODO 4:
        // Check that it is finite and not earlier than currentTime_.
        return std::isfinite(timestamp) &&
               timestamp + kEpsilon >= currentTime_;
    }

    bool validLoad(double watts) const {
        // TODO 5: reflect the problem's load-range policy.
        return std::isfinite(watts) &&
               watts >= 0.0 &&
               watts <= maxLoad_;
    }

    bool validCoreId(const CoreId& coreId) const {
        return cores_.find(coreId) != cores_.end();
    }

    double passiveCoolingPerCore() const {
        // TODO 6: decide which set of cores passive cooling is distributed over.
        // The current assumption is an even split across the total core count.
        if (cores_.empty()) return 0.0;
        return passiveCooling_ / static_cast<double>(cores_.size());
    }

    double temperatureRate(const Core& core) const {
        // TODO 7:
        // Separate the temperature rate for RUNNING cores and SHUTDOWN cores.
        if (core.status == Status::Shutdown) {
            return -passiveCoolingPerCore();
        }

        return core.requestedLoad
             - activeCoolingPerCore_
             - passiveCoolingPerCore();
    }

    std::optional<double> timeToShutdown(const Core& core) const {
        // TODO 8:
        // Compute the time to reach the shutdown threshold at the current rate.
        // Return an empty optional if already shut down or if rate <= 0.
        if (core.status == Status::Shutdown) return std::nullopt;

        const double rate = temperatureRate(core);
        if (rate <= 0.0) return std::nullopt;

        const double remaining = shutdownThreshold_ - core.temperature;
        if (remaining <= kEpsilon) return 0.0;

        return remaining / rate;
    }

    void advanceTo(double targetTime) {
        // TODO 9: the core function of this problem.
        //
        // Step to the earliest of the following events, up to targetTime:
        // - targetTime
        // - the time a running core reaches the shutdown threshold
        //
        // For each interval:
        // 1. Update every core's temperature by deltaTime.
        // 2. Clamp so it never drops below ambientTemperature.
        // 3. Shut down every core that reached the threshold at the same event time.
        // 4. Record the IDs in changedSinceLastTick_.
        // 5. Update currentTime_ and keep processing the remaining time.
        //
        // Check epsilon and forward progress so time boundaries can't cause an infinite loop.
        (void)targetTime;
    }

    void applyRestartIfEligible(Core& core) {
        // TODO 10:
        // SHUTDOWN && requestedLoad > 0 &&
        // Switch back to RUNNING when temperature <= restartThreshold_.
        (void)core;
    }

    void markChanged(const CoreId& coreId) {
        changedSinceLastTick_.insert(coreId);
    }
};

