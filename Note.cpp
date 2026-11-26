#include "Note.h"

NOTE::NOTE() : fullName_("Неизвестно"), phoneNumber_("Нет номера") {
    birthday_[0] = 1;
    birthday_[1] = 1;
    birthday_[2] = 2000;
    std::cout << "[NOTE] Вызван конструктор по умолчанию\n";
}

NOTE::NOTE(const std::string& fullName, const std::string& phoneNumber, int day, int month, int year) {
    std::cout << "[NOTE] Вызван конструктор с параметрами для: " << fullName << "\n";
    setFullName(fullName);
    setPhoneNumber(phoneNumber);
    setBirthday(day, month, year);
}

NOTE::NOTE(const NOTE& other)
    : fullName_(other.fullName_), phoneNumber_(other.phoneNumber_) {
    for (int i = 0; i < 3; ++i) {
        birthday_[i] = other.birthday_[i];
    }
    std::cout << "[NOTE] Вызван конструктор копирования для: " << fullName_ << "\n";
}

NOTE::~NOTE() {
    std::cout << "[NOTE] Вызван деструктор для: " << fullName_ << "\n";
}

void NOTE::setFullName(const std::string& fullName) {
    if (fullName.empty()) {
        throw Exception("Ошибка: Фамилия и имя не могут быть пустыми!");
    }
    fullName_ = fullName;
}

std::string NOTE::getFullName() const {
    return fullName_;
}

void NOTE::setPhoneNumber(const std::string& phoneNumber) {
    if (phoneNumber.empty()) {
        throw Exception("Ошибка: Номер телефона не может быть пустым!");
    }
    phoneNumber_ = phoneNumber;
}

std::string NOTE::getPhoneNumber() const {
    return phoneNumber_;
}

void NOTE::setBirthday(int day, int month, int year) {
    if (day < 1 || day > 31) {
        throw Exception("Ошибка: Некорректный день рождения (допустимо 1-31)!");
    }
    if (month < 1 || month > 12) {
        throw Exception("Ошибка: Некорректный месяц рождения (допустимо 1-12)!");
    }
    if (year < 1900 || year > 2026) {
        throw Exception("Ошибка: Некорректный год рождения (допустимо 1900-2026)!");
    }
    birthday_[0] = day;
    birthday_[1] = month;
    birthday_[2] = year;
}

int NOTE::getDay() const { return birthday_[0]; }
int NOTE::getMonth() const { return birthday_[1]; }
int NOTE::getYear() const { return birthday_[2]; }

void NOTE::edit() {
    std::cout << "\n--- Редактирование записи: " << fullName_ << " ---\n";
    std::cout << "1. Изменить фамилию и имя\n";
    std::cout << "2. Изменить номер телефона\n";
    std::cout << "3. Изменить дату рождения\n";
    std::cout << "0. Отмена\n";
    std::cout << "Ваш выбор: ";

    int choice;
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw Exception("Ошибка: Введено не число!");
    }
    std::cin.ignore(10000, '\n');

    std::string str;
    switch (choice) {
        case 1:
            std::cout << "Введите новые фамилию и имя: ";
            std::getline(std::cin, str);
            setFullName(str);
            break;
        case 2:
            std::cout << "Введите новый номер телефона: ";
            std::getline(std::cin, str);
            setPhoneNumber(str);
            break;
        case 3: {
            int d, m, y;
            std::cout << "Введите день, месяц и год через пробел (например, 15 05 2001): ";
            if (!(std::cin >> d >> m >> y)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                throw Exception("Ошибка: Дата должна состоять из трех целых чисел!");
            }
            std::cin.ignore(10000, '\n');
            setBirthday(d, m, y);
            break;
        }
        case 0:
            break;
        default:
            throw Exception("Ошибка: Неверный пункт меню редактирования!");
    }
}

NOTE& NOTE::operator=(const NOTE& other) {
    if (this == &other) {
        return *this;
    }
    fullName_ = other.fullName_;
    phoneNumber_ = other.phoneNumber_;
    for (int i = 0; i < 3; ++i) {
        birthday_[i] = other.birthday_[i];
    }
    return *this;
}

bool NOTE::operator<(const NOTE& other) const {
    if (birthday_[2] != other.birthday_[2]) return birthday_[2] < other.birthday_[2];
    if (birthday_[1] != other.birthday_[1]) return birthday_[1] < other.birthday_[1];
    return birthday_[0] < other.birthday_[0];
}

std::ostream& operator<<(std::ostream& os, const NOTE& note) {
    os << "ФИО:           " << note.fullName_ << "\n"
       << "Телефон:       " << note.phoneNumber_ << "\n"
       << "Дата рождения: "
       << (note.birthday_[0] < 10 ? "0" : "") << note.birthday_[0] << "."
       << (note.birthday_[1] < 10 ? "0" : "") << note.birthday_[1] << "."
       << note.birthday_[2] << "\n";
    return os;
}

std::istream& operator>>(std::istream& is, NOTE& note) {
    std::string name, phone;
    int d, m, y;

    std::cout << "Введите фамилию и имя: ";
    std::getline(is, name);
    note.setFullName(name);

    std::cout << "Введите номер телефона: ";
    std::getline(is, phone);
    note.setPhoneNumber(phone);

    std::cout << "Введите день рождения (день месяц год через пробел): ";
    if (!(is >> d >> m >> y)) {
        is.clear();
        is.ignore(10000, '\n');
        throw Exception("Ошибка: Дата должна состоять из трех целых чисел!");
    }
    is.ignore(10000, '\n');
    note.setBirthday(d, m, y);

    return is;
}