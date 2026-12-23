#include <iostream>
#include <string>


class Student {
    std::string name_;
    std::vector<int> grades_;
public:
    Student(std::string name, std::vector<int> grades) : name_(name), grades_(grades) {}
    Student(std::string name) {
        grades_();
    }
};