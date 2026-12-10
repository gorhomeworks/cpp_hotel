class Employee : public Person {
private:
    std::string password;
public:
    Employee(int id, std::string name, int age, std::string password);
    bool checkPassword(std::string enteredPassword);
    bool changePassword(std::string oldPassword, std::string newPassword);
    void displayInfo();
};
