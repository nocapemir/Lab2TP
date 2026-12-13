#include "TextProcessor.h"
#include <iostream>
#include <fstream>
#include <sstream>

TextProcessor::TextProcessor() : filename_("") {
    std::cout << "[TextProcessor] Вызван конструктор по умолчанию\n";
}

TextProcessor::TextProcessor(const std::string& filename) : filename_(filename) {
    std::cout << "[TextProcessor] Вызван конструктор с параметрами\n";
}

TextProcessor::TextProcessor(const TextProcessor& other) : filename_(other.filename_) {
    std::cout << "[TextProcessor] Вызван конструктор копирования\n";
}

TextProcessor::~TextProcessor() {
    std::cout << "[TextProcessor] Вызван деструктор\n";
}

void TextProcessor::setFilename(const std::string& filename) {
    if (filename.empty()) {
        throw Exception("Ошибка: Имя файла не может быть пустым!");
    }
    filename_ = filename;
}

std::string TextProcessor::getFilename() const {
    return filename_;
}

bool TextProcessor::startsWithDash(const std::string& sentence) const {
    size_t i = 0;
    while (i < sentence.size() &&
           (sentence[i] == ' ' || sentence[i] == '\t' || sentence[i] == '\n' || sentence[i] == '\r')) {
        ++i;
    }
    if (i >= sentence.size()) {
        return false;
    }
    if (sentence[i] == '-') {
        return true;
    }
    if (i + 2 < sentence.size()) {
        unsigned char c1 = static_cast<unsigned char>(sentence[i]);
        unsigned char c2 = static_cast<unsigned char>(sentence[i + 1]);
        unsigned char c3 = static_cast<unsigned char>(sentence[i + 2]);
        if (c1 == 0xE2 && c2 == 0x80 && (c3 == 0x93 || c3 == 0x94)) {
            return true;
        }
    }
    return false;
}

void TextProcessor::printDashSentences() const {
    if (filename_.empty()) {
        throw Exception("Ошибка: Имя файла не задано!");
    }
    std::ifstream file(filename_);
    if (!file.is_open()) {
        throw Exception("Ошибка: Не удалось открыть файл: " + filename_);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    std::string text = buffer.str();
    if (text.empty()) {
        throw Exception("Ошибка: Файл пуст!");
    }

    std::stringstream sentenceStream;
    int count = 0;
    bool hasContent = false;

    std::cout << "\nПредложения, начинающиеся с тире\n";
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        sentenceStream << ch;

        if (ch != ' ' && ch != '\t' && ch != '\n' && ch != '\r' &&
            ch != '.' && ch != '!' && ch != '?') {
            hasContent = true;
        }

        if (hasContent && (ch == '.' || ch == '!' || ch == '?')) {
            while (i + 1 < text.size() &&
                   (text[i + 1] == '.' || text[i + 1] == '!' || text[i + 1] == '?')) {
                ++i;
                sentenceStream << text[i];
            }

            std::string sentence = sentenceStream.str();
            if (startsWithDash(sentence)) {
                ++count;
                size_t start = 0;
                while (start < sentence.size() && (sentence[start] == '\n' || sentence[start] == '\r')) {
                    ++start;
                }
                std::cout << count << ") " << sentence.substr(start) << "\n";
            }
            sentenceStream.str("");
            sentenceStream.clear();
            hasContent = false; 
        }
    }

    std::string tail = sentenceStream.str();
    if (startsWithDash(tail)) {
        ++count;
        size_t start = 0;
        while (start < tail.size() && (tail[start] == '\n' || tail[start] == '\r')) {
            ++start;
        }
        std::cout << count << ") " << tail.substr(start) << "\n";
    }

    if (count == 0) {
        std::cout << "Предложений, начинающихся с тире, не найдено.\n";
    }
}