
#include "Student.h"

#include <iomanip>
#include <sstream>

// مقدار اولیه شمارنده هر رشته
int Student::serialCounters[3] = {1, 1, 1};

// Constructor پیش فرض
Student::Student() {
    nationalId = "";
    fullName = "";
    gender = Gender::Male;
    phone = "";
    rank = 0;
    majorCode = 0;
    status = Status::Registered;
    studentId = "";
}

// Constructor اصلی
Student::Student(
    const std::string& id,
    const std::string& name,
    Gender g,
    const std::string& ph,
    int r,
    int major
) {
    nationalId = id;
    fullName = name;
    gender = g;
    phone = ph;
    rank = r;
    majorCode = major;
    status = Status::Registered;
    studentId = "";
}

// Getters
std::string Student::getNationalId() const {
    return nationalId;
}

std::string Student::getFullName() const {
    return fullName;
}

Gender Student::getGender() const {
    return gender;
}

std::string Student::getPhone() const {
    return phone;
}

int Student::getRank() const {
    return rank;
}

int Student::getMajorCode() const {
    return majorCode;
}

Status Student::getStatus() const {
    return status;
}

std::string Student::getStudentId() const {
    return studentId;
}

// Setters
void Student::setNationalId(const std::string& id) {
    nationalId = id;
}

void Student::setFullName(const std::string& name) {
    fullName = name;
}

void Student::setGender(Gender g) {
    gender = g;
}

void Student::setPhone(const std::string& ph) {
    phone = ph;
}

void Student::setRank(int r) {
    rank = r;
}

void Student::setMajorCode(int code) {
    majorCode = code;
}

void Student::setStatus(Status s) {
    status = s;
}

void Student::setStudentId(const std::string& id) {
    studentId = id;
}

// تولید شماره دانشجویی
std::string Student::generateStudentId(int majorCode) {

    int index;

    if (majorCode == 11)
        index = 0;
    else if (majorCode == 12)
        index = 1;
    else if (majorCode == 13)
        index = 2;
    else
        return "";

    int serial = serialCounters[index]++;

    std::ostringstream result;

    result << "405"
           << majorCode
           << std::setw(3)
           << std::setfill('0')
           << serial;

    return result.str();
}

// مقایسه کد ملی
bool Student::operator==(const Student& other) const {
    return nationalId == other.nationalId;
}

// مقایسه رتبه
bool Student::operator<(const Student& other) const {
    return rank < other.rank;
}

// چاپ اطلاعات دانشجو
std::ostream& operator<<(
    std::ostream& out,
    const Student& student
) {

    std::string genderText;
    std::string statusText;

    if (student.gender == Gender::Male)
        genderText = "M";
    else
        genderText = "F";

    if (student.status == Status::Registered)
        statusText = "Registered";
    else if (student.status == Status::Confirmed)
        statusText = "Confirmed";
    else
        statusText = "Rejected";

    if (student.studentId.empty())
        out << "[--------] ";
    else
        out << "[" << student.studentId << "] ";

    out << student.fullName
        << " (" << genderText << ")"
        << " | Major: " << student.majorCode
        << " | Rank: " << student.rank
        << " | " << statusText;

    return out;
}
