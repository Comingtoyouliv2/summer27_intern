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
        // 1. timestamp/coreId/watts를 먼저 검증한다.
        // 2. advanceTo(timestamp)를 호출한다.
        // 3. requestedLoad를 갱신한다.
        // 4. shutdown core의 restart 조건을 확인한다.
        // 5. 실패한 요청은 어떤 상태도 변경하지 않도록 한다.
        (void)timestamp;
        (void)coreId;
        (void)watts;
        return false;
    }

    std::vector<CoreId> tick(double timestamp) {
        // TODO 3:
        // 1. timestamp를 검증한다.
        // 2. advanceTo(timestamp)를 호출한다.
        // 3. changedSinceLastTick_을 정렬하여 반환한다.
        // 4. 반환 후 changed set을 비운다.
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
        // finite이고 currentTime_보다 작지 않은지 확인한다.
        return std::isfinite(timestamp) &&
               timestamp + kEpsilon >= currentTime_;
    }

    bool validLoad(double watts) const {
        // TODO 5: 문제의 load 범위 정책을 반영한다.
        return std::isfinite(watts) &&
               watts >= 0.0 &&
               watts <= maxLoad_;
    }

    bool validCoreId(const CoreId& coreId) const {
        return cores_.find(coreId) != cores_.end();
    }

    double passiveCoolingPerCore() const {
        // TODO 6: passive cooling을 어떤 core 집합에 분배할지 결정한다.
        // 현재 문제 가정은 전체 core 수로 균등 분배하는 것이다.
        if (cores_.empty()) return 0.0;
        return passiveCooling_ / static_cast<double>(cores_.size());
    }

    double temperatureRate(const Core& core) const {
        // TODO 7:
        // RUNNING core와 SHUTDOWN core의 온도 변화율을 분리한다.
        if (core.status == Status::Shutdown) {
            return -passiveCoolingPerCore();
        }

        return core.requestedLoad
             - activeCoolingPerCore_
             - passiveCoolingPerCore();
    }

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

    void advanceTo(double targetTime) {
        // TODO 9: 이 문제의 핵심 함수.
        //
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
        (void)targetTime;
    }

    void applyRestartIfEligible(Core& core) {
        // TODO 10:
        // SHUTDOWN && requestedLoad > 0 &&
        // temperature <= restartThreshold_이면 RUNNING으로 전환한다.
        (void)core;
    }

    void markChanged(const CoreId& coreId) {
        changedSinceLastTick_.insert(coreId);
    }
};

