#include <iostream>
#include <string>
#include <ctime>
using namespace std;

class Worker {
private:
    string name;
    string position;
    int yearStart;
    double salary;

public:
    explicit Worker(const string& n = "", const string& p = "", int y = 0, double s = 0)
        : name(n), position(p), yearStart(y), salary(s) {
    }

    void input() {
        cout << "Enter full name: ";
        getline(cin, name);
        cout << "Enter position: ";
        getline(cin, position);
        cout << "Enter year of employment: ";
        cin >> yearStart;
        cout << "Enter salary: ";
        cin >> salary;
        cin.ignore();
    }

    void show() const {
        cout << "Full name: " << name
            << "\nPosition: " << position
            << "\nYear of employment: " << yearStart
            << "\nSalary: " << salary << " UAH\n";
        cout << "-----------------------------\n";
    }

    int getExperience() const {
        time_t t = time(nullptr);
        tm now;
        localtime_s(&now, &t);
        int currentYear = now.tm_year + 1900;
        return currentYear - yearStart;
    }

    double getSalary() const { return salary; }
    string getPosition() const { return position; }
};

int main() {
    setlocale(LC_ALL, "uk_UA.UTF-8");

    int n;
    cout << "Enter number of workers: ";
    cin >> n;
    cin.ignore();

    Worker* arr = new Worker[n];

    cout << "\n=== Data Input ===\n";
    for (int i = 0; i < n; ++i) {
        cout << "\nWorker #" << i + 1 << ":\n";
        arr[i].input();
    }

    int minYears;
    cout << "\nEnter minimum experience (years): ";
    cin >> minYears;

    cout << "\nWorkers with experience more than " << minYears << " years:\n";
    for (int i = 0; i < n; ++i) {
        if (arr[i].getExperience() > minYears)
            arr[i].show();
    }

    double minSalary;
    cout << "\nEnter minimum salary: ";
    cin >> minSalary;

    cout << "\nWorkers with salary more than " << minSalary << " UAH:\n";
    for (int i = 0; i < n; ++i) {
        if (arr[i].getSalary() > minSalary)
            arr[i].show();
    }

    cin.ignore();
    string pos;
    cout << "\nEnter position to search: ";
    getline(cin, pos);

    cout << "\nWorkers with position \"" << pos << "\":\n";
    for (int i = 0; i < n; ++i) {
        if (arr[i].getPosition() == pos)
            arr[i].show();
    }
    delete[] arr;
    return 0;
}