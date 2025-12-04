#ifndef STRUCTS_H
#define STRUCTS_H

#include <iostream>
#include <windows.h>
#include <iomanip>
#include <string>
#include <conio.h>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <memory>
#include <map>
#include <stdexcept>

namespace Service {
    void SetConsoleColor(int color);
    void SetCursorPosition(int x, int y);
    void hidePassword(int size, int type, bool high, bool chis, bool need);
    std::string hash(std::string password);
}

void SearchStudents();
void SortStudents();
void OutputStudents();
void CalculateScholarships();
void CalculateAllScholarships();
void CalculateSingleStudentScholarship();
void PrintStatistics();
void UsersDatabase();
void ControlUsersAccess();
void ChangeStudents();
void DeleteStudents();
void Authorization_User();
void Authorization_Admin();
void Menu();
void drawMenu(int chosen_option, std::vector<std::string>& a);
void drawMenuAdmin(int chosen_option, std::vector<std::string>& a);
void drawMenuUser(int chosen_option, std::vector<std::string>& a);
void MenuAdmin();
void MenuUser();
void EnterAcademicData();
void EnterScientificData();
void EnterSportsData();
void EnterPenalties();
void ChangeLoginData();
void ViewDataWithFilters(int type);
void GenerateRating();
void FilterStudents();
int CheckInt();
std::string Lower(std::string str);
std::string CheckStr();
std::string CheckName();
std::vector<std::string> WrapText(const std::string& text, int width);

class Student {
private:
    std::string firstName;
    std::string lastName;
    std::string group;
    bool budgetForm;
    double averageScore;
    bool hasDebts;
    bool socialBenefits;
    int scientificActivities;
    int sportsAchievements;
    int creativeActivities;
    double totalScholarship;
    std::string login;
    std::string password;
    bool approved;

public:
    Student() : budgetForm(true), averageScore(0.0), hasDebts(false),
        socialBenefits(false), scientificActivities(0),
        sportsAchievements(0), creativeActivities(0), totalScholarship(0.0),
        approved(true) {
    }

    Student(const std::string& fname, const std::string& lname, const std::string& grp,
        bool budget, double avgScore, bool debts, bool social,
        int science, int sports, int creative, const std::string& log = "", const std::string& pass = "")
        : firstName(fname), lastName(lname), group(grp), budgetForm(budget),
        averageScore(avgScore), hasDebts(debts), socialBenefits(social),
        scientificActivities(science), sportsAchievements(sports),
        creativeActivities(creative), totalScholarship(0.0),
        login(log), password(pass), approved(true) {
    }

    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getFullName() const { return firstName + " " + lastName; }
    std::string getGroup() const { return group; }
    bool isBudgetForm() const { return budgetForm; }
    double getAverageScore() const { return averageScore; }
    bool getHasDebts() const { return hasDebts; }
    bool hasSocialBenefits() const { return socialBenefits; }
    int getScientificActivities() const { return scientificActivities; }
    int getSportsAchievements() const { return sportsAchievements; }
    int getCreativeActivities() const { return creativeActivities; }
    double getTotalScholarship() const { return totalScholarship; }
    std::string getLogin() const { return login; }
    std::string getPassword() const { return password; }
    bool isApproved() const { return approved; }

    void setTotalScholarship(double amount) { totalScholarship = amount; }
    void setAverageScore(double score) { averageScore = score; }
    void setHasDebts(bool debts) { hasDebts = debts; }
    void setSocialBenefits(bool social) { socialBenefits = social; }
    void setScientificActivities(int activities) { scientificActivities = activities; }
    void setSportsAchievements(int achievements) { sportsAchievements = achievements; }
    void setCreativeActivities(int activities) { creativeActivities = activities; }
    void setLogin(const std::string& log) { login = log; }
    void setPassword(const std::string& pass) { password = pass; }
    void setApproved(bool appr) { approved = appr; }
    void ban() { approved = false; }
    void unban() { approved = true; }

    void Input();
    void Output() const;
    void Change();
    double calculateRating() const;
};

class Scholarship {
protected:
    std::string type;
    double amount;
    std::string criteria;
public:
    Scholarship(const std::string& t, double a, const std::string& c): type(t), amount(a), criteria(c) {}
    virtual ~Scholarship() = default;
    virtual double calculateAmount(const Student& student) const = 0;
    virtual std::string getDescription() const = 0;
    std::string getType() const { return type; }
    double getBaseAmount() const { return amount; }
};

class AcademicScholarship : public Scholarship {
public:
    AcademicScholarship() : Scholarship("Академическая", 100.0, "Средний балл >= 5.0, без долгов") {}
    double calculateAmount(const Student& student) const override {
        if (!student.isBudgetForm() || student.getHasDebts() || student.getAverageScore() < 5.0) {
            return 0.0;
        }
        double baseAmount = getBaseAmount();
        if (student.getAverageScore() >= 9.0) {
            return baseAmount * 1.5;
        }
        return baseAmount;
    }
    std::string getDescription() const override {
        return "Академическая стипендия за успехи в учебе";
    }
};

class SocialScholarship : public Scholarship {
public:
    SocialScholarship() : Scholarship("Социальная", 80.0, "Наличие социальных льгот") {}
    double calculateAmount(const Student& student) const override {
        if (!student.isBudgetForm() || !student.hasSocialBenefits()) {
            return 0.0;
        }
        return getBaseAmount();
    }
    std::string getDescription() const override {
        return "Социальная стипендия для студентов с льготами";
    }
};

class AdvancedScholarship : public Scholarship {
public:
    AdvancedScholarship() : Scholarship("Повышенная", 150.0, "Высокие достижения в науке/спорте/творчестве") {}
    double calculateAmount(const Student& student) const override {
        if (!student.isBudgetForm() || student.getHasDebts()) {
            return 0.0;
        }
        int totalActivities = student.getScientificActivities() +
            student.getSportsAchievements() +
            student.getCreativeActivities();
        if (totalActivities >= 3) {
            return getBaseAmount();
        }
        return 0.0;
    }
    std::string getDescription() const override {
        return "Повышенная стипендия за внеучебные достижения";
    }
};

template<typename T>
class DataManager {
private:
    std::vector<T> data;
public:
    DataManager() = default;
    DataManager(const DataManager& other) : data(other.data) {}
    DataManager& operator=(const DataManager& other) {
        if (this != &other) {
            data = other.data;
        }
        return *this;
    }
    void add(const T& item) { data.push_back(item); }
    void remove(int index) {
        if (index >= 0 && index < data.size()) {
            data.erase(data.begin() + index);
        }
    }
    T& get(int index) { return data[index]; }
    const T& get(int index) const { return data[index]; }
    int size() const { return data.size(); }
    bool empty() const { return data.empty(); }
    template<typename Predicate>
    DataManager<T> find(Predicate pred) const {
        DataManager<T> result;
        for (const auto& item : data) {
            if (pred(item)) {
                result.add(item);
            }
        }
        return result;
    }
    template<typename Compare>
    void sort(Compare comp) {
        std::sort(data.begin(), data.end(), comp);
    }
    void clear() { data.clear(); }
    auto begin() { return data.begin(); }
    auto end() { return data.end(); }
    auto begin() const { return data.begin(); }
    auto end() const { return data.end(); }
};

extern bool isAdminMode;
extern const Student* currentStudent;
extern DataManager<Student> students;
extern std::vector<std::shared_ptr<Scholarship>> scholarships;

#endif