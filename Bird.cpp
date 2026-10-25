#include "Bird.h"

Bird::Bird()
    : Base(), food("Ne ukazano"), habitat("Ne ukazano") {
    std::cout << "Bird " << this
        << ": konstruktor bez parametrov\n";
}

Bird::Bird(
    const std::string& breed,
    const std::string& color,
    const std::string& food,
    const std::string& habitat
)
    : Base(breed, color), food(food), habitat(habitat) {
    validateText(food);
    validateText(habitat);

    std::cout << "Bird " << this
        << ": konstruktor s parametrami\n";
}

Bird::Bird(const Bird& other)
    : Base(other), food(other.food), habitat(other.habitat) {
    std::cout << "Bird " << this
        << ": konstruktor kopirovaniya\n";
}

Bird& Bird::operator=(const Bird& other) {
    if (this != &other) {
        Base::operator=(other);
        food = other.food;
        habitat = other.habitat;
    }

    return *this;
}

Bird::~Bird() {
    std::cout << "Bird " << this << ": destruktor\n";
}

const std::string& Bird::getFood() const {
    return food;
}

const std::string& Bird::getHabitat() const {
    return habitat;
}

void Bird::setFood(const std::string& value) {
    validateText(value);
    food = value;
}

void Bird::setHabitat(const std::string& value) {
    validateText(value);
    habitat = value;
}

void Bird::print() const {
    std::cout << "Tip: Ptitsa\n";
    printCommon();
    std::cout << "Chem pitaetsya: " << food << '\n';
    std::cout << "Gde obitaet: " << habitat << '\n';
}

void Bird::read() {
    readCommon();
    setFood(readText("Chem pitaetsya: "));
    setHabitat(readText("Gde obitaet: "));
}

Base* Bird::clone() const {
    return new Bird(*this);
}