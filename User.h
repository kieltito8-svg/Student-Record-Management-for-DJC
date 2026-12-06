#ifndef USER_H
#define USER_H

#include <string>

enum class Role {
    STUDENT,
    TEACHER,
    SCHOOL_ADMIN
};

class User {
private:
    std::string username;
    Role role;
    int linkedStudentId = 0;

public:
    User() = default;

    User(const std::string& username,
         Role role,
         int linkedStudentId = 0)
        : username(username),
          role(role),
          linkedStudentId(linkedStudentId) {}

    std::string getUsername() const {
        return username;
    }

    std::string getRoleName() const {
        if (role == Role::STUDENT) return "Student";
        if (role == Role::TEACHER) return "Teacher";
        return "School Admin";
    }

    Role getRole() const {
        return role;
    }

    int getLinkedStudentId() const {
        return linkedStudentId;
    }

    bool canViewOwnInfo() const {
        return role == Role::STUDENT;
    }

    bool canViewOwnGrades() const {
        return role == Role::STUDENT;
    }

    bool canComputeOwnGwa() const {
        return role == Role::STUDENT;
    }

    bool canViewAllStudents() const {
        return role == Role::TEACHER || role == Role::SCHOOL_ADMIN;
    }

    bool canAddStudent() const {
        return role == Role::TEACHER || role == Role::SCHOOL_ADMIN;
    }

    bool canAddSubject() const {
        return role == Role::TEACHER || role == Role::SCHOOL_ADMIN;
    }

    bool canUpdateGrade() const {
        return role == Role::TEACHER || role == Role::SCHOOL_ADMIN;
    }

    bool canComputeAnyGwa() const {
        return role == Role::TEACHER || role == Role::SCHOOL_ADMIN;
    }

    bool canUpdateStudentInfo() const {
        return role == Role::SCHOOL_ADMIN;
    }

    bool canSaveOrLoadFiles() const {
        return role == Role::TEACHER || role == Role::SCHOOL_ADMIN;
    }
};

#endif