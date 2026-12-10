class LuxuryRoom : public StandardRoom {
private:
    int jacuzzi;
    int parking;
public:
    LuxuryRoom(int number, int bedrooms, double price, int balcony, int hasJacuzzi, int parkingSlots);
    std::string getLevel();
    void displayInfo();
    void saveToFile(std::ostream& file);
};
