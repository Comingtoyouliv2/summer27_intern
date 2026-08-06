#include <algorithm>
#include <cmath>
#include <limits>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <stdexcept>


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
            // if not is in the core map, then initiate
            if (!validCoreId(id)) {
                cores_.emplace(id, Core{}); // std::unordered_map<CoreId, Core> cores_;
                cores_[id].temperature = ambientTemperature;
                cores_[id].status = Status::Running;
            } else {
                // if core is already in the map, then throw invalid 
                throw std::invalid_argument("Duplicated ID has been found");
            }
        }
    }

    /// Advances the controller to @p timestamp, then changes the given core's
    /// requested load to @p watts.
    ///
    /// Time advancement and the load change happen strictly in that order: the
    /// thermal evolution over [currentTime_, timestamp) is computed using the
    /// *previous* load, and the new load only takes effect at timestamp. Any
    /// core that reaches the shutdown threshold during that interval is shut
    /// down here and recorded in the changed set.
    ///
    /// @param timestamp  Must be finite and >= the timestamp of the last
    ///                   successful request. Gaps between calls may be
    ///                   arbitrarily large, but timestamps never go backward.
    /// @param coreId     Must be an ID registered in the constructor.
    /// @param watts      Must be finite and within [0, maxLoad]. 0 is a valid
    ///                   load, not a failure. Re-setting the same load is an
    ///                   allowed no-op.
    ///
    /// @return true if the request was applied, false if validation failed.
    ///
    /// @note On failure (false), currentTime_, every core's temperature/load/
    ///       status, and the changed set are all left exactly as they were.
    ///       Validation must complete before time is advanced.
    ///
    /// Restart rule — if the core is currently SHUTDOWN, it transitions to
    /// RUNNING immediately (with active cooling applying from that instant)
    /// and is recorded in the changed set, provided all of the following hold:
    ///   1. current status is SHUTDOWN
    ///   2. watts > 0
    ///   3. the temperature just before applying this request is <= restartThreshold
    /// If any condition fails (watts == 0, or temperature above
    /// restartThreshold), the request still succeeds but only stores the load;
    /// the core stays SHUTDOWN. It will never restart on its own via tick —
    /// only a later setCoreLoad call can trigger a restart.
    ///
    /// When multiple requests share the same timestamp, they are processed in
    /// call order. A shutdown triggered by an earlier request is visible to a
    /// later request's restart-eligibility check.
    bool setCoreLoad(double timestamp,
                     const CoreId& coreId,
                     double watts) {
        // TODO 2:
        // 1. Validate timestamp/coreId/watts first.
        // 2. Call advanceTo(timestamp).
        // 3. Update requestedLoad.
        // 4. Check the restart condition for shutdown cores.
        // 5. Make sure a failed request changes no state at all.
        if (!validTimestamp(timestamp) || !validCoreId(coreId) || !validLoad(watts)) {
            return false;
        }

        advanceTo(timestamp);
        // std::unordered_map<CoreId, Core> cores_;
        cores_[coreId].requestedLoad = watts;
        applyRestartIfEligible(cores_[coreId], coreId);

        return true;
    }

    /*
        std::unordered_map<CoreId, Core> cores_;
        std::unordered_set<CoreId> changedSinceLastTick_;
    */
    std::vector<CoreId> tick(double timestamp) {
        // TODO 3:
        // 1. Validate the timestamp.
        // 2. Call advanceTo(timestamp).
        // 3. Return changedSinceLastTick_ in sorted order.
        // 4. Clear the changed set after returning.
        if(!validTimestamp(timestamp)) return {};
        advanceTo(timestamp);

        std::vector<CoreId> result(changedSinceLastTick_.begin(), changedSinceLastTick_.end());
        std::sort(result.begin(), result.end());
        
        changedSinceLastTick_.clear();

        return result;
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
        // TODO 4: check that it is finite and not earlier than currentTime_.
        return std::isfinite(timestamp) && timestamp + kEpsilon >= currentTime_;
    }

    bool validLoad(double watts) const {
        // TODO 5: reflect the problem's load-range policy.
        return std::isfinite(watts) &&
               watts >= 0.0 &&
               watts <= maxLoad_;
    }
    // duplicate check
    bool validCoreId(const CoreId& coreId) const {
        return cores_.find(coreId) != cores_.end();
    }

    double passiveCoolingPerCore() const {
        // TODO 6: decide which set of cores passive cooling is distributed over.
        // The current assumption is an even split across the total core count.
        if (cores_.empty()) return 0.0;
        return passiveCooling_ / static_cast<double>(cores_.size());
    }

    // Gives how many degrees per second a core's temperature changes.
    double temperatureRate(const Core& core) const {
        // TODO 7:
        // Separate the temperature rate for RUNNING cores and SHUTDOWN cores.
        if (core.status == Status::Shutdown) {
            return -passiveCoolingPerCore();
        }

        return core.requestedLoad - activeCoolingPerCore_ - passiveCoolingPerCore();
    }

    // Calculate the reaching time on shutdown threshold. 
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

    // No timer/background stage. This proceed time when setCoreLoad & tick function called.
    //     std::unordered_map<CoreId, Core> cores_;
    //     std::unordered_set<CoreId> changedSinceLastTick_;  
    void advanceTo(double targetTime) {
        // TODO 9: the core function of this problem.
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
        

        while (currentTime_ + kEpsilon < targetTime) {
            double nextEvent = targetTime;
            for(const auto& [coreID, core] : cores_) {
                std::optional<double> t = timeToShutdown(core);
                if (t) {
                    nextEvent = std::min(nextEvent, currentTime_ + *t);
                }
            }
            double dt = nextEvent - currentTime_;

            for(auto& [coreId, core] : cores_) {
                core.temperature += temperatureRate(core) * dt;
                if(core.temperature < ambientTemperature_) {
                    core.temperature = ambientTemperature_;
                }
            }

            for(auto& [coreId, core] : cores_) {
                if (core.status == Status::Running && 
                        core.temperature + kEpsilon >= shutdownThreshold_) {
                
                core.status = Status::Shutdown;
                changedSinceLastTick_.emplace(coreId);
            }
            
        }
    }

    void applyRestartIfEligible(Core& core, const CoreId& coreId) {
        // TODO 10:
        // SHUTDOWN && requestedLoad > 0 &&
        // Switch back to RUNNING when temperature <= restartThreshold_.
        if (core.status == Status::Shutdown && core.requestedLoad > 0 
                && core.temperature <= restartThreshold_) {
            core.status = Status::Running;
            markChanged(coreId);
        } 
    }

    void markChanged(const CoreId& coreId) {
        changedSinceLastTick_.insert(coreId);
    }
};

