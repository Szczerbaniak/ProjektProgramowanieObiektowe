#include <memory>
#include <vector>
#include <string>

class Room; 

class RoomPredicate {
public:
    virtual ~RoomPredicate() = default;
    
    // The pure virtual call operator makes any child class a predicate
    virtual bool operator()(const Room& room) const = 0;
};

class MaxPricePredicate : public RoomPredicate {
    private:
        double maxPrice;
    public:
        MaxPricePredicate(double price) : maxPrice(price) {}
        bool operator()(const Room& room) const override {
            // Use Room's actual rent price for comparison
            return room.getActualRentPrice() <= maxPrice;
        }
};