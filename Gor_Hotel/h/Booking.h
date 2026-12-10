#include <string>

class Booking {
public:
    std::string guestName;
    std::string passport;
    std::string type;
    std::string level;
    int bedrooms;
    int checkIn;
    int checkOut;
    int roomNumber;

    Booking();
};
