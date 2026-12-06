#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include "StudentManager.h"

class Person {
public:
    void viewStudentInfo(const StudentManager& student) const {
        std::cout << "\n--- Student Information ---\n";
        std::cout << "Student ID: " << student.getStudentId() << "\n";
        std::cout << "Full Name: " << student.getFullname() << "\n";
        std::cout << "Program: " << student.getProgram() << "\n";
        std::cout << "Section: " << student.getSection() << "\n";
        std::cout << "Overall GWA: " << student.getGwa() << "\n";
    }
};

#endif