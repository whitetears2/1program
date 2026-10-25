#pragma once

#include "Base.h"

class Keeper {
private:
    Base** objects;
    int count;

    void checkIndex(int index) const;

public:
    Keeper();
    ~Keeper();

    Keeper(const Keeper&) = delete;
    Keeper& operator=(const Keeper&) = delete;

    void add(const Base& animal);
    void remove(int index);
    void edit(int index);

    void showAll() const;
    int getCount() const;
};