#ifndef SUBJECT_H
#define SUBJECT_H

#include <string>

struct Subject {
    std::string subjName = "";
    std::string subjCode = "";
    int units = 0;
    float grade = 0.0f;
    std::string remarks = "";
};

#endif