#ifndef NOTEBOOK_H
#define NOTEBOOK_H

#include "Note.h"
#include "Exception.h"
#include <string>

class NoteBook {
private:
    NOTE** notes_;
    int size_;

public:
    NoteBook();
    NoteBook(const NoteBook& other);
    ~NoteBook();

    int getSize() const;
    void addAt(NOTE* note, int position);
    void removeAt(int index);
    void editAt(int index);
    void sortByBirthday();
    void findByPhone(const std::string& phone) const;
    void printAll() const;
    void clear();

    NoteBook& operator=(const NoteBook& other);
};

#endif 