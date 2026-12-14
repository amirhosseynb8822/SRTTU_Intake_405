
#ifndef SECTION_H
#define SECTION_H

#include <string>
#include "Student.h"

class Section {
private:
    std::string sectionId;

    static const int MAX_STUDENTS = 20;

    Student students[MAX_STUDENTS];

    int studentCount;

public:
    Section();

    Section(const std::string& id);

    std::string getSectionId() const;

    int getStudentCount() const;

    Student getStudent(int index) const;

    bool isFull() const;

    Section& operator+=(const Student& student);
};

#endif
