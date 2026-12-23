// Теория: что такое инвариант класса, привести пример и показать, как конструктор и какой-то нибудь модифицирующий метод поддерживают инвариант (в целом на всю теорию нужно писать пример кода)
// Практика:
// - Написать класс Student, хранящий фио и список оценок, к нему написать конструктор от фио, метод добавления оценки, метод подсчёта средней оценки (надо использовать accumulate)
// - Написать класс Group, хранящий список студентов с прямым доступом по фио (как именно это реализовать на ваше усмотрение), к нему метод добавления студента и кучу методов статистики (средняя оценка студента по фио, средняя оценка по группе, топ n студентов по успеваемости, всех студентов со средней оценкой выше определённого значения и т.п.),
// там использовать методы stl, count_if и прочее.
// - Везде обработка ошибок через throw
// - Дзюба много обращал внимание на const в сигнатурах

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <map>
#include <numeric>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>


class Student {
    std::string name_;
    std::vector<int> grades_;
    static bool is_valid_grade(int grade){
        return grade >= 2 && grade <= 5;
    }
public:
    explicit Student(std::string name) : name_(std::move(name)) {
        if (name_.empty()) {
            throw std::invalid_argument("ФИО не может быть пустым");
        }
    }
    Student(std::string name, std::vector<int> grades)
        : name_(std::move(name)), grades_(std::move(grades)) {
        if (name_.empty()) {
            throw std::invalid_argument("ФИО студента не может быть пустым");
        }
        if (!std::all_of(grades_.begin(), grades_.end(), is_valid_grade)) {
            throw std::invalid_argument("Оценка должна быть в диапазоне от 2 до 5");
        }
    }
    const std::string& name() const noexcept {
        return name_;
    }
    const std::vector<int>& grades() const noexcept {
        return grades_;
    }
    void add_grade(int grade) {
        if (!is_valid_grade(grade)) {
            throw std::invalid_argument("Оценка должна быть в диапазоне от 2 до 5");
        }
        grades_.push_back(grade);
    }
    double average() const {
        if (grades_.empty()) {
            throw std::logic_error(
                "Нельзя вычислить среднее без оценок");
        }

        double sum = 0;
        for (const auto& g : grades_){
            sum += g;
        }
        // const double sum = std::accumulate(grades_.cbegin(), grades_.cend(), 0.0);
        return sum / static_cast<double>(grades_.size());
    }
};



class Group {
    std::map<std::string, Student> students_;
public:
    void add_student(const Student& student) {
        const auto [position, inserted] =
            students_.emplace(student.name(), student);
        static_cast<void>(position);
        if (!inserted) {
            throw std::invalid_argument(
                "Студент с таким ФИО уже есть в группе");
        }
    }

    const Student& find(const std::string& full_name) const {
        const auto position = students_.find(full_name);
        if (position == students_.end()) {
            throw std::out_of_range(
                "Студент не найден: " + full_name);
        }
        return position->second;
        // for (const auto& [name, student] : students_) {
        //     if (name == full_name) {
        //         return student;
        //     }
        // }
        // throw std::out_of_range("Студент не найден: " + full_name);
    }

     double average() const {
        const auto grade_count = std::accumulate(
            students_.begin(), students_.end(), std::size_t{0},
            [](std::size_t count, const auto& entry) {
                return count + entry.second.grades().size();
            });

        if (grade_count == 0) {
            throw std::logic_error("В группе нет оценок");
        }

        const double sum = std::accumulate(
            students_.begin(), students_.end(), 0.0,
            [](double current, const auto& entry) {
                const auto& grades = entry.second.grades();
                return current + std::accumulate(
                    grades.begin(), grades.end(), 0.0);
            });

        return sum / static_cast<double>(grade_count);
    }

    std::vector<Student> top_students(std::size_t count) const {
        std::vector<Student> result;

        for (const auto& [name, student] : students_) {
            static_cast<void>(name);
            if (!student.grades().empty()) {
                result.push_back(student);
            }
        }

        std::sort(result.begin(), result.end(),
                  [](const Student& lhs, const Student& rhs) {
                      return lhs.average() > rhs.average();
                  });

        if (result.size() > count) {
            result.erase(
                result.begin() + static_cast<std::ptrdiff_t>(count),
                result.end());
        }

        return result;
    }

    std::vector<Student> students_above(double threshold) const {
        std::vector<Student> result;
        for (const auto& [name, student] : students_) {
            static_cast<void>(name);
            if (!student.grades().empty() && student.average() > threshold) {
                result.push_back(student);
            }
        }
        return result;
    }

    std::size_t count_above(double threshold) const {
        const auto n = std::count_if(
            students_.begin(), students_.end(),
            [threshold](const auto& entry) {
                const auto& student = entry.second;
                return !student.grades().empty() &&
                       student.average() > threshold;
            });
        return static_cast<std::size_t>(n);
    }
};

int main() {
    Student student{"Иван Иванов", {5, 4, 5}};
    student.add_grade(4);

    std::cout << student.name() << ": средний балл = "
              << student.average() << '\n';

    try {
        student.add_grade(6);
    } catch (const std::invalid_argument& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
    }

    try {
        const Student without_grades{"Пётр Петров", {}};
        std::cout << without_grades.average();
    } catch (const std::logic_error& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
    }

    Group group;
    group.add_student(student);
    group.add_student(Student{"Мария Смирнова", {5, 5, 5}});
    group.add_student(Student{"Алексей Соколов", {3, 4, 3, 4}});

    // Все запросы ниже доступны для константного объекта.
    const Group& view = group;

    std::cout << "Поиск: "
              << view.find("Мария Смирнова").name() << '\n';
    std::cout << "Средний балл группы: "
              << view.average() << '\n';

    std::cout << "Топ-2 студентов:\n";
    for (const auto& top_student : view.top_students(2)) {
        std::cout << top_student.name()
                  << " — " << top_student.average() << '\n';
    }

    std::cout << "Средний балл выше 4.5:\n";
    for (const auto& good_student : view.students_above(4.5)) {
        std::cout << good_student.name()
                  << " — " << good_student.average() << '\n';
    }

    try {
        static_cast<void>(view.find("Нет Такого Студента"));
    } catch (const std::out_of_range& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
    }

    try {
        group.add_student(student);
    } catch (const std::invalid_argument& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
    }
}