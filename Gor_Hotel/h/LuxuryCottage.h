class LuxuryCottage : public Cottage {
private:
    int privatePool;
    int jacuzzi;
    int parking;
public:
    LuxuryCottage(int number, int bedrooms, double price, int terrace, int pool, int hasJacuzzi, int parkingSlots);
    std::string getLevel();
    void displayInfo();
    void saveToFile(std::ostream& file);
};
