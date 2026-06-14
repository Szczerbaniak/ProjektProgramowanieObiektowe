#include <stdexcept>
#include <string>

class HotelException : public std::logic_error {
public:
    explicit HotelException(const std::string& message) : std::logic_error(message) {}
};

class ElementNotFoundException : public HotelException {
public:
    explicit ElementNotFoundException(const std::string& msg = "Element not found in repository.") 
        : HotelException(msg) {}
};

class RoomAlreadyRentedException : public HotelException {
public:
    explicit RoomAlreadyRentedException(const std::string& msg = "Room is currently rented.") 
        : HotelException(msg) {}
};

class ClientHasActiveRentsException : public HotelException {
public:
    explicit ClientHasActiveRentsException(const std::string& msg = "Cannot delete client with active rents.") 
        : HotelException(msg) {}
};

class ClientAlreadyExistsException : public HotelException {
public:
    explicit ClientAlreadyExistsException(const std::string& msg = "Cannot create client, it already exists.") 
    : HotelException(msg) {}
};

class RoomAlreadyExistsException : public HotelException {
public:
    explicit RoomAlreadyExistsException(const std::string& msg = "Cannot create room, it already exists.") 
    : HotelException(msg) {}
};

class UnsupportedViewTypeException : public HotelException {
    public:
        explicit UnsupportedViewTypeException(const std::string& msg = "View type is not supported.") 
        : HotelException(msg) {}
    };