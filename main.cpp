#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

// Структура "Человек"
struct Person {
    string surname;
    string name;
    char gender;
    double height;
    double weight;
    string birthDate;
    string phone;
    string address;
};

// Прототипы функций
void loadFromFile(vector<Person>& persons, string filename);
void saveToFile(vector<Person>& persons, string filename);
void showAll(vector<Person>& persons);
void searchPerson(vector<Person>& persons);
void addPerson(vector<Person>& persons);
void deletePerson(vector<Person>& persons);
void clearInput();

int main() {
    vector<Person> persons;
    string filename = "persons.txt";
    int choice;
    
    do {
        cout << "\n===== МЕНЮ =====\n";
        cout << "1. Загрузить из файла\n";
        cout << "2. Показать всех\n";
        cout << "3. Поиск\n";
        cout << "4. Добавить\n";
        cout << "5. Удалить\n";
        cout << "6. Сохранить в файл\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;
        clearInput();
        
        switch(choice) {
            case 1: loadFromFile(persons, filename); break;
            case 2: showAll(persons); break;
            case 3: searchPerson(persons); break;
            case 4: addPerson(persons); break;
            case 5: deletePerson(persons); break;
            case 6: saveToFile(persons, filename); break;
            case 0: cout << "До свидания!\n"; break;
            default: cout << "Неверный выбор!\n";
        }
        
        if(choice != 0) {
            cout << "\nНажмите Enter...";
            cin.get();
        }
    } while(choice != 0);
    
    return 0;
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void loadFromFile(vector<Person>& persons, string filename) {
    ifstream file(filename);
    if(!file.is_open()) {
        cout << "Ошибка открытия файла!\n";
        return;
    }
    
    persons.clear();
    Person p;
    
    while(getline(file, p.surname)) {
        getline(file, p.name);
        file >> p.gender;
        file >> p.height;
        file >> p.weight;
        file.ignore();
        getline(file, p.birthDate);
        getline(file, p.phone);
        getline(file, p.address);
        persons.push_back(p);
    }
    
    file.close();
    cout << "Загружено " << persons.size() << " записей\n";
}

void saveToFile(vector<Person>& persons, string filename) {
    ofstream file(filename);
    if(!file.is_open()) {
        cout << "Ошибка создания файла!\n";
        return;
    }
    
    for(Person p : persons) {
        file << p.surname << endl;
        file << p.name << endl;
        file << p.gender << endl;
        file << p.height << endl;
        file << p.weight << endl;
        file << p.birthDate << endl;
        file << p.phone << endl;
        file << p.address << endl;
    }
    
    file.close();
    cout << "Сохранено " << persons.size() << " записей\n";
}

void showAll(vector<Person>& persons) {
    if(persons.empty()) {
        cout << "Список пуст!\n";
        return;
    }
    
    cout << "\n=== Все записи ===\n";
    for(int i = 0; i < persons.size(); i++) {
        cout << "\n--- Запись #" << i+1 << " ---\n";
        cout << "Фамилия: " << persons[i].surname << endl;
        cout << "Имя: " << persons[i].name << endl;
        cout << "Пол: " << persons[i].gender << endl;
        cout << "Рост: " << persons[i].height << " м\n";
        cout << "Вес: " << persons[i].weight << " кг\n";
        cout << "Дата рождения: " << persons[i].birthDate << endl;
        cout << "Телефон: " << persons[i].phone << endl;
        cout << "Адрес: " << persons[i].address << endl;
    }
}

void searchPerson(vector<Person>& persons) {
    if(persons.empty()) {
        cout << "Список пуст!\n";
        return;
    }
    
    string searchStr;
    cout << "Введите фамилию для поиска: ";
    getline(cin, searchStr);
    
    bool found = false;
    for(int i = 0; i < persons.size(); i++) {
        if(persons[i].surname == searchStr) {
            cout << "\nНайдена запись #" << i+1 << ":\n";
            cout << persons[i].name << ", " << persons[i].phone << endl;
            found = true;
        }
    }
    
    if(!found) {
        cout << "Ничего не найдено\n";
    }
}

void addPerson(vector<Person>& persons) {
    Person p;
    
    cout << "\n=== Добавление записи ===\n";
    cout << "Фамилия: "; getline(cin, p.surname);
    cout << "Имя: "; getline(cin, p.name);
    cout << "Пол (M/F): "; cin >> p.gender; clearInput();
    cout << "Рост (м): "; cin >> p.height; clearInput();
    cout << "Вес (кг): "; cin >> p.weight; clearInput();
    cout << "Дата рождения: "; getline(cin, p.birthDate);
    cout << "Телефон: "; getline(cin, p.phone);
    cout << "Адрес: "; getline(cin, p.address);
    
    persons.push_back(p);
    cout << "Запись добавлена!\n";
}

void deletePerson(vector<Person>& persons) {
    if(persons.empty()) {
        cout << "Список пуст!\n";
        return;
    }
    
    showAll(persons);
    
    int num;
    cout << "Введите номер записи для удаления: ";
    cin >> num;
    clearInput();
    
    if(num < 1 || num > persons.size()) {
        cout << "Неверный номер!\n";
        return;
    }
    
    persons.erase(persons.begin() + num - 1);
    cout << "Запись удалена!\n";
}