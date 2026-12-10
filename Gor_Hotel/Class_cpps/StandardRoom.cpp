#include "Room.h"
#include "../h/StandardRoom.h"

StandardRoom::StandardRoom(int number, int bedroomCount, double roomPrice, int hasBalcony)
    : Room(number, bedroomCount, roomPrice) {
    balcony = hasBalcony;
}

std::string StandardRoom::getType() { return "Room"; }
std::string StandardRoom::getLevel() { return "Standard"; }

void StandardRoom::displayInfo() {
    std::cout << "Room " << roomNumber << " | Standard Room | Bedrooms: " << bedrooms
              << " | Price: " << price << " | Balcony: " << balcony << '\n';
}

void StandardRoom::saveToFile(std::ostream& file) {
    file << "SR " << roomNumber << ' ' << bedrooms << ' ' << price << ' ' << balcony << '\n';
}
