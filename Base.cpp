#include "Base.h"
#include <stdexcept>

Base::Base()
    : breed("Ne ukazana"), color("Ne ukazan") {
    std::cout << "Base " << this
        << ": konstruktor bez parametrov\n";
}

Base::Base(const std::string& breed, const std::string& color)
    : breed(breed), color(color) {
    validateText(breed);
    validateText(color);

    std::cout << "Base " << this
        << ": konstruktor s parametrami\n";
}

Base::Base(const Base& other)
    : breed(other.breed), color(other.color) {
    std::cout << "Base " << this
        << ": konstruktor kopirovaniya\n";
}

Base& Base::operator=(const Base& other) {
    if (this != &other) {
        breed = other.breed;
        color = other.color;
    }

    return *this;
}

Base::~Base() {
    std::cout << "Base " << this << ": destruktor\n";
}

const std::string& Base::getBreed() const {
    return breed;
}

const std::string& Base::getColor() const {
    return color;
}

void Base::validateText(const std::string& value) {
    if (value.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("Pole ne mozhet byt pustym.");
    }

    if (value.find_first_of("\r\n") != std::string::npos) {
        throw std::invalid_argument(
            "Pole ne dolzhno soderzhat perevod stroki."
        );
    }
}

void Base::setBreed(const std::string& value) {
    validateText(value);
    breed = value;
}

void Base::setColor(const std::string& value) {
    validateText(value);
    color = value;
}

std::string Base::readText(const char* prompt) {
    std::cout << prompt;

    std::string value;

    if (!std::getline(std::cin, value)) {
        throw std::runtime_error("Ne udalos prochitat dannye.");
    }

    validateText(value);
    return value;
}

void Base::readCommon() {
    setBreed(readText("Poroda: "));
    setColor(readText("Okras: "));
}

void Base::printCommon() const {
    std::cout << "Poroda: " << breed << '\n';
    std::cout << "Okras: " << color << '\n';
}