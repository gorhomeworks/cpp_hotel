#include "../h/Room.h"
#include "../h/Cottage.h"
#include "../h/LuxuryCottage.h"

LuxuryCottage::LuxuryCottage(int number, int bedroomCount, double roomPrice, int hasTerrace, int pool, int hasJacuzzi, int parkingSlots)
    : Cottage(number, bedroomCount, roomPrice, hasTerrace) {
    privatePool = pool;
    jacuzzi = hasJacuzzi;
    parking = parkingSlots;
}

std::string LuxuryCottage::getLevel() { return "Luxury"; }

void LuxuryCottage::displayInfo() {
    std::cout << "Room " << roomNumber << " | Luxury Cottage | Bedrooms: " << bedrooms
              << " | Price: " << price << " | Terrace: " << terrace
              << " | Private pool: " << privatePool << " | Jacuzzi: " << jacuzzi
              << " | Parking: " << parking << '\n';
}

void LuxuryCottage::saveToFile(std::ostream& file) {
    file << "LC " << roomNumber << ' ' << bedrooms << ' ' << price << ' '
         << terrace << ' ' << privatePool << ' ' << jacuzzi << ' ' << parking << '\n';
}
