#include <iostream>
#include <string>
#include <fstream>
#include <stdexcept>
#include "StudentManager.h"

void StudentManager::addStudent() {
    std::cout << "Enter Student ID: ";
    std::cin >> studentId;
    std::cin.ignore();

    std::cout << "Enter Full Name: ";
    std::getline(std::cin, fullname);

    std::cout << "Enter Program: ";
    std::getline(std::cin, program);

    std::cout << "Enter Section: ";
    std::cin >> section;
    std::cin.ignore();

    std::cout << "Record added successfully!\n";
}

bool StudentManager::findStudent(int searchId) const {
    if (searchId == studentId) {
        std::cout << "\n--- Student Information ---\n";
        std::cout << "Student ID: " << studentId << "\n";
        std::cout << "Full Name: " << fullname << "\n";
        std::cout << "Program: " << program << "\n";
        std::cout << "Section: " << section << "\n";
        std::cout << "Overall GWA: " << gwa << "\n";

        return true;
    }

    std::cout << "Record not found!\n";
    return false;
}

void StudentManager::updateOverallGwa() {
    float newGwa = 0.0f;

    std::cout << "\nEnter new overall GWA: ";
    std::cin >> newGwa;
    std::cin.ignore();

    gwa = newGwa;

    std::cout << "\nOverall GWA updated successfully!";
}

float StudentManager::computeGwa() const {
    return gwa;
}

void StudentManager::saveToFile(const Grade& grade) const {
    const std::string fileName = "grades.txt";

    try {
        std::ofstream outFile(fileName);

        if (!outFile.is_open()) {
            throw std::runtime_error("\nUnable to open " + fileName + " for writing.");
        }

        outFile << "\n===== STUDENT RECORD =====\n";
        outFile << "Student ID: " << studentId << "\n";
        outFile << "Full Name: " << fullname << "\n";
        outFile << "Program: " << program << "\n";
        outFile << "Section: " << section << "\n";
        outFile << "Overall GWA: " << gwa << "\n";

        grade.saveToFile(outFile);

        outFile.close();

        std::cout << "\nStudent record, subjects, and grades saved successfully to " << fileName << "!\n";
    }
    catch (const std::ios_base::failure& e) {
        std::cerr << "\nFile stream error while saving: " << e.what() << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "\nError while saving file: " << e.what() << "\n";
    }
}

void StudentManager::loadFromFile() {
    const std::string fileName = "grades.txt";
    std::string line;

    try {
        std::ifstream inFile(fileName);

        if (!inFile.is_open()) {
            throw std::runtime_error("\nUnable to open " + fileName + " for reading.");
        }

        std::cout << "\n--- Saved Student Record ---\n";

        while (std::getline(inFile, line)) {
            std::cout << line << "\n";
        }

        inFile.close();

        std::cout << "File loaded successfully!\n";
    }
    catch (const std::ios_base::failure& e) {
        std::cerr << "\nFile stream error while loading: " << e.what() << "\n";
    }
    catch (const std::exception& e) {
        std::cerr << "\nError while loading file: " << e.what() << "\n";
    }
}

int StudentManager::getStudentId() const {
    return studentId;
}

std::string StudentManager::getFullname() const {
    return fullname;
}

std::string StudentManager::getProgram() const {
    return program;
}

int StudentManager::getSection() const {
    return section;
}

float StudentManager::getGwa() const {
    return gwa;
}

void StudentManager::setGwa(float newGwa) {
    gwa = newGwa;
}