#include "Functions.h"
#include "structs.h"

using namespace std;

std::string Service::hash(std::string password) {
    std::string salt = "ggAWF412wresf342sfdklifjoeu4234wreu8t7u53weriaRU85OI5REUIJ5OI3WERFUIHNJi590weruifJI90U8259HRF9Iru8itjgopi4t3uhitji0e384325u9hotwerj9-3284504htujiw038534wjeirontuhei83504tKMIJ@O!#$()RJIJROUR!IWRUO*!(I@PO$RWEUOIPO12j4uqoWRIJRIUOHIJO!@$UGIHOJ#!@$U(#OHITJ(#)!*$I@UO#%THEWN)(#@JN(U%ORTIPJ@#U(OIP%JTER)WIRJAORUDIJ@$#I$OEWNLFWIJ#erdit403uti09589u34ojerirj9023rjoe9treoiwurpjewkjerbrds3456exrdtfvgbhYFGVHFCXSF345hft43etrHDFQEWEWEASGD312dgf3543";
    std::string alphabet = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    password += salt;
    std::string hash = "";
    int sum = 0;
    for (int i = 0; i < password.size(); i++) {
        sum += password[i];
    }
    while (sum > 0) {
        hash += alphabet[sum % alphabet.size()];
        sum /= 62;
    }
    return hash;
}

int CheckInt() {
    while (true) {
        int data;
        cin >> data;
        if (cin.good()) {
            cin.setf(ios::skipws);
            return data;
        }
        else if (cin.bad()) {
            cout << "Фатальная ошибка\n";
        }
        else if (cin.eof()) {
            cout << "Достигнут конец потока\n";
        }
        else if (cin.fail()) {
            cout << "Ошибка ввода!\n";
        }
        cin.clear();
        cout << "Введите число:\n";
        cin.ignore(10, '\n');
    }
}

std::string CheckName() {
    std::string text;
    bool good = true;
    while (true) {
        good = true;
        getline(std::cin, text);
        if (!text.empty()) {
            for (int i = 0; i < text.size(); i++) {
                if (!((text[i] >= 'a' && text[i] <= 'z') ||
                    (text[i] >= 'A' && text[i] <= 'Z') ||
                    (text[i] >= 'а' && text[i] <= 'я') ||
                    (text[i] >= 'А' && text[i] <= 'Я') ||
                    text[i] == ' ' || text[i] == '-' || text[i] == 'ё' || text[i] == 'Ё')) {
                    good = false;
                    break;
                }
            }
        }
        if (good && !text.empty()) {
            return text;
        }
        else {
            std::cout << "Ошибка: можно использовать только буквы, пробел и дефис. Попробуйте снова:\n";
        }
    }
}

std::string CheckStr() {
    std::string text;
    bool good = true;
    while (true) {
        good = true;
        getline(std::cin, text);
        if (!text.empty()) {
            for (int i = 0; i < text.size(); i++) {
                if ((text[i] <= '9' && text[i] >= '0') ||
                    (text[i] <= 'z' && text[i] >= 'A') ||
                    text[i] == ' ' || text[i] == '-' || text[i] == '!' ||
                    text[i] == '+' || text[i] == '/' || text[i] == '(' ||
                    text[i] == ')' || (text[i] <= 'я' && text[i] >= 'а') ||
                    (text[i] <= 'Я' && text[i] >= 'А') || text[i] == '.' ||
                    text[i] == 'ё' || text[i] == 'Ё') {
                    continue;
                }
                else {
                    good = false;
                    break;
                }
            }
        }
        if (good && !text.empty()) {
            return text;
        }
        else {
            std::cout << "Ошибка: введены недопустимые символы. Попробуйте снова:\n";
        }
    }
}

string Lower(string str) {
    string result = str;
    for (char& c : result) {
        if (c >= 'A' && c <= 'Z') c += 32;
        else if (c >= 'А' && c <= 'Я') c += 32;
        else if (c == 'Ё') c = 'ё';
    }
    return result;
}

void Service::SetCursorPosition(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void Service::SetConsoleColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void Service::hidePassword(int size, int type, bool high, bool chis, bool need) {
    Service::SetCursorPosition(0, 0);
    int hard = 0;
    if (type == 0)
        std::cout << "Введите пароль: ";
    if (type == 1) {
        if (size >= 8) {
            system("cls");
        }
        std::cout << "Придумайте пароль (минимум 8 символов): ";
    }
    for (int i = 0; i < size; i++) {
        std::cout << '*';
    }
    if (need) {
        if (size >= 8) {
            hard++;
        }
        else {
            Service::SetConsoleColor(4);
            std::cout << "\nПароль слишком короткий (минимум 8 символов)";
            Service::SetConsoleColor(7);
            return;
        }
        if (size > 12) {
            hard++;
        }
        if (high == 1 && chis == 1) {
            hard++;
        }
        if (hard == 1) {
            Service::SetConsoleColor(3);
            std::cout << "\nСлабый пароль";
            Service::SetConsoleColor(7);
        }
        else if (hard == 2) {
            Service::SetConsoleColor(6);
            std::cout << "\nСредний пароль";
            Service::SetConsoleColor(7);
        }
        else if (hard >= 3) {
            Service::SetConsoleColor(2);
            std::cout << "\nСложный пароль";
            Service::SetConsoleColor(7);
        }
    }
}

void SortStudents() {
    int counter = 1, chosen_option = 1;
    std::vector<std::string> options = {
        "Сортировать по фамилии", "Сортировать по группе",
        "Сортировать по среднему баллу", "Сортировать по стипендии",
        "Закончить сортировку"
    };
    while (true) {
        Service::SetCursorPosition(0, 0);
        Service::SetConsoleColor(6);
        std::cout << "СОРТИРОВКА СТУДЕНТОВ " << std::endl;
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
            switch (chosen_option) {
            case 1:
                students.sort([](const Student& a, const Student& b) {
                    return a.getLastName() < b.getLastName();
                    });
                break;
            case 2:
                students.sort([](const Student& a, const Student& b) {
                    return a.getGroup() < b.getGroup();
                    });
                break;
            case 3:
                students.sort([](const Student& a, const Student& b) {
                    return a.getAverageScore() > b.getAverageScore();
                    });
                break;
            case 4:
                students.sort([](const Student& a, const Student& b) {
                    return a.getTotalScholarship() > b.getTotalScholarship();
                    });
                break;
            case 5:
                return;
            }
            OutputStudents();
            std::cout << "Нажмите любую кнопку для продолжения. . .\n";
            _getch();
            system("cls");
        }
    }
}

void SearchStudents() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
        return;
    }
    int counter = 1, chosen_option = 1;
    std::vector<std::string> options = {
        "Поиск по ФИО",
        "Поиск по группе",
        "Поиск по всем полям",
        "Закончить поиск"
    };
    while (true) {
        Service::SetCursorPosition(0, 0);
        Service::SetConsoleColor(6);
        std::cout << "ПОИСК СТУДЕНТОВ" << std::endl;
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

            if (chosen_option == 4) {
                return;
            }

            std::cout << "Введите ключевое слово для поиска: ";
            std::string keyword = CheckStr();

            if (keyword.empty()) {
                std::cout << "Ошибка: ключевое слово не может быть пустым!\n";
                std::cout << "Нажмите любую кнопку для продолжения. . .\n";
                _getch();
                continue;
            }

            DataManager<Student> searchResults;
            std::string searchType;
            for (int i = 0; i < students.size(); i++) {
                const Student& student = students.get(i);
                bool found = false;
                switch (chosen_option) {
                case 1:
                    searchType = "по ФИО";
                    if (Lower(student.getFullName()).find(Lower(keyword)) != std::string::npos) {
                        found = true;
                    }
                    break;
                case 2:
                    searchType = "по группе";
                    if (Lower(student.getGroup()).find(Lower(keyword)) != std::string::npos) {
                        found = true;
                    }
                    break;
                case 3:
                    searchType = "по всем полям";
                    if (Lower(student.getLastName()).find(Lower(keyword)) != std::string::npos ||
                        Lower(student.getFirstName()).find(Lower(keyword)) != std::string::npos ||
                        Lower(student.getGroup()).find(Lower(keyword)) != std::string::npos) {
                        found = true;
                    }
                    break;
                case 4:
                    return;
                }

                if (found) {
                    searchResults.add(student);
                }
            }
            system("cls");
            std::cout << "РЕЗУЛЬТАТЫ ПОИСКА " << searchType << ": '" << keyword << "'\n";
            std::cout << "+--------------------------------------------------------------------------------------+\n";
            std::cout << "Найдено студентов: " << searchResults.size() << "\n";
            if (searchResults.empty()) {
                std::cout << "Студенты по заданному критерию не найдены.\n";
                std::cout << "Попробуйте изменить ключевое слово или критерий поиска.\n";
            }
            else {
                std::cout << "+----------------------+------------+----------+----------+--------+--------+--------------+\n";
                std::cout << "| ФИО                  | Группа     | Форма    | Ср. балл | Долги  | Льготы | Стипендия    |\n";
                std::cout << "+----------------------+------------+----------+----------+--------+--------+--------------+\n";
                searchResults.sort([](const Student& a, const Student& b) {
                    return a.getLastName() < b.getLastName();
                    });
                for (int i = 0; i < searchResults.size(); i++) {
                    searchResults.get(i).Output();
                }
                std::cout << "+----------------------+------------+----------+----------+--------+--------+--------------+\n";
            }
            std::cout << "\nНажмите любую кнопку для продолжения. . .\n";
            _getch();
            system("cls");
        }
    }
}

std::vector<std::string> WrapText(const std::string& text, int width) {
    std::vector<std::string> lines;
    if (text.length() <= width) {
        lines.push_back(text);
        return lines;
    }
    int start = 0;
    while (start < text.length()) {
        int end = start + width;
        if (end >= text.length()) {
            lines.push_back(text.substr(start));
            break;
        }
        int last_space = text.rfind(' ', end);
        if (last_space != std::string::npos && last_space > start) {
            end = last_space;
        }
        lines.push_back(text.substr(start, end - start));
        start = end + 1;
    }
    return lines;
}

void OutputStudents() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
        return;
    }
    std::cout << "+--------------------+----------+--------+----------+------+------+------------+\n";
    std::cout << "| ФИО               | Группа   | Форма  | Ср. балл| Долги|Льготы| Стипендия  |\n";
    std::cout << "+--------------------+----------+--------+----------+------+------+------------+\n";
    for (int i = 0; i < students.size(); i++) {
        const Student& student = students.get(i);
        std::string fullName = student.getFullName();
        if (fullName.length() > 18) {
            fullName = fullName.substr(0, 15) + "...";
        }
        std::string group = student.getGroup();
        if (group.length() > 8) {
            group = group.substr(0, 6) + "..";
        }
        std::cout << "| " << std::left << std::setw(18) << fullName << " | "
            << std::setw(8) << group << " | "
            << std::setw(6) << (student.isBudgetForm() ? "Бюдж." : "Плат.") << " | "
            << std::setw(8) << std::fixed << std::setprecision(2) << student.getAverageScore() << " | "
            << std::setw(4) << (student.getHasDebts() ? "Да" : "Нет") << " | "
            << std::setw(4) << (student.hasSocialBenefits() ? "Да" : "Нет") << " | "
            << std::setw(10) << std::fixed << std::setprecision(2) << student.getTotalScholarship() << " |\n";
    }
    std::cout << "+--------------------+----------+--------+----------+------+------+------------+\n";
}

void CalculateScholarships() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
        return;
    }
    if (scholarships.empty()) {
        scholarships = LoadScholarships();
    }
    if (isAdminMode) {
        CalculateAllScholarships();
    }
    else {
        CalculateSingleStudentScholarship();
    }
}

void CalculateAllScholarships() {
    double totalAmount = 0.0;
    int recipients = 0;
    std::cout << "РАСЧЕТ СТИПЕНДИЙ (ВСЕ СТУДЕНТЫ):\n";
    std::cout << "+----------------------+------------+";
    for (const auto& scholarship : scholarships) {
        std::cout << "+----------+";
    }
    std::cout << "+--------------+\n";
    std::cout << "| ФИО                  | Группа     |";
    for (const auto& scholarship : scholarships) {
        std::cout << std::setw(10) << scholarship->getType().substr(0, 9) << "|";
    }
    std::cout << " Итоговая   |\n";
    std::cout << "+----------------------+------------+";
    for (int i = 0; i < scholarships.size(); i++) {
        std::cout << "+----------+";
    }
    std::cout << "+--------------+\n";
    for (int i = 0; i < students.size(); i++) {
        Student& student = students.get(i);
        double total = 0.0;
        std::cout << "| " << std::left << std::setw(20) << student.getFullName() << " | " << std::setw(10) << student.getGroup() << " |";
        for (const auto& scholarship : scholarships) {
            double amount = scholarship->calculateAmount(student);
            total += amount;
            std::cout << std::setw(10) << std::fixed << std::setprecision(2) << amount << "|";
        }
        student.setTotalScholarship(total);
        if (total > 0) {
            recipients++;
            totalAmount += total;
        }
        std::cout << std::setw(12) << std::fixed << std::setprecision(2) << total << " |\n";
    }
    std::cout << "+----------------------+------------+";
    for (int i = 0; i < scholarships.size(); i++) {
        std::cout << "+----------+";
    }
    std::cout << "+--------------+\n";
    std::cout << "\nСТАТИСТИКА:\n";
    std::cout << "Всего студентов: " << students.size() << "\n";
    std::cout << "Получают стипендию: " << recipients << "\n";
    std::cout << "Общая сумма выплат: " << totalAmount << " руб.\n";
}

void CalculateSingleStudentScholarship() {
    if (currentStudent == nullptr) {
        std::cout << "Ошибка: данные студента не найдены!\n";
        return;
    }
    Student& student = const_cast<Student&>(*currentStudent);
    double total = 0.0;
    std::cout << "ВАША СТИПЕНДИЯ\n";
    std::cout << "========================================\n";
    std::cout << "Студент: " << student.getFullName() << "\n";
    std::cout << "Группа: " << student.getGroup() << "\n";
    std::cout << "Форма обучения: " << (student.isBudgetForm() ? "Бюджет" : "Платное") << "\n";
    std::cout << "Средний балл: " << std::fixed << std::setprecision(2) << student.getAverageScore() << "\n";
    std::cout << "Академические задолженности: " << (student.getHasDebts() ? "Да" : "Нет") << "\n";
    std::cout << "Социальные льготы: " << (student.hasSocialBenefits() ? "Да" : "Нет") << "\n";
    std::cout << "========================================\n\n";
    std::cout << "РАСЧЕТ СТИПЕНДИЙ:\n";
    std::cout << "+--------------------------------+------------+\n";
    std::cout << "| Тип стипендии                  |Сумма (руб.)|\n";
    std::cout << "+--------------------------------+------------+\n";

    for (const auto& scholarship : scholarships) {
        double amount = scholarship->calculateAmount(student);
        total += amount;
        std::string type = scholarship->getType();
        if (type.length() > 30) {
            type = type.substr(0, 27) + "...";
        }
        std::cout << "| " << std::left << std::setw(30) << type
            << " | " << std::setw(10) << std::fixed << std::setprecision(2) << amount << " |\n";
    }
    student.setTotalScholarship(total);
    std::cout << "+--------------------------------+------------+\n";
    std::cout << "| ИТОГО:                         | "<< std::setw(10) << std::fixed << std::setprecision(2) << total << " |\n";
    std::cout << "+--------------------------------+------------+\n";
    std::cout << "\nОБЪЯСНЕНИЕ РАСЧЕТА:\n";
    std::cout << "-------------------\n";
    bool anyScholarship = false;
    for (const auto& scholarship : scholarships) {
        double amount = scholarship->calculateAmount(student);
        if (amount > 0) {
            anyScholarship = true;
            std::string desc = scholarship->getDescription();
            std::vector<std::string> lines = WrapText(desc, 50);
            std::cout << lines[0] << " - " << amount << " руб.\n";
            for (int i = 1; i < lines.size(); i++) {
                std::cout << "  " << lines[i] << "\n";
            }
        }
    }

    if (!anyScholarship) {
        std::cout << "К сожалению, вы не соответствуете критериям для получения стипендии.\n\n";
        std::cout << "Возможные причины:\n";
        std::cout << (!student.isBudgetForm() ? "Обучаетесь на платной основе\n" : "");
        std::cout << (student.getHasDebts() ? "Имеете академические задолженности\n" : "");
        std::cout << (student.getAverageScore() < 5.0 ? "Средний балл ниже 5.0 (ваш балл: " + std::to_string(student.getAverageScore()) + ")\n" : "");
        std::cout << (!student.hasSocialBenefits() ? "Не имеете социальных льгот\n" : "");
        int totalActivities = student.getScientificActivities() +
            student.getSportsAchievements() +
            student.getCreativeActivities();
        std::cout << "• " << (totalActivities < 3 ?
            "Недостаточно внеучебных достижений (ваши достижения: " + std::to_string(totalActivities) + ")\n" : "");
    }
}

void PrintStatistics() {
    if (students.size() < 3) {
        std::cout << "Недостаточно студентов для составления статистики!\n";
        return;
    }
    Service::SetConsoleColor(2);
    std::cout << " Топ 3 студента с наибольшим средним баллом:\n";
    Service::SetConsoleColor(7);
    DataManager<Student> tempStudents;
    for (int i = 0; i < students.size(); i++) {
        tempStudents.add(students.get(i));
    }
    tempStudents.sort([](const Student& a, const Student& b) {
        return a.getAverageScore() > b.getAverageScore();
        });
    std::cout << "+----------------------+------------+----------+----------+\n";
    std::cout << "| ФИО                  | Группа     | Ср. балл | Рейтинг  |\n";
    std::cout << "+----------------------+------------+----------+----------+\n";
    for (int i = 0; i < (std::min)(3, (int)tempStudents.size()); i++) {
        std::cout << "| " << std::left << std::setw(20) << tempStudents.get(i).getFullName()
            << " | " << std::setw(10) << tempStudents.get(i).getGroup()
            << " | " << std::setw(8) << std::fixed << std::setprecision(2) << tempStudents.get(i).getAverageScore()
            << " | " << std::setw(8) << std::fixed << std::setprecision(2) << tempStudents.get(i).calculateRating() << " |\n";
    }
    std::cout << "+----------------------+------------+----------+----------+\n";
    Service::SetConsoleColor(2);
    std::cout << "\n Топ 3 студента с наибольшей стипендией:\n";
    Service::SetConsoleColor(7);
    tempStudents.sort([](const Student& a, const Student& b) {
        return a.getTotalScholarship() > b.getTotalScholarship();
        });
    std::cout << "+----------------------+------------+--------------+----------+\n";
    std::cout << "| ФИО                  | Группа     | Стипендия    | Рейтинг  |\n";
    std::cout << "+----------------------+------------+--------------+----------+\n";
    for (int i = 0; i < (std::min)(3, (int)tempStudents.size()); i++) {
        std::cout << "| " << std::left << std::setw(20) << tempStudents.get(i).getFullName()
            << " | " << std::setw(10) << tempStudents.get(i).getGroup()
            << " | " << std::setw(12) << std::fixed << std::setprecision(2) << tempStudents.get(i).getTotalScholarship()
            << " | " << std::setw(8) << std::fixed << std::setprecision(2) << tempStudents.get(i).calculateRating() << " |\n";
    }
    std::cout << "+----------------------+------------+--------------+----------+\n";
    Service::SetConsoleColor(2);
    std::cout << "\n Статистика по группам:\n";
    Service::SetConsoleColor(7);
    std::map<std::string, std::pair<int, double>> groupStats;
    for (int i = 0; i < students.size(); i++) {
        const Student& student = students.get(i);
        std::string group = student.getGroup();
        groupStats[group].first++;
        groupStats[group].second += student.getTotalScholarship();
    }
    std::cout << "+------------+----------+----------------+\n";
    std::cout << "| Группа     | Студентов| Сумма стипендий|\n";
    std::cout << "+------------+----------+----------------+\n";
    for (auto& pair : groupStats) {
        std::cout << "| " << std::setw(10) << pair.first
            << " | " << std::setw(8) << pair.second.first
            << " | " << std::setw(14) << std::fixed << std::setprecision(2) << pair.second.second << " |\n";
    }
    std::cout << "+------------+----------+----------------+\n";
}

void SaveStudents(DataManager<Student>& students, const std::string& filename) {
    std::ofstream file(filename);
    if (file.is_open()) {
        for (int i = 0; i < students.size(); i++) {
            const Student& student = students.get(i);
            file << student.getFirstName() << ";"
                << student.getLastName() << ";"
                << student.getGroup() << ";"
                << student.isBudgetForm() << ";"
                << student.getAverageScore() << ";"
                << student.getHasDebts() << ";"
                << student.hasSocialBenefits() << ";"
                << student.getScientificActivities() << ";"
                << student.getSportsAchievements() << ";"
                << student.getCreativeActivities() << ";"
                << student.getTotalScholarship() << ";"
                << student.getLogin() << ";"
                << student.getPassword() << ";"
                << student.isApproved() << "\n";
        }
        file.close();
    }
    else {
        std::cerr << "Не удалось открыть файл для записи.\n";
    }
}

DataManager<Student> LoadStudents(const std::string& filename) {
    std::ifstream file(filename);
    DataManager<Student> students;
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::istringstream stream(line);
            std::string firstName, lastName, group, login, password;
            bool budgetForm, hasDebts, socialBenefits, approved;
            double averageScore, totalScholarship;
            int scientificActivities, sportsAchievements, creativeActivities;
            char delimiter;
            std::getline(stream, firstName, ';');
            std::getline(stream, lastName, ';');
            std::getline(stream, group, ';');
            stream >> budgetForm >> delimiter
                >> averageScore >> delimiter
                >> hasDebts >> delimiter
                >> socialBenefits >> delimiter
                >> scientificActivities >> delimiter
                >> sportsAchievements >> delimiter
                >> creativeActivities >> delimiter
                >> totalScholarship >> delimiter;
            std::getline(stream, login, ';');
            std::getline(stream, password, ';');
            stream >> approved;
            Student student(firstName, lastName, group, budgetForm, averageScore,
                hasDebts, socialBenefits, scientificActivities,
                sportsAchievements, creativeActivities, login, password);
            student.setTotalScholarship(totalScholarship);
            student.setApproved(approved);
            students.add(student);
        }
        file.close();
    }
    else {
        std::cerr << "Не удалось открыть файл для чтения. Будет создана новая база.\n";
    }
    return students;
}

std::vector<std::shared_ptr<Scholarship>> LoadScholarships() {
    std::vector<std::shared_ptr<Scholarship>> scholarships;
    scholarships.push_back(std::make_shared<AcademicScholarship>());
    scholarships.push_back(std::make_shared<SocialScholarship>());
    scholarships.push_back(std::make_shared<AdvancedScholarship>());
    return scholarships;
}

void EnterAcademicData() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
        return;
    }
    int pos;
    std::cout << "Введите номер студента для ввода данных об успеваемости (от 1 до " << students.size() << ")\n";
    pos = CheckInt();
    while (pos > students.size() || pos < 1) {
        std::cout << "Неверный номер студента. Введите снова:\n";
        pos = CheckInt();
    }
    Student& student = students.get(pos - 1);

    std::cout << "Ввод данных об успеваемости для " << student.getFullName() << ":\n";

    std::cout << "Введите средний балл:\n";
    while (true) {
        std::string input = CheckStr();
        try {
            double score = std::stod(input);
            if (score >= 0.0 && score <= 10.0) {
                student.setAverageScore(score);
                break;
            }
            std::cout << "Средний балл должен быть от 0 до 10:\n";
        }
        catch (...) {
            std::cout << "Неверный формат ввода:\n";
        }
    }

    std::cout << "Есть ли академические задолженности? (1-да, 0-нет):\n";
    std::string input = CheckStr();
    while (input != "1" && input != "0") {
        std::cout << "Неверный формат ввода. Введите 1 или 0:\n";
        input = CheckStr();
    }
    student.setHasDebts(input == "1");

    std::cout << "Данные об успеваемости успешно обновлены!\n";
}

void EnterScientificData() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
        return;
    }

    int pos;
    std::cout << "Введите номер студента для ввода данных о научной деятельности (от 1 до " << students.size() << ")\n";
    pos = CheckInt();
    while (pos > students.size() || pos < 1) {
        std::cout << "Неверный номер студента. Введите снова:\n";
        pos = CheckInt();
    }
    Student& student = students.get(pos - 1);
    std::cout << "Ввод данных о научной деятельности для " << student.getFullName() << ":\n";
    std::cout << "Количество научных мероприятий:\n";
    int science = CheckInt();
    student.setScientificActivities(science);
    std::cout << "Данные о научной деятельности успешно обновлены!\n";
}

void EnterSportsData() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
        return;
    }

    int pos;
    std::cout << "Введите номер студента для ввода данных о спортивных мероприятиях (от 1 до " << students.size() << ")\n";
    pos = CheckInt();
    while (pos > students.size() || pos < 1) {
        std::cout << "Неверный номер студента. Введите снова:\n";
        pos = CheckInt();
    }

    Student& student = students.get(pos - 1);

    std::cout << "Ввод данных о спортивных мероприятиях для " << student.getFullName() << ":\n";

    std::cout << "Количество спортивных достижений:\n";
    int sports = CheckInt();
    student.setSportsAchievements(sports);

    std::cout << "Количество творческих мероприятий:\n";
    int creative = CheckInt();
    student.setCreativeActivities(creative);

    std::cout << "Данные о спортивных и общественных мероприятиях успешно обновлены!\n";
}

void EnterPenalties() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
        return;
    }

    int pos;
    std::cout << "Введите номер студента для ввода взысканий (от 1 до " << students.size() << ")\n";
    pos = CheckInt();
    while (pos > students.size() || pos < 1) {
        std::cout << "Неверный номер студента. Введите снова:\n";
        pos = CheckInt();
    }

    Student& student = students.get(pos - 1);

    std::cout << "Ввод взысканий для " << student.getFullName() << ":\n";
    std::cout << "Установить академические задолженности? (1-да, 0-нет): ";
    std::string input = CheckStr();
    while (input != "1" && input != "0") {
        std::cout << "Неверный формат ввода. Введите 1 или 0:\n";
        input = CheckStr();
    }
    student.setHasDebts(input == "1");

    std::cout << "Взыскания успешно применены!\n";
}

void ChangeLoginData() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет зарегистрированных студентов\n";
        return;
    }
    std::cout << "Изменение данных для входа:\n";
    std::cout << "Введите текущий логин: ";
    std::string currentLogin = CheckStr();
    std::cout << "Введите текущий пароль: ";
    std::string currentPassword = CheckStr();
    int studentIndex = -1;
    for (int i = 0; i < students.size(); i++) {
        if (Lower(students.get(i).getLogin()) == Lower(currentLogin) &&
            students.get(i).getPassword() == currentPassword) {
            studentIndex = i;
            break;
        }
    }
    if (studentIndex == -1) {
        std::cout << "Неверный логин или пароль!\n";
        return;
    }
    Student& student = students.get(studentIndex);
    std::cout << "Введите новый логин: ";
    std::string newLogin = CheckStr();
    for (int i = 0; i < students.size(); i++) {
        if (i != studentIndex && Lower(students.get(i).getLogin()) == Lower(newLogin)) {
            std::cout << "Этот логин уже занят!\n";
            return;
        }
    }
    std::cout << "Введите новый пароль: ";
    std::string newPassword = CheckStr();
    student.setLogin(newLogin);
    student.setPassword(Service::hash(newPassword));
    std::cout << "Данные для входа успешно изменены!\n";
}

void GenerateRating() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
        return;
    }
    DataManager<Student> tempStudents;
    for (int i = 0; i < students.size(); i++) {
        tempStudents.add(students.get(i));
    }
    tempStudents.sort([](const Student& a, const Student& b) {
        return a.calculateRating() > b.calculateRating();
        });
    std::cout << "РЕЙТИНГ СТУДЕНТОВ:\n";
    std::cout << "+----+----------------------+------------+----------+----------+--------+--------+----------+\n";
    std::cout << "| №  | ФИО                  | Группа     | Ср. балл | Долги    | Льготы | Рейтинг| Стипендия|\n";
    std::cout << "+----+----------------------+------------+----------+----------+--------+--------+----------+\n";
    for (int i = 0; i < tempStudents.size(); i++) {
        const Student& student = tempStudents.get(i);
        std::cout << "| " << std::left << std::setw(2) << i + 1
            << " | " << std::setw(20) << student.getFullName()
            << " | " << std::setw(10) << student.getGroup()
            << " | " << std::setw(8) << std::fixed << std::setprecision(2) << student.getAverageScore()
            << " | " << std::setw(8) << (student.getHasDebts() ? "Да" : "Нет")
            << " | " << std::setw(6) << (student.hasSocialBenefits() ? "Да" : "Нет")
            << " | " << std::setw(7) << std::fixed << std::setprecision(2) << student.calculateRating()
            << " | " << std::setw(8) << std::fixed << std::setprecision(2) << student.getTotalScholarship() << " |\n";
    }
    std::cout << "+----+----------------------+------------+----------+----------+--------+--------+----------+\n";
}

void FilterStudents() {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
        return;
    }
    std::string lastNameFilter, groupFilter;
    double minScore = 0.0, maxScore = 10.0;
    bool budgetFilter = true, debtsFilter = false, socialFilter = false;
    bool useBudgetFilter = false, useDebtsFilter = false, useSocialFilter = false;
    std::cout << "ФИЛЬТРАЦИЯ СТУДЕНТОВ\n\n";
    std::cout << "Фамилия (Enter - пропустить): ";
    lastNameFilter = CheckStr();
    std::cout << "Группа (Enter - пропустить): ";
    groupFilter = CheckStr();
    std::cout << "Минимальный средний балл (0 - пропустить): ";
    std::string scoreInput = CheckStr();
    if (!scoreInput.empty()) {
        try {
            minScore = std::stod(scoreInput);
        }
        catch (...) {
            minScore = 0.0;
        }
    }
    std::cout << "Максимальный средний балл (10 - пропустить): ";
    scoreInput = CheckStr();
    if (!scoreInput.empty()) {
        try {
            maxScore = std::stod(scoreInput);
        }
        catch (...) {
            maxScore = 10.0;
        }
    }
    std::cout << "Форма обучения (1-бюджет, 0-платное, Enter - пропустить): ";
    std::string budgetInput = CheckStr();
    if (!budgetInput.empty()) {
        useBudgetFilter = true;
        budgetFilter = (budgetInput == "1");
    }
    std::cout << "Наличие долгов (1-да, 0-нет, Enter - пропустить): ";
    std::string debtsInput = CheckStr();
    if (!debtsInput.empty()) {
        useDebtsFilter = true;
        debtsFilter = (debtsInput == "1");
    }
    std::cout << "Социальные льготы (1-да, 0-нет, Enter - пропустить): ";
    std::string socialInput = CheckStr();
    if (!socialInput.empty()) {
        useSocialFilter = true;
        socialFilter = (socialInput == "1");
    }
    if (lastNameFilter.empty() && groupFilter.empty() && minScore == 0.0 &&
        maxScore == 10.0 && !useBudgetFilter && !useDebtsFilter && !useSocialFilter) {
        std::cout << "ОШИБКА: Не указано ни одного критерия фильтрации!\n";
        std::cout << "Нажмите любую кнопку для продолжения. . .\n";
        _getch();
        return;
    }
    DataManager<Student> filteredStudents;
    for (int i = 0; i < students.size(); i++) {
        const Student& student = students.get(i);
        bool matches = true;
        if (!lastNameFilter.empty()) {
            std::string studentLastName = Lower(student.getLastName());
            std::string filterLastName = Lower(lastNameFilter);
            if (studentLastName.find(filterLastName) == std::string::npos) {
                matches = false;
            }
        }
        if (matches && !groupFilter.empty()) {
            std::string studentGroup = Lower(student.getGroup());
            std::string filterGroup = Lower(groupFilter);
            if (studentGroup != filterGroup) {
                matches = false;
            }
        }
        if (matches) {
            double score = student.getAverageScore();
            if (score < minScore || score > maxScore) {
                matches = false;
            }
        }
        if (matches && useBudgetFilter) {
            if (student.isBudgetForm() != budgetFilter) {
                matches = false;
            }
        }
        if (matches && useDebtsFilter) {
            if (student.getHasDebts() != debtsFilter) {
                matches = false;
            }
        }
        if (matches && useSocialFilter) {
            if (student.hasSocialBenefits() != socialFilter) {
                matches = false;
            }
        }
        if (matches) {
            filteredStudents.add(student);
        }
    }

    system("cls");
    std::cout << "РЕЗУЛЬТАТЫ ФИЛЬТРАЦИИ:\n";
    std::cout << "+--------------------------------------------------------------------------------------+\n";
    std::cout << "Критерии поиска: ";
    bool first = true;
    if (!lastNameFilter.empty()) {
        if (!first) std::cout << ", ";
        std::cout << "фамилия: '" << lastNameFilter << "'";
        first = false;
    }
    if (!groupFilter.empty()) {
        if (!first) std::cout << ", ";
        std::cout << "группа: '" << groupFilter << "'";
        first = false;
    }
    if (minScore > 0.0) {
        if (!first) std::cout << ", ";
        std::cout << "ср. балл от: " << minScore;
        first = false;
    }
    if (maxScore < 10.0) {
        if (!first) std::cout << ", ";
        std::cout << "ср. балл до: " << maxScore;
        first = false;
    }
    if (useBudgetFilter) {
        if (!first) std::cout << ", ";
        std::cout << "форма: " << (budgetFilter ? "бюджет" : "платное");
        first = false;
    }
    if (useDebtsFilter) {
        if (!first) std::cout << ", ";
        std::cout << "долги: " << (debtsFilter ? "да" : "нет");
        first = false;
    }
    if (useSocialFilter) {
        if (!first) std::cout << ", ";
        std::cout << "льготы: " << (socialFilter ? "да" : "нет");
        first = false;
    }
    std::cout << "\n";
    std::cout << "+--------------------------------------------------------------------------------------+\n";

    if (filteredStudents.empty()) {
        std::cout << "Студенты по заданным критериям не найдены.\n";
        std::cout << "Попробуйте изменить критерии поиска.\n";
    }
    else {
        std::cout << "Найдено студентов: " << filteredStudents.size() << "\n";
        std::cout << "+----------------------+------------+----------+----------+--------+--------+--------------+\n";
        std::cout << "| ФИО                  | Группа     | Форма    | Ср. балл | Долги  | Льготы | Стипендия    |\n";
        std::cout << "+----------------------+------------+----------+----------+--------+--------+--------------+\n";
        filteredStudents.sort([](const Student& a, const Student& b) {
            return a.getLastName() < b.getLastName();
            });

        for (int i = 0; i < filteredStudents.size(); i++) {
            filteredStudents.get(i).Output();
        }
        std::cout << "+----------------------+------------+----------+----------+--------+--------+--------------+\n";
        std::cout << "\nСТАТИСТИКА ПО РЕЗУЛЬТАТАМ:\n";
        std::cout << "+------------------------+----------+\n";
        std::cout << "| Показатель            | Значение |\n";
        std::cout << "+------------------------+----------+\n";

        double totalScholarship = 0.0;
        double totalScore = 0.0;
        int budgetCount = 0;

        for (int i = 0; i < filteredStudents.size(); i++) {
            const Student& student = filteredStudents.get(i);
            totalScholarship += student.getTotalScholarship();
            totalScore += student.getAverageScore();
            if (student.isBudgetForm()) budgetCount++;
        }

        std::cout << "| Всего студентов       | " << std::setw(8) << filteredStudents.size() << " |\n";
        std::cout << "| Бюджетная форма       | " << std::setw(8) << budgetCount << " |\n";
        std::cout << "| Средний балл          | " << std::setw(8) << std::fixed << std::setprecision(2) << (totalScore / filteredStudents.size()) << " |\n";
        std::cout << "| Сумма стипендий       | " << std::setw(8) << std::fixed << std::setprecision(2) << totalScholarship << " |\n";
        std::cout << "+------------------------+----------+\n";
    }

    std::cout << "\nНажмите любую кнопку для продолжения. . .\n";
    _getch();
}

void ViewDataWithFilters(int type) {
    if (students.empty()) {
        std::cout << "Ошибка. Нет данных о студентах\n";
        std::cout << "Нажмите любую кнопку для продолжения. . .\n";
        _getch();
        return;
    }
    DataManager<Student> currentView;
    for (int i = 0; i < students.size(); i++) {
        currentView.add(students.get(i));
    }
    bool exitView = false;
    while (!exitView) {
        system("cls");
        std::cout << "ПРОСМОТР ДАННЫХ О СТУДЕНТАХ\n\n";
        std::cout << "+----------------------+------------+----------+----------+--------+--------+--------------+\n";
        std::cout << "| ФИО                  | Группа     | Форма    | Ср. балл | Долги  | Льготы | Стипендия    |\n";
        std::cout << "+----------------------+------------+----------+----------+--------+--------+--------------+\n";
        for (int i = 0; i < currentView.size(); i++) {
            currentView.get(i).Output();
        }
        std::cout << "+----------------------+------------+----------+----------+--------+--------+--------------+\n";
        std::cout << "Всего записей: " << currentView.size() << "\n\n";
        if (type == 1)
            return;
        Service::SetConsoleColor(6);
        std::cout << "ДОСТУПНЫЕ ДЕЙСТВИЯ:\n";
        Service::SetConsoleColor(7);
        std::cout << "1 - Сортировка данных\n";
        std::cout << "2 - Фильтрация данных\n";
        std::cout << "3 - Вернуться в меню\n";
        std::cout << "Выберите действие: ";
        char choice = _getch();
        std::cout << choice << std::endl;
        switch (choice) {
        case '1': {
            system("cls");
            std::cout << "ВЫБЕРИТЕ ТИП СОРТИРОВКИ:\n";
            std::cout << "1 - По фамилии (А-Я)\n";
            std::cout << "2 - По фамилии (Я-А)\n";
            std::cout << "3 - По среднему баллу (по убыванию)\n";
            std::cout << "4 - По среднему баллу (по возрастанию)\n";
            std::cout << "5 - По стипендии (по убыванию)\n";
            std::cout << "6 - По группе\n";
            std::cout << "7 - По рейтингу (по убыванию)\n";
            std::cout << "8 - По рейтингу (по возрастанию)\n";
            std::cout << "Выберите вариант: ";
            char sortChoice = _getch();
            std::cout << sortChoice << std::endl;
            switch (sortChoice) {
            case '1':
                currentView.sort([](const Student& a, const Student& b) {
                    return Lower(a.getLastName()) < Lower(b.getLastName());
                    });
                break;
            case '2':
                currentView.sort([](const Student& a, const Student& b) {
                    return Lower(a.getLastName()) > Lower(b.getLastName());
                    });
                break;
            case '3':
                currentView.sort([](const Student& a, const Student& b) {
                    return a.getAverageScore() > b.getAverageScore();
                    });
                break;
            case '4':
                currentView.sort([](const Student& a, const Student& b) {
                    return a.getAverageScore() < b.getAverageScore();
                    });
                break;
            case '5':
                currentView.sort([](const Student& a, const Student& b) {
                    return a.getTotalScholarship() > b.getTotalScholarship();
                    });
                break;
            case '6':
                currentView.sort([](const Student& a, const Student& b) {
                    return Lower(a.getGroup()) < Lower(b.getGroup());
                    });
                break;
            case '7':
                currentView.sort([](const Student& a, const Student& b) {
                    return a.calculateRating() > b.calculateRating();
                    });
                break;
            case '8':
                currentView.sort([](const Student& a, const Student& b) {
                    return a.calculateRating() < b.calculateRating();
                    });
                break;
            default:
                std::cout << "Неверный выбор!\n";
                std::cout << "Нажмите любую кнопку для продолжения. . .\n";
                _getch();
                break;
            }
            break;
        }

        case '2': {
            system("cls");
            std::cout << "ФИЛЬТРАЦИЯ СТУДЕНТОВ\n\n";

            std::string lastNameFilter, groupFilter;
            double minScore = 0.0, maxScore = 10.0;
            std::string budgetFilter, debtsFilter, socialFilter;

            std::cout << "Фамилия (Enter - пропустить): ";
            std::string input;
            std::getline(std::cin, input);
            if (!input.empty()) {
                lastNameFilter = input;
            }

            std::cout << "Группа (Enter - пропустить): ";
            std::getline(std::cin, input);
            if (!input.empty()) {
                groupFilter = input;
            }

            std::cout << "Минимальный средний балл (Enter - пропустить): ";
            std::getline(std::cin, input);
            if (!input.empty()) {
                try {
                    minScore = std::stod(input);
                }
                catch (...) {
                    minScore = 0.0;
                }
            }

            std::cout << "Максимальный средний балл (Enter - пропустить): ";
            std::getline(std::cin, input);
            if (!input.empty()) {
                try {
                    maxScore = std::stod(input);
                }
                catch (...) {
                    maxScore = 10.0;
                }
            }

            std::cout << "Форма обучения (1-бюджет, 0-платное, Enter - пропустить): ";
            std::getline(std::cin, input);
            if (!input.empty()) {
                budgetFilter = input;
            }

            std::cout << "Наличие долгов (1-да, 0-нет, Enter - пропустить): ";
            std::getline(std::cin, input);
            if (!input.empty()) {
                debtsFilter = input;
            }

            std::cout << "Социальные льготы (1-да, 0-нет, Enter - пропустить): ";
            std::getline(std::cin, input);
            if (!input.empty()) {
                socialFilter = input;
            }

            if (lastNameFilter.empty() && groupFilter.empty() &&
                minScore == 0.0 && maxScore == 10.0 &&
                budgetFilter.empty() && debtsFilter.empty() && socialFilter.empty()) {
                std::cout << "\nОШИБКА: Не указано ни одного критерия фильтрации!\n";
                std::cout << "Нажмите любую кнопку для продолжения. . .\n";
                _getch();
                break;
            }
            DataManager<Student> baseView;
            for (int i = 0; i < students.size(); i++) {
                baseView.add(students.get(i));
            }
            DataManager<Student> filteredView;
            for (int i = 0; i < baseView.size(); i++) {
                const Student& student = baseView.get(i);
                bool matches = true;
                if (!lastNameFilter.empty()) {
                    std::string studentLastName = Lower(student.getLastName());
                    std::string filterLastName = Lower(lastNameFilter);
                    if (studentLastName.find(filterLastName) == std::string::npos) {
                        matches = false;
                    }
                }
                if (matches && !groupFilter.empty()) {
                    std::string studentGroup = Lower(student.getGroup());
                    std::string filterGroup = Lower(groupFilter);
                    if (studentGroup.find(filterGroup) == std::string::npos) {
                        matches = false;
                    }
                }
                if (matches) {
                    double score = student.getAverageScore();
                    if (score < minScore || score > maxScore) {
                        matches = false;
                    }
                }
                if (matches && !budgetFilter.empty()) {
                    bool isBudget = (budgetFilter == "1");
                    if (student.isBudgetForm() != isBudget) {
                        matches = false;
                    }
                }
                if (matches && !debtsFilter.empty()) {
                    bool hasDebts = (debtsFilter == "1");
                    if (student.getHasDebts() != hasDebts) {
                        matches = false;
                    }
                }
                if (matches && !socialFilter.empty()) {
                    bool hasBenefits = (socialFilter == "1");
                    if (student.hasSocialBenefits() != hasBenefits) {
                        matches = false;
                    }
                }

                if (matches) {
                    filteredView.add(student);
                }
            }

            if (filteredView.empty()) {
                std::cout << "\nСтуденты по заданным критериям не найдены.\n";
                std::cout << "Нажмите любую кнопку для продолжения. . .\n";
                _getch();
            }
            else {
                currentView = filteredView;
                std::cout << "\nФильтр применен! Найдено студентов: " << currentView.size() << "\n";
                std::cout << "Нажмите любую кнопку для продолжения. . .\n";
                _getch();
            }
            break;
        }

        case '3':
            exitView = true;
            break;

        default:
            std::cout << "Неверный выбор!\n";
            std::cout << "Нажмите любую кнопку для продолжения. . .\n";
            _getch();
            break;
        }
    }
}