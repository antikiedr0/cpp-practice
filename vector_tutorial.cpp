// PORADNIK: std::vector w C++
//
// Kompilacja i uruchomienie:
//   g++ -std=c++17 -Wall -Wextra vector_tutorial.cpp -o vector_tutorial && ./vector_tutorial
//
// Każda sekcja to osobna funkcja. Czytaj kod od góry i porównuj z tym, co wypisuje program.

#include <algorithm>  // sort, find, reverse, remove_if, min_element...
#include <iostream>
#include <numeric>    // accumulate
#include <string>
#include <vector>

// Pomocnicza funkcja do wypisywania vectora.
// const& = nie kopiujemy vectora i obiecujemy go nie zmieniać (patrz sekcja 7).
void print(const std::string &name, const std::vector<int> &v) {
    std::cout << name << " = [";
    for (size_t i = 0; i < v.size(); i++) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]  (size=" << v.size() << ", capacity=" << v.capacity() << ")\n";
}

void header(const std::string &title) {
    std::cout << "\n=== " << title << " ===\n";
}

// ---------------------------------------------------------------------------
// 1. TWORZENIE
// ---------------------------------------------------------------------------
// std::vector to dynamiczna tablica: rośnie i maleje w trakcie działania programu,
// a elementy leżą w pamięci jeden za drugim (jak w zwykłej tablicy).
void section1_creating() {
    header("1. Tworzenie");

    std::vector<int> empty;                  // pusty vector
    std::vector<int> a = {1, 2, 3, 4, 5};    // lista inicjalizacyjna
    std::vector<int> zeros(5);               // 5 elementów, każdy = 0
    std::vector<int> sevens(5, 7);           // 5 elementów, każdy = 7
    std::vector<int> copy = a;               // KOPIA (głęboka) - zmiana copy nie rusza a
    std::vector<int> part(a.begin() + 1, a.begin() + 4);  // z zakresu [1, 4) -> {2, 3, 4}

    print("empty ", empty);
    print("a     ", a);
    print("zeros ", zeros);
    print("sevens", sevens);
    print("copy  ", copy);
    print("part  ", part);

    // UWAGA: nawiasy () i {} to nie to samo!
    std::vector<int> x(3, 1);  // 3 elementy o wartości 1  -> {1, 1, 1}
    std::vector<int> y{3, 1};  // 2 elementy: 3 oraz 1     -> {3, 1}
    print("x(3, 1)", x);
    print("y{3, 1}", y);

    std::cout << "empty.empty() = " << std::boolalpha << empty.empty() << "\n";
}

// ---------------------------------------------------------------------------
// 2. DOSTĘP DO ELEMENTÓW
// ---------------------------------------------------------------------------
void section2_access() {
    header("2. Dostęp do elementów");

    std::vector<int> v = {10, 20, 30, 40, 50};

    std::cout << "v[0]      = " << v[0] << "\n";       // bez sprawdzania zakresu (szybkie)
    std::cout << "v.at(1)   = " << v.at(1) << "\n";     // ze sprawdzaniem zakresu
    std::cout << "v.front() = " << v.front() << "\n";   // pierwszy
    std::cout << "v.back()  = " << v.back() << "\n";    // ostatni

    v[2] = 99;  // zapis też działa
    print("v", v);

    // v[10] to niezdefiniowane zachowanie (UB): program może "działać", wywalić się
    // albo zwrócić śmieci. v.at(10) rzuca wyjątek std::out_of_range, który da się złapać.
    // (Tekst e.what() zależy od kompilatora - na clang/libc++ to po prostu "vector".)
    try {
        std::cout << v.at(10) << "\n";
    } catch (const std::out_of_range &e) {
        std::cout << "at(10) rzucil wyjatek: " << e.what() << "\n";
    }

    // front()/back() na PUSTYM vectorze to też UB - sprawdzaj empty().
    // v.data() zwraca surowy wskaźnik do tablicy (przydatne przy API w stylu C).
    int *raw = v.data();
    std::cout << "raw[1] = " << raw[1] << "\n";
}

// ---------------------------------------------------------------------------
// 3. DODAWANIE I USUWANIE
// ---------------------------------------------------------------------------
void section3_modifying() {
    header("3. Dodawanie i usuwanie");

    std::vector<int> v;

    v.push_back(1);   // dopisz na końcu (szybkie, O(1) zamortyzowane)
    v.push_back(2);
    v.push_back(3);
    print("po push_back x3", v);

    v.pop_back();     // usuń ostatni (nic nie zwraca!)
    print("po pop_back    ", v);

    v.insert(v.begin(), 100);       // wstaw na początku (O(n) - reszta się przesuwa)
    print("insert na pocz.", v);

    v.insert(v.begin() + 1, 200);   // wstaw na pozycji 1
    print("insert na poz.1", v);

    v.erase(v.begin());             // usuń pierwszy element (O(n))
    print("erase pierwszy", v);

    v.erase(v.begin(), v.begin() + 1);  // usuń zakres [0, 1)
    print("erase zakres  ", v);

    v.clear();                      // usuń wszystko (size = 0, ale capacity zostaje!)
    print("po clear      ", v);

    // emplace_back tworzy obiekt "na miejscu" - przydatne przy typach z konstruktorem.
    std::vector<std::pair<std::string, int>> people;
    people.push_back({"Ala", 20});        // tworzy pair, potem kopiuje/przenosi
    people.emplace_back("Ola", 25);       // przekazuje argumenty prosto do konstruktora
    std::cout << "people: " << people[0].first << ", " << people[1].first << "\n";

    // resize zmienia rozmiar: dopełnia zerami albo obcina.
    std::vector<int> r = {1, 2, 3};
    r.resize(5);
    print("resize(5)     ", r);
    r.resize(2);
    print("resize(2)     ", r);
}

// ---------------------------------------------------------------------------
// 4. SIZE vs CAPACITY
// ---------------------------------------------------------------------------
// size()     = ile elementów jest w vectorze
// capacity() = ile zmieści się bez ponownej alokacji pamięci
// Gdy capacity się kończy, vector alokuje nową, większą tablicę (zwykle x2)
// i kopiuje/przenosi do niej wszystkie elementy - to kosztowne.
// Konkretne wartości capacity zależą od kompilatora (tu: 1, 2, 4, 8...; MSVC rośnie x1.5).
void section4_capacity() {
    header("4. size vs capacity");

    std::vector<int> v;
    size_t last = v.capacity();
    std::cout << "Obserwuj kiedy capacity rosnie:\n";
    for (int i = 0; i < 20; i++) {
        v.push_back(i);
        if (v.capacity() != last) {
            last = v.capacity();
            std::cout << "  size=" << v.size() << " -> capacity=" << v.capacity() << "\n";
        }
    }

    // Jeśli wiesz ile elementów będzie, zarezerwuj miejsce z góry - unikasz realokacji.
    std::vector<int> w;
    w.reserve(1000);
    std::cout << "po reserve(1000): size=" << w.size() << ", capacity=" << w.capacity() << "\n";

    // reserve NIE zmienia size (nie tworzy elementów), resize - tak.
    // shrink_to_fit() prosi o zwolnienie nadmiarowej pamięci (to tylko prośba).
    w.push_back(1);
    w.shrink_to_fit();
    std::cout << "po shrink_to_fit: size=" << w.size() << ", capacity=" << w.capacity() << "\n";
}

// ---------------------------------------------------------------------------
// 5. ITEROWANIE
// ---------------------------------------------------------------------------
void section5_iterating() {
    header("5. Iterowanie");

    std::vector<int> v = {1, 2, 3, 4, 5};

    // a) klasyczna pętla po indeksie (size_t, bo size() zwraca typ bez znaku)
    std::cout << "indeks:      ";
    for (size_t i = 0; i < v.size(); i++) std::cout << v[i] << " ";
    std::cout << "\n";

    // b) range-based for - najczytelniejsza, gdy nie potrzebujesz indeksu
    std::cout << "range-for:   ";
    for (int x : v) std::cout << x << " ";      // x to KOPIA elementu
    std::cout << "\n";

    // c) przez referencję - możesz modyfikować elementy
    for (int &x : v) x *= 2;
    print("po x*=2 (int&)", v);

    // d) przez const& - bez kopii i bez modyfikacji (dobre dla dużych typów, np. string)
    std::vector<std::string> words = {"ala", "ma", "kota"};
    std::cout << "const&:      ";
    for (const std::string &w : words) std::cout << w << " ";
    std::cout << "\n";

    // e) iteratory - to "wskaźniki" na elementy; potrzebne dla algorytmów i insert/erase
    std::cout << "iteratory:   ";
    for (auto it = v.begin(); it != v.end(); ++it) std::cout << *it << " ";
    std::cout << "\n";

    // f) od tyłu
    std::cout << "od tylu:     ";
    for (auto it = v.rbegin(); it != v.rend(); ++it) std::cout << *it << " ";
    std::cout << "\n";
}

// ---------------------------------------------------------------------------
// 6. ALGORYTMY Z <algorithm> i <numeric>
// ---------------------------------------------------------------------------
void section6_algorithms() {
    header("6. Algorytmy");

    std::vector<int> v = {5, 3, 8, 1, 9, 2, 8};

    std::sort(v.begin(), v.end());                       // rosnąco
    print("sort           ", v);

    std::sort(v.begin(), v.end(), std::greater<int>());  // malejąco
    print("sort malejaco  ", v);

    std::reverse(v.begin(), v.end());
    print("reverse        ", v);

    // find zwraca iterator; gdy nie znajdzie - v.end()
    auto it = std::find(v.begin(), v.end(), 8);
    if (it != v.end()) {
        std::cout << "find(8): indeks " << (it - v.begin()) << "\n";
    }
    std::cout << "count(8) = " << std::count(v.begin(), v.end(), 8) << "\n";

    int sum = std::accumulate(v.begin(), v.end(), 0);
    std::cout << "suma = " << sum << "\n";
    std::cout << "min  = " << *std::min_element(v.begin(), v.end()) << "\n";
    std::cout << "max  = " << *std::max_element(v.begin(), v.end()) << "\n";

    // sort z własnym warunkiem (lambda): parzyste przed nieparzystymi
    std::sort(v.begin(), v.end(), [](int a, int b) {
        if (a % 2 != b % 2) return a % 2 < b % 2;
        return a < b;
    });
    print("parzyste najpierw", v);

    // Usuwanie elementów spełniających warunek.
    // Idiom erase-remove (działa od C++11):
    // remove_if tylko PRZESUWA "dobre" elementy na początek i zwraca nowy koniec -
    // dopiero erase faktycznie skraca vector.
    v.erase(std::remove_if(v.begin(), v.end(), [](int x) { return x % 2 == 0; }), v.end());
    print("bez parzystych ", v);

    // W C++20 to samo jest jedną linijką:
    //   std::erase_if(v, [](int x) { return x % 2 == 0; });

    // Usuń duplikaty: posortuj + unique + erase
    std::vector<int> d = {3, 1, 3, 2, 1, 3};
    std::sort(d.begin(), d.end());
    d.erase(std::unique(d.begin(), d.end()), d.end());
    print("bez duplikatow ", d);
}

// ---------------------------------------------------------------------------
// 7. VECTOR JAKO ARGUMENT I WYNIK FUNKCJI
// ---------------------------------------------------------------------------
int sum_by_value(std::vector<int> v) {          // KOPIUJE cały vector - unikaj
    int s = 0;
    for (int x : v) s += x;
    return s;
}

int sum_by_const_ref(const std::vector<int> &v) {  // bez kopii, bez zmian - domyślny wybór
    int s = 0;
    for (int x : v) s += x;
    return s;
}

void double_all(std::vector<int> &v) {          // zwykła referencja: funkcja MOŻE zmienić vector
    for (int &x : v) x *= 2;
}

std::vector<int> make_squares(int n) {          // zwracanie przez wartość jest tanie (move/RVO)
    std::vector<int> result;
    result.reserve(n);
    for (int i = 1; i <= n; i++) result.push_back(i * i);
    return result;
}

void section7_functions() {
    header("7. Vector w funkcjach");

    std::vector<int> v = {1, 2, 3};
    std::cout << "sum_by_value     = " << sum_by_value(v) << "\n";
    std::cout << "sum_by_const_ref = " << sum_by_const_ref(v) << "\n";

    double_all(v);
    print("po double_all", v);

    std::vector<int> squares = make_squares(6);  // nie martw się o kopiowanie przy return
    print("kwadraty", squares);
}

// ---------------------------------------------------------------------------
// 8. VECTOR WEKTORÓW (2D)
// ---------------------------------------------------------------------------
void section8_2d() {
    header("8. Vector 2D");

    int rows = 3, cols = 4;
    std::vector<std::vector<int>> grid(rows, std::vector<int>(cols, 0));  // 3x4 wypełnione zerami

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            grid[r][c] = r * cols + c;
        }
    }

    for (const auto &row : grid) {
        for (int x : row) std::cout << x << "\t";
        std::cout << "\n";
    }

    // Wiersze mogą mieć różną długość ("jagged array"):
    std::vector<std::vector<int>> triangle;
    for (int i = 1; i <= 4; i++) triangle.push_back(std::vector<int>(i, i));
    for (const auto &row : triangle) {
        for (int x : row) std::cout << x << " ";
        std::cout << "\n";
    }
}

// ---------------------------------------------------------------------------
// 9. TYPOWE PUŁAPKI
// ---------------------------------------------------------------------------
void section9_pitfalls() {
    header("9. Typowe pulapki");

    // (1) size() jest typu size_t (bez znaku). Gdy vector jest pusty, size() - 1 to
    //     ogromna liczba, a nie -1!
    std::vector<int> empty;
    std::cout << "empty.size() - 1 = " << empty.size() - 1 << "   <- niespodzianka\n";
    // Zamiast: for (size_t i = 0; i < v.size() - 1; i++)
    // pisz:    for (size_t i = 0; i + 1 < v.size(); i++)

    // (2) push_back/insert/erase mogą UNIEWAŻNIĆ iteratory, wskaźniki i referencje.
    //     Przy realokacji cała tablica przenosi się w inne miejsce w pamięci.
    std::vector<int> v = {1, 2, 3};
    int *before = &v[0];
    v.reserve(1000);  // wymusza realokację
    std::cout << "adres v[0] przed i po reserve: "
              << (before == &v[0] ? "ten sam" : "INNY (stary wskaznik jest niewazny!)") << "\n";

    // (3) Modyfikowanie vectora w trakcie range-for to błąd:
    //       for (int x : v) if (x == 2) v.push_back(4);   // UB!
    //     Usuwanie w pętli robi się przez erase_if albo przez iterator zwracany z erase:
    std::vector<int> nums = {1, 2, 3, 4, 5, 6};
    for (auto it = nums.begin(); it != nums.end();) {
        if (*it % 2 == 0) {
            it = nums.erase(it);   // erase zwraca iterator na następny element
        } else {
            ++it;                  // przesuwamy tylko gdy nic nie usunęliśmy
        }
    }
    print("bez parzystych (petla)", nums);

    // (4) Przypisanie vector = vector kopiuje wszystko. Żeby przenieść bez kopiowania: std::move.
    std::vector<int> big(1000, 1);
    std::vector<int> stolen = std::move(big);   // big jest teraz "puste, ale poprawne"
    std::cout << "po move: big.size()=" << big.size() << ", stolen.size()=" << stolen.size() << "\n";

    // (5) std::vector<bool> jest specjalizacją, która pakuje bity - nie zwraca prawdziwych
    //     referencji do bool (np. &v[0] nie zadziała). Jeśli to problem, użyj std::vector<char>
    //     albo std::deque<bool>.
}

// ---------------------------------------------------------------------------
// 10. ZŁOŻONOŚĆ (ściąga)
// ---------------------------------------------------------------------------
//   v[i], at(i), front(), back(), size()   O(1)
//   push_back, emplace_back                O(1) zamortyzowane
//   pop_back                               O(1)
//   insert / erase w środku lub na początku O(n)
//   find (szukanie liniowe)                O(n)
//   sort                                   O(n log n)
//
// Kiedy vector, a kiedy coś innego?
//   - Domyślnie ZAWSZE zaczynaj od std::vector - jest szybki dzięki ciągłej pamięci (cache).
//   - Częste wstawianie/usuwanie na początku -> std::deque.
//   - Szybkie wyszukiwanie po kluczu -> std::unordered_map / std::set.
//   - Rozmiar znany w czasie kompilacji -> std::array.

int main() {
    section1_creating();
    section2_access();
    section3_modifying();
    section4_capacity();
    section5_iterating();
    section6_algorithms();
    section7_functions();
    section8_2d();
    section9_pitfalls();

    // ZADANIA DLA CIEBIE (praktyka w practice4.cpp):
    //  1. Napisz funkcję zwracającą vector z liczbami parzystymi z podanego vectora.
    //  2. Napisz funkcję odwracającą vector BEZ użycia std::reverse (dwa indeksy: początek i koniec).
    //  3. Wczytaj z std::cin n liczb do vectora i wypisz ich średnią.
    //  4. Napisz funkcję rozbijającą string na vector<string> po spacjach.
    return 0;
}
