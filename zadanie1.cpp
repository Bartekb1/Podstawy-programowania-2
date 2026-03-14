#include <iostream>
#include <vector>
#include <limits>

// Program implementuje prosty stos (LIFO) oparty na std::vector<int>.
// Przy uruchomieniu programu na stosie znajduje się już jedna liczba,
// dodana bezpośrednio w kodzie (tak, jak w wymaganiu).
//
// Dostępne operacje (menu):
// 1. Push  - doda nową liczbę podaną przez użytkownika na szczyt stosu
// 2. Pop   - usunie i wyświetli liczbę ze szczytu stosu (jeśli stos nie jest pusty)
// 3. Size  - wyświetli liczbę elementów na stosie
// 4. Empty - sprawdzi, czy stos jest pusty
// 5. Zakończenie programu - wyjście z pętli i zakończenie programu
//
// Po każdej operacji program ponownie wyświetla menu i oczekuje wyboru.

void showMainMenu()
{
    // Wyświetlenie opisu i opcji menu zgodnie z wymaganiem
    std::cout << "Menu glowne stosu (opis operacji):\n";
    std::cout << "1. Push  - dodaj liczbe na stos (uzytkownik podaje liczbe)\n";
    std::cout << "2. Pop   - usun i wyswietl liczbe ze szczytu stosu\n";
    std::cout << "3. Size  - wyswietl liczbe elementow na stosie\n";
    std::cout << "4. Empty - sprawdz czy stos jest pusty\n";
    std::cout << "5. Zakoncz program\n";
    std::cout << "Wybierz operacje (1-5): ";
}

// Bezpieczne wczytanie liczby typu int z wejścia.
// Jeśli użytkownik poda dane nie będące liczbą, funkcja oczyści wejście i poprosi ponownie.
int readInt()
{
    int value;
    while (true) {
        if (std::cin >> value) {
            // poprawne odczytanie
            return value;
        }
        else {
            // błąd odczytu (np. podano tekst). Oczyść stan strumienia i pomin niepoprawne dane.
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Niepoprawna wartosc. Podaj liczbe calkowita: ";
        }
    }
}

int main()
{
    // Reprezentacja stosu jako wektor całkowitych.
    // Korzystamy z vector, gdzie koniec wektora odpowiada szczytowi stosu.
    std::vector<int> stack;

    // Wymóg: "Ostatnią liczbę na stosie (należy jedną dodać w kodzie programu)".
    // Dodajemy tutaj jedną liczbę na starcie — można zmienić tę wartość w kodzie.
    const int hardcodedInitial = 7; // <-- tu można zmienić wartość "ostatniej liczby"
    stack.push_back(hardcodedInitial);

    // Wyświetlenie informacji o ostatniej (szczytowej) liczbie na stosie.
    std::cout << "Ostatnia liczba na stosie (dodana w kodzie programu): "
        << stack.back() << "\n\n";

    // Główna pętla programu: pokazuje menu, odczytuje wybór i wykonuje operację.
    while (true) {
        showMainMenu();

        int choice = readInt();

        switch (choice) {
        case 1: { // Push
            std::cout << "Podaj liczbe do dodania na stos: ";
            int x = readInt();
            stack.push_back(x);
            std::cout << "Dodano " << x << " na stos.\n\n";
            break;
        }
        case 2: { // Pop
            if (stack.empty()) {
                std::cout << "Stos jest pusty. Brak elementu do usuniecia.\n\n";
            }
            else {
                int top = stack.back();       // pobranie elementu ze szczytu
                stack.pop_back();             // usuniecie elementu
                std::cout << "Usunieto ze stosu: " << top << "\n\n";
            }
            break;
        }
        case 3: { // Size
            std::cout << "Rozmiar stosu: " << stack.size() << "\n\n";
            break;
        }
        case 4: { // Empty
            std::cout << "Stos jest " << (stack.empty() ? "pusty.\n\n" : "nie jest pusty.\n\n");
            break;
        }
        case 5: { // Exit
            std::cout << "Koniec programu.\n";
            return 0;
        }
        default: {
            std::cout << "Niepoprawny wybor. Wybierz opcje 1-5.\n\n";
            break;
        }
        }
    }

    return 0;
}