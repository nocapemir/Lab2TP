#include <iostream>
#include <string>
#include <clocale>

#include "NoteBook.h"
#include "TextProcessor.h"
#include "Exception.h"

int readInt(const std::string& prompt) {
    std::cout << prompt;
    int value;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw Exception("Ошибка ввода: ожидалось целое число!");
    }
    std::cin.ignore(10000, '\n');
    return value;
}

void printMenu() {
    std::cout << "      Стандартные потоки\n";
    std::cout << "1. Добавить запись на любую позицию\n";
    std::cout << "2. Удалить запись по номеру\n";
    std::cout << "3. Редактировать запись по номеру\n";
    std::cout << "4. Вывести все записи на экран\n";
    std::cout << "5. Упорядочить записи по дате рождения\n";
    std::cout << "6. Найти человека по номеру телефона\n";
    std::cout << "      Файловые и строковые потоки\n";
    std::cout << "7. Вывести предложения из файла, начинающиеся с тире\n";
    std::cout << "0. Выход из программы\n";
}

int main() {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    NoteBook book;
    bool running = true;

    while (running) {
        printMenu();
        try {
            int choice = readInt("Выберите действие: ");
            switch (choice) {
                case 1: {
                    NOTE* newNote = new NOTE();
                    try {
                        std::cin >> *newNote;
                        int pos = 1;
                        if (book.getSize() > 0) {
                            pos = readInt("Введите позицию для вставки (от 1 до " +
                                          std::to_string(book.getSize() + 1) + "): ");
                        }
                        book.addAt(newNote, pos - 1);
                        std::cout << "Запись успешно добавлена!\n";
                    } catch (...) {
                        delete newNote;
                        throw;
                    }
                    break;
                }
                case 2: {
                    book.printAll();
                    int index = readInt("Введите номер записи для удаления: ");
                    book.removeAt(index - 1);
                    std::cout << "Запись успешно удалена.\n";
                    break;
                }
                case 3: {
                    book.printAll();
                    int index = readInt("Введите номер записи для редактирования: ");
                    book.editAt(index - 1);
                    std::cout << "Запись успешно обновлена.\n";
                    break;
                }
                case 4:
                    book.printAll();
                    break;
                case 5:
                    book.sortByBirthday();
                    std::cout << "Записи упорядочены по дате рождения.\n";
                    book.printAll();
                    break;
                case 6: {
                    std::string phone;
                    std::cout << "Введите номер телефона для поиска: ";
                    std::getline(std::cin, phone);
                    book.findByPhone(phone);
                    break;
                }
                case 7: {
                    std::string filename;
                    std::cout << "Введите имя текстового файла (например, text.txt): ";
                    std::getline(std::cin, filename);
                    TextProcessor processor(filename);
                    processor.printDashSentences();
                    break;
                }
                case 0:
                    running = false;
                    std::cout << "Завершение работы программы...\n";
                    break;
                default:
                    throw Exception("Ошибка: Неизвестный пункт меню!");
            }
        } catch (const Exception& ex) {
            std::cout << "\n[ИСКЛЮЧЕНИЕ] " << ex.getMessage() << "\n";
        }
    }

    return 0;
}
