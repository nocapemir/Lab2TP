#ifndef TEXTPROCESSOR_H
#define TEXTPROCESSOR_H

#include <string>
#include "Exception.h"

class TextProcessor {
private:
    std::string filename_;

    bool startsWithDash(const std::string& sentence) const;

public:
    TextProcessor();
    TextProcessor(const std::string& filename);
    TextProcessor(const TextProcessor& other);
    ~TextProcessor();

    void setFilename(const std::string& filename);
    std::string getFilename() const;

    void printDashSentences() const;
};

#endif