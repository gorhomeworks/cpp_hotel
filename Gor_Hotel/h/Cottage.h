class Cottage : public Room {
protected:
    int terrace;
public:
    Cottage(int number, int bedrooms, double price, int hasTerrace);
    std::string getType();
    std::string getLevel();
    void displayInfo();
    void saveToFile(std::ostream& file);
};
