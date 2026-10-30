#pragma once

#include "Base.h"

class Keeper {
private:
    Base** objects;
    int count;

    void checkIndex(int index) const;
    void swap(Keeper& other) noexcept;

public:
    Keeper();
    explicit Keeper(const Base& animal);
    Keeper(const Keeper& other);
    Keeper& operator=(const Keeper& other);
    ~Keeper();

    void add(const Base& animal);
    void remove(int index);
    void edit(int index);

    void showAll() const;
    int getCount() const;
    void clear() noexcept;

    void save(const std::string& filename) const;
    void load(const std::string& filename);
};