#pragma once

#include "Base.h"

class Cat : public Base {
private:
    std::string owner;
    std::string name;

public:
    Cat();

    Cat(
        const std::string& breed,
        const std::string& color,
        const std::string& owner,
        const std::string& name
    );

    Cat(const Cat& other);
    Cat& operator=(const Cat& other);
    ~Cat() override;

    const std::string& getOwner() const;
    const std::string& getName() const;

    void setOwner(const std::string& value);
    void setName(const std::string& value);

    void print() const override;
    void read() override;
    Base* clone() const override;
};