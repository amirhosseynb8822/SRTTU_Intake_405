
#ifndef MAJOR_H
#define MAJOR_H

#include <string>

class Major {
private:
    int code;
    std::string name;
    int capacity;

public:
    Major();

    Major(int c, const std::string& n, int cap);

    int getCode() const;
    std::string getName() const;
    int getCapacity() const;

    void setCode(int c);
    void setName(const std::string& n);
    void setCapacity(int cap);
};

#endif
