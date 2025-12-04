#include "structs.h"


DataManager<Student> students;
std::vector<std::shared_ptr<Scholarship>> scholarships;
bool isAdminMode = false;
const Student* currentStudent = nullptr;

void Student::Input() {
    std::cout << "Введите фамилию студента:\n";
    lastName = CheckName();

    std::cout << "Введите имя студента:\n";
    firstName = CheckName();

    std::cout << "Введите группу:\n";
    while (true) {
        group = CheckStr();
        try {
            int temp = std::stoi(group);
            if (temp >= 100000 && temp <= 999999) break;
            std::cout << "Группа должна состоять из 6 цифр:\n";
        }
        catch (...) {
            std::cout << "Неверный формат ввода:\n";
        }
    }

    std::cout << "Придумайте логин: ";
    bool loginValid = false;
    while (!loginValid) {
        login = CheckStr();
        loginValid = true;
        for (int i = 0; i < students.size(); i++) {
            if (Lower(students.get(i).getLogin()) == Lower(login)) {
                std::cout << "Данный логин уже занят. Введите другой логин:\n";
                loginValid = false;
                break;
            }
        }
        if (login.empty()) {
            std::cout << "Логин не может быть пустым. Введите логин:\n";
            loginValid = false;
        }
    }
    system("cls");
    int symbol;
    std::string NewPassword = "";
    bool validPassword = false;
    while (!validPassword) {
        bool high = 0, chis = 0;
        for (int i = 0; i < NewPassword.size(); i++) {
            if (NewPassword[i] >= 'A' && NewPassword[i] <= 'Z')
                high = 1;
            if (NewPassword[i] >= '0' && NewPassword[i] <= '9')
                chis = 1;
        }
        Service::hidePassword(NewPassword.size(), 1, high, chis, 1);
        symbol = _getch();
        if (symbol == 13) {
            if (NewPassword.size() >= 8) {
                validPassword = true;
                //password = NewPassword;
                password = Service::hash(NewPassword);
                break;
            }
        }
        else if (symbol == 0x08) {
            if (NewPassword.size() == 0)
                continue;
            NewPassword.pop_back();
            system("cls");
        }
        else {
            NewPassword += char(symbol);
        }
    }
    system("cls");
    std::cout << "Форма обучения (1-бюджет, 0-платное):\n";
    std::string input;
    input = CheckStr();
    while (input != "1" && input != "0") {
        std::cout << "Неверный формат ввода:\n";
        input = CheckStr();
    }
    budgetForm = (input == "1");
    std::cout << "Введите средний балл:\n";
    while (true) {
        input = CheckStr();
        try {
            averageScore = std::stod(input);
            if (averageScore >= 0.0 && averageScore <= 10.0) break;
            std::cout << "Средний балл должен быть от 0 до 10:\n";
        }
        catch (...) {
            std::cout << "Неверный формат ввода:\n";
        }
    }
    std::cout << "Есть ли академические задолженности? (1-да, 0-нет):\n";
    input = CheckStr();
    while (input != "1" && input != "0") {
        std::cout << "Неправильная формат ввода:\n";
        input = CheckStr();
    }
    hasDebts = (input == "1");
    std::cout << "Есть ли социальные льготы? (1-да, 0-нет):\n";
    input = CheckStr();
    while (input != "1" && input != "0") {
        std::cout << "Неправильная формат ввода:\n";
        input = CheckStr();
    }
    socialBenefits = (input == "1");
    std::cout << "Количество научных мероприятий:\n";
    scientificActivities = CheckInt();
    std::cout << "Количество спортивных достижений:\n";
    sportsAchievements = CheckInt();
    std::cout << "Количество творческих мероприятий:\n";
    creativeActivities = CheckInt();
    approved = true;
}

void Student::Output() const {
    std::cout << "| " << std::left << std::setw(20) << getFullName() << " | "
        << std::setw(10) << group << " | "
        << std::setw(8) << (budgetForm ? "Бюджет" : "Платное") << " | "
        << std::setw(8) << std::fixed << std::setprecision(2) << averageScore << " | "
        << std::setw(6) << (hasDebts ? "Да" : "Нет") << " | "
        << std::setw(6) << (socialBenefits ? "Да" : "Нет") << " | "
        << std::setw(12) << std::fixed << std::setprecision(2) << totalScholarship << " |\n";
}

double Student::calculateRating() const {
    double rating = averageScore * 10;
    rating += scientificActivities * 5;
    rating += sportsAchievements * 3;
    rating += creativeActivities * 3;
    if (hasDebts) rating -= 50;
    return rating;
}

void Student::Change() {
    int counter = 1, chosen_option = 1;
    std::vector<std::string> options = {
        "Изменить фамилию", "Изменить имя", "Изменить группу",
        "Изменить форму обучения", "Изменить средний балл",
        "Изменить наличие задолженностей", "Изменить социальные льготы",
        "Изменить научные мероприятия", "Изменить спортивные достижения",
        "Изменить творческие мероприятия", "Закончить изменения"
    };
    while (true) {
        int input1;
        Service::SetCursorPosition(0, 0);
        Service::SetConsoleColor(6);
        std::cout << " РЕДАКТИРОВАНИЕ СТУДЕНТА " << std::endl;
        Service::SetConsoleColor(7);
        for (int i = 0; i < options.size(); i++) {
            if (i + 1 == counter) {
                Service::SetConsoleColor(13);
                std::cout << options[i] << std::endl;
                Service::SetConsoleColor(7);
            }
            else {
                std::cout << options[i] << std::endl;
            }
        }
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == 72 && counter > 1) counter--;
            else if (key == 72) counter = options.size();
            if (key == 80 && counter < options.size()) counter++;
            else if (key == 80) counter = 1;
        }
        else if (key == 13) {
            system("cls");
            chosen_option = counter;
            std::string input;
            switch (chosen_option) {
            case 1:
                std::cout << "Введите новую фамилию:\n";
                lastName = CheckName();
                break;
            case 2:
                std::cout << "Введите новое имя:\n";
                firstName = CheckName();
                break;
            case 3:
                std::cout << "Введите новую группу:\n";
                while (true) {
                    group = CheckStr();
                    try {
                        int temp = std::stoi(group);
                        if (temp >= 100000 && temp <= 999999) break;
                        std::cout << "Группа должна состоять из 6 цифр:\n";
                    }
                    catch (...) {
                        std::cout << "Неверный формат ввода:\n";
                    }
                }
                break;
            case 4:
                std::cout << "Форма обучения (1-бюджет, 0-платное):\n";
                input = CheckStr();
                while (input != "1" && input != "0") {
                    std::cout << "Неверный формат ввода:\n";
                    input = CheckStr();
                }
                budgetForm = (input == "1");
                break;
            case 5:
                std::cout << "Введите новый средний балл:\n";
                while (true) {
                    input = CheckStr();
                    try {
                        averageScore = std::stod(input);
                        if (averageScore >= 0.0 && averageScore <= 10.0) break;
                        std::cout << "Средний балл должен быть от 0 до 10:\n";
                    }
                    catch (...) {
                        std::cout << "Неверный формат ввода:\n";
                    }
                }
                break;
            case 6:
                std::cout << "Есть ли академические задолженности? (1-да, 0-нет):\n";
                input = CheckStr();
                while (input != "1" && input != "0") {
                    std::cout << "Неправильная формат ввода:\n";
                    input = CheckStr();
                }
                hasDebts = (input == "1");
                break;
            case 7:
                std::cout << "Есть ли социальные льготы? (1-да, 0-нет):\n";
                input = CheckStr();
                while (input != "1" && input != "0") {
                    std::cout << "Неправильная формат ввода:\n";
                    input = CheckStr();
                }
                socialBenefits = (input == "1");
                break;
            case 8:
                std::cout << "Количество научных мероприятий:\n";
                scientificActivities = CheckInt();
                break;
            case 9:
                std::cout << "Количество спортивных достижений:\n";
                sportsAchievements = CheckInt();
                break;
            case 10:
                std::cout << "Количество творческих мероприятий:\n";
                creativeActivities = CheckInt();
                break;
            case 11:
                return;
            }
            std::cout << "Нажмите любую кнопку для продолжения. . .\n";
            _getch();
            system("cls");
        }
    }
}