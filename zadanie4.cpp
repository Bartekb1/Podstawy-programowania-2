#include <iostream>
#include <limits>
#include <string>

// Program poprosi użytkownika o wybranie ulubionego filmu spośród dostępnych opcji.
// Wykorzystamy typ wyliczeniowy (enum class) do reprezentacji wyboru użytkownika.

// Definicja typu wyliczeniowego reprezentującego dostępne filmy.
// Przypisujemy jawne wartości zaczynając od 1, żeby pasowały do numeracji w menu.
enum class Movie : int {
    Shawshank = 1,
    Godfather = 2,
    ForrestGump = 3,
    GroundhogDay = 4,
    HomeAlone = 5,
    TheMask = 6,
    BladeRunner = 7,
    Matrix = 8,
    Interstellar = 9,
    NoneOfTheAbove = 10
};

// Funkcja pomocnicza do bezpiecznego wczytania liczby całkowitej.
// Jeżeli użytkownik poda nie-liczbę, funkcja czyści błąd wejścia i prosi ponownie.
int readInt() {
    int value;
    while (true) {
        if (std::cin >> value) {
            // poprawny odczyt
            return value;
        }
        // Błąd: np. wpisano tekst zamiast liczby
        std::cin.clear(); // wyczyść flagi błędu
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // pomiń złe wejście
        std::cout << "Nieprawidlowe dane. Prosze podac liczbe odpowiadajaca wyborowi: ";
    }
}

int main() {
    // Opis autorowego ulubionego filmu (ustawiamy tutaj "ulubiony film autora programu"):
    const Movie authorsFavorite = Movie::Interstellar;

    // Wypisanie powitania i listy dostępnych filmów (menu) pogrupowanych według gatunków.
    std::cout << "Wybierz swoj ulubiony film spośród ponizszych gatunkow/tytulow:\n";
    std::cout << "Gatunek: Dramat\n";
    std::cout << " 1. Skazani na Shawshank\n";
    std::cout << " 2. Ojciec chrzestny\n";
    std::cout << " 3. Forrest Gump\n";
    std::cout << "Gatunek: Komedia\n";
    std::cout << " 4. Dzien swistaka\n";
    std::cout << " 5. Kevin sam w domu\n";
    std::cout << " 6. Maska\n";
    std::cout << "Gatunek: Science Fiction\n";
    std::cout << " 7. Blade Runner\n";
    std::cout << " 8. The Matrix\n";
    std::cout << " 9. Interstellar\n";
    std::cout << "10. Zaden z wymienionych\n";
    std::cout << "Podaj numer opcji (1-10): ";

    // Wczytanie wyboru z walidacją typu wejścia (int) i zakresu.
    Movie userChoice;
    while (true) {
        int choice = readInt(); // bezpieczne wczytanie liczby
        if (choice >= static_cast<int>(Movie::Shawshank) && choice <= static_cast<int>(Movie::NoneOfTheAbove)) {
            userChoice = static_cast<Movie>(choice);
            break;
        }
        else {
            // Niepoprawny zakres — wypisz komunikat i poproś ponownie.
            std::cout << "Nieprawidlowy wybor. Prosze wybrac opcje 1-10: ";
        }
    }

    // Wyświetlenie, co użytkownik wybrał (czytelny tekst).
    std::string chosenText;
    switch (userChoice) {
    case Movie::Shawshank:    chosenText = "Skazani na Shawshank"; break;
    case Movie::Godfather:    chosenText = "Ojciec chrzestny"; break;
    case Movie::ForrestGump:  chosenText = "Forrest Gump"; break;
    case Movie::GroundhogDay: chosenText = "Dzien swistaka"; break;
    case Movie::HomeAlone:    chosenText = "Kevin sam w domu"; break;
    case Movie::TheMask:      chosenText = "Maska"; break;
    case Movie::BladeRunner:  chosenText = "Blade Runner"; break;
    case Movie::Matrix:       chosenText = "The Matrix"; break;
    case Movie::Interstellar: chosenText = "Interstellar"; break;
    case Movie::NoneOfTheAbove: chosenText = "Zaden z wymienionych"; break;
    }
    std::cout << "Wybrales: " << chosenText << "\n";

    // Porównanie z ulubionym filmem autora i wypisanie wyniku.
    if (userChoice == authorsFavorite) {
        std::cout << "Gratulacje — lubisz ten sam film co autor programu.\n";
    }
    else {
        // Jeśli użytkownik wybrał "Żaden z wymienionych", lub inny tytuł.
        std::cout << "Nie, nie lubisz tego samego filmu co autor programu.\n";
        // (opcjonalnie: wyświetlamy jaki jest ulubiony filmu autora)
        std::cout << "Ulubiony film autora programu to: ";
        switch (authorsFavorite) {
        case Movie::Shawshank:    std::cout << "Skazani na Shawshank\n"; break;
        case Movie::Godfather:    std::cout << "Ojciec chrzestny\n"; break;
        case Movie::ForrestGump:  std::cout << "Forrest Gump\n"; break;
        case Movie::GroundhogDay: std::cout << "Dzien swistaka\n"; break;
        case Movie::HomeAlone:    std::cout << "Kevin sam w domu\n"; break;
        case Movie::TheMask:      std::cout << "Maska\n"; break;
        case Movie::BladeRunner:  std::cout << "Blade Runner\n"; break;
        case Movie::Matrix:       std::cout << "The Matrix\n"; break;
        case Movie::Interstellar: std::cout << "Interstellar\n"; break;
        default:                   std::cout << "nieznany\n"; break;
        }
    }

    return 0;
}