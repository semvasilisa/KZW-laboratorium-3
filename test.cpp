#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <fstream> 

using namespace std;

struct City {
    int id;
    double x, y;
};

// odlegość pomiędzy miastami a i b
double distance(const City& a, const City& b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

// długość trasy
double routeLength(const vector<int>& route, const vector<City>& cities) {
    double total = 0;
    int n = route.size();
    for (int i = 0; i < n; i++) {
        int from = route[i];
        int to = route[(i + 1) % n]; // ostatni łączy się z pierwszym
        total += distance(cities[from], cities[to]);
    }
    return total;
}

// sprawdzamy skrzyżowania, skukamy t i u dla wzorów
double cross(double ax, double ay, double bx, double by) {
    return ax * by - ay * bx;
}

// czy dwa odcinki (a,b) i (c,d) się przecinają
bool segmentsIntersect(const City& a, const City& b, const City& c, const City& d) {
    // punkt na odcinky AB = A + t * (B - A), punkt na oscinku CD = C + u * (D - C)
    double d1x = b.x - a.x, d1y = b.y - a.y;
    double d2x = d.x - c.x, d2y = d.y - c.y;
    double denom = cross(d1x, d1y, d2x, d2y); // czym bliżej do 0 tym mniej prawdopodobieństwo przecinania, bo odcinki są prawie równoległe
    if (fabs(denom) < 1e-10) return false; // równoległe

    double t = cross(c.x - a.x, c.y - a.y, d2x, d2y) / denom;
    double u = cross(c.x - a.x, c.y - a.y, d1x, d1y) / denom;

    // przecinanie jest tylko jeśli t i u są w przedziale (0, 1)
    return t > 1e-10 && t < 1 - 1e-10 && u > 1e-10 && u < 1 - 1e-10;
}

// usuwamy przecinania z trasy
void removeCrossings(vector<int>& route, const vector<City>& cities) {
    int n = route.size();
    bool improved = true;
    while (improved) {
        improved = false;
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 2; j < n; j++) {
                if (i == 0 && j == n - 1) continue; // pierwszy i ostatni odcinek nie mogą się przecinać, bo łączą się ze sobą

                int a = route[i], b = route[i + 1];
                int c = route[j], d = route[(j + 1) % n];

                if (segmentsIntersect(cities[a], cities[b], cities[c], cities[d])) {
                    // jeśli odcinki się przecinają, to odwracamy fragment trasy między i+1 a j
                    reverse(route.begin() + i + 1, route.begin() + j + 1);
                    improved = true;
                }
            }
        }
    }
}

int main() {
    srand(time(0)); // losowość w symulowanym odżywaniu

    vector<City> cities;
    ifstream file("kroA100.tsp");
 
    if (!file.is_open()) {
        cout << "Error opening kroA100.tsp" << endl;
        return 1;
    }
 
    int id;
    double x, y;
    while (file >> id >> x >> y) {
        City c;
        c.id = id;
        c.x = x;
        c.y = y;
        cities.push_back(c);
    }
    file.close();
 
    if (cities.empty()) {
        cout << "Error: file is empty or has wrong format" << endl;
        return 1;
    }
 
    cout << "Cities loaded: " << cities.size() << endl;

    int n = cities.size();

    // miasta po kolei
    vector<int> currentRoute(n);
    for (int i = 0; i < n; i++) currentRoute[i] = i;

    // dalej ustawiamy miasta w losowej kolejności
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(currentRoute[i], currentRoute[j]);
    }

    // liczymy długość trasy
    double currentLength = routeLength(currentRoute, cities);

    // zapamiętujemy najlepszą trasę i jej długość
    vector<int> bestRoute = currentRoute;
    double bestLength = currentLength; 

    // parametry algorytmu 
    double temperature = 2000.0;  // temp początkowa
    double coolingRate = 0.995;   // chłodzenie
    double minTemperature = 0.1;  // koniec chłodzenia
    int stepsPerTemp = 100;       // iłość powtórzeń na każdej temperaturze

    ofstream logFile("animation_data.txt"); // tworzymy plik do zapisu danych do animacji

    ofstream routeLog("route_snapshots.txt");
    routeLog << n << "\n";
    for (int i = 0; i < n; i++) {
        routeLog << cities[i].x << " " << cities[i].y << "\n";
    }
    routeLog << "---\n";

    int totalStep = 0;

    while (temperature > minTemperature) {
        for (int step = 0; step < stepsPerTemp; step++) {
            totalStep++;

            // wybieramy losowo dwa miasta i zmieniamy pozycję
            int i = rand() % n;
            int j = rand() % n;
            while (j == i) j = rand() % n; // jeśli jedno misto dwa razy, znowu losujemy

            // tworzymy nową trasę po zamianę dwóch miast
            vector<int> newRoute = currentRoute;
            swap(newRoute[i], newRoute[j]);

            double newLength = routeLength(newRoute, cities);
            double delta = newLength - currentLength; 

            // jeśli delta<0 nowa trasa jest krótsza i akceptujemy ją
            if (delta < 0) {
                // akceptujemy krótszą trasę
                currentRoute = newRoute;
                currentLength = newLength;
            } else {
                // liczymy prawdopodobieństwo akceptacji gorszej trasy
                double p = exp(-delta / temperature);
                double r = (double)rand() / RAND_MAX; // liczba pomiędzy 0 a 1
                // jeśli r < p, akceptujemy gorszą trasę z prawdopodobieństwem p
                if (r < p) {
                    currentRoute = newRoute;
                    currentLength = newLength;
                }
                logFile << temperature << " " << delta << " " << p << "\n"; // zapisujemy dane do animacji: temperatura, pogorszenie trasy i prawdopodobieństwo akceptacji
            }

            // zapamiętujemy najlepszy wynik
            if (currentLength < bestLength) {
                bestRoute = currentRoute;
                bestLength = currentLength;
            }

            if (totalStep % 500 == 0) {
                vector<int> snapshot = bestRoute;
                removeCrossings(snapshot, cities);
                double snapshotLength = routeLength(snapshot, cities);
                routeLog << snapshotLength << "\n";
                for (int k = 0; k < n; k++) {
                    routeLog << snapshot[k];
                    if (k < n - 1) routeLog << " ";
                }
                routeLog << "\n";
            }
        }

        // zmniejszamy temperaturę na następny etap
        temperature *= coolingRate;
    }

    logFile.close(); 

    // usuwamy przecinania z najlepszej trasy
    removeCrossings(bestRoute, cities);
    bestLength = routeLength(bestRoute, cities);

    routeLog << bestLength << "\n";
    for (int k = 0; k < n; k++) {
        routeLog << bestRoute[k];
        if (k < n - 1) routeLog << " ";
    }
    routeLog << "\n";
    routeLog.close();

    cout << "Best route:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "  City " << cities[bestRoute[i]].id
             << " (" << cities[bestRoute[i]].x << ", " << cities[bestRoute[i]].y << ")" << endl;
    }
    cout << " return to city " << cities[bestRoute[0]].id << endl;
    cout << "\nLength of the route: " << bestLength << endl;

    return 0;
}