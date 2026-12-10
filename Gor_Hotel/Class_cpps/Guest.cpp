#include "../h/Person.h"
#include "../h/Guest.h"

Guest::Guest(int guestId, std::string guestName, int guestAge, std::string passport)
    : Person(guestId, guestName, guestAge) {
    passportNumber = passport;
}

std::string Guest::getPassportNumber() {
    return passportNumber;
}

void Guest::displayInfo() {
    std::cout << "Guest: " << name << " | Passport: " << passportNumber << '\n';
}
