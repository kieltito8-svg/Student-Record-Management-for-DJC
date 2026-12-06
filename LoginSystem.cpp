#include "LoginSystem.h"
#include "PasswordHash.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QRandomGenerator>
#include <QVariant>

namespace {
bool passwordsMatch(const QByteArray& password,
                    const QByteArray& salt,
                    const QByteArray& expectedHash) {
    const QByteArray actualHash = derivePasswordHash(password, salt);

    if (actualHash.size() != expectedHash.size()) {
        return false;
    }

    unsigned char difference = 0;
    for (qsizetype i = 0; i < actualHash.size(); ++i) {
        difference |= static_cast<unsigned char>(
            actualHash.at(i) ^ expectedHash.at(i));
    }
    return difference == 0;
}
}

LoginSystem::LoginSystem(const QSqlDatabase& database)
    : database(database) {}

bool LoginSystem::login(const std::string& username,
                        const std::string& password,
                        User& loggedInUser,
                        QString& error) const {
    error.clear();
    QSqlQuery query(database);
    query.prepare(
        "SELECT password_hash, salt, role, student_id "
        "FROM users WHERE username = :username");
    query.bindValue(":username", QString::fromStdString(username));
    if (!query.exec()) {
        error = query.lastError().text();
        return false;
    }

    if (!query.next()) {
        return false;
    }

    const QByteArray expectedHash =
        QByteArray::fromHex(query.value(0).toByteArray());
    const QByteArray salt = QByteArray::fromHex(query.value(1).toByteArray());
    if (!passwordsMatch(QByteArray::fromStdString(password), salt, expectedHash)) {
        return false;
    }

    const QString role = query.value(2).toString();
    Role userRole;
    if (role == "student") {
        userRole = Role::STUDENT;
    } else if (role == "teacher") {
        userRole = Role::TEACHER;
    } else if (role == "school_admin") {
        userRole = Role::SCHOOL_ADMIN;
    } else {
        error = "The account has an unsupported role.";
        return false;
    }

    const int studentId = query.value(3).isNull()
        ? 0
        : query.value(3).toInt();
    loggedInUser = User(username, userRole, studentId);
    return true;
}

bool LoginSystem::createAccount(const QString& username,
                                const QString& password,
                                Role role,
                                int studentId,
                                QString& error) const {
    error.clear();
    const QString normalizedUsername = username.trimmed();
    if (normalizedUsername.isEmpty() || password.isEmpty()) {
        error = "Username and password are required.";
        return false;
    }

    QString roleName;
    if (role == Role::STUDENT) {
        roleName = "student";
        if (studentId <= 0) {
            error = "Enter a valid student ID for a student account.";
            return false;
        }

        QSqlQuery studentQuery(database);
        studentQuery.prepare("SELECT 1 FROM students WHERE id = :id");
        studentQuery.bindValue(":id", studentId);
        if (!studentQuery.exec()) {
            error = studentQuery.lastError().text();
            return false;
        }
        if (!studentQuery.next()) {
            error = "The student ID does not exist.";
            return false;
        }
        studentQuery.finish();
    } else if (role == Role::TEACHER) {
        roleName = "teacher";
        studentId = 0;
    } else if (role == Role::SCHOOL_ADMIN) {
        roleName = "school_admin";
        studentId = 0;
    } else {
        error = "Choose a valid account role.";
        return false;
    }

    QByteArray salt;
    for (int i = 0; i < 4; ++i) {
        const quint32 randomValue = QRandomGenerator::system()->generate();
        salt.append(reinterpret_cast<const char*>(&randomValue),
                    sizeof(randomValue));
    }

    QSqlQuery insertQuery(database);
    insertQuery.prepare(
        "INSERT INTO users (username, password_hash, salt, role, student_id) "
        "VALUES (:username, :password_hash, :salt, :role, :student_id)");
    insertQuery.bindValue(":username", normalizedUsername);
    insertQuery.bindValue(
        ":password_hash",
        derivePasswordHash(password.toUtf8(), salt).toHex());
    insertQuery.bindValue(":salt", salt.toHex());
    insertQuery.bindValue(":role", roleName);
    insertQuery.bindValue(
        ":student_id",
        role == Role::STUDENT ? QVariant(studentId) : QVariant());
    if (!insertQuery.exec()) {
        error = insertQuery.lastError().text();
        return false;
    }
    return true;
}