class Guest : public Person {
private:
    std::string passportNumber;
public:
    Guest(int id, std::string name, int age, std::string passportNumber);
    std::string getPassportNumber();
    void displayInfo();
};
