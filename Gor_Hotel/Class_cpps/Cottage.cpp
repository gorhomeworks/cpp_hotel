#include "../h/Room.h"
#include "../h/Cottage.h"

Cottage::Cottage(int number, int bedroomCount, double roomPrice, int hasTerrace)
    : Room(number, bedroomCount, roomPrice) {
    terrace = hasTerrace;
}

std::string Cottage::getType() { return "Cottage"; }
std::string Cottage::getLevel() { return "Standard"; }

void Cottage::displayInfo() {
    std::cout << "Room " << roomNumber << " | Standard Cottage | Bedrooms: " << bedrooms
              << " | Price: " << price << " | Terrace: " << terrace << '\n';
}

void Cottage::saveToFile(std::ostream& file) {
    file << "SC " << roomNumber << ' ' << bedrooms << ' ' << price << ' ' << terrace << '\n';
}
