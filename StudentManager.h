#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H

#include <string>
#include <fstream>
#include "Grade.h"

class StudentManager {
private:
    int studentId = 0;
    std::string fullname = "";
    std::string program = "";
    int section = 0;
    float gwa = 0.0f;

public:
    void addStudent();
    bool findStudent(int searchId) const;
    void updateOverallGwa();
    float computeGwa() const;

    void saveToFile(const Grade& grade) const;
    void loadFromFile();

    int getStudentId() const;
    std::string getFullname() const;
    std::string getProgram() const;
    int getSection() const;
    float getGwa() const;

    void setGwa(float newGwa);
};

#endif