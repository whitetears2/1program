#pragma once
#pragma once

#include "Base.h"

class Fish : public Base {
private:
    std::string foodType;

public:
    Fish();

    Fish(
        const std::string& breed,
        const std::string& color,
        const std::string& foodType
    );

    Fish(const Fish& other);
    Fish& operator=(const Fish& other);
    ~Fish() override;

    const std::string& getFoodType() const;
    void setFoodType(const std::string& value);

    void print() const override;
    void read() override;
    Base* clone() const override;
};