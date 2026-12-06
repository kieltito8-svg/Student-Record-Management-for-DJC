#ifndef LOGINSYSTEM_H
#define LOGINSYSTEM_H

#include <QSqlDatabase>
#include <QString>

#include <string>
#include "User.h"

class LoginSystem {
private:
    QSqlDatabase database;

public:
    explicit LoginSystem(const QSqlDatabase& database);

    bool login(const std::string& username,
               const std::string& password,
               User& loggedInUser,
               QString& error) const;
    bool createAccount(const QString& username,
                       const QString& password,
                       Role role,
                       int studentId,
                       QString& error) const;
};

#endif