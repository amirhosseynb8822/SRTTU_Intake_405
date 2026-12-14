
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

enum class Gender {
    Male,
    Female
};

enum class Status {
    Registered,
    Confirmed,
    Rejected
};

class Student {
private:
    std::string nationalId;
    std::string fullName;
    Gender gender;
    std::string phone;
    int rank;
    int majorCode;
    Status status;
    std::string studentId;

    static int serialCounters[3];

public:
    Student();

    Student(
        const std::string& id,
        const std::string& name,
        Gender g,
        const std::string& ph,
        int r,
        int major
    );

    // Getters
    std::string getNationalId() const;
    std::string getFullName() const;
    Gender getGender() const;
    std::string getPhone() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStudentId() const;

    // Setters
    void setNationalId(const std::string& id);
    void setFullName(const std::string& name);
    void setGender(Gender g);
    void setPhone(const std::string& ph);
    void setRank(int r);
    void setMajorCode(int code);
    void setStatus(Status s);
    void setStudentId(const std::string& id);

    // Static function
    static std::string generateStudentId(int majorCode);

    // Operators
    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    friend std::ostream& operator<<(
        std::ostream& out,
        const Student& student
    );
};

#endif
