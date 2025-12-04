#include "structs.h"
#include "Menus.h"
#include "Functions.h"
#include "AdminFunctions.h"

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    students = LoadStudents("Students9.txt");
    scholarships = LoadScholarships();
    system("cls");

    Menu();

    SaveStudents(students, "Students9.txt");

    return 0;
}