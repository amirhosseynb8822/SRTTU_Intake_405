
#include "UniversitySystem.h"

#include <cctype>
#include <string>

// Constructor
UniversitySystem::UniversitySystem() {

    studentCount = 0;
    sectionCount = 0;

    majors[0] = Major(11, "Computer Engineering", 40);
    majors[1] = Major(12, "Electrical Engineering", 40);
    majors[2] = Major(13, "Mechanical Engineering", 30);
}

// Find Student by National ID
int UniversitySystem::findStudentIndex(
    const std::string& nationalId
) const {

    for (int i = 0; i < studentCount; i++) {

        if (students[i].getNationalId() == nationalId) {
            return i;
        }
    }

    return -1;
}

// Find Major by Code
int UniversitySystem::findMajorIndex(int majorCode) const {

    for (int i = 0; i < 3; i++) {

        if (majors[i].getCode() == majorCode) {
            return i;
        }
    }

    return -1;
}

// Register Student
void UniversitySystem::registerStudent(
    const std::string& nationalId,
    const std::string& fullName,
    Gender gender,
    const std::string& phone,
    int rank,
    int majorCode
) {

    // Check National ID length
    if (nationalId.length() != 10) {
        throw UniversityError("National ID must have exactly 10 digits.");
    }

    // Check National ID digits
    for (char c : nationalId) {

        if (!std::isdigit(static_cast<unsigned char>(c))) {
            throw UniversityError("National ID must contain digits only.");
        }
    }

    // Check duplicate National ID
    if (findStudentIndex(nationalId) != -1) {
        throw UniversityError("National ID already exists.");
    }

    // Check Full Name
    bool hasName = false;

    for (char c : fullName) {

        if (c == ',') {
            throw UniversityError("Name must not contain comma.");
        }

        if (!std::isspace(static_cast<unsigned char>(c))) {
            hasName = true;
        }
    }

    if (!hasName) {
        throw UniversityError("Name cannot be empty.");
    }

    // Check Gender
    if (gender != Gender::Male &&
        gender != Gender::Female) {

        throw UniversityError("Invalid gender.");
    }

    // Check Phone length and prefix
    if (phone.length() != 11 ||
        phone.substr(0, 2) != "09") {

        throw UniversityError("Phone must have 11 digits and start with 09.");
    }

    // Check Phone digits
    for (char c : phone) {

        if (!std::isdigit(static_cast<unsigned char>(c))) {
            throw UniversityError("Phone must contain digits only.");
        }
    }

    // Check Rank
    if (rank <= 0) {
        throw UniversityError("Rank must be positive.");
    }

    // Check Major
    int majorIndex = findMajorIndex(majorCode);

    if (majorIndex == -1) {
        throw UniversityError("Invalid major code.");
    }

    // Check Major Capacity
    int majorStudentCount = 0;

    for (int i = 0; i < studentCount; i++) {

        if (students[i].getMajorCode() == majorCode &&
            students[i].getStatus() != Status::Rejected) {

            majorStudentCount++;
        }
    }

    if (majorStudentCount >= majors[majorIndex].getCapacity()) {
        throw UniversityError("Major capacity is full.");
    }

    // Check Total Capacity
    if (studentCount >= 100) {
        throw UniversityError("Maximum student capacity reached.");
    }

    // Create and Store Student
    Student newStudent(
        nationalId,
        fullName,
        gender,
        phone,
        rank,
        majorCode
    );

    students[studentCount] = newStudent;

    studentCount++;

    // Old sections must be rebuilt
    sectionCount = 0;
}

// Confirm Student
void UniversitySystem::confirmStudent(
    const std::string& nationalId
) {

    int index = findStudentIndex(nationalId);

    if (index == -1) {
        throw UniversityError("Student not found.");
    }

    if (students[index].getStatus() != Status::Registered) {
        throw UniversityError("Only Registered students can be confirmed.");
    }

    // Generate Student ID
    std::string id = Student::generateStudentId(
        students[index].getMajorCode()
    );

    if (id.empty()) {
        throw UniversityError("Could not generate student ID.");
    }

    students[index].setStudentId(id);

    students[index].setStatus(Status::Confirmed);

    sectionCount = 0;
}

// Reject Student
void UniversitySystem::rejectStudent(
    const std::string& nationalId
) {

    int index = findStudentIndex(nationalId);

    if (index == -1) {
        throw UniversityError("Student not found.");
    }

    if (students[index].getStatus() == Status::Rejected) {
        throw UniversityError("Student is already rejected.");
    }

    students[index].setStatus(Status::Rejected);

    // Old sections must be rebuilt
    sectionCount = 0;
}

// Search Student
Student UniversitySystem::searchStudent(
    const std::string& nationalId
) const {

    int index = findStudentIndex(nationalId);

    if (index == -1) {
        throw UniversityError("Student not found.");
    }

    return students[index];
}

// Get Student Count
int UniversitySystem::getStudentCount() const {

    return studentCount;
}

// Get Student by Index
Student UniversitySystem::getStudent(int index) const {

    if (index < 0 || index >= studentCount) {
        throw UniversityError("Invalid student index.");
    }

    return students[index];
}

// Build Class Sections
void UniversitySystem::buildSections() {

    sectionCount = 0;

    for (int m = 0; m < 3; m++) {

        int majorCode = majors[m].getCode();

        Student temp[100];

        int count = 0;

        // Collect Confirmed Students
        for (int i = 0; i < studentCount; i++) {

            if (students[i].getMajorCode() == majorCode &&
                students[i].getStatus() == Status::Confirmed) {

                temp[count] = students[i];

                count++;
            }
        }

        // Sort Students by Rank (Bubble Sort)
        for (int i = 0; i < count - 1; i++) {

            for (int j = 0; j < count - i - 1; j++) {

                if (temp[j + 1] < temp[j]) {

                    Student swapStudent = temp[j];

                    temp[j] = temp[j + 1];

                    temp[j + 1] = swapStudent;
                }
            }
        }

        // Calculate Number of Sections
        int groupCount = (count + 19) / 20;

        int startIndex = sectionCount;

        // Create Sections
        for (int i = 0; i < groupCount; i++) {

            std::string sectionId =
                std::to_string(majorCode) + "-" +
                char('A' + i);

            sections[sectionCount] = Section(sectionId);

            sectionCount++;
        }

        // Distribute Students in Round-Robin Order
        for (int i = 0; i < count; i++) {

            int targetGroup = i % groupCount;

            sections[startIndex + targetGroup] += temp[i];
        }
    }
}

// Get Section Count
int UniversitySystem::getSectionCount() const {

    return sectionCount;
}

// Get Section by Index
Section UniversitySystem::getSection(int index) const {

    if (index < 0 || index >= sectionCount) {
        throw UniversityError("Invalid section index.");
    }

    return sections[index];
}

// Get Major Report
MajorReport UniversitySystem::getMajorReport(
    int majorCode
) const {

    int majorIndex = findMajorIndex(majorCode);

    if (majorIndex == -1) {
        throw UniversityError("Invalid major code.");
    }

    int count = 0;

    int totalRank = 0;

    int bestRank = 0;

    // Calculate Report
    for (int i = 0; i < studentCount; i++) {

        if (students[i].getMajorCode() == majorCode &&
            students[i].getStatus() == Status::Confirmed) {

            int currentRank = students[i].getRank();

            count++;

            totalRank += currentRank;

            if (bestRank == 0 || currentRank < bestRank) {
                bestRank = currentRank;
            }
        }
    }

    // Create Report
    MajorReport report;

    report.code = majorCode;

    report.name = majors[majorIndex].getName();

    report.confirmedCount = count;

    if (count > 0) {
        report.averageRank =
            static_cast<double>(totalRank) / count;
    }
    else {
        report.averageRank = 0;
    }

    report.bestRank = bestRank;

    return report;
}

// Get Total Confirmed Students
int UniversitySystem::getConfirmedCount() const {

    int count = 0;

    for (int i = 0; i < studentCount; i++) {

        if (students[i].getStatus() == Status::Confirmed) {
            count++;
        }
    }

    return count;
}
