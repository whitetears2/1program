#include "Keeper.h"
#include "Fish.h"
#include "Bird.h"
#include "Cat.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

// Chitaet odno tekstovoe pole iz fayla.
namespace {
    std::string readField(std::istream& input) {
        std::string value;

        if (!std::getline(input, value)) {
            throw std::runtime_error(
                "Fayl povrezhden ili dannykh nedostatochno."
            );
        }

        if (!value.empty() && value.back() == '\r') {
            value.pop_back();
        }

        if (value.find_first_not_of(" \t\r\n")
            == std::string::npos) {
            throw std::runtime_error(
                "V fayle obnaruzheno pustoe pole."
            );
        }

        return value;
    }
}

Keeper::Keeper() : objects(nullptr), count(0) {
    std::cout << "Keeper: konstruktor bez parametrov\n";
}

Keeper::Keeper(const Base& animal)
    : objects(nullptr), count(0) {
    add(animal);

    std::cout << "Keeper: konstruktor s parametrami\n";
}

Keeper::Keeper(const Keeper& other)
    : objects(nullptr), count(0) {
    try {
        for (int i = 0; i < other.count; ++i) {
            add(*other.objects[i]);
        }
    }
    catch (...) {
        clear();
        throw;
    }

    std::cout << "Keeper: konstruktor kopirovaniya\n";
}

Keeper& Keeper::operator=(const Keeper& other) {
    if (this != &other) {
        Keeper copy(other);
        swap(copy);
    }

    return *this;
}

Keeper::~Keeper() {
    clear();

    std::cout << "Keeper: destruktor\n";
}

void Keeper::swap(Keeper& other) noexcept {
    std::swap(objects, other.objects);
    std::swap(count, other.count);
}

void Keeper::clear() noexcept {
    for (int i = 0; i < count; ++i) {
        delete objects[i];
    }

    delete[] objects;

    objects = nullptr;
    count = 0;
}

void Keeper::checkIndex(int index) const {
    if (index < 0 || index >= count) {
        throw std::out_of_range(
            "Zhivotnogo s takim nomerom net."
        );
    }
}

void Keeper::add(const Base& animal) {
    Base** newObjects =
        new Base * [static_cast<std::size_t>(count) + 1];

    for (int i = 0; i < count; ++i) {
        newObjects[i] = objects[i];
    }

    try {
        newObjects[count] = animal.clone();
    }
    catch (...) {
        delete[] newObjects;
        throw;
    }

    delete[] objects;

    objects = newObjects;
    ++count;
}

void Keeper::remove(int index) {
    checkIndex(index);

    delete objects[index];

    for (int i = index; i < count - 1; ++i) {
        objects[i] = objects[i + 1];
    }

    --count;

    if (count == 0) {
        delete[] objects;
        objects = nullptr;
    }
    else {
        objects[count] = nullptr;
    }
}

void Keeper::edit(int index) {
    checkIndex(index);

    Base* edited = objects[index]->clone();

    try {
        edited->read();
    }
    catch (...) {
        delete edited;
        throw;
    }

    delete objects[index];
    objects[index] = edited;
}

void Keeper::showAll() const {
    if (count == 0) {
        std::cout << "Khranilishche pustoe.\n";
        return;
    }

    for (int i = 0; i < count; ++i) {
        std::cout << "\nZhivotnoe No " << i + 1 << '\n';
        objects[i]->print();
    }
}

int Keeper::getCount() const {
    return count;
}

void Keeper::save(const std::string& filename) const {
    if (filename.find_first_not_of(" \t\r\n")
        == std::string::npos) {
        throw std::invalid_argument(
            "Imya fayla ne mozhet byt pustym."
        );
    }

    std::ofstream output(filename);

    if (!output) {
        throw std::runtime_error(
            "Ne udalos otkryt fayl dlya zapisi."
        );
    }

    output << "ANIMALS_V1\n";
    output << count << '\n';

    for (int i = 0; i < count; ++i) {
        const Base* animal = objects[i];

        const Fish* fish = dynamic_cast<const Fish*>(animal);
        const Bird* bird = dynamic_cast<const Bird*>(animal);
        const Cat* cat = dynamic_cast<const Cat*>(animal);

        if (fish) {
            output << "FISH\n";
        }
        else if (bird) {
            output << "BIRD\n";
        }
        else if (cat) {
            output << "CAT\n";
        }
        else {
            throw std::runtime_error(
                "Neizvestnyi tip zhivotnogo."
            );
        }

        output << animal->getBreed() << '\n';
        output << animal->getColor() << '\n';

        if (fish) {
            output << fish->getFoodType() << '\n';
        }
        else if (bird) {
            output << bird->getFood() << '\n';
            output << bird->getHabitat() << '\n';
        }
        else if (cat) {
            output << cat->getOwner() << '\n';
            output << cat->getName() << '\n';
        }
    }

    output.close();

    if (!output) {
        throw std::runtime_error(
            "Oshibka pri zapisi fayla."
        );
    }
}

void Keeper::load(const std::string& filename) {
    std::ifstream input(filename);

    if (!input) {
        throw std::runtime_error(
            "Ne udalos otkryt fayl dlya chteniya."
        );
    }

    if (readField(input) != "ANIMALS_V1") {
        throw std::runtime_error(
            "Nevernyi format fayla."
        );
    }

    std::istringstream parser(readField(input));
    int total;
    char extra;

    if (!(parser >> total) || (parser >> extra) || total < 0) {
        throw std::runtime_error(
            "Nevernoe kolichestvo zhivotnykh v fayle."
        );
    }

    Keeper loaded;

    for (int i = 0; i < total; ++i) {
        std::string type = readField(input);

        if (type != "FISH" && type != "BIRD" && type != "CAT") {
            throw std::runtime_error(
                "Neizvestnyi tip zhivotnogo v fayle."
            );
        }

        std::string breed = readField(input);
        std::string color = readField(input);

        if (type == "FISH") {
            std::string foodType = readField(input);

            Fish animal(breed, color, foodType);
            loaded.add(animal);
        }
        else if (type == "BIRD") {
            std::string food = readField(input);
            std::string habitat = readField(input);

            Bird animal(breed, color, food, habitat);
            loaded.add(animal);
        }
        else {
            std::string owner = readField(input);
            std::string name = readField(input);

            Cat animal(breed, color, owner, name);
            loaded.add(animal);
        }
    }

    input >> std::ws;

    if (!input.eof()) {
        throw std::runtime_error(
            "V kontse fayla est lishnie dannye."
        );
    }

    // Zamenyaem dannye tolko posle uspeshnoy zagruzki.
    swap(loaded);
}