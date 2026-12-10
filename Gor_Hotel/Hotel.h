#include "Booking.h"

class Room;

class Hotel {
private:
    Room** rooms;
    int roomCount;
    Booking* bookings;
    int bookingCount;
public:
    Hotel();
    ~Hotel();
    void addRoom(Room* room);
    void removeRoom(int number);
    void displayRooms();
    void bookRoom(Booking booking);
    void saveRooms();
    void loadRooms();
    void saveBookings();
    void loadBookings();
    bool roomIsBooked(int roomNumber, int checkIn, int checkOut);
};
