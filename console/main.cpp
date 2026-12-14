
#include <iostream>
#include <string>
#include <iomanip>

#include "../core/UniversitySystem.h"

using namespace std;

// Read integer safely
int readInt(const string& message) {

    while (true) {

        cout << message;

        string input;
        getline(cin, input);

        try {

            size_t pos;

            int value = stoi(input, &pos);

            if (pos != input.length()) {
                throw invalid_argument("Invalid");
            }

            return value;
        }
        catch (...) {

            cout << "Invalid input! Enter an integer.\n";
        }
    }
}

// Main Menu
void showMenu() {

    cout << "\n";
    cout << "========================================\n";
    cout << " SRTTU UNIVERSITY INTAKE SYSTEM (405)\n";
    cout << "========================================\n";

    cout << "1. Register Student\n";
    cout << "2. Confirm / Reject Student\n";
    cout << "3. Search & List Students\n";
    cout << "4. Build & Show Sections\n";
    cout << "5. Major Report\n";
    cout << "0. Exit\n";

    cout << "========================================\n";
}

// Register Student
void registerStudent(UniversitySystem& university) {

    string nationalId;
    string fullName;
    string phone;

    cout << "National ID: ";
    getline(cin, nationalId);

    cout << "Full Name: ";
    getline(cin, fullName);

    char genderInput;

    cout << "Gender (M/F): ";
    cin >> genderInput;
    cin.ignore(10000, '\n');

    Gender gender;

    if (genderInput == 'M' || genderInput == 'm') {
        gender = Gender::Male;
    }
    else if (genderInput == 'F' || genderInput == 'f') {
        gender = Gender::Female;
    }
    else {
        throw UniversityError("Gender must be M or F.");
    }

    cout << "Phone: ";
    getline(cin, phone);

    int rank = readInt("Entrance Rank: ");

    int majorCode = readInt("Major Code (11, 12, 13): ");

    university.registerStudent(
        nationalId,
        fullName,
        gender,
        phone,
        rank,
        majorCode
    );

    cout << "\nStudent registered successfully!\n";
}

// Confirm or Reject
void confirmRejectStudent(UniversitySystem& university) {

    string nationalId;

    cout << "National ID: ";
    getline(cin, nationalId);

    cout << "1. Confirm Student\n";
    cout << "2. Reject Student\n";

    int choice = readInt("Choose: ");

    if (choice == 1) {

        university.confirmStudent(nationalId);

        cout << "Student confirmed successfully!\n";

        cout << university.searchStudent(nationalId) << "\n";
    }
    else if (choice == 2) {

        university.rejectStudent(nationalId);

        cout << "Student rejected successfully!\n";
    }
    else {

        cout << "Invalid choice!\n";
    }
}

// Search and List
void searchAndListStudents(UniversitySystem& university) {

    cout << "1. Search by National ID\n";
    cout << "2. Show All Students\n";

    int choice = readInt("Choose: ");

    if (choice == 1) {

        string nationalId;

        cout << "National ID: ";
        getline(cin, nationalId);

        Student student = university.searchStudent(nationalId);

        cout << "\nStudent Information:\n";
        cout << student << "\n";
    }
    else if (choice == 2) {

        cout << "\nAll Students:\n";

        for (int i = 0; i < university.getStudentCount(); i++) {

            cout << university.getStudent(i) << "\n";
        }
    }
    else {

        cout << "Invalid choice!\n";
    }
}

// Build and Show Sections
void buildAndShowSections(UniversitySystem& university) {

    university.buildSections();

    cout << "\nClass Sections:\n";

    for (int i = 0; i < university.getSectionCount(); i++) {

        Section section = university.getSection(i);

        cout << "\nSection: " << section.getSectionId() << "\n";

        cout << "Students: "
             << section.getStudentCount() << "\n";

        for (int j = 0; j < section.getStudentCount(); j++) {

            cout << section.getStudent(j) << "\n";
        }
    }

    if (university.getSectionCount() == 0) {
        cout << "No confirmed students available.\n";
    }
}

// Major Report
void showMajorReport(UniversitySystem& university) {

    cout << fixed << setprecision(2);

    for (int code : {11, 12, 13}) {

        MajorReport report = university.getMajorReport(code);

        cout << "\n--------------------------------\n";

        cout << "Major: " << report.name << "\n";

        cout << "Code: " << report.code << "\n";

        cout << "Confirmed Students: "
             << report.confirmedCount << "\n";

        cout << "Average Rank: "
             << report.averageRank << "\n";

        if (report.confirmedCount > 0) {

            cout << "Best Rank: "
                 << report.bestRank << "\n";
        }
        else {

            cout << "Best Rank: N/A\n";
        }
    }
}

// Main
int main() {

    UniversitySystem university;

    int choice;

    do {

        showMenu();

        choice = readInt("Enter your choice: ");

        try {

            switch (choice) {

                case 1:
                    registerStudent(university);
                    break;

                case 2:
                    confirmRejectStudent(university);
                    break;

                case 3:
                    searchAndListStudents(university);
                    break;

                case 4:
                    buildAndShowSections(university);
                    break;

                case 5:
                    showMajorReport(university);
                    break;

                case 0:
                    cout << "Exiting program...\n";
                    break;

                default:
                    cout << "Invalid menu option!\n";
            }
        }
        catch (const UniversityError& error) {

            cout << "\nERROR: "
                 << error.getMessage()
                 << "\n";
        }

    } while (choice != 0);

    return 0;
}
