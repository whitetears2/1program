#include "Cat.h"

Cat::Cat()
    : Base(), owner("Ne ukazan"), name("Ne ukazana") {
    std::cout << "Cat " << this
        << ": konstruktor bez parametrov\n";
}

Cat::Cat(
    const std::string& breed,
    const std::string& color,
    const std::string& owner,
    const std::string& name
)
    : Base(breed, color), owner(owner), name(name) {
    validateText(owner);
    validateText(name);

    std::cout << "Cat " << this
        << ": konstruktor s parametrami\n";
}

Cat::Cat(const Cat& other)
    : Base(other), owner(other.owner), name(other.name) {
    std::cout << "Cat " << this
        << ": konstruktor kopirovaniya\n";
}

Cat& Cat::operator=(const Cat& other) {
    if (this != &other) {
        Base::operator=(other);
        owner = other.owner;
        name = other.name;
    }

    return *this;
}

Cat::~Cat() {
    std::cout << "Cat " << this << ": destruktor\n";
}

const std::string& Cat::getOwner() const {
    return owner;
}

const std::string& Cat::getName() const {
    return name;
}

void Cat::setOwner(const std::string& value) {
    validateText(value);
    owner = value;
}

void Cat::setName(const std::string& value) {
    validateText(value);
    name = value;
}

void Cat::print() const {
    std::cout << "Tip: Koshka\n";
    printCommon();
    std::cout << "FIO vladeltsa: " << owner << '\n';
    std::cout << "Klichka: " << name << '\n';
}

void Cat::read() {
    readCommon();
    setOwner(readText("FIO vladeltsa: "));
    setName(readText("Klichka: "));
}

Base* Cat::clone() const {
    return new Cat(*this);
}