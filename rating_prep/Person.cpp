// Дополнительная мини-задача

// Постройте иерархию Person → Student, Employee → WorkingStudent. Используйте виртуальное наследование Person, покажите порядок конструирования и объясните, почему виртуальную базу инициализирует WorkingStudent.



#include <iostream>

struct Person {
    std::string name;
    explicit Person(std::string n) : name(std::move(n)) {
        std::cout << "1. Person(" << name << ")\n";
    }
    virtual ~Person() = default;
};

struct Student : virtual Person {
    std::string university;
    Student(std::string n, std::string uni)
        : Person(n), university(uni) {
        std::cout << "2. Student(" << university << ")\n";
    }
};

struct Employee : virtual Person {
    std::string company;
    Employee(std::string n, std::string comp)
        : Person(n), company(comp) {
        std::cout << "3. Employee(" << company << ")\n";
    }
};

struct WorkingStudent final : Student, Employee {
    WorkingStudent(std::string n, std::string uni, std::string comp)
        : Person(n), Student(n, uni), Employee(n, comp) {
        std::cout << "4. WorkingStudent\n";
    }
};
