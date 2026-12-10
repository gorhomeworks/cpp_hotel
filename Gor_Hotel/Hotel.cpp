#include "Hotel.h"
#include "h/Room.h"
#include "h/StandardRoom.h"
#include "h/LuxuryRoom.h"
#include "h/Cottage.h"
#include "h/LuxuryCottage.h"
#include <fstream>

Hotel::Hotel() {
    rooms = new Room*[100];
    roomCount = 0;
    bookings = new Booking[500];
    bookingCount = 0;
    loadRooms();
    loadBookings();
}

Hotel::~Hotel() {
    for (int i = 0; i < roomCount; i++) {
        delete rooms[i];
    }
    delete[] rooms;
    delete[] bookings;
}

void Hotel::addRoom(Room* room) {
    if (roomCount == 100) {
        std::cout << "Room limit reached.\n";
        delete room;
        return;
    }

    for (int i = 0; i < roomCount; i++) {
        if (rooms[i]->getRoomNumber() == room->getRoomNumber()) {
            std::cout << "This room number already exists.\n";
            delete room;
            return;
        }
    }

    rooms[roomCount] = room;
    roomCount++;
    saveRooms();
    std::cout << "Room added and saved.\n";
}

void Hotel::removeRoom(int number) {
    int position = -1;

    for (int i = 0; i < roomCount; i++) {
        if (rooms[i]->getRoomNumber() == number) {
            position = i;
        }
    }

    if (position == -1) {
        std::cout << "Room not found.\n";
        return;
    }

    delete rooms[position];
    for (int i = position; i < roomCount - 1; i++) {
        rooms[i] = rooms[i + 1];
    }
    roomCount--;
    saveRooms();
    std::cout << "Room removed and file updated.\n";
}

bool Hotel::roomIsBooked(int number, int checkIn, int checkOut) {
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].roomNumber == number &&
            checkIn < bookings[i].checkOut && checkOut > bookings[i].checkIn) {
            return true;
        }
    }
    return false;
}

void Hotel::displayRooms() {
    if (roomCount == 0) {
        std::cout << "There are no rooms.\n";
        return;
    }
    
    std::cout << "\n--- ALL ROOMS ---\n";
    for (int i = 0; i < roomCount; i++) {
        rooms[i]->displayInfo();
    }
}

void Hotel::bookRoom(Booking booking) {
    int selected = -1;

    for (int i = 0; i < roomCount; i++) {
        if (rooms[i]->getType() == booking.type &&
            rooms[i]->getLevel() == booking.level &&
            rooms[i]->getBedrooms() == booking.bedrooms &&
            !roomIsBooked(rooms[i]->getRoomNumber(), booking.checkIn, booking.checkOut)) {
            selected = i;
            break;
        }
    }

    if (selected == -1) {
        std::cout << "Sorry, no matching room is available for these dates.\n";
        return;
    }

    if (bookingCount == 500) {
        std::cout << "Booking limit reached.\n";
        return;
    }

    booking.roomNumber = rooms[selected]->getRoomNumber();
    bookings[bookingCount] = booking;
    bookingCount++;
    saveBookings();

    std::cout << "Your room is booked successfully! Room number: "
              << booking.roomNumber << '\n';
}

void Hotel::saveRooms() {
    std::ofstream file("rooms.txt");
    for (int i = 0; i < roomCount; i++) {
        rooms[i]->saveToFile(file);
    }
    file.close();
}

void Hotel::loadRooms() {
    std::ifstream file("rooms.txt");
    std::string code;

    while (file >> code && roomCount < 100) {
        int number, bedrooms, balcony, terrace, jacuzzi, parking, pool;
        double price;

        if (code == "SR") {
            if (file >> number >> bedrooms >> price >> balcony) {
                rooms[roomCount] = new StandardRoom(number, bedrooms, price, balcony);
                roomCount++;
            }
        } else if (code == "LR") {
            if (file >> number >> bedrooms >> price >> balcony >> jacuzzi >> parking) {
                rooms[roomCount] = new LuxuryRoom(number, bedrooms, price, balcony, jacuzzi, parking);
                roomCount++;
            }
        } else if (code == "SC") {
            if (file >> number >> bedrooms >> price >> terrace) {
                rooms[roomCount] = new Cottage(number, bedrooms, price, terrace);
                roomCount++;
            }
        } else if (code == "LC") {
            if (file >> number >> bedrooms >> price >> terrace >> pool >> jacuzzi >> parking) {
                rooms[roomCount] = new LuxuryCottage(number, bedrooms, price, terrace, pool, jacuzzi, parking);
                roomCount++;
            }
        }
    }
    file.close();
}

void Hotel::saveBookings() {
    std::ofstream file("bookings.txt");

    for (int i = 0; i < bookingCount; i++) {
        file << bookings[i].guestName << '\n';
        file << bookings[i].passport << '\n';
        file << bookings[i].type << '\n';
        file << bookings[i].level << '\n';
        file << bookings[i].bedrooms << '\n';
        file << bookings[i].checkIn << '\n';
        file << bookings[i].checkOut << '\n';
        file << bookings[i].roomNumber << '\n';
    }
    file.close();
}

void Hotel::loadBookings() {
    std::ifstream file("bookings.txt");

    while (bookingCount < 500 && std::getline(file, bookings[bookingCount].guestName)) {
        if (!std::getline(file, bookings[bookingCount].passport)) break;
        if (!std::getline(file, bookings[bookingCount].type)) break;
        if (!std::getline(file, bookings[bookingCount].level)) break;

        if (!(file >> bookings[bookingCount].bedrooms
                  >> bookings[bookingCount].checkIn
                  >> bookings[bookingCount].checkOut
                  >> bookings[bookingCount].roomNumber)) {
            break;
        }
        file.ignore(1000, '\n');
        bookingCount++;
    }
    file.close();
}
