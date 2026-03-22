#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;

struct Employee {
    string surnameInitials;
    string position;
    int hireYear;
    double salary;
};

int inputInt(const string& text, int min, int max) {
    int x;
    do {
        cout << text;
        cin >> x;
    } while (x < min || x > max);
    return x;
}

double inputDouble(const string& text, double min) {
    double x;
    do {
        cout << text;
        cin >> x;
    } while (x < min);
    return x;
}

string inputString(const string& text) {
    string s;
    cout << text;
    cin.ignore(cin.rdbuf()->in_avail());
    getline(cin, s);
    return s;
}

void printHeader() {
    cout << "\n===============================================================================\n";
    cout << "| №  | Прізвище та ініціали   | Посада              | Рік   | Оклад         |\n";
    cout << "===============================================================================\n";
}

void printEmployee(const Employee& e, int index) {
    cout << left;
    cout << "| " << setw(2) << index + 1
        << "| " << setw(23) << e.surnameInitials
        << "| " << setw(20) << e.position
        << "| " << setw(6) << e.hireYear
        << "| " << setw(13) << fixed << setprecision(2) << e.salary
        << "|\n";
}

void printEmployees(Employee* arr, int size) {
    if (size == 0) {
        cout << "\nСписок порожній.\n";
        return;
    }

    printHeader();
    for (int i = 0; i < size; i++) {
        printEmployee(arr[i], i);
    }
    cout << "===============================================================================\n";
}

void inputEmployee(Employee& e) {
    e.surnameInitials = inputString("Введіть прізвище та ініціали: ");
    e.position = inputString("Введіть посаду: ");
    e.hireYear = inputInt("Введіть рік прийому на роботу (1900-2100): ", 1900, 2100);
    e.salary = inputDouble("Введіть оклад: ", 0.0);
}

void addEmployee(Employee*& arr, int& size) {
    Employee* newArr = new Employee[size + 1];

    for (int i = 0; i < size; i++) {
        newArr[i] = arr[i];
    }

    cout << "\nВведення нового службовця:\n";
    inputEmployee(newArr[size]);

    delete[] arr;
    arr = newArr;
    size++;

    cout << "Службовця додано.\n";
}

void removeEmployee(Employee*& arr, int& size) {
    if (size == 0) {
        cout << "\nСписок порожній.\n";
        return;
    }

    int index = inputInt("Введіть номер службовця для вилучення: ", 1, size) - 1;

    Employee* newArr = nullptr;
    if (size > 1) {
        newArr = new Employee[size - 1];
    }

    for (int i = 0, j = 0; i < size; i++) {
        if (i != index) {
            newArr[j] = arr[i];
            j++;
        }
    }

    delete[] arr;
    arr = newArr;
    size--;

    cout << "Службовця вилучено.\n";
}

void editEmployee(Employee* arr, int size) {
    if (size == 0) {
        cout << "\nСписок порожній.\n";
        return;
    }

    int index = inputInt("Введіть номер службовця для редагування: ", 1, size) - 1;

    cout << "\nПоточні дані:\n";
    printHeader();
    printEmployee(arr[index], index);
    cout << "===============================================================================\n";

    cout << "\nВведіть нові дані:\n";
    inputEmployee(arr[index]);

    cout << "Інформацію змінено.\n";
}

void sortBySurname(Employee* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].surnameInitials > arr[j + 1].surnameInitials) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void sortBySalary(Employee* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].salary > arr[j + 1].salary) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void sortByHireYear(Employee* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].hireYear > arr[j + 1].hireYear) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

int findEmployeeBySurname(Employee* arr, int size, const string& surname) {
    for (int i = 0; i < size; i++) {
        if (arr[i].surnameInitials == surname) {
            return i;
        }
    }
    return -1;
}

void showEmployeeBySurname(Employee* arr, int size) {
    if (size == 0) {
        cout << "\nСписок порожній.\n";
        return;
    }

    string surname = inputString("Введіть прізвище та ініціали для пошуку: ");
    int index = findEmployeeBySurname(arr, size, surname);

    if (index == -1) {
        cout << "Службовця не знайдено.\n";
    }
    else {
        printHeader();
        printEmployee(arr[index], index);
        cout << "===============================================================================\n";
    }
}

void saveToFile(Employee* arr, int size) {
    string filename = inputString("Введіть ім'я файлу для запису: ");
    ofstream fout(filename);

    if (!fout) {
        cout << "Не вдалося відкрити файл.\n";
        return;
    }

    fout << size << endl;
    for (int i = 0; i < size; i++) {
        fout << arr[i].surnameInitials << endl;
        fout << arr[i].position << endl;
        fout << arr[i].hireYear << endl;
        fout << arr[i].salary << endl;
    }

    fout.close();
    cout << "Дані записано у файл.\n";
}

void loadFromFile(Employee*& arr, int& size) {
    string filename = inputString("Введіть ім'я файлу для зчитування: ");
    ifstream fin(filename);

    if (!fin) {
        cout << "Не вдалося відкрити файл.\n";
        return;
    }

    int newSize;
    fin >> newSize;
    fin.ignore();

    Employee* newArr = new Employee[newSize];

    for (int i = 0; i < newSize; i++) {
        getline(fin, newArr[i].surnameInitials);
        getline(fin, newArr[i].position);
        fin >> newArr[i].hireYear;
        fin >> newArr[i].salary;
        fin.ignore();
    }

    delete[] arr;
    arr = newArr;
    size = newSize;

    fin.close();
    cout << "Дані з файлу зчитано.\n";
}

void sortMenu(Employee* arr, int size) {
    if (size == 0) {
        cout << "\nСписок порожній.\n";
        return;
    }

    cout << "\n1. Сортувати за прізвищем\n";
    cout << "2. Сортувати за окладом\n";
    cout << "3. Сортувати за роком прийому\n";

    int choice = inputInt("Ваш вибір: ", 1, 3);

    switch (choice) {
    case 1:
        sortBySurname(arr, size);
        cout << "Відсортовано за прізвищем.\n";
        break;
    case 2:
        sortBySalary(arr, size);
        cout << "Відсортовано за окладом.\n";
        break;
    case 3:
        sortByHireYear(arr, size);
        cout << "Відсортовано за роком прийому.\n";
        break;
    }
}

void correctionMenu(Employee*& arr, int& size) {
    cout << "\n1. Додати службовця\n";
    cout << "2. Вилучити службовця\n";
    cout << "3. Редагувати службовця\n";

    int choice = inputInt("Ваш вибір: ", 1, 3);

    switch (choice) {
    case 1:
        addEmployee(arr, size);
        break;
    case 2:
        removeEmployee(arr, size);
        break;
    case 3:
        editEmployee(arr, size);
        break;
    }
}

void printMenu() {
    cout << "\n========= МЕНЮ =========\n";
    cout << "1. Ввести список з клавіатури\n";
    cout << "2. Вивести список на екран\n";
    cout << "3. Корегування списку\n";
    cout << "4. Сортування\n";
    cout << "5. Пошук службовця за прізвищем\n";
    cout << "6. Запис у файл\n";
    cout << "7. Зчитування з файлу\n";
    cout << "0. Вихід\n";
}

void inputEmployees(Employee*& arr, int& size) {
    delete[] arr;
    size = inputInt("Введіть кількість службовців: ", 1, 1000);
    arr = new Employee[size];

    for (int i = 0; i < size; i++) {
        cout << "\nСлужбовець #" << i + 1 << endl;
        inputEmployee(arr[i]);
    }
}

int main() {
    setlocale(LC_ALL, "ukr");

    Employee* arr = nullptr;
    int size = 0;
    int choice;

    do {
        printMenu();
        choice = inputInt("Оберіть пункт меню: ", 0, 7);

        switch (choice) {
        case 1:
            inputEmployees(arr, size);
            break;
        case 2:
            printEmployees(arr, size);
            break;
        case 3:
            correctionMenu(arr, size);
            break;
        case 4:
            sortMenu(arr, size);
            break;
        case 5:
            showEmployeeBySurname(arr, size);
            break;
        case 6:
            saveToFile(arr, size);
            break;
        case 7:
            loadFromFile(arr, size);
            break;
        case 0:
            cout << "Роботу завершено.\n";
            break;
        }
    } while (choice != 0);

    delete[] arr;
    return 0;
}