#ifndef STUDENTRECORDMANAGER_H
#define STUDENTRECORDMANAGER_H

#include <QSqlDatabase>
#include <QDateTime>
#include <QString>

#include <string>
#include <vector>
#include "Student.h"

struct DocumentRequest {
    int id = 0;
    int studentId = 0;
    std::string studentName;
    std::string documentType;
    std::string status;
    std::string requestedAt;
    std::string scheduledAt;
};

class StudentRecordManager {
private:
    QSqlDatabase database;
    std::vector<Student> students;

    int findStudentIndex(int studentId) const;

public:
    explicit StudentRecordManager(const QSqlDatabase& database);

    bool addStudent(int studentId,
                    const std::string& fullname,
                    const std::string& program,
                    int section);
    bool enrollStudent(int studentId,
                       const std::string& fullname,
                       const std::string& program,
                       int section,
                       QString& error);

    bool studentExists(int studentId) const;
    bool findStudentInDatabase(int studentId,
                               Student& student,
                               QString& error) const;
    bool createDocumentRequest(int studentId,
                               const QString& documentType,
                               QString& error);
    bool getDocumentRequests(std::vector<DocumentRequest>& requests,
                             QString& error) const;
    bool getStudentDocumentRequests(
        int studentId,
        std::vector<DocumentRequest>& requests,
        QString& error) const;
    bool updateDocumentRequestStatus(int requestId,
                                     const QString& status,
                                     const QDateTime& scheduledAt,
                                     QString& error);

    std::string getStudentInfo(int studentId) const;
    std::string getStudentGrades(int studentId) const;

    bool addSubject(int studentId, const Subject& subject);
    bool updateGrade(int studentId,
                     const std::string& subjectCode,
                     float newGrade);

    bool updateStudentInfo(int studentId,
                           const std::string& fullname,
                           const std::string& program,
                           int section);

    bool computeGwa(int studentId);
    std::string getAllStudentsText() const;

    bool saveAllToFile() const;
    bool saveAllToDatabase(QString& error);
    bool loadFromFile();
    bool loadFromDatabase(QString& error);
};

#endif