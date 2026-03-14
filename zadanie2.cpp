#include <iostream>
#include <queue>
#include <vector>
#include <limits>
#include <optional>

// Funkcja bezpiecznego wczytania liczby całkowitej z wejścia.
// W pętli prosi ponownie, gdy użytkownik poda niepoprawne dane.
int readInt() {
    int value;
    while (true) {
        if (std::cin >> value) return value;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Niepoprawna wartosc. Podaj liczbe calkowita: ";
    }
}

// Funkcja zwracająca "ostatni element kolejki priorytetowej".
// Interpretacja: element o najniższym priorytecie (dla standardowej max-heap
// jest to minimalna wartość). Ponieważ std::priority_queue nie udostępnia
// iteracji, kopiujemy kolejkę i wypychamy elementy aż do pustej kolejki;
// ostatni pobrany element to element o najniższym priorytecie.
// Zwracamy std::optional<int> — std::nullopt gdy kolejka jest pusta.
std::optional<int> getLastElement(std::priority_queue<int> pq) {
    if (pq.empty()) return std::nullopt;
    int last = pq.top();
    while (!pq.empty()) {
        last = pq.top();
        pq.pop();
    }
    return last;
}

// Wyświetlenie menu głównego z opisami operacji.
void showMenu() {
    std::cout << "Menu glowne kolejki (opis operacji):\n";
    std::cout << "1. Push  - dodaj liczbe do kolejki (uzytkownik podaje liczbe)\n";
    std::cout << "2. Pop   - usun element o najwyzszym priorytecie (top)\n";
    std::cout << "3. Size  - wyswietl liczbe elementow w kolejce\n";
    std::cout << "4. Empty - sprawdz czy kolejka jest pusta\n";
    std::cout << "5. Zakoncz program\n";
    std::cout << "Wybierz operacje (1-5): ";
}

int main() {
    // Uzywamy standardowej kolejki priorytetowej (max-heap):
    // element o najwiekszej wartosci ma najwiekszy priorytet.
    std::priority_queue<int> pq;

    // Wymóg: na starcie program powinien mieć 3 elementy dodane w kodzie.
    // Można tu zmienić te trzy liczby wedle potrzeb.
    pq.push(15);
    pq.push(7);
    pq.push(23);

    // Po uruchomieniu program wyświetla "ostatni element kolejki".
    std::optional<int> last = getLastElement(pq);
    if (last.has_value()) {
        std::cout << "Ostatni element kolejki (element o najnizszym priorytecie): "
            << last.value() << "\n\n";
    }
    else {
        std::cout << "Kolejka jest pusta.\n\n";
    }

    // Główna pętla obsługi menu.
    while (true) {
        showMenu();
        int choice = readInt();

        switch (choice) {
        case 1: { // Push
            std::cout << "Podaj liczbe do dodania do kolejki: ";
            int x = readInt();
            pq.push(x);
            std::cout << "Dodano " << x << " do kolejki.\n";

            // Po dodaniu wyświetlamy jej "ostatni element".
            last = getLastElement(pq);
            if (last.has_value()) {
                std::cout << "Ostatni element kolejki po dodaniu: " << last.value() << "\n\n";
            }
            else {
                std::cout << "Kolejka jest pusta.\n\n";
            }
            break;
        }

        case 2: { // Pop
            if (pq.empty()) {
                std::cout << "Kolejka jest pusta. Brak elementu do usuniecia.\n\n";
            }
            else {
                int top = pq.top(); // pobieramy element o najwyższym priorytecie
                pq.pop();           // usuwamy go
                std::cout << "Usunieto element o najwyzszym priorytecie: " << top << "\n";

                // Po usunięciu wyświetlamy "ostatni element".
                last = getLastElement(pq);
                if (last.has_value()) {
                    std::cout << "Ostatni element kolejki po usunieciu: " << last.value() << "\n\n";
                }
                else {
                    std::cout << "Kolejka jest teraz pusta.\n\n";
                }
            }
            break;
        }

        case 3: { // Size
            std::cout << "Rozmiar kolejki: " << pq.size() << "\n\n";
            break;
        }

        case 4: { // Empty
            std::cout << "Kolejka jest " << (pq.empty() ? "pusta.\n\n" : "nie jest pusta.\n\n");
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
        // Po wykonaniu danej operacji program powróci do początku pętli,
        // gdzie (jeśli użytkownik chce) zostanie wyświetlone menu ponownie.
    }

    return 0;
}