#include <iostream>
#include <list>
#include <algorithm>
#include <limits>

// Funkcja do bezpiecznego wczytania liczby całkowitej z wejścia.
// Jeśli użytkownik poda niepoprawne dane, prosi ponownie.
int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            // poprawnie odczytano liczbę
            // skonsumuj ewentualny znak końca linii pozostawiony w buforze
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        // jeżeli błąd odczytu — wyczyść stan i pomiń linię wejścia
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Niepoprawna wartosc. Sprobuj ponownie.\n";
    }
}

// Funkcja pomocnicza do wypisania aktualnego stanu listy na konsolę.
// Wypisuje wszystkie elementy w jednej linii oddzielone spacjami.
void printList(const std::list<int>& lst, const std::string& header = "Stan listy") {
    std::cout << header << ": ";
    if (lst.empty()) {
        std::cout << "(pusta)\n";
        return;
    }
    for (auto it = lst.begin(); it != lst.end(); ++it) {
        if (it != lst.begin()) std::cout << " ";
        std::cout << *it;
    }
    std::cout << "\n";
}

int main() {
    // Używamy kontenera std::list<int>, który umożliwia szybkie
    // dodawanie/usuwanie elementów na początku i na końcu oraz sortowanie.
    std::list<int> lst;

    // 1) Początkowo program powinien dodać na początek listy liczby:
    //    najpierw 35, a następnie 89.
    // Dodajemy 35 jako pierwszy element na początku listy:
    std::cout << "Operacja: dodanie 35 na poczatek listy.\n";
    lst.push_front(35); // lista: [35]

    // Następnie dodajemy 89 na początek listy:
    std::cout << "Operacja: dodanie 89 na poczatek listy.\n";
    lst.push_front(89); // lista: [89, 35]

    // 2) W kolejnym kroku program powinien dodać na koniec listy: 9
    std::cout << "Operacja: dodanie 9 na koniec listy.\n";
    lst.push_back(9); // lista: [89, 35, 9]

    // 3) W następnym kroku program powinien wyświetlić stan listy.
    printList(lst, "Stan listy po dodaniu elementow poczatkowych i koncowych");

    // 4) Spytać jaki element dodać do listy na początek
    int valueFront = readInt("Podaj liczbe do dodania na poczatek listy: ");
    std::cout << "Operacja: dodanie " << valueFront << " na poczatek listy.\n";
    lst.push_front(valueFront);

    // 5) Spytać jaki element dodać do listy na koniec
    int valueBack = readInt("Podaj liczbe do dodania na koniec listy: ");
    std::cout << "Operacja: dodanie " << valueBack << " na koniec listy.\n";
    lst.push_back(valueBack);

    // 6) Wyświetlić stan listy
    printList(lst, "Stan listy po dodaniu uzytkownika");

    // 7) Posortować elementy na liście rosnąco
    std::cout << "Operacja: sortowanie listy rosnaco.\n";
    lst.sort(); // std::list ma wbudowane sortowanie (stabilne, O(n log n) typowo)

    // 8) Wyświetlić stan listy
    printList(lst, "Stan listy po sortowaniu rosnacym");

    // 9) Zastosować sortowanie odwrotne (malejąco)
    std::cout << "Operacja: sortowanie listy malejaco (odwrotne).\n";
    // Możemy posortować z wykorzystaniem komparatora std::greater<int>()
    lst.sort(std::greater<int>());

    // 10) Wyświetlić stan listy
    printList(lst, "Stan listy po sortowaniu malejacym");

    std::cout << "Koniec programu.\n";
    return 0;
}