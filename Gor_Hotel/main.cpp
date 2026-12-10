#include <iostream>
#include <fstream>
#include <string>
#include "Person.h"
#include "Employee.h"
#include "Guest.h"
#include "Room.h"
#include "StandardRoom.h"
#include "LuxuryRoom.h"
#include "Cottage.h"
#include "LuxuryCottage.h"
#include "Hotel.h"

int readNumber() {
    int number;
    while (!(std::cin >> number)) {
        std::cout << "Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(1000, '\n');
    }
    return number;
}

double readPrice() {
    double price;
    while (!(std::cin >> price)) {
        std::cout << "Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(1000, '\n');
    }
    return price;
}

int readYesNo() {
    int answer;
    std::cout << "Enter 1 for Yes or 0 for No: ";
    answer = readNumber();
    while (answer != 0 && answer != 1) {
        std::cout << "Only 1 or 0 is allowed. Try again: ";
        answer = readNumber();
    }
    return answer;
}

bool checkPassport(std::string passport) {
    if (passport.length() != 8) {
        return false;
    }

    if (!((passport[0] >= 'A' && passport[0] <= 'Z') ||
          (passport[0] >= 'a' && passport[0] <= 'z'))) {
        return false;
    }

    if (!((passport[1] >= 'A' && passport[1] <= 'Z') ||
          (passport[1] >= 'a' && passport[1] <= 'z'))) {
        return false;
    }

    for (int i = 2; i < 8; i++) {
        if (passport[i] < '0' || passport[i] > '9') {
            return false;
        }
    }

    return true;
}


void guestMenu(Hotel& hotel) {
    Booking booking;
    int typeChoice, levelChoice;

    std::string name, passport;
    std::cout << "\n--- GUEST BOOKING ---\n";
    std::cout << "Enter your name: ";
    std::cin.ignore(1000, '\n');
    std::getline(std::cin, name);
    std::cout << "Enter passport number: ";
    std::cin >> passport;

    while (!checkPassport(passport)) {
    std::cout << "Invalid passport! Enter 2 letters and 6 digits: ";
    std::cin >> passport;
    }

    std::cout << "\nChoose accommodation type:\n";
    std::cout << "1. Room\n2. Cottage\nChoose: ";
    typeChoice = readNumber();
    while (typeChoice < 1 || typeChoice > 2) {
        std::cout << "Choose 1 or 2: ";
        typeChoice = readNumber();
    }

    std::cout << "\nChoose room level:\n";
    std::cout << "1. Standard\n2. Luxury\nChoose: ";
    levelChoice = readNumber();
    while (levelChoice < 1 || levelChoice > 2) {
        std::cout << "Choose 1 or 2: ";
        levelChoice = readNumber();
    }

    booking.guestName = name;
    booking.passport = passport;
    if (typeChoice == 1) booking.type = "Room";
    else booking.type = "Cottage";
    if (levelChoice == 1) booking.level = "Standard";
    else booking.level = "Luxury";

    std::cout << "Number of bedrooms: ";
    booking.bedrooms = readNumber();
    while (booking.bedrooms < 1) {
        std::cout << "Enter at least 1 bedroom: ";
        booking.bedrooms = readNumber();
    }

    std::cout << "Check-in date (YYYYMMDD): ";
    booking.checkIn = readNumber();
    std::cout << "Check-out date (YYYYMMDD): ";
    booking.checkOut = readNumber();

    while (booking.checkOut <= booking.checkIn) {
        std::cout << "Check-out must be after check-in. Enter check-out again: ";
        booking.checkOut = readNumber();
    }

    hotel.bookRoom(booking);
    std::cout << "\nReturning to the main menu...\n";
}

void addRoomMenu(Hotel& hotel) {
    int type, number, bedrooms;
    double price;

    std::cout << "\n--- ADD ROOM ---\n";
    std::cout << "1. Standard Room\n";
    std::cout << "2. Luxury Room\n";
    std::cout << "3. Standard Cottage\n";
    std::cout << "4. Luxury Cottage\n";
    std::cout << "Choose: ";
    type = readNumber();

    while (type < 1 || type > 4) {
        std::cout << "Choose a number from 1 to 4: ";
        type = readNumber();
    }

    std::cout << "Room number: ";
    number = readNumber();
    std::cout << "Number of bedrooms: ";
    bedrooms = readNumber();
    std::cout << "Price: ";
    price = readPrice();

    if (type == 1) {
        int balcony;
        std::cout << "Balcony? ";
        balcony = readYesNo();
        hotel.addRoom(new StandardRoom(number, bedrooms, price, balcony));
    } else if (type == 2) {
        int balcony, jacuzzi, parking;
        std::cout << "Balcony? ";
        balcony = readYesNo();
        std::cout << "Jacuzzi? ";
        jacuzzi = readYesNo();
        std::cout << "Parking slots: ";
        parking = readNumber();
        hotel.addRoom(new LuxuryRoom(number, bedrooms, price, balcony, jacuzzi, parking));
    } else if (type == 3) {
        int terrace;
        std::cout << "Terrace? ";
        terrace = readYesNo();
        hotel.addRoom(new Cottage(number, bedrooms, price, terrace));
    } else if (type == 4) {
        int terrace, pool, jacuzzi, parking;
        std::cout << "Terrace? ";
        terrace = readYesNo();
        std::cout << "Private pool? ";
        pool = readYesNo();
        std::cout << "Jacuzzi? ";
        jacuzzi = readYesNo();
        std::cout << "Parking slots: ";
        parking = readNumber();
        hotel.addRoom(new LuxuryCottage(number, bedrooms, price, terrace, pool, jacuzzi, parking));
    }
}

void adminMenu(Hotel& hotel, Employee& admin) {
    std::string password;
    std::cout << "Enter admin password: ";
    std::cin >> password;

    if (!admin.checkPassword(password)) {
        std::cout << "Wrong password.\n";
        return;
    }

    int choice = 0;
    while (choice != 5) {
        std::cout << "\n--- ADMIN MENU ---\n";
        std::cout << "1. Add room\n";
        std::cout << "2. Remove room\n";
        std::cout << "3. Display all rooms\n";
        std::cout << "4. Change password\n";
        std::cout << "5. Back to main menu\n";
        std::cout << "Choose: ";
        choice = readNumber();

        if (choice == 1) {
            addRoomMenu(hotel);
        } else if (choice == 2) {
            int number;
            std::cout << "Enter room number to remove: ";
            number = readNumber();
            hotel.removeRoom(number);
        } else if (choice == 3) {
            hotel.displayRooms();
        } else if (choice == 4) {
            std::string oldPassword, newPassword;
            std::cout << "Current password: ";
            std::cin >> oldPassword;
            std::cout << "New password: ";
            std::cin >> newPassword;

            if (admin.changePassword(oldPassword, newPassword)) {
                std::ofstream passwordFile("admin.txt");
                passwordFile << newPassword;
                passwordFile.close();
                std::cout << "Password changed.\n";
            } else {
                std::cout << "Incorrect current password.\n";
            }
        } else if (choice == 5) {
            std::cout << "Returning to the main menu...\n";
        } else {
            std::cout << "Choose a number from 1 to 5.\n";
        }
    }
}

int main() {
    Hotel hotel;
    Employee admin(1, "Admin", 30, "admin123");

    std::ifstream passwordFile("admin.txt");
    std::string savedPassword;
    if (passwordFile >> savedPassword) {
        admin.changePassword("admin123", savedPassword);
    }
    passwordFile.close();

    int userChoice = 0;
    while (userChoice != 3) {
        std::cout << "\n===== HOTEL MANAGEMENT SYSTEM =====\n";
        std::cout << "1. Guest\n";
        std::cout << "2. Admin\n";
        std::cout << "3. Exit program\n";
        std::cout << "Choose: ";
        userChoice = readNumber();

        if (userChoice == 1) {
            guestMenu(hotel);
        } else if (userChoice == 2) {
            adminMenu(hotel, admin);
        } else if (userChoice == 3) {
            std::cout << "Thank you for using the system.\n";
        } else {
            std::cout << "Choose 1, 2 or 3.\n";
        }
    }

    return 0;
}
