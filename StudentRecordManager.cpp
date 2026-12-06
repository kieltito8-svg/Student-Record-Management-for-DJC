#include <fstream>
#include <filesystem>
#include <sstream>
#include <utility>
#include <QCoreApplication>
#include <QSqlError>
#include <QSqlQuery>
#include <QStringList>
#include "StudentRecordManager.h"

namespace {
bool fieldValue(const std::string& line,
                const std::string& field,
                std::string& value) {
    if (line.compare(0, field.size(), field) != 0) {
        return false;
    }

    value = line.substr(field.size());
    return true;
}

template <typename Number>
bool parseNumber(const std::string& value, Number& number) {
    std::istringstream input(value);
    input >> number;
    return !input.fail() && input.peek() == std::char_traits<char>::eof();
}

std::filesystem::path recordsDirectory() {
    std::vector<std::filesystem::path> startDirectories;
    const QString applicationDirectory = QCoreApplication::applicationDirPath();
    if (!applicationDirectory.isEmpty()) {
        startDirectories.emplace_back(applicationDirectory.toStdWString());
    }

    std::error_code error;
    const std::filesystem::path workingDirectory =
        std::filesystem::current_path(error);
    if (!error) {
        startDirectories.push_back(workingDirectory);
    }

    for (const std::filesystem::path& startDirectory : startDirectories) {
        for (std::filesystem::path directory = startDirectory;
             !directory.empty();
             directory = directory.parent_path()) {
            error.clear();
            const bool hasStudents =
                std::filesystem::exists(directory / "students.txt", error);
            error.clear();
            const bool hasGrades =
                std::filesystem::exists(directory / "grades.txt", error);
            if (hasStudents && hasGrades) {
                return directory;
            }

            if (directory == directory.root_path()) {
                break;
            }
        }
    }

    if (!startDirectories.empty()) {
        return startDirectories.front();
    }
    return ".";
}
}

StudentRecordManager::StudentRecordManager(const QSqlDatabase& database)
    : database(database) {}

int StudentRecordManager::findStudentIndex(int studentId) const {
    for (std::size_t i = 0; i < students.size(); i++) {
        if (students[i].getStudentId() == studentId) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

bool StudentRecordManager::addStudent(int studentId,
                                      const std::string& fullname,
                                      const std::string& program,
                                      int section) {
    QString error;
    return enrollStudent(studentId, fullname, program, section, error);
}

bool StudentRecordManager::enrollStudent(int studentId,
                                         const std::string& fullname,
                                         const std::string& program,
                                         int section,
                                         QString& error) {
    error.clear();
    if (studentExists(studentId)) {
        error = "A student with this ID already exists.";
        return false;
    }

    QSqlQuery query(database);
    query.prepare("SELECT 1 FROM students WHERE id = :id");
    query.bindValue(":id", studentId);
    if (!query.exec()) {
        error = query.lastError().text();
        return false;
    }
    if (query.next()) {
        error = "A student with this ID already exists in the database.";
        return false;
    }
    query.finish();

    QSqlQuery insertQuery(database);
    insertQuery.prepare(
        "INSERT INTO students (id, full_name, program, section) "
        "VALUES (:id, :full_name, :program, :section)");
    insertQuery.bindValue(":id", studentId);
    insertQuery.bindValue(":full_name", QString::fromStdString(fullname));
    insertQuery.bindValue(":program", QString::fromStdString(program));
    insertQuery.bindValue(":section", section);
    if (!insertQuery.exec()) {
        error = insertQuery.lastError().text();
        return false;
    }

    students.emplace_back(studentId, fullname, program, section);
    return true;
}

bool StudentRecordManager::studentExists(int studentId) const {
    return findStudentIndex(studentId) != -1;
}

bool StudentRecordManager::findStudentInDatabase(int studentId,
                                                 Student& student,
                                                 QString& error) const {
    error.clear();

    QSqlQuery studentQuery(database);
    studentQuery.prepare(
        "SELECT id, full_name, program, section "
        "FROM students WHERE id = :id");
    studentQuery.bindValue(":id", studentId);
    if (!studentQuery.exec()) {
        error = studentQuery.lastError().text();
        return false;
    }
    if (!studentQuery.next()) {
        error = "Student not found.";
        return false;
    }

    Student foundStudent(
        studentQuery.value(0).toInt(),
        studentQuery.value(1).toString().toStdString(),
        studentQuery.value(2).toString().toStdString(),
        studentQuery.value(3).toInt());
    studentQuery.finish();

    QSqlQuery gradeQuery(database);
    gradeQuery.prepare(
        "SELECT subject_code, subject_name, units, grade "
        "FROM grades WHERE student_id = :id ORDER BY subject_code");
    gradeQuery.bindValue(":id", studentId);
    if (!gradeQuery.exec()) {
        error = gradeQuery.lastError().text();
        return false;
    }

    while (gradeQuery.next()) {
        Subject subject;
        subject.subjCode = gradeQuery.value(0).toString().toStdString();
        subject.subjName = gradeQuery.value(1).toString().toStdString();
        subject.units = gradeQuery.value(2).toInt();
        subject.grade = gradeQuery.value(3).toFloat();
        if (!foundStudent.getGrade().addSubject(subject)) {
            error = "The database contains duplicate subject codes for this student.";
            return false;
        }
    }

    foundStudent.setGwa(foundStudent.getGrade().computeGwa());
    student = std::move(foundStudent);
    return true;
}

bool StudentRecordManager::createDocumentRequest(
    int studentId,
    const QString& documentType,
    QString& error) {
    error.clear();
    const QStringList allowedTypes = {
        "Certificate of Enrollment",
        "Transcript of Records",
        "Good Moral Certificate",
        "Form 137",
        "Form 138"
    };
    if (!allowedTypes.contains(documentType)) {
        error = "Choose a valid document type.";
        return false;
    }

    QSqlQuery query(database);
    query.prepare(
        "INSERT INTO document_requests (student_id, document_type) "
        "VALUES (:student_id, :document_type)");
    query.bindValue(":student_id", studentId);
    query.bindValue(":document_type", documentType);
    if (!query.exec()) {
        error = query.lastError().text();
        return false;
    }
    return true;
}

bool StudentRecordManager::getDocumentRequests(
    std::vector<DocumentRequest>& requests,
    QString& error) const {
    error.clear();
    requests.clear();

    QSqlQuery query(database);
    if (!query.exec(
            "SELECT r.id, r.student_id, s.full_name, r.document_type, "
            "r.status, r.requested_at, r.scheduled_at "
            "FROM document_requests r "
            "JOIN students s ON s.id = r.student_id "
            "WHERE r.status = 'Pending' "
            "ORDER BY r.requested_at DESC")) {
        error = query.lastError().text();
        return false;
    }

    while (query.next()) {
        DocumentRequest request;
        request.id = query.value(0).toInt();
        request.studentId = query.value(1).toInt();
        request.studentName = query.value(2).toString().toStdString();
        request.documentType = query.value(3).toString().toStdString();
        request.status = query.value(4).toString().toStdString();
        request.requestedAt = query.value(5).toString().toStdString();
        request.scheduledAt = query.value(6).toString().toStdString();
        requests.push_back(std::move(request));
    }
    return true;
}

bool StudentRecordManager::getStudentDocumentRequests(
    int studentId,
    std::vector<DocumentRequest>& requests,
    QString& error) const {
    error.clear();
    requests.clear();

    QSqlQuery query(database);
    query.prepare(
        "SELECT id, student_id, document_type, status, requested_at, scheduled_at "
        "FROM document_requests WHERE student_id = :student_id "
        "ORDER BY requested_at DESC");
    query.bindValue(":student_id", studentId);
    if (!query.exec()) {
        error = query.lastError().text();
        return false;
    }

    while (query.next()) {
        DocumentRequest request;
        request.id = query.value(0).toInt();
        request.studentId = query.value(1).toInt();
        request.documentType = query.value(2).toString().toStdString();
        request.status = query.value(3).toString().toStdString();
        request.requestedAt = query.value(4).toString().toStdString();
        request.scheduledAt = query.value(5).toString().toStdString();
        requests.push_back(std::move(request));
    }
    return true;
}

bool StudentRecordManager::updateDocumentRequestStatus(
    int requestId,
    const QString& status,
    const QDateTime& scheduledAt,
    QString& error) {
    error.clear();
    if (status != "Accepted" && status != "Rejected") {
        error = "Choose Accepted or Rejected.";
        return false;
    }
    if (status == "Accepted" &&
        (!scheduledAt.isValid() ||
         scheduledAt <= QDateTime::currentDateTime())) {
        error = "Choose a future date and time for the scheduled pickup.";
        return false;
    }

    QSqlQuery query(database);
    query.prepare(
        "UPDATE document_requests SET status = :status, scheduled_at = :scheduled_at "
        "WHERE id = :id AND status = 'Pending'");
    query.bindValue(":status", status);
    query.bindValue(
        ":scheduled_at",
        status == "Accepted"
            ? QVariant(scheduledAt.toString(Qt::ISODate))
            : QVariant());
    query.bindValue(":id", requestId);
    if (!query.exec()) {
        error = query.lastError().text();
        return false;
    }
    if (query.numRowsAffected() != 1) {
        error = "The request was not found or has already been reviewed.";
        return false;
    }
    return true;
}

std::string StudentRecordManager::getStudentInfo(int studentId) const {
    int index = findStudentIndex(studentId);

    if (index == -1) {
        return "Student not found.\n";
    }

    return students[index].getInfoText();
}

std::string StudentRecordManager::getStudentGrades(int studentId) const {
    int index = findStudentIndex(studentId);

    if (index == -1) {
        return "Student not found.\n";
    }

    return students[index].getGrade().getGradesText();
}

bool StudentRecordManager::addSubject(int studentId, const Subject& subject) {
    int index = findStudentIndex(studentId);

    if (index == -1) {
        return false;
    }

    return students[index].getGrade().addSubject(subject);
}

bool StudentRecordManager::updateGrade(int studentId,
                                       const std::string& subjectCode,
                                       float newGrade) {
    int index = findStudentIndex(studentId);

    if (index == -1) {
        return false;
    }

    return students[index].getGrade().updateGrade(subjectCode, newGrade);
}

bool StudentRecordManager::updateStudentInfo(int studentId,
                                             const std::string& fullname,
                                             const std::string& program,
                                             int section) {
    int index = findStudentIndex(studentId);

    if (index == -1) {
        return false;
    }

    students[index].setFullname(fullname);
    students[index].setProgram(program);
    students[index].setSection(section);

    return true;
}

bool StudentRecordManager::computeGwa(int studentId) {
    int index = findStudentIndex(studentId);

    if (index == -1) {
        return false;
    }

    students[index].setGwa(students[index].getGrade().computeGwa());
    return true;
}

std::string StudentRecordManager::getAllStudentsText() const {
    if (students.empty()) {
        return "No student records available.\n";
    }

    std::string result;

    for (const Student& student : students) {
        result += student.getInfoText() + "\n";
    }

    return result;
}

bool StudentRecordManager::saveAllToFile() const {
    const std::filesystem::path directory = recordsDirectory();
    std::ofstream studentsFile(directory / "students.txt");
    std::ofstream gradesFile(directory / "grades.txt");

    if (!studentsFile.is_open() || !gradesFile.is_open()) {
        return false;
    }

    for (const Student& student : students) {
        student.saveToFile(studentsFile);
        gradesFile << "===== STUDENT GRADES =====\n";
        gradesFile << "Student ID: " << student.getStudentId() << "\n";
        gradesFile << "Full Name: " << student.getFullname() << "\n";
        student.getGrade().saveToFile(gradesFile);
        gradesFile << "\n";
    }

    studentsFile.flush();
    gradesFile.flush();
    const bool saved = studentsFile.good() && gradesFile.good();
    studentsFile.close();
    gradesFile.close();
    return saved && !studentsFile.fail() && !gradesFile.fail();
}

bool StudentRecordManager::saveAllToDatabase(QString& error) {
    error.clear();
    if (!database.transaction()) {
        error = database.lastError().text();
        return false;
    }

    QSqlQuery studentQuery(database);
    studentQuery.prepare(
        "INSERT INTO students (id, full_name, program, section) "
        "VALUES (:id, :full_name, :program, :section) "
        "ON CONFLICT(id) DO UPDATE SET "
        "full_name = excluded.full_name, "
        "program = excluded.program, "
        "section = excluded.section");

    QSqlQuery gradeQuery(database);
    gradeQuery.prepare(
        "INSERT INTO grades "
        "(student_id, subject_code, subject_name, units, grade) "
        "VALUES (:student_id, :subject_code, :subject_name, :units, :grade) "
        "ON CONFLICT(student_id, subject_code) DO UPDATE SET "
        "subject_name = excluded.subject_name, "
        "units = excluded.units, "
        "grade = excluded.grade");

    for (const Student& student : students) {
        studentQuery.bindValue(":id", student.getStudentId());
        studentQuery.bindValue(
            ":full_name", QString::fromStdString(student.getFullname()));
        studentQuery.bindValue(
            ":program", QString::fromStdString(student.getProgram()));
        studentQuery.bindValue(":section", student.getSection());
        if (!studentQuery.exec()) {
            error = studentQuery.lastError().text();
            database.rollback();
            return false;
        }
        studentQuery.finish();

        for (const Subject& subject : student.getGrade().getSubjects()) {
            gradeQuery.bindValue(":student_id", student.getStudentId());
            gradeQuery.bindValue(
                ":subject_code", QString::fromStdString(subject.subjCode));
            gradeQuery.bindValue(
                ":subject_name", QString::fromStdString(subject.subjName));
            gradeQuery.bindValue(":units", subject.units);
            gradeQuery.bindValue(":grade", subject.grade);
            if (!gradeQuery.exec()) {
                error = gradeQuery.lastError().text();
                database.rollback();
                return false;
            }
            gradeQuery.finish();
        }
    }

    if (!database.commit()) {
        error = database.lastError().text();
        database.rollback();
        return false;
    }
    return true;
}

bool StudentRecordManager::loadFromFile() {
    const std::filesystem::path directory = recordsDirectory();
    std::ifstream studentsFile(directory / "students.txt");
    std::ifstream gradesFile(directory / "grades.txt");

    if (!studentsFile.is_open() || !gradesFile.is_open()) {
        return false;
    }

    std::vector<Student> loadedStudents;
    int studentId = 0;
    int section = 0;
    float gwa = 0.0f;
    std::string fullname;
    std::string program;
    bool hasStudent = false;

    auto finishStudent = [&]() {
        if (!hasStudent) {
            return true;
        }

        for (const Student& student : loadedStudents) {
            if (student.getStudentId() == studentId) {
                return false;
            }
        }

        loadedStudents.emplace_back(studentId, fullname, program, section);
        loadedStudents.back().setGwa(gwa);
        hasStudent = false;
        return true;
    };

    std::string line;
    while (std::getline(studentsFile, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::string value;
        if (fieldValue(line, "Student ID: ", value)) {
            if (!finishStudent() || !parseNumber(value, studentId)) {
                return false;
            }

            section = 0;
            gwa = 0.0f;
            fullname.clear();
            program.clear();
            hasStudent = true;
        } else if (hasStudent && fieldValue(line, "Full Name: ", value)) {
            fullname = value;
        } else if (hasStudent && fieldValue(line, "Program: ", value)) {
            program = value;
        } else if (hasStudent && fieldValue(line, "Section: ", value)) {
            if (!parseNumber(value, section)) {
                return false;
            }
        } else if (hasStudent && fieldValue(line, "Overall GWA: ", value)) {
            if (!parseNumber(value, gwa)) {
                return false;
            }
        }
    }

    if (studentsFile.bad() || !finishStudent()) {
        return false;
    }

    int gradeStudentId = 0;
    Subject subject;
    bool hasSubject = false;

    auto finishSubject = [&]() {
        if (!hasSubject) {
            return true;
        }

        for (Student& student : loadedStudents) {
            if (student.getStudentId() == gradeStudentId) {
                const bool added = student.getGrade().addSubject(subject);
                hasSubject = false;
                return added;
            }
        }

        return false;
    };

    while (std::getline(gradesFile, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::string value;
        if (fieldValue(line, "Student ID: ", value)) {
            if (!finishSubject() || !parseNumber(value, gradeStudentId)) {
                return false;
            }
        } else if (fieldValue(line, "Subject Name: ", value)) {
            if (!finishSubject()) {
                return false;
            }
            subject = Subject{};
            subject.subjName = value;
            hasSubject = true;
        } else if (hasSubject && fieldValue(line, "Subject Code: ", value)) {
            subject.subjCode = value;
        } else if (hasSubject && fieldValue(line, "Units: ", value)) {
            if (!parseNumber(value, subject.units)) {
                return false;
            }
        } else if (hasSubject && fieldValue(line, "Grade: ", value)) {
            if (!parseNumber(value, subject.grade)) {
                return false;
            }
        }
    }

    if (gradesFile.bad() || !finishSubject()) {
        return false;
    }

    students = std::move(loadedStudents);
    return true;
}

bool StudentRecordManager::loadFromDatabase(QString& error) {
    error.clear();
    std::vector<Student> loadedStudents;
    QSqlQuery studentQuery(database);
    if (!studentQuery.exec(
            "SELECT id, full_name, program, section FROM students ORDER BY id")) {
        error = studentQuery.lastError().text();
        return false;
    }

    while (studentQuery.next()) {
        loadedStudents.emplace_back(
            studentQuery.value(0).toInt(),
            studentQuery.value(1).toString().toStdString(),
            studentQuery.value(2).toString().toStdString(),
            studentQuery.value(3).toInt());
    }
    studentQuery.finish();

    QSqlQuery gradeQuery(database);
    gradeQuery.prepare(
        "SELECT subject_code, subject_name, units, grade "
        "FROM grades WHERE student_id = :id ORDER BY subject_code");
    for (Student& student : loadedStudents) {
        gradeQuery.bindValue(":id", student.getStudentId());
        if (!gradeQuery.exec()) {
            error = gradeQuery.lastError().text();
            return false;
        }
        while (gradeQuery.next()) {
            Subject subject;
            subject.subjCode = gradeQuery.value(0).toString().toStdString();
            subject.subjName = gradeQuery.value(1).toString().toStdString();
            subject.units = gradeQuery.value(2).toInt();
            subject.grade = gradeQuery.value(3).toFloat();
            if (!student.getGrade().addSubject(subject)) {
                error = "The database contains duplicate subject codes.";
                return false;
            }
        }
        gradeQuery.finish();
        student.setGwa(student.getGrade().computeGwa());
    }

    students = std::move(loadedStudents);
    return true;
}
