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
        // - coreIds가 유효한지 검증한다.
        // - 각 core를 ambientTemperature에서 RUNNING으로 생성한다.
        // - 중복 ID를 처리할 정책을 결정한다.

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
        // 1. timestamp/coreId/watts를 먼저 검증한다.
        // 2. advanceTo(timestamp)를 호출한다.
        // 3. requestedLoad를 갱신한다.
        // 4. shutdown core의 restart 조건을 확인한다.
        // 5. 실패한 요청은 어떤 상태도 변경하지 않도록 한다.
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
        // 1. timestamp를 검증한다.
        // 2. advanceTo(timestamp)를 호출한다.
        // 3. changedSinceLastTick_을 정렬하여 반환한다.
        // 4. 반환 후 changed set을 비운다.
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
        // TODO 4: finite이고 currentTime_보다 작지 않은지 확인한다.
        return std::isfinite(timestamp) && timestamp + kEpsilon >= currentTime_;
    }

    bool validLoad(double watts) const {
        // TODO 5: 문제의 load 범위 정책을 반영한다.
        return std::isfinite(watts) &&
               watts >= 0.0 &&
               watts <= maxLoad_;
    }
    // 중복검사
    bool validCoreId(const CoreId& coreId) const {
        return cores_.find(coreId) != cores_.end();
    }

    double passiveCoolingPerCore() const {
        // TODO 6: passive cooling을 어떤 core 집합에 분배할지 결정한다.
        // 현재 문제 가정은 전체 core 수로 균등 분배하는 것이다.
        if (cores_.empty()) return 0.0;
        return passiveCooling_ / static_cast<double>(cores_.size());
    }

    // core 의 온도가 초당 몇 도씩 변하는가를 보여준다. 
    double temperatureRate(const Core& core) const {
        // TODO 7:
        // RUNNING core와 SHUTDOWN core의 온도 변화율을 분리한다.
        if (core.status == Status::Shutdown) {
            return -passiveCoolingPerCore();
        }

        return core.requestedLoad - activeCoolingPerCore_ - passiveCoolingPerCore();
    }

    // Calculate the reaching time on shutdown threshold. 
    std::optional<double> timeToShutdown(const Core& core) const {
        // TODO 8:
        // 현재 변화율로 shutdown threshold에 도달하는 시간을 계산한다.
        // 이미 shutdown이거나 rate <= 0이면 optional empty를 반환한다.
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
        // TODO 9: 이 문제의 핵심 함수.
        // targetTime까지 다음 event 중 가장 빠른 지점으로 이동한다.
        // - targetTime
        // - running core가 shutdown threshold에 도달하는 시간
        //
        // 각 구간마다:
        // 1. 모든 core의 온도를 deltaTime만큼 갱신한다.
        // 2. ambientTemperature 아래로 내려가지 않게 clamp한다.
        // 3. 같은 event time에 threshold에 도달한 core를 모두 shutdown한다.
        // 4. changedSinceLastTick_에 ID를 기록한다.
        // 5. currentTime_을 갱신하고 남은 시간을 계속 처리한다.
        //
        // 시간 경계에서 무한 루프가 생기지 않도록 epsilon과 progress를 점검한다.
        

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
        // temperature <= restartThreshold_이면 RUNNING으로 전환한다.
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

