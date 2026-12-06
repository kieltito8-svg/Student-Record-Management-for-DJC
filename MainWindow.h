#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtWidgets/QMainWindow>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QPushButton>
#include <QCloseEvent>

#include "StudentRecordManager.h"
#include "User.h"
#include "LoginSystem.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(const User& user,
               StudentRecordManager& records,
               LoginSystem& loginSystem,
               QWidget *parent = nullptr);

signals:
    void logoutRequested();

private slots:
    void findStudent();
    void viewInfo();
    void viewGrades();
    void computeGwa();
    void requestDocument();
    void viewMyDocumentRequests();
    void reviewDocumentRequests();
    void createAccount();
    void printRecords();
    void generateReportCard();
    void addStudent();
    void enrollStudent();
    void addSubject();
    void updateGrade();
    void updateStudentInfo();
    void saveRecords();
    void loadRecords();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    bool loadSelectedStudent(Student& student);
    bool persistChanges();

    User currentUser;
    StudentRecordManager& recordManager;
    LoginSystem& loginSystem;

    QLineEdit *studentIdInput;
    QLineEdit *fullnameInput;
    QLineEdit *programInput;
    QLineEdit *sectionInput;

    QLineEdit *subjectNameInput;
    QLineEdit *subjectCodeInput;
    QLineEdit *unitsInput;
    QLineEdit *gradeInput;

    QTextEdit *outputArea;
};

#endif