#include "Fish.h"

Fish::Fish()
    : Base(), foodType("Ne ukazan") {
    std::cout << "Fish: konstruktor bez parametrov\n";
}

Fish::Fish(
    const std::string& breed,
    const std::string& color,
    const std::string& foodType
)
    : Base(breed, color), foodType(foodType) {
    validateText(foodType);

    std::cout << "Fish: konstruktor s parametrami\n";
}

Fish::Fish(const Fish& other)
    : Base(other), foodType(other.foodType) {
    std::cout << "Fish: konstruktor kopirovaniya\n";
}

Fish& Fish::operator=(const Fish& other) {
    if (this != &other) {
        Base::operator=(other);
        foodType = other.foodType;
    }

    return *this;
}

Fish::~Fish() {
    std::cout << "Fish: destruktor\n";
}

const std::string& Fish::getFoodType() const {
    return foodType;
}

void Fish::setFoodType(const std::string& value) {
    validateText(value);
    foodType = value;
}

void Fish::print() const {
    std::cout << "Tip: Ryba\n";
    printCommon();
    std::cout << "Tip pitaniya: " << foodType << '\n';
}

void Fish::read() {
    readCommon();
    setFoodType(readText("Tip pitaniya: "));
}

Base* Fish::clone() const {
    return new Fish(*this);
}