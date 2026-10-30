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

std::string readFilename() {
    std::cout << "Imya fayla, naprimer animals.txt: ";

    std::string filename;

    if (!std::getline(std::cin, filename)) {
        throw std::runtime_error(
            "Ne udalos prochitat imya fayla."
        );
    }

    if (filename.find_first_not_of(" \t\r\n")
        == std::string::npos) {
        throw std::invalid_argument(
            "Imya fayla ne mozhet byt pustym."
        );
    }

    return filename;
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
            std::cout << "6. Sokhranit v fayl\n";
            std::cout << "7. Zagruzit iz fayla\n";
            std::cout << "8. Proverit kopirovanie\n";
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

            case 6:
                keeper.save(readFilename());
                std::cout << "Dannye sokhraneny.\n";
                break;

            case 7:
                std::cout
                    << "Zagruzka zamenit tekushchie dannye.\n";

                keeper.load(readFilename());

                std::cout << "Dannye zagruzheny.\n";
                break;

            case 8: {
                Keeper copy(keeper);

                Keeper assigned;
                assigned = keeper;

                std::cout << "\nKopiya khranilishcha:\n";
                copy.showAll();

                std::cout << "\nRezultat prisvaivaniya:\n";
                assigned.showAll();

                if (copy.getCount() > 0) {
                    copy.remove(0);

                    std::cout
                        << "\nIz kopii udaleno pervoe zhivotnoe.\n"
                        << "V kopii: " << copy.getCount() << '\n'
                        << "V originale: "
                        << keeper.getCount() << '\n';
                }

                break;
            }

            case 0:
                std::cout
                    << "Vykhod. Avtosokhraneniya net.\n";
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