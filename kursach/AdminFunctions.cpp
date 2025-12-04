#include "AdminFunctions.h"
#include "Functions.h"
#include "structs.h"

void UsersDatabase() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет зарегистрированных студентов\n";
        return;
    }

    Service::SetConsoleColor(9);
    std::cout << "БАЗА ДАННЫХ СТУДЕНТОВ:\n";
    Service::SetConsoleColor(7);

    for (int i = 0; i < students.size(); i++) {
        const Student& student = students.get(i);
        Service::SetConsoleColor(9);
        std::cout << "Пользователь номер " << i + 1 << std::endl;
        Service::SetConsoleColor(7);
        std::cout <<"ФИО: "<< student.getFullName() << std::endl <<"Логин: " << student.getLogin() << std::endl<<"Статус:" << (student.isApproved() ? "Активен" : "Заблокирован") << "\n";
    }
}

void ControlUsersAccess() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет зарегистрированных студентов\n";
        return;
    }

    UsersDatabase();

    std::cout << "\nВведите номер студента для блокировки/разблокировки (от 1 до " << students.size() << "): ";
    int pos = CheckInt();

    while (pos < 1 || pos > students.size()) {
        std::cout << "Неверный номер. Введите снова: ";
        pos = CheckInt();
    }

    Student& student = students.get(pos - 1);

    if (student.isApproved()) {
        student.ban();
        std::cout << "Студент " << student.getFullName() << " заблокирован.\n";
    }
    else {
        student.unban();
        std::cout << "Студент " << student.getFullName() << " разблокирован.\n";
    }
}

void ChangeStudents() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
    }
    else {
        int pos;
        std::cout << "Введите номер студента, которого хотите изменить(от 1 до " << students.size() << ")\n";
        pos = CheckInt();
        while (pos > students.size() || pos < 1) {
            std::cout << "Неверный номер студента. Введите снова:\n";
            pos = CheckInt();
        }
        system("cls");
        students.get(pos - 1).Change();
    }
}

void DeleteStudents() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
    }
    else {
        int pos;
        std::cout << "Введите номер студента, которого хотите удалить(от 1 до " << students.size() << ")\n";
        pos = CheckInt();
        while (pos > students.size() || pos < 1) {
            std::cout << "Неверный номер студента. Введите снова:\n";
            pos = CheckInt();
        }
        system("cls");
        students.remove(pos - 1);
        std::cout << "Студент успешно удален\n";
    }
}