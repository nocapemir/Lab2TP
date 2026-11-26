#ifndef NOTE_H
#define NOTE_H

#include <iostream>
#include <string>
#include "Exception.h"

class NOTE {
private:
    std::string fullName_;
    std::string phoneNumber_;
    int birthday_[3];

public:
    NOTE();
    NOTE(const std::string& fullName, const std::string& phoneNumber, int day, int month, int year);
    NOTE(const NOTE& other);
    ~NOTE();

    void setFullName(const std::string& fullName);
    std::string getFullName() const;

    void setPhoneNumber(const std::string& phoneNumber);
    std::string getPhoneNumber() const;

    void setBirthday(int day, int month, int year);
    int getDay() const;
    int getMonth() const;
    int getYear() const;

    void edit();

    NOTE& operator=(const NOTE& other);
    bool operator<(const NOTE& other) const;
    friend std::ostream& operator<<(std::ostream& os, const NOTE& note);
    friend std::istream& operator>>(std::istream& is, NOTE& note);
};

#endif