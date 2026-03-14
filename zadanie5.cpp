#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>

// Program przechowuje informacje o przedmiotach w magazynie firmy wysylkowej.
// Główne kategorie przedmiotów: komputery, telefony, tablety, odtwarzacze BR.
// Każdy przedmiot ma: kategorię, nazwę (model), rozmiar (opisowy), wartość (PLN) oraz datę sprowadzenia.
// Program wykonuje dwie główne operacje:
// a) wyświetla w przejrzysty sposób wszystkie przedmioty (podprogram printInventory)
// b) pozwala dodać nową pozycję do magazynu i wyświetla listę po aktualizacji (podprogram addItem)

// Typ wyliczeniowy reprezentujący kategorię przedmiotu.
enum class Category {
    Computer = 1,
    Phone,
    Tablet,
    BRPlayer
};

// Struktura reprezentująca datę (dzień, miesiąc, rok).
struct Date {
    int day;
    int month;
    int year;
};

// Struktura reprezentująca pojedynczy przedmiot magazynowy.
struct Item {
    Category category;   // kategoria (enum)
    std::string name;    // nazwa/model
    std::string size;    // rozmiar/opis (np. "30x20x3 cm")
    double value;        // wartość (np. w PLN)
    Date arrival;        // data sprowadzenia do magazynu
};

// Pomocnicza funkcja konwertująca kategorię na czytelny napis.
std::string categoryToString(Category c) {
    switch (c) {
    case Category::Computer: return "Komputer";
    case Category::Phone:    return "Telefon";
    case Category::Tablet:   return "Tablet";
    case Category::BRPlayer: return "Odtwarzacz BR";
    default:                 return "Nieznana kategoria";
    }
}

// Funkcja bezpiecznego wczytywania całkowitej liczby z przedziału [minVal, maxVal].
// W przypadku nieprawidłowych danych użytkownik zostanie poproszony ponownie.
int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    int x;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x) {
            if (x >= minVal && x <= maxVal) {
                // skonsumuj znak końca linii pozostały w buforze
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return x;
            }
            std::cout << "Wartosc spoza zakresu [" << minVal << "-" << maxVal << "]. Sprobuj ponownie.\n";
        }
        else {
            std::cout << "Nieprawidlowe dane. Prosze podac liczbe calkowita.\n";
            // wyczysc bledny stan i pomiń resztę linii
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

// Funkcja bezpiecznego wczytywania zmiennoprzecinkowej wartości (double).
double readDouble(const std::string& prompt) {
    double x;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return x;
        }
        else {
            std::cout << "Nieprawidlowe dane. Prosze podac liczbe (np. 1234.56).\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

// Funkcja bezpiecznego wczytania całego wiersza tekstu (używana do nazwy i rozmiaru).
std::string readLine(const std::string& prompt) {
    std::string s;
    std::cout << prompt;
    std::getline(std::cin, s);
    // Jeśli bufor był wcześniej pusty (np. po numeric read) i getline zwróci pusty string,
    // poproś ponownie, aż użytkownik poda coś (trim można dodać, ale tu prosta walidacja).
    while (s.empty()) {
        std::cout << "Wprowadz niepusty tekst: ";
        std::getline(std::cin, s);
    }
    return s;
}

// Podprogram a): wypisuje wszystkie przedmioty w magazynie w czytelnej formie.
// Przyjmuje referencję do wektora elementów.
void printInventory(const std::vector<Item>& inv) {
    std::cout << "\n---- Stan magazynu (" << inv.size() << " pozycji) ----\n";
    if (inv.empty()) {
        std::cout << "(magazyn pusty)\n";
        return;
    }
    // Nagłówek tabeli
    std::cout << std::left << std::setw(15) << "Kategoria"
        << std::setw(30) << "Nazwa/Model"
        << std::setw(15) << "Rozmiar"
        << std::setw(12) << "Wartosc[PLN]"
        << "Data sprowadzenia\n";
    std::cout << std::string(80, '-') << "\n";
    // Wypisz każdy element
    for (const auto& it : inv) {
        std::cout << std::left << std::setw(15) << categoryToString(it.category)
            << std::setw(30) << it.name
            << std::setw(15) << it.size
            << std::right << std::setw(10) << std::fixed << std::setprecision(2) << it.value
            << "  "
            << std::to_string(it.arrival.day) << "."
            << std::to_string(it.arrival.month) << "."
            << std::to_string(it.arrival.year)
            << "\n";
        // Przywróć wyrównanie na lewo dla następnego wiersza
        std::cout << std::left;
    }
    std::cout << "----------------------------------------------\n\n";
}

// Podprogram b): pozwala dodać nową pozycję do magazynu.
// Wczytuje od użytkownika wszystkie pola struktury Item, waliduje dane i dopisuje element.
void addItem(std::vector<Item>& inv) {
    std::cout << "---- Dodawanie nowej pozycji do magazynu ----\n";
    // Wybór kategorii (enum)
    std::cout << "Wybierz kategorie przedmiotu:\n";
    std::cout << "1) Komputer\n2) Telefon\n3) Tablet\n4) Odtwarzacz BR\n";
    int cat = readIntInRange("Podaj numer kategorii (1-4): ", 1, 4);
    Category category = static_cast<Category>(cat);

    // Nazwa/model (string)
    std::string name = readLine("Podaj nazwe/model przedmiotu: ");

    // Rozmiar/Opis (string)
    std::string size = readLine("Podaj rozmiar/opis (np. '30x20x3 cm' lub '10 cali'): ");

    // Wartość (double)
    double value = readDouble("Podaj wartosc przedmiotu w PLN (np. 1299.99): ");

    // Data sprowadzenia: wczytamy dzień, miesiąc, rok osobno i wykonamy podstawową walidację.
    int day = readIntInRange("Podaj dzien sprowadzenia (1-31): ", 1, 31);
    int month = readIntInRange("Podaj miesiac sprowadzenia (1-12): ", 1, 12);
    int year = readIntInRange("Podaj rok sprowadzenia (np. 2023): ", 1900, 3000);

    Item newItem;
    newItem.category = category;
    newItem.name = name;
    newItem.size = size;
    newItem.value = value;
    newItem.arrival = Date{ day, month, year };

    inv.push_back(newItem);
    std::cout << "Nowa pozycja zostala dodana do magazynu.\n\n";
}

int main() {
    // Przygotowanie początkowego stanu magazynu (kilka przykładowych pozycji,
    // tak by program od razu miał czym operować).
    std::vector<Item> inventory;

    inventory.push_back(Item{
        Category::Computer,
        "Dell XPS 13",
        "30x20x1.5 cm",
        4999.00,
        Date{12, 1, 2024}
        });
    inventory.push_back(Item{
        Category::Phone,
        "iPhone 13",
        "14.7x7.1x0.7 cm",
        3299.00,
        Date{5, 2, 2024}
        });
    inventory.push_back(Item{
        Category::Tablet,
        "iPad Air",
        "24x17x0.6 cm",
        3299.00,
        Date{20, 3, 2024}
        });
    inventory.push_back(Item{
        Category::BRPlayer,
        "Sony BDP-S6700",
        "43x26x6 cm",
        699.00,
        Date{2, 4, 2024}
        });

    // Podprogram a): wypisz wszystkie przedmioty (stan poczatkowy).
    std::cout << "=== Poczatkowy stan magazynu ===\n";
    printInventory(inventory);

    // Podprogram b): dodaj nową pozycję, a następnie wypisz zaktualizowany stan.
    addItem(inventory);

    std::cout << "=== Stan magazynu po dodaniu nowej pozycji ===\n";
    printInventory(inventory);

    std::cout << "Koniec programu.\n";
    return 0;
}