#include <string>
#include <utility>
#include <vector>
#include <unordered_map>
#include <cmath> 
#include <unordered_set>

class Subscriber {
public:

    using Client = int;
    using Truck = int;

    struct TruckPosition {
        double x;
        double y;
    };

    struct TruckPositionDelta {
        int truckId;
        double deltaX;
        double deltaY;
    };

    explicit Subscriber(const std::vector<TruckPosition>& initialPositions)
        : TruckPositions(initialPositions) {}

    // return type is struct. 
    TruckPosition subscribeToTruck(int clientId, int truckId) {
        if(!isClientIdValid(clientId)) return {};
        if(!isTruckIdValid(truckId)) return {};

        subscriberByTruck[truckId].insert(clientId);
        pendingUpdatesByClient.try_emplace(clientId);

        return TruckPositions[truckId];
        
        
    }

    /*
        - Apply the movement to the truck's current absolute position.
        - If the truck was initially at `(x, y)`, a movement `(deltaX, deltaY)` changes it to:

        ```text
        (x + deltaX, y + deltaY))
        ```

        std::vector<TruckPosition> TruckPositions;
        std::unordered_map<Truck, std::unordered_set<Client>> subscriberByTruck;
        std::unordered_map<Client, std::vector<TruckPositionDelta>> pendingUpdatesByClient;
    */
    void processUpdate(int truckId, double deltaX, double deltaY) {
        auto it = subscriberByTruck.find(truckId);
        
        if (it == subscriberByTruck.end()) return;

        for(int clientId : it->second) {
            pendingUpdatesByClient[clientId].push_back(
                TruckPositionDelta{truckId, deltaX, deltaY}
            );
        }
    }

    /*
      - Return all pending updates for that client across all trucks to which it is subscribed.
      - Return them in the original order in which `processUpdate` received them.
      - Each returned update contains the truck ID and its `(deltaX, deltaY)`.
      - Clear only the updates returned for this client.
      - A second request without a new relevant server update returns an empty list.
      - Asking for updates must not change any truck's absolute position.
    */
    std::vector<TruckPositionDelta> getUpdates(int clientId) {
        auto it = pendingUpdatesByClient.find(clientId);

        if(it == pendingUpdatesByClient.end()) return {};

        auto result = std::move(it->second); // need to be removed from the vector
        it->second.clear();

        return result;
    }

private:

    std::vector<TruckPosition> TruckPositions;
    std::unordered_map<Truck, std::unordered_set<Client>> subscriberByTruck;
    std::unordered_map<Client, std::vector<TruckPositionDelta>> pendingUpdatesByClient;


    bool isClientIdValid(int clientId) const { 
        return clientId >= 0;
    }

    bool isTruckIdValid(int truckId) const {
        return truckId >= 0 &&
               static_cast<std::size_t>(truckId) < TruckPositions.size();
    }


};
