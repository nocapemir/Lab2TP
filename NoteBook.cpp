#include "NoteBook.h"
#include <iostream>

NoteBook::NoteBook() : notes_(nullptr), size_(0) {
    std::cout << "[NoteBook] Вызван конструктор по умолчанию\n";
}

NoteBook::NoteBook(const NoteBook& other) : notes_(nullptr), size_(other.size_) {
    std::cout << "[NoteBook] Вызван конструктор копирования\n";
    if (size_ > 0) {
        notes_ = new NOTE*[size_];
        for (int i = 0; i < size_; ++i) {
            notes_[i] = new NOTE(*other.notes_[i]);
        }
    }
}

NoteBook::~NoteBook() {
    std::cout << "[NoteBook] Вызван деструктор\n";
    clear();
}

int NoteBook::getSize() const {
    return size_;
}

void NoteBook::addAt(NOTE* note, int position) {
    if (note == nullptr) {
        throw Exception("Ошибка: Попытка добавить пустой указатель!");
    }
    if (position < 0 || position > size_) {
        throw Exception("Ошибка: Некорректная позиция для вставки!");
    }

    NOTE** newNotes = new NOTE*[size_ + 1];
    for (int i = 0; i < position; ++i) {
        newNotes[i] = notes_[i];
    }
    newNotes[position] = note;
    for (int i = position; i < size_; ++i) {
        newNotes[i + 1] = notes_[i];
    }

    delete[] notes_;
    notes_ = newNotes;
    ++size_;
}

void NoteBook::removeAt(int index) {
    if (size_ == 0) {
        throw Exception("Ошибка: Список записей пуст!");
    }
    if (index < 0 || index >= size_) {
        throw Exception("Ошибка: Некорректный индекс для удаления!");
    }

    delete notes_[index];

    if (size_ == 1) {
        delete[] notes_;
        notes_ = nullptr;
        size_ = 0;
        return;
    }

    NOTE** newNotes = new NOTE*[size_ - 1];
    for (int i = 0, j = 0; i < size_; ++i) {
        if (i != index) {
            newNotes[j++] = notes_[i];
        }
    }
    delete[] notes_;
    notes_ = newNotes;
    --size_;
}

void NoteBook::editAt(int index) {
    if (size_ == 0) {
        throw Exception("Ошибка: Список записей пуст!");
    }
    if (index < 0 || index >= size_) {
        throw Exception("Ошибка: Некорректный индекс для редактирования!");
    }
    notes_[index]->edit();
}

void NoteBook::sortByBirthday() {
    if (size_ < 2) {
        return;
    }
    for (int i = 0; i < size_ - 1; ++i) {
        for (int j = 0; j < size_ - i - 1; ++j) {
            if (*notes_[j + 1] < *notes_[j]) {
                NOTE* temp = notes_[j];
                notes_[j] = notes_[j + 1];
                notes_[j + 1] = temp;
            }
        }
    }
}

void NoteBook::findByPhone(const std::string& phone) const {
    if (size_ == 0) {
        throw Exception("Ошибка: Список записей пуст!");
    }
    if (phone.empty()) {
        throw Exception("Ошибка: Номер телефона для поиска не может быть пустым!");
    }

    bool found = false;
    for (int i = 0; i < size_; ++i) {
        if (notes_[i]->getPhoneNumber() == phone) {
            std::cout << "\nНайдена запись #" << i + 1 << ":\n" << *notes_[i];
            found = true;
        }
    }
    if (!found) {
        std::cout << "Человек с номером телефона '" << phone << "' не найден.\n";
    }
}

void NoteBook::printAll() const {
    if (size_ == 0) {
        throw Exception("Список записей пуст!");
    }
    std::cout << "\nСПИСОК ЗАПИСЕЙ NOTE \n";
    for (int i = 0; i < size_; ++i) {
        std::cout << "Запись #" << i + 1 << ":\n" << *notes_[i];
    }
}

void NoteBook::clear() {
    for (int i = 0; i < size_; ++i) {
        delete notes_[i];
    }
    delete[] notes_;
    notes_ = nullptr;
    size_ = 0;
}

NoteBook& NoteBook::operator=(const NoteBook& other) {
    if (this == &other) {
        return *this;
    }
    clear();
    size_ = other.size_;
    if (size_ > 0) {
        notes_ = new NOTE*[size_];
        for (int i = 0; i < size_; ++i) {
            notes_[i] = new NOTE(*other.notes_[i]);
        }
    }
    return *this;
}