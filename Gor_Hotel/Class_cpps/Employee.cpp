#include "../h/Person.h"
#include "../h/Employee.h"

Employee::Employee(int employeeId, std::string employeeName, int employeeAge, std::string employeePassword)
    : Person(employeeId, employeeName, employeeAge) {
    password = employeePassword;
}

bool Employee::checkPassword(std::string enteredPassword) {
    return password == enteredPassword;
}

bool Employee::changePassword(std::string oldPassword, std::string newPassword) {
    if (password == oldPassword && newPassword != "") {
        password = newPassword;
        return true;
    }
    return false;
}

void Employee::displayInfo() {
    std::cout << "Administrator: " << name << '\n';
}
