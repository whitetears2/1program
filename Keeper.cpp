#include "Keeper.h"
#include <stdexcept>

Keeper::Keeper() : objects(nullptr), count(0) {
    std::cout << "Keeper " << this
        << ": konstruktor bez parametrov\n";
}

Keeper::~Keeper() {
    for (int i = 0; i < count; ++i) {
        delete objects[i];
    }

    delete[] objects;

    std::cout << "Keeper " << this << ": destruktor\n";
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