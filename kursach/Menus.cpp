#include "Menus.h"
#include "structs.h"
#include "AdminFunctions.h"

void drawMenuUser(int chosen_option, std::vector<std::string>& a) {
    Service::SetCursorPosition(0, 0);
    Service::SetConsoleColor(6);
    std::cout << "МЕНЮ ПОЛЬЗОВАТЕЛЯ" << std::endl;
    Service::SetConsoleColor(7);
    for (int i = 0; i < a.size(); i++) {
        if (i + 1 == chosen_option) {
            Service::SetConsoleColor(13);
            std::cout << a[i] << std::endl;
            Service::SetConsoleColor(7);
        }
        else
            std::cout << a[i] << std::endl;
    }
}

void drawMenuAdmin(int chosen_option, std::vector<std::string>& a) {
    Service::SetCursorPosition(0, 0);
    Service::SetConsoleColor(4);
    std::cout << "МЕНЮ АДМИНИСТРАТОРА" << std::endl;
    Service::SetConsoleColor(7);
    for (int i = 0; i < a.size(); i++) {
        if (i + 1 == chosen_option) {
            Service::SetConsoleColor(13);
            std::cout << a[i] << std::endl;
            Service::SetConsoleColor(7);
        }
        else
            std::cout << a[i] << std::endl;
    }
}

void drawMenu(int chosen_option, std::vector<std::string>& a) {
    Service::SetCursorPosition(0, 0);
    Service::SetConsoleColor(6);
    std::cout << "МЕНЮ" << std::endl;
    Service::SetConsoleColor(7);
    for (int i = 0; i < a.size(); i++) {
        if (i + 1 == chosen_option) {
            Service::SetConsoleColor(13);
            std::cout << a[i] << std::endl;
            Service::SetConsoleColor(7);
        }
        else
            std::cout << a[i] << std::endl;
    }
}

void Menu() {
    int counter = 1, chosen_option = 1;
    std::vector<std::string> options = { "Вход от имени администратора", "Вход от имени пользователя", "Выход из программы" };
    while (true) {
        drawMenu(counter, options);
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == 72 && counter > 1) counter--;
            else if (key == 72)
                counter = options.size();
            if (key == 80 && counter < options.size()) counter++;
            else if (key == 80)
                counter = 1;
        }
        else if (key == 13) {
            system("cls");
            chosen_option = counter;
            switch (chosen_option) {
            case 1:
                Authorization_Admin();
                continue;
            case 2:
                Authorization_User();
                continue;
            case 3:
                return;
            }
            std::cout << "Нажмите любую кнопку для продолжения. . .\n";
            _getch();
            system("cls");
        }
    }
}

void MenuAdmin() {
    int counter = 1, chosen_option = 1;
    Student newStudent;
    std::vector<std::string> options = {
        "Добавить нового студента",
        "Просмотреть данные (с сортировкой/фильтрацией)",
        "Поиск студентов",
        "Редактировать информацию о студенте",
        "Удалить студента",
        "Ввести данные об успеваемости студента",
        "Ввести данные о научной деятельности студента",
        "Ввести данные о спортивных/общественных мероприятиях",
        "Ввести взыскания",
        "Рассчитать стипендии",
        "Сформировать рейтинг",
        "Просмотр учётных записей пользователей",
        "Настройка прав доступа для пользователей",
        "Выход в меню 1-го уровня"
    };
    while (true) {
        drawMenuAdmin(counter, options);
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == 72 && counter > 1) counter--;
            else if (key == 72)
                counter = options.size();
            if (key == 80 && counter < options.size()) counter++;
            else if (key == 80)
                counter = 1;
        }
        else if (key == 13) {
            system("cls");
            chosen_option = counter;
            switch (chosen_option) {
            case 1:
                newStudent.Input();
                students.add(newStudent);
                break;
            case 2:
                ViewDataWithFilters(0);
                break;
            case 3:
                SearchStudents();
                break;
            case 4:
                ViewDataWithFilters(1);
                ChangeStudents();
                break;
            case 5:
                ViewDataWithFilters(1);
                DeleteStudents();
                break;
            case 6:
                EnterAcademicData();
                break;
            case 7:
                EnterScientificData();
                break;
            case 8:
                EnterSportsData();
                break;
            case 9:
                EnterPenalties();
                break;
            case 10:
                CalculateScholarships();
                break;
            case 11:
                GenerateRating();
                break;
            case 12:
                UsersDatabase();
                break;
            case 13:
                ControlUsersAccess();
                break;
            case 14:
                isAdminMode = false;
                currentStudent = nullptr;
                return;
            }
            std::cout << "Нажмите любую кнопку для продолжения. . .\n";
            _getch();
            system("cls");
        }
    }
}

void MenuUser() {
    int counter = 1, chosen_option = 1;
    std::vector<std::string> options = {
        "Просмотреть данные (с сортировкой/фильтрацией)",
        "Поиск студентов",
        "Сформировать рейтинг",
        "Рассчитать стипендию",
        "Вывести статистику",
        "Изменить данные для входа",
        "Выход в меню 1-го уровня"
    };

    while (true) {
        drawMenuUser(counter, options);
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == 72 && counter > 1) counter--;
            else if (key == 72)
                counter = options.size();
            if (key == 80 && counter < options.size()) counter++;
            else if (key == 80)
                counter = 1;
        }
        else if (key == 13) {
            system("cls");
            chosen_option = counter;
            switch (chosen_option) {
            case 1:
                ViewDataWithFilters(0);
                break;
            case 2:
                SearchStudents();
                break;
            case 3:
                GenerateRating();
                break;
            case 4:
                CalculateScholarships();
                break;
            case 5:
                PrintStatistics();
                break;
            case 6:
                ChangeLoginData();
                break;
            case 7:
                isAdminMode = false;
                currentStudent = nullptr;
                return;
            }
            std::cout << "Нажмите любую кнопку для продолжения. . .\n";
            _getch();
            system("cls");
        }
    }
}

void Authorization_Admin() {
    while (true) {
        std::string Login, Password = "";
        int symbol;
        std::cout << "Введите логин: ";
        Login = CheckStr();
        system("cls");
        int size = 0;
        while (true) {
            Service::hidePassword(Password.size(), 0, 0, 0, 0);
            symbol = _getch();
            if (symbol == 13) {
                break;
            }
            else if (symbol == 0x08) {
                if (Password.size() == 0)
                    continue;
                Password.pop_back();
                system("cls");
            }
            else {
                Password += char(symbol);
            }
        }
        system("cls");
        if (Lower(Login) == "admin" && Password == "admin") {
            isAdminMode = true;
            currentStudent = nullptr;
            Service::SetConsoleColor(4);
            std::cout << "Успешная авторизация! Добро пожаловать, администратор!\n";
            Service::SetConsoleColor(7);
            std::cout << "Нажмите любую кнопку для продолжения. . .\n";
            _getch();
            system("cls");
            MenuAdmin();
            return;
        }
        else {
            Service::SetConsoleColor(3);
            std::cout << "Неправильный логин или пароль!\n";
            Service::SetConsoleColor(7);
            std::cout << "Нажмите любую кнопку для продолжения. . .\n";
            _getch();
            system("cls");
            return;
        }
    }
}

void Authorization_User() {
    int counter = 1, chosen_option = 1;
    std::string Login, Password;
    std::vector<std::string> options{ "Войти в аккаунт", "Вернуться назад" };
    while (true) {
        system("cls");
        drawMenu(counter, options);
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == 72 && counter > 1) counter--;
            else if (key == 72)
                counter = options.size();
            if (key == 80 && counter < options.size()) counter++;
            else if (key == 80)
                counter = 1;
        }
        else if (key == 13) {
            system("cls");
            chosen_option = counter;
            std::string Login, Password;
            switch (chosen_option) {
            case 1:
                while (true) {
                    std::cout << "Введите логин: ";
                    Login = CheckStr();
                    system("cls");
                    int symbol;
                    Password = "";
                    while (true) {
                        Service::hidePassword(Password.size(), 0, 0, 0, 0);
                        symbol = _getch();
                        if (symbol == 13) {
                            break;
                        }
                        else if (symbol == 0x08) {
                            if (Password.size() == 0)
                                continue;
                            Password.pop_back();
                            system("cls");
                        }
                        else {
                            Password += char(symbol);
                        }
                    }
                    system("cls");
                    bool found = false;
                    for (int i = 0; i < students.size(); i++) {
                        Student& student = students.get(i);
                        if (Lower(student.getLogin()) == Lower(Login) &&
                            Service::hash(student.getPassword()) == Service::hash(Password)) {
                            found = true;

                            if (!student.isApproved()) {
                                Service::SetConsoleColor(4);
                                std::cout << "Аккаунт заблокирован администратором\n";
                                Service::SetConsoleColor(7);
                            }
                            else {
                                isAdminMode = false;
                                currentStudent = &student;

                                Service::SetConsoleColor(6);
                                std::cout << "Успешная авторизация! Добро пожаловать, "
                                    << student.getFullName() << "!\n";
                                Service::SetConsoleColor(7);
                                std::cout << "Нажмите любую кнопку для продолжения. . .\n";
                                _getch();
                                system("cls");
                                MenuUser();
                            }
                            break;
                        }
                    }
                    if (!found) {
                        Service::SetConsoleColor(3);
                        std::cout << "Неправильный логин или пароль!\n";
                        Service::SetConsoleColor(7);
                    }
                    break;
                }
                break;
            case 2:
                return;
            }
            std::cout << "Нажмите любую кнопку для продолжения. . .\n";
            _getch();
            system("cls");
        }
    }
}