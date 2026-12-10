#include <iostream>
#include <string>

class Room {
protected:
    int roomNumber;
    int bedrooms;
    double price;
public:
    Room(int number, int bedroomCount, double roomPrice);
    virtual ~Room();
    int getRoomNumber();
    int getBedrooms();
    double getPrice();
    virtual std::string getType() = 0;
    virtual std::string getLevel() = 0;
    virtual void displayInfo() = 0;
    virtual void saveToFile(std::ostream& file) = 0;
};
