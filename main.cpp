#include <QApplication>
#include <QProgressDialog>
#include <QEventLoop>
#include <QMessageBox>

#include "Database.h"
#include "LoginDialog.h"
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);
    QCoreApplication::setOrganizationName("ITE103");
    QCoreApplication::setApplicationName("ITE103FinalProject");
    app.setStyle("Fusion");
    app.setStyleSheet(
        "QMainWindow { background: #f3f6fb; }"
        "QWidget { color: #1e293b; font-family: 'Segoe UI'; font-size: 12pt; }"
        "QFrame#headerFrame, QGroupBox { background: #ffffff; }"
        "QFrame#headerFrame { border: 1px solid #e2e8f0; border-radius: 12px; }"
        "QLabel#pageTitle { color: #0f172a; font-size: 22pt; font-weight: 700; }"
        "QLabel#pageSubtitle { color: #64748b; font-size: 10pt; }"
        "QLabel#userBadge { color: #334155; background: #f1f5f9; "
        "border-radius: 8px; padding: 8px 10px; }"
        "QGroupBox { border: 1px solid #e2e8f0; border-radius: 10px; "
        "margin-top: 16px; padding: 22px 18px 18px; font-size: 12pt; "
        "font-weight: 600; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 12px; "
        "padding: 0 5px; }"
        "QLineEdit { background: #ffffff; border: 1px solid #cbd5e1; "
        "border-radius: 7px; min-height: 48px; padding: 8px 12px; "
        "font-size: 12pt; selection-background-color: #2563eb; }"
        "QTextEdit { background: #ffffff; border: 1px solid #cbd5e1; "
        "border-radius: 7px; padding: 10px 12px; font-size: 12pt; "
        "selection-background-color: #2563eb; }"
        "QScrollArea { border: none; background: transparent; }"
        "QLineEdit:focus, QTextEdit:focus { border: 1px solid #2563eb; }"
        "QPushButton { background: #e2e8f0; border: none; border-radius: 7px; "
        "min-height: 50px; min-width: 110px; padding: 8px 12px; "
        "font-size: 11pt; font-weight: 600; }"
        "QPushButton:hover { background: #cbd5e1; }"
        "QPushButton[primary=\"true\"] { background: #2563eb; color: #ffffff; }"
        "QPushButton[primary=\"true\"]:hover { background: #1d4ed8; }"
        "QPushButton#logoutButton { background: #ffffff; color: #b91c1c; "
        "border: 1px solid #fecaca; }"
        "QPushButton#logoutButton:hover { background: #fef2f2; }");

    QProgressDialog startupDialog(
        "Preparing the local database and demo accounts...",
        QString(),
        0,
        0);
    startupDialog.setWindowTitle("Starting");
    startupDialog.setWindowModality(Qt::ApplicationModal);
    startupDialog.setCancelButton(nullptr);
    startupDialog.setMinimumDuration(0);
    startupDialog.show();
    app.processEvents();

    QSqlDatabase database;
    QString databaseError;
    if (!initializeDatabase(database, databaseError)) {
        startupDialog.close();
        QMessageBox::critical(
            nullptr,
            "Database Error",
            "Could not create or open the school database:\n" + databaseError);
        return 1;
    }
    startupDialog.close();

    LoginSystem loginSystem(database);
    while (true) {
        User currentUser;
        LoginDialog loginDialog(loginSystem, currentUser);
        if (loginDialog.exec() != QDialog::Accepted) {
            return 0;
        }

        StudentRecordManager records(database);
        if (!records.loadFromFile()) {
            QString loadError;
            if (!records.loadFromDatabase(loadError)) {
                QMessageBox::critical(
                    nullptr,
                    "Load Failed",
                    "Could not load student records from files or database:\n" +
                        loadError);
                return 1;
            }
            QMessageBox::warning(
                nullptr,
                "Text Files Unavailable",
                "Could not find students.txt and grades.txt. "
                "Records were loaded from the database instead.");
        }

        QString databaseError;
        if (!records.saveAllToDatabase(databaseError)) {
            QMessageBox::critical(
                nullptr,
                "Database Error",
                "Could not load student records into the database:\n" +
                    databaseError);
            return 1;
        }

        MainWindow mainWindow(currentUser, records, loginSystem);
        QEventLoop sessionLoop;
        QObject::connect(
            &mainWindow, &MainWindow::logoutRequested,
            &sessionLoop, &QEventLoop::quit);
        mainWindow.show();
        sessionLoop.exec();
    }
}