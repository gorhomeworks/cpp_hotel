class StandardRoom : public Room {
protected:
    int balcony;
public:
    StandardRoom(int number, int bedrooms, double price, int hasBalcony);
    std::string getType();
    std::string getLevel();
    void displayInfo();
    void saveToFile(std::ostream& file);
};
