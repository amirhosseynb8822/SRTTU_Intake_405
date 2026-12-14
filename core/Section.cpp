
#include "Section.h"
#include "UniversityError.h"

Section::Section() {
    sectionId = "";
    studentCount = 0;
}

Section::Section(const std::string& id) {
    sectionId = id;
    studentCount = 0;
}

std::string Section::getSectionId() const {
    return sectionId;
}

int Section::getStudentCount() const {
    return studentCount;
}

Student Section::getStudent(int index) const {

    if (index < 0 || index >= studentCount) {
        throw UniversityError("Invalid student index.");
    }

    return students[index];
}

bool Section::isFull() const {
    return studentCount >= MAX_STUDENTS;
}

Section& Section::operator+=(const Student& student) {

    if (isFull()) {
        throw UniversityError("Section is full.");
    }

    students[studentCount] = student;

    studentCount++;

    return *this;
}
