#include "Grade.h"

bool Grade::addSubject(const Subject& newSubject) {
    for (const Subject& subject : subjects) {
        if (subject.subjCode == newSubject.subjCode) {
            return false;
        }
    }

    Subject subject = newSubject;
    subject.remarks = (subject.grade >= 74.0f) ? "Passed" : "Failed";

    subjects.push_back(subject);
    return true;
}

bool Grade::updateGrade(const std::string& subjectCode, float newGrade) {
    for (Subject& subject : subjects) {
        if (subject.subjCode == subjectCode) {
            subject.grade = newGrade;
            subject.remarks = (newGrade >= 74.0f) ? "Passed" : "Failed";
            return true;
        }
    }

    return false;
}

std::string Grade::getGradesText() const {
    if (subjects.empty()) {
        return "No grades recorded yet.\n";
    }

    std::string result;

    for (const Subject& subject : subjects) {
        result += "Subject Name: " + subject.subjName + "\n";
        result += "Subject Code: " + subject.subjCode + "\n";
        result += "Units: " + std::to_string(subject.units) + "\n";
        result += "Grade: " + std::to_string(subject.grade) + "\n";
        result += "Remarks: " + subject.remarks + "\n\n";
    }

    return result;
}

float Grade::computeGwa() const {
    if (subjects.empty()) {
        return 0.0f;
    }

    float totalPoints = 0.0f;
    int totalUnits = 0;

    for (const Subject& subject : subjects) {
        totalPoints += subject.grade * subject.units;
        totalUnits += subject.units;
    }

    if (totalUnits == 0) {
        return 0.0f;
    }

    return totalPoints / totalUnits;
}

bool Grade::isEmpty() const {
    return subjects.empty();
}

void Grade::saveToFile(std::ofstream& outFile) const {
    outFile << "Total Subjects: " << subjects.size() << "\n";

    for (const Subject& subject : subjects) {
        outFile << "Subject Name: " << subject.subjName << "\n";
        outFile << "Subject Code: " << subject.subjCode << "\n";
        outFile << "Units: " << subject.units << "\n";
        outFile << "Grade: " << subject.grade << "\n";
        outFile << "Remarks: " << subject.remarks << "\n\n";
    }
}