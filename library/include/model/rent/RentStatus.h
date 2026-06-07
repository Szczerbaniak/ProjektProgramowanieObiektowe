//
// Created by Administrator on 7.06.2026.
//

#ifndef LIBRARY_RENTSTATUS_H
#define LIBRARY_RENTSTATUS_H

#include <ostream>

enum class RentStatus {
    Active,
    Finished
};

// Overload for Boost.Test to be able to print the enum
inline std::ostream& operator<<(std::ostream& os, RentStatus status) {
    switch (status) {
        case RentStatus::Active:
            os << "Active";
            break;
        case RentStatus::Finished:
            os << "Finished";
            break;
    }
    return os;
}

#endif //LIBRARY_RENTSTATUS_H