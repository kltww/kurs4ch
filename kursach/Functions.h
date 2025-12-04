#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "structs.h"

//std::string hash(std::string password);
DataManager<Student> LoadStudents(const std::string& filename);
std::vector<std::shared_ptr<Scholarship>> LoadScholarships();
void SaveStudents(DataManager<Student>& students, const std::string& filename);

#endif