#include "../h/Person.h"

Person::Person(int personId, std::string personName, int personAge) {
    id = personId;
    name = personName;
    age = personAge;
}

Person::~Person() {
}


