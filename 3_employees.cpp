#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
struct Employee {
    string fullName;
    string position;
    double salary;
};
void inputEmployees(Employee employees[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "\n--- " << i + 1 << "-қызметкердің мәліметтерін енгізу ---" << endl;
        cout << "Аты-жөні: ";
        getline(cin >> ws, employees[i].fullName);
        cout << "Лауазымы: ";
        getline(cin, employees[i].position);
        while (true) {
            cout << "Жалақысы: ";
            if (cin >> employees[i].salary && employees[i].salary >= 0) {
                cin.ignore(10000, '\n');
                break;
            } else {
                cout << "[Қате]: Жалақы теріс емес сан болуы керек! Қайта енгізіңіз.\n";
                cin.clear();
                while (cin.get() != '\n');
            }
        }
    }
}
double calculateAverageSalary(const Employee employees[], int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += employees[i].salary;
    }
    return sum / n;
}
void findAndPrintAboveAverage(const Employee employees[], int n, double avgSalary) {
    cout << "\n================ ОРТАША ЖАЛАҚЫДАН ЖОҒАРЫ ҚЫЗМЕТКЕРЛЕР ================" << endl;
    cout << "Орташа жалақы (Average Salary): " << fixed << setprecision(1) << avgSalary << endl;
    cout << "---------------------------------------------------------------------" << endl;
    bool found = false;
    for (int i = 0; i < n; i++) {
        if (employees[i].salary > avgSalary) {
            cout << "Аты-жөні: " << employees[i].fullName
                 << " | Лауазымы: " << employees[i].position
                 << " | Жалақысы: " << fixed << setprecision(1) << employees[i].salary << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "Орташа жалақыдан жоғары қызметкерлер жоқ." << endl;
    }
    cout << "=====================================================================" << endl;
}
void sortEmployeesBySalary(Employee employees[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (employees[j].salary > employees[i].salary) {
                Employee temp = employees[i];
                employees[i] = employees[j];
                employees[j] = temp;
            }
        }
    }
}
void printAllEmployees(const Employee employees[], int n) {
    cout << "\n================ ҚЫЗМЕТКЕРЛЕР ТІЗІМІ (КЕМУ РЕТІМЕН) ================" << endl;
    cout << left
         << setw(5)  << "No"
         << setw(25) << "Aty-zhoni"
         << setw(25) << "Lauazymy"
         << setw(14) << "Zhalaqy" << endl;
    cout << "---------------------------------------------------------------------" << endl;
    for (int i = 0; i < n; i++) {
        cout << left
             << setw(5)  << i + 1
             << setw(25) << employees[i].fullName
             << setw(25) << employees[i].position
             << fixed << setprecision(1) << setw(14) << employees[i].salary
             << endl;
    }
    cout << "=====================================================================" << endl;
}
int main() {
    const int SIZE = 5;
    Employee employees[SIZE];
    inputEmployees(employees, SIZE);
    double avgSalary = calculateAverageSalary(employees, SIZE);
    findAndPrintAboveAverage(employees, SIZE, avgSalary);
    sortEmployeesBySalary(employees, SIZE);
    printAllEmployees(employees, SIZE);
    return 0;
}
