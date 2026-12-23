// в практике RAII FileLogger работа с файлами, запись, проверка на открытость,
// конструктор открывает файл, если файл не удалось открыть то выбрасывать исключение.
// В директору закрывать файл
// запретить копирование
// сделать правильное перемещение
// При записке если файл закрыт на запись то выбрасывать исключение


#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

class FileLogger {
    std::ofstream file_;
    bool active_ = false;
public:
    explicit FileLogger(const std::string& path) : file_(path){
        if (!file_.is_open() || !file_) {
            throw std::runtime_error("Не удалось открыть файл: " + path);
        }
        active_ = true;
    }

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    FileLogger(FileLogger&& other) noexcept : file_(std::move(other.file_)), active_(std::exchange(other.active_, false)){}
    FileLogger& operator=(FileLogger&& other) noexcept {
        if (this != &other) {
            close();
            file_ = std::move(other.file_);
            active_ = std::exchange(other.active_, false);
        }
        return *this;
    }

    ~FileLogger() noexcept {close();}

    void write(std::string_view text) {
        if (!active_ || !file_.is_open()) {
            throw std::logic_error("Запись в закрытый или перемещённый logger");
        }
        file_ << text << '\n';
        if (!file_) {
            throw std::runtime_error("Ошибка записи в файл");
        }
    }

    void close() noexcept {
        if (file_.is_open()) {
            file_.close();
        }
        active_ = false;
    }

    bool is_open() const noexcept {
        return active_ && file_.is_open();
    }
};


int main() {
    try {
        FileLogger logger{"logger_demo.txt"};
        logger.write("Первая строка");
        std::cout << "logger открыт: " << logger.is_open() << '\n';

        FileLogger moved{std::move(logger)};
        moved.write("Строка после перемещения");

        std::cout << "После move: logger = " << logger.is_open()
                  << ", moved = " << moved.is_open() << '\n';

        try {
            logger.write("Ошибка: источник уже перемещён");
        } catch (const std::logic_error& error) {
            std::cerr << "Ожидаемая ошибка: " << error.what() << '\n';
        }

        FileLogger assigned{"logger_other.txt"};
        assigned = std::move(moved);
        assigned.write("Строка после перемещающего присваивания");

        FileLogger closed{"logger_closed.txt"};
        closed.close();

        try {
            closed.write("Нельзя писать после close");
        } catch (const std::logic_error& error) {
            std::cerr << "Ожидаемая ошибка: " << error.what() << '\n';
        }

        try {
            FileLogger invalid{"/no_such_directory_for_logger/log.txt"};
        } catch (const std::runtime_error& error) {
            std::cerr << "Ожидаемая ошибка: " << error.what() << '\n';
        }

        // FileLogger copy = assigned;
        // Ошибка компиляции: копирование запрещено.

        std::cout << "Результат записан в logger_demo.txt\n";
    } catch (const std::exception& error) {
        std::cerr << "Необработанная ошибка: " << error.what() << '\n';
        return 1;
    }
}