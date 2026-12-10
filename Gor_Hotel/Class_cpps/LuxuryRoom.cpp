#include "Room.h"
#include "../h/StandardRoom.h"
#include "../h/LuxuryRoom.h"

LuxuryRoom::LuxuryRoom(int number, int bedroomCount, double roomPrice, int hasBalcony, int hasJacuzzi, int parkingSlots)
    : StandardRoom(number, bedroomCount, roomPrice, hasBalcony) {
    jacuzzi = hasJacuzzi;
    parking = parkingSlots;
}

std::string LuxuryRoom::getLevel() { return "Luxury"; }

void LuxuryRoom::displayInfo() {
    std::cout << "Room " << roomNumber << " | Luxury Room | Bedrooms: " << bedrooms
              << " | Price: " << price << " | Balcony: " << balcony
              << " | Jacuzzi: " << jacuzzi << " | Parking: " << parking << '\n';
}

void LuxuryRoom::saveToFile(std::ostream& file) {
    file << "LR " << roomNumber << ' ' << bedrooms << ' ' << price << ' '
         << balcony << ' ' << jacuzzi << ' ' << parking << '\n';
}
