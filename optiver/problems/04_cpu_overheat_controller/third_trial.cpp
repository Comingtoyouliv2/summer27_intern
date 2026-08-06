/*
Design an OverheatPreventionController that simulates multiple processor cores without physical sensors. 

Each core has a power load and temperature. 
Cooling combines one passive capacity shared across the processor with an active capacity assigned per running core.


Explain the state model, time advancement, event ordering, shutdown/restart behavior, and tests. 
Do not guess a particular heat equation or threshold; 
identify those as requirements that must be clarified.

*** Asking about the perspective between per-core state & controller-wide state 

Constraints & Assumptions
1. Timestamps are monotonic but may have gaps of arbitrary length.
2. Load changes are processed lazily through time advancement rather than a background thread.
3. A core can be running or shut down, and its temperature and requested load must be tracked.
4. The result of tick must have deterministic ordering.
5. All state changes at one timestamp must be handled atomically from the caller's perspective.
*/

#include <unordered_map>
#include <string>
#include <unordered_set>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <limits>

class OverheatPreventionController {
public:
    enum class Status {
        Running,
        Shutdown,
    };

    using coreId = std::string; 

    // initialization with cooling capacities and stable core IDs;
    OverheatPreventionController(const std::vector<coreId>& coreIds, 
        double coolingCapcity, 
        double currentTime,
        double maxLoad) : 
        coolingCapacity_{coolingCapcity}, 
        currentTime_{currentTime},
        maxLoad_{maxLoad}
    {

    }

    /*
        which schedules or applies a load change and may restart a shut-down core
    */
    void set_core_load(double timestamp, coreId core_id, double watts) {
        
    }

    /*
        tick(timestamp), which advances the simulation and 
        returns the IDs of cores whose externally 
        visible state changed since the previous tick.
    */
    void tick(double timestamp) {

    }


    // One centralized advance_to(timestamp) path used by both public operations.
    void advance_to(double timestamp) {

    }


    

private: 
    struct Core {
        double powerLoad;
        double temperature;
        Status status = Status::Running;
    };

    double coolingCapacity_;
    double stableCoreIds_;
    double currentTime_;
    double maxLoad_;

    std::unordered_map<coreId,Core> cores_; 
    // The result of tick must have deterministic ordering.
    

    bool validTime(double timestamp) {
        return std::isfinite(timestamp) && timestamp >= currentTime_;
    }

    bool validPower(double watt) {
        return std::isfinite(watt) && (watt >= 0.0 && watt <= maxLoad_);
    }

    // check whether the map has id
    bool validCoreId(const coreId& id) {
        return cores_.find(id) != cores_.end(); 
    }

};