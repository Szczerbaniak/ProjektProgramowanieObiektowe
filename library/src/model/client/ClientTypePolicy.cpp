#include "model/client/ClientTypePolicy.h"
#include "model/client/Normal.h"
#include "model/client/Bronze.h"
#include "model/client/Silver.h"
#include "model/client/Gold.h"
#include "model/client/Platinum.h"

std::shared_ptr<ClientType> ClientTypePolicy::calculateType(int rentCount) {
    if (rentCount <= 5) {
        return std::make_shared<Normal>();
    } else if (rentCount <= 10) {
        return std::make_shared<Bronze>();
    } else if (rentCount <= 20) {
        return std::make_shared<Silver>();
    } else if (rentCount <= 40) {
        return std::make_shared<Gold>();
    } else {
        return std::make_shared<Platinum>();
    }
}
