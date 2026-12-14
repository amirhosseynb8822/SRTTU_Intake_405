
#ifndef UNIVERSITYSYSTEM_H
#define UNIVERSITYSYSTEM_H

#include "Student.h"
#include "Major.h"
#include "Section.h"
#include "UniversityError.h"

#include <string>

struct MajorReport {
    int code;
    std::string name;
    int confirmedCount;
    double averageRank;
    int bestRank;
};

class UniversitySystem {
private:
    Major majors[3];
    Student students[100];

    int studentCount;

    Section sections[6];
    int sectionCount;

    int findStudentIndex(const std::string& nationalId) const;
    int findMajorIndex(int majorCode) const;

public:
    UniversitySystem();

    // Register
    void registerStudent(
        const std::string& nationalId,
        const std::string& fullName,
        Gender gender,
        const std::string& phone,
        int rank,
        int majorCode
    );

    // Confirm and Reject
    void confirmStudent(const std::string& nationalId);
    void rejectStudent(const std::string& nationalId);

    // Search and List
    Student searchStudent(const std::string& nationalId) const;

    int getStudentCount() const;
    Student getStudent(int index) const;

    // Sections
    void buildSections();

    int getSectionCount() const;
    Section getSection(int index) const;

    // Reports
    MajorReport getMajorReport(int majorCode) const;

    int getConfirmedCount() const;
};

#endif
