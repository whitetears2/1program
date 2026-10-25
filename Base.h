#pragma once

#include <iostream>
#include <string>

class Base {
private:
    std::string breed;
    std::string color;

protected:
    void printCommon() const;
    void readCommon();

    static std::string readText(const char* prompt);
    static void validateText(const std::string& value);

public:
    Base();
    Base(const std::string& breed, const std::string& color);
    Base(const Base& other);
    Base& operator=(const Base& other);
    virtual ~Base();

    const std::string& getBreed() const;
    const std::string& getColor() const;

    void setBreed(const std::string& value);
    void setColor(const std::string& value);

    virtual void print() const = 0;
    virtual void read() = 0;
    virtual Base* clone() const = 0;
};