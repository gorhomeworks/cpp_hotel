#include <iostream>
#include <string>

class Person {
protected:
    int id;
    std::string name;
    int age;
public:
    Person(int id, std::string name, int age);
    virtual ~Person();

    virtual void displayInfo() = 0;
};
