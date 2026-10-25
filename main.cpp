#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <exception>

#include "Keeper.h"
#include "Fish.h"
#include "Bird.h"
#include "Cat.h"

int readNumber(const char* prompt) {
    std::cout << prompt;

    std::string line;

    if (!std::getline(std::cin, line)) {
        throw std::runtime_error(
            "Ne udalos prochitat vvod."
        );
    }

    std::istringstream input(line);
    int number;
    char extra;

    if (!(input >> number) || (input >> extra)) {
        throw std::invalid_argument(
            "Vvedite tseloe chislo."
        );
    }

    return number;
}

int readIndex(const Keeper& keeper) {
    int number = readNumber("Nomer zhivotnogo: ");

    if (number < 1 || number > keeper.getCount()) {
        throw std::out_of_range(
            "Zhivotnogo s takim nomerom net."
        );
    }

    return number - 1;
}

void addAnimal(Keeper& keeper) {
    std::cout << "\n1. Ryba\n";
    std::cout << "2. Ptitsa\n";
    std::cout << "3. Koshka\n";

    int type = readNumber("Vyberite tip: ");

    switch (type) {
    case 1: {
        Fish animal;
        animal.read();
        keeper.add(animal);
        break;
    }

    case 2: {
        Bird animal;
        animal.read();
        keeper.add(animal);
        break;
    }

    case 3: {
        Cat animal;
        animal.read();
        keeper.add(animal);
        break;
    }

    default:
        throw std::invalid_argument(
            "Takogo tipa zhivotnogo net."
        );
    }

    std::cout << "Zhivotnoe dobavleno.\n";
}

int main() {
    Keeper keeper;

    while (true) {
        try {
            std::cout << "\n--- Zhivotnye ---\n";
            std::cout << "1. Dobavit zhivotnoe\n";
            std::cout << "2. Pokazat vsekh\n";
            std::cout << "3. Izmenit zhivotnoe\n";
            std::cout << "4. Udalit zhivotnoe\n";
            std::cout << "5. Kolichestvo zhivotnykh\n";
            std::cout << "0. Vykhod\n";

            int choice = readNumber("Vyberite deystvie: ");

            switch (choice) {
            case 1:
                addAnimal(keeper);
                break;

            case 2:
                keeper.showAll();
                break;

            case 3:
                keeper.edit(readIndex(keeper));
                std::cout << "Dannye izmeneny.\n";
                break;

            case 4:
                keeper.remove(readIndex(keeper));
                std::cout << "Zhivotnoe udaleno.\n";
                break;

            case 5:
                std::cout << "Zhivotnykh: "
                    << keeper.getCount() << '\n';
                break;

            case 0:
                return 0;

            default:
                std::cout << "Takogo punkta menyu net.\n";
            }
        }
        catch (const std::exception& error) {
            std::cout << "Oshibka: "
                << error.what() << '\n';

            if (std::cin.eof() || std::cin.bad()) {
                break;
            }
        }
    }

    return 0;
}