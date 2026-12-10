#include "../h/Room.h"

Room::Room(int number, int bedroomCount, double roomPrice) {
    roomNumber = number;
    bedrooms = bedroomCount;
    price = roomPrice;
}

Room::~Room() {
}

int Room::getRoomNumber() { return roomNumber; }
int Room::getBedrooms() { return bedrooms; }
double Room::getPrice() { return price; }
