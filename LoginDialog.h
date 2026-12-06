#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

#include "LoginSystem.h"
#include "User.h"

class QLabel;
class QLineEdit;

class LoginDialog : public QDialog {
public:
    LoginDialog(LoginSystem& loginSystem,
                User& authenticatedUser,
                QWidget *parent = nullptr);

private:
    void authenticate();

    LoginSystem& loginSystem;
    User& authenticatedUser;
    QLineEdit *usernameInput;
    QLineEdit *passwordInput;
    QLabel *statusLabel;
};

#endif
