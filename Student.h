#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include "Grade.h"

class Student {
private:
    int studentId = 0;
    std::string fullname = "";
    std::string program = "";
    int section = 0;
    float gwa = 0.0f;
    Grade grade;

public:
    Student() = default;

    Student(int studentId,
            const std::string& fullname,
            const std::string& program,
            int section)
        : studentId(studentId),
          fullname(fullname),
          program(program),
          section(section) {}

    int getStudentId() const {
        return studentId;
    }

    std::string getFullname() const {
        return fullname;
    }

    std::string getProgram() const {
        return program;
    }

    int getSection() const {
        return section;
    }

    float getGwa() const {
        return gwa;
    }

    Grade& getGrade() {
        return grade;
    }

    const Grade& getGrade() const {
        return grade;
    }

    void setFullname(const std::string& newFullname) {
        fullname = newFullname;
    }

    void setProgram(const std::string& newProgram) {
        program = newProgram;
    }

    void setSection(int newSection) {
        section = newSection;
    }

    void setGwa(float newGwa) {
        gwa = newGwa;
    }

    std::string getInfoText() const {
        std::string result;

        result += "Student ID: " + std::to_string(studentId) + "\n";
        result += "Full Name: " + fullname + "\n";
        result += "Program: " + program + "\n";
        result += "Section: " + std::to_string(section) + "\n";
        result += "Overall GWA: " + std::to_string(gwa) + "\n";

        return result;
    }

    void saveToFile(std::ofstream& outFile) const {
        outFile << "===== STUDENT RECORD =====\n";
        outFile << "Student ID: " << studentId << "\n";
        outFile << "Full Name: " << fullname << "\n";
        outFile << "Program: " << program << "\n";
        outFile << "Section: " << section << "\n";
        outFile << "Overall GWA: " << gwa << "\n\n";

        grade.saveToFile(outFile);
    }
};

#endif