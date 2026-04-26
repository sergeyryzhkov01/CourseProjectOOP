#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <locale.h>
#include <Windows.h>

using namespace std;

class Grade {
private:
    string subject;
    int value;

public:
    Grade() {
        this->subject = "";
        this->value = 0;
    }

    Grade(string subject, int value) {
        this->subject = subject;
        this->value = value;
    }

    string getSubject() const { return subject; }
    int getValue() const { return value; }

    void show() const {
        cout << subject << ": " << value;
    }

    void save(ofstream& out) {
        out << subject << endl;
        out << value << endl;
    }

    void load(ifstream& in) {
        getline(in, subject);
        in >> value;
        in.ignore(10000, '\n');
    }
};

class Person {
protected:
    string name;
    int id;

public:
    Person() {
        this->name = "";
        this->id = 0;
    }

    Person(string name, int id) {
        this->name = name;
        this->id = id;
    }

    virtual void showInfo() const {
        cout << "ID: " << id << ", Имя: " << name << endl;
    }

    int getId() const { return id; }

    virtual ~Person() {}
};

class Student : public Person {
private:
    string group;
    vector<Grade> grades;

public:
    Student() : Person() {
        this->group = "";
    }

    Student(string name, int id, string group) : Person(name, id) {
        this->group = group;
    }

    void addGrade(const Grade& grade) {
        grades.push_back(grade);
    }

    string getGroup() const { return group; }

    double getAverage() const {
        if (grades.empty()) return 0;

        int sum = 0;
        for (const auto& g : grades)
            sum += g.getValue();

        return (double)sum / grades.size();
    }

    void showInfo() const override {
        Person::showInfo();
        cout << "Группа: " << group << endl;

        cout << "Оценки:\n";
        for (const auto& g : grades) {
            cout << "  ";
            g.show();
            cout << endl;
        }

        cout << "Средний балл: " << getAverage() << endl;
    }

    void save(ofstream& out) {
        out << id << endl;
        out << name << endl;
        out << group << endl;

        out << grades.size() << endl;
        for (auto& g : grades) {
            g.save(out);
        }
    }

    void load(ifstream& in) {
        int count;

        in >> id;
        in.ignore(10000, '\n');

        getline(in, name);
        getline(in, group);

        in >> count;
        in.ignore(10000, '\n');

        grades.clear();
        for (int i = 0; i < count; i++) {
            Grade g;
            g.load(in);
            grades.push_back(g);
        }
    }
};

class StudentSystem {
private:
    vector<Student> students;

    int inputInt() {
        int x;
        while (true) {
            cin >> x;
            if (cin.fail()) {
                cout << "Ошибка ввода! Введите число: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            else {
                cin.ignore(10000, '\n');
                return x;
            }
        }
    }

public:
    void addStudent() {
        string name, group;
        int id;

        cout << "Введите ID: ";
        id = inputInt();

        if (findStudent(id) != nullptr) {
            cout << "Студент с ID " << id << " уже существует!\n";
            return;
        }

        cout << "Введите имя: ";
        getline(cin, name);

        cout << "Введите группу: ";
        getline(cin, group);

        students.push_back(Student(name, id, group));
        cout << "Студент добавлен!\n";
    }

    Student* findStudent(int id) {
        for (auto& s : students) {
            if (s.getId() == id) return &s;
        }
        return nullptr;
    }

    void addGrade() {
        int id;

        cout << "Введите ID студента: ";
        id = inputInt();

        Student* s = findStudent(id);
        if (!s) {
            cout << "Студент не найден!\n";
            return;
        }

        string subject;
        cout << "Введите дисциплину: ";
        getline(cin, subject);

        int grade;
        while (true) {
            cout << "Введите оценку (2-5): ";
            grade = inputInt();

            if (grade >= 2 && grade <= 5) break;
            cout << "Оценка должна быть от 2 до 5!\n";
        }

        Grade g(subject, grade);
        s->addGrade(g);
        cout << "Оценка добавлена!\n";
    }

    void showStudent() {
        cout << "Введите ID студента: ";
        int id = inputInt();

        Student* s = findStudent(id);
        if (!s) {
            cout << "Студент не найден!\n";
            return;
        }

        s->showInfo();
    }

    void showAll() {
        if (students.empty()) {
            cout << "Список студентов пуст.\n";
            return;
        }

        for (const auto& s : students) {
            s.showInfo();
            cout << "----------------\n";
        }
    }

    void showByGroup() {
        string group;

        cout << "Введите группу: ";
        getline(cin, group);

        bool found = false;

        for (const auto& s : students) {
            if (s.getGroup() == group) {
                s.showInfo();
                cout << "----------------\n";
                found = true;
            }
        }

        if (!found) {
            cout << "Студенты не найдены.\n";
        }
    }

    void saveToFile() {
        ofstream out("students.txt");

        out << students.size() << endl;
        for (auto& s : students) {
            s.save(out);
            out << "******************************************" << endl;
        }
    }

    void loadFromFile() {
        ifstream in("students.txt");
        if (!in) return;

        int count;
        in >> count;
        in.ignore(10000, '\n');

        students.clear();

        for (int i = 0; i < count; i++) {
            Student s;
            s.load(in);
            students.push_back(s);

            string separator;
            getline(in, separator);
        }
    }
};

int main() {
    setlocale(LC_CTYPE, "RUS");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    StudentSystem studentSystem;
    studentSystem.loadFromFile();

    int choice;

    do {
        cout << "\n===== МЕНЮ =====\n";
        cout << "1. Добавить студента\n";
        cout << "2. Добавить оценку\n";
        cout << "3. Показать студента\n";
        cout << "4. Показать всех студентов\n";
        cout << "5. Показать по группе\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";

        cin >> choice;
        cin.ignore(10000, '\n');

        switch (choice) {
        case 1: studentSystem.addStudent(); break;
        case 2: studentSystem.addGrade(); break;
        case 3: studentSystem.showStudent(); break;
        case 4: studentSystem.showAll(); break;
        case 5: studentSystem.showByGroup(); break;
        case 0:
            studentSystem.saveToFile();
            cout << "Данные сохранены. Выход...\n";
            break;
        default:
            cout << "Неверный выбор!\n";
        }

    } while (choice != 0);

    return 0;
}
