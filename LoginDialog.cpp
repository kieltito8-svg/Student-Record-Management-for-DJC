#include "LoginDialog.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

LoginDialog::LoginDialog(LoginSystem& loginSystem,
                         User& authenticatedUser,
                         QWidget *parent)
    : QDialog(parent),
      loginSystem(loginSystem),
      authenticatedUser(authenticatedUser) {
    setWindowTitle("LPNSHS - DJC School Portal Login");
    setModal(true);
    resize(520, 500);
    setMinimumSize(460, 450);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(42, 34, 42, 30);
    layout->setSpacing(14);

    QLabel *brand = new QLabel("DJC SCHOOL PORTAL", this);
    brand->setStyleSheet(
        "color: #2563eb; font-size: 10pt; font-weight: 700; "
        "letter-spacing: 1px;");
    layout->addWidget(brand);

    QLabel *title = new QLabel("Welcome back", this);
    title->setStyleSheet("font-size: 24pt; font-weight: 700; color: #0f172a;");
    layout->addWidget(title);

    QLabel *subtitle = new QLabel(
        "Sign in to manage student information and academic records.", this);
    subtitle->setWordWrap(true);
    subtitle->setStyleSheet("color: #64748b;");
    layout->addWidget(subtitle);
    layout->addSpacing(14);

    QLabel *usernameLabel = new QLabel("Username", this);
    usernameInput = new QLineEdit(this);
    usernameInput->setPlaceholderText("Enter your username");
    usernameInput->setMinimumHeight(44);
    layout->addWidget(usernameLabel);
    layout->addWidget(usernameInput);

    QLabel *passwordLabel = new QLabel("Password", this);
    passwordInput = new QLineEdit(this);
    passwordInput->setPlaceholderText("Enter your password");
    passwordInput->setEchoMode(QLineEdit::Password);
    passwordInput->setMinimumHeight(44);
    layout->addWidget(passwordLabel);
    layout->addWidget(passwordInput);

    statusLabel = new QLabel(this);
    statusLabel->setWordWrap(true);
    statusLabel->setStyleSheet("color: #b91c1c;");
    layout->addWidget(statusLabel);

    QPushButton *loginButton = new QPushButton("Sign in", this);
    loginButton->setProperty("primary", true);
    loginButton->setMinimumHeight(44);
    layout->addWidget(loginButton);

    QPushButton *cancelButton = new QPushButton("Exit", this);
    cancelButton->setMinimumHeight(40);
    layout->addWidget(cancelButton);
    layout->addStretch();

    connect(loginButton, &QPushButton::clicked,
            this, [this]() { authenticate(); });
    connect(passwordInput, &QLineEdit::returnPressed,
            this, [this]() { authenticate(); });
    connect(cancelButton, &QPushButton::clicked,
            this, &QDialog::reject);

    usernameInput->setFocus();
}

void LoginDialog::authenticate() {
    const QString username = usernameInput->text().trimmed();
    const QString password = passwordInput->text();
    if (username.isEmpty() || password.isEmpty()) {
        statusLabel->setText("Enter both your username and password.");
        return;
    }

    QString error;
    if (loginSystem.login(
            username.toStdString(),
            password.toStdString(),
            authenticatedUser,
            error)) {
        accept();
        return;
    }

    statusLabel->setText(
        error.isEmpty()
            ? "Invalid username or password."
            : "Could not sign in: " + error);
}
