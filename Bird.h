#pragma once

#include "Base.h"

class Bird : public Base {
private:
    std::string food;
    std::string habitat;

public:
    Bird();

    Bird(
        const std::string& breed,
        const std::string& color,
        const std::string& food,
        const std::string& habitat
    );

    Bird(const Bird& other);
    Bird& operator=(const Bird& other);
    ~Bird() override;

    const std::string& getFood() const;
    const std::string& getHabitat() const;

    void setFood(const std::string& value);
    void setHabitat(const std::string& value);

    void print() const override;
    void read() override;
    Base* clone() const override;
};