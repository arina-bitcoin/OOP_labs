// Практическое заданне: Вектор в трёхмерном пространстве
// Трёхмерный вектор задаєтся треми коораинатами. Солдайте класс "Vеctor3D' с векторной алгеброй и
// храненнем объектов в умных указателях.
// Требовання
// 1. Класс хранит три координаты ('double*) закрыто; доступ — через методы.
// 2. Конструктор по умолчанию создает нулевой вектор; конструктор принимает три координаты.
// 3. Операцни: сложение, вычитание, умножение на число (в обе стороны: вектор × число и число × вектор), проверка равенства.
// 4. Методы: длина вектора; скалярное произведение (число); векторное пронзведение (вектор, перпендикулярный обоим); нормирование (вектор того же направления с длиной 1).
// 5. Вывод в поток в виде(х, у, z)*.
// 6. Набор векторов хранится в контейнере умных указателей; в *main" находится вектор наибольшей длины.
// Сырые указатели запрещены.
// Что показать в main
// * Примеры всех операций, длину, скалярное и векторнос произведения, нормирование.
// * Набор векторов в умных указателях и поиск вектора наибольшей длины.
// * Проверку равенства.
// * Обработку ошибочной ситуацин.


#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

class Vector3D{
    double x_ = 0.0, y_ = 0.0, z_ = 0.0;
public:
    Vector3D() = default;
    Vector3D(double x, double y, double z) : x_(x), y_(y), z_(z) {
        if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) {
            throw std::invalid_argument("Координаты вектора должны быть конечными числами");
        }
    }

    double x() const noexcept { return x_; }
    double y() const noexcept { return y_; }
    double z() const noexcept { return z_; }

    double length() const {
        return std::sqrt(x_ * x_ + y_ * y_ + z_ * z_);
    }

    double scalar(const Vector3D& other) const {
        return x_ * other.x_ + y_ * other.y_ + z_ * other.z_;
    }

    Vector3D cross(const Vector3D& other) const noexcept {
        return {
            y_ * other.z_ - z_ * other.y_,
            z_ * other.x_ - x_ * other.z_,
            x_ * other.y_ - y_ * other.x_
        };
    }

    Vector3D normalized() const{
        const double len = length();
        if (len == 0.0) {
            throw std::invalid_argument(
                "Нельзя нормировать нулевой вектор");
        }
        return {x_ / len, y_ / len, z_ / len};
    }

    Vector3D& operator+=(const Vector3D& other){
        x_ += other.x_;
        y_ += other.y_;
        z_ += other.z_;
        return *this;
    }
    Vector3D& operator-=(const Vector3D& other) noexcept {
        x_ -= other.x_;
        y_ -= other.y_;
        z_ -= other.z_;
        return *this;
    }
    Vector3D& operator*=(double factor) noexcept {
        x_ *= factor;
        y_ *= factor;
        z_ *= factor;
        return *this;
    }

    bool operator==(const Vector3D& other) const noexcept {
        constexpr double eps = 1e-9;
        return std::fabs(x_ - other.x_) <= eps &&
               std::fabs(y_ - other.y_) <= eps &&
               std::fabs(z_ - other.z_) <= eps;
    }
};


Vector3D operator+(Vector3D lhs, const Vector3D& rhs) {
    return lhs += rhs;
}

Vector3D operator-(Vector3D lhs, const Vector3D& rhs) {
    return lhs -= rhs;
}

Vector3D operator*(Vector3D vector, double factor) {
    return vector *= factor;
}

Vector3D operator*(double factor, Vector3D vector) {
    return vector *= factor;
}

std::ostream& operator<<(std::ostream& out, const Vector3D& vector) {
    return out << '(' << vector.x() << ", " << vector.y() << ", "
               << vector.z() << ')';
}
 
int main() {
    const Vector3D zero;
    const Vector3D a{1.0, 2.0, 3.0};
    const Vector3D b{2.0, -1.0, 1.0};

    std::cout << "Нулевой вектор: " << zero << '\n';
    std::cout << "a = " << a << ", b = " << b << '\n';
    std::cout << "a + b = " << a + b << '\n';
    std::cout << "a - b = " << a - b << '\n';
    std::cout << "a * 2 = " << a * 2.0 << '\n';
    std::cout << "2 * a = " << 2.0 * a << '\n';
    std::cout << "|a| = " << a.length() << '\n';
    std::cout << "a · b = " << a.scalar(b) << '\n';
    std::cout << "a × b = " << a.cross(b) << '\n';
    std::cout << "normalize(a) = " << a.normalized() << '\n';

    std::cout << "a == Vector3D(1, 2, 3): "
              << (a == Vector3D{1.0, 2.0, 3.0}) << '\n';

    std::vector<std::unique_ptr<Vector3D>> vectors;
    vectors.push_back(std::make_unique<Vector3D>(1.0, 0.0, 0.0));
    vectors.push_back(std::make_unique<Vector3D>(0.0, 5.0, 0.0));
    vectors.push_back(std::make_unique<Vector3D>(2.0, 2.0, 1.0));

    const auto longest = std::max_element(
        vectors.begin(), vectors.end(),
        [](const auto& lhs, const auto& rhs) {
            return lhs->length() < rhs->length();
        });

    if (longest != vectors.end()) {
        std::cout << "Самый длинный вектор: " << **longest
                  << ", длина = " << (*longest)->length() << '\n';
    }

    try {
        std::cout << zero.normalized();
    } catch (const std::invalid_argument& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
    }
}