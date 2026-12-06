#ifndef GRADE_H
#define GRADE_H

#include <string>
#include <vector>
#include <fstream>
#include "Subject.h"

class Grade {
private:
    std::vector<Subject> subjects;

public:
    bool addSubject(const Subject& newSubject);
    bool updateGrade(const std::string& subjectCode, float newGrade);
    std::string getGradesText() const;
    float computeGwa() const;
    bool isEmpty() const;
    const std::vector<Subject>& getSubjects() const {
        return subjects;
    }

    void saveToFile(std::ofstream& outFile) const;
};

#endif