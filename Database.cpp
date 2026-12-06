#include "Database.h"
#include "PasswordHash.h"

#include <QDir>
#include <QRandomGenerator>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QVariant>

namespace {
bool insertDemoStudent(QSqlDatabase& database,
                       int id,
                       const QString& name,
                       const QString& program,
                       int section,
                       QString& error) {
    QSqlQuery query(database);
    query.prepare(
        "INSERT OR IGNORE INTO students (id, full_name, program, section) "
        "VALUES (:id, :name, :program, :section)");
    query.bindValue(":id", id);
    query.bindValue(":name", name);
    query.bindValue(":program", program);
    query.bindValue(":section", section);
    if (!query.exec()) {
        error = query.lastError().text();
        return false;
    }
    return true;
}

bool insertDemoAccount(QSqlDatabase& database,
                       const QString& username,
                       const QString& password,
                       const QString& role,
                       int studentId,
                       QString& error) {
    QSqlQuery checkQuery(database);
    checkQuery.prepare("SELECT 1 FROM users WHERE username = :username");
    checkQuery.bindValue(":username", username);
    if (!checkQuery.exec()) {
        error = checkQuery.lastError().text();
        return false;
    }
    if (checkQuery.next()) {
        return true;
    }

    QByteArray salt;
    for (int i = 0; i < 4; ++i) {
        const quint32 randomValue = QRandomGenerator::system()->generate();
        salt.append(reinterpret_cast<const char*>(&randomValue), sizeof(randomValue));
    }

    QSqlQuery insertQuery(database);
    insertQuery.prepare(
        "INSERT INTO users (username, password_hash, salt, role, student_id) "
        "VALUES (:username, :password_hash, :salt, :role, :student_id)");
    insertQuery.bindValue(":username", username);
    insertQuery.bindValue(
        ":password_hash",
        derivePasswordHash(password.toUtf8(), salt).toHex());
    insertQuery.bindValue(":salt", salt.toHex());
    insertQuery.bindValue(":role", role);
    insertQuery.bindValue(
        ":student_id",
        studentId > 0 ? QVariant(studentId) : QVariant());
    if (!insertQuery.exec()) {
        error = insertQuery.lastError().text();
        return false;
    }
    return true;
}

bool migrateDocumentRequests(QSqlDatabase& database, QString& error) {
    QSqlQuery schemaQuery(database);
    schemaQuery.prepare(
        "SELECT sql FROM sqlite_master "
        "WHERE type = 'table' AND name = 'document_requests'");
    if (!schemaQuery.exec()) {
        error = schemaQuery.lastError().text();
        return false;
    }
    if (!schemaQuery.next()) {
        error = "The document request table could not be found.";
        return false;
    }

    const QString schema = schemaQuery.value(0).toString();
    schemaQuery.finish();
    if (schema.contains("'Accepted'") &&
        schema.contains("scheduled_at", Qt::CaseInsensitive)) {
        return true;
    }

    if (!database.transaction()) {
        error = database.lastError().text();
        return false;
    }

    const QStringList migrationStatements = {
        "CREATE TABLE document_requests_migrated ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "student_id INTEGER NOT NULL REFERENCES students(id), "
        "document_type TEXT NOT NULL CHECK (document_type IN "
        "('Certificate of Enrollment', 'Transcript of Records', "
        "'Good Moral Certificate', 'Form 137', 'Form 138')), "
        "status TEXT NOT NULL DEFAULT 'Pending' CHECK "
        "(status IN ('Pending', 'Accepted', 'Rejected')), "
        "requested_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP, "
        "scheduled_at TEXT)",
        "INSERT INTO document_requests_migrated "
        "(id, student_id, document_type, status, requested_at, scheduled_at) "
        "SELECT id, student_id, document_type, "
        "CASE WHEN status = 'Approved' THEN 'Accepted' ELSE status END, "
        "requested_at, NULL FROM document_requests",
        "DROP TABLE document_requests",
        "ALTER TABLE document_requests_migrated "
        "RENAME TO document_requests"
    };

    QSqlQuery migrationQuery(database);
    for (const QString& statement : migrationStatements) {
        if (!migrationQuery.exec(statement)) {
            error = migrationQuery.lastError().text();
            database.rollback();
            return false;
        }
    }

    if (!database.commit()) {
        error = database.lastError().text();
        database.rollback();
        return false;
    }
    return true;
}
}

bool initializeDatabase(QSqlDatabase& database, QString& error) {
    const QString appDataDirectory =
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (appDataDirectory.isEmpty() || !QDir().mkpath(appDataDirectory)) {
        error = "Could not create the application data directory.";
        return false;
    }

    database = QSqlDatabase::addDatabase("QSQLITE", "school_connection");
    database.setDatabaseName(QDir(appDataDirectory).filePath("school.db"));

    if (!database.open()) {
        error = database.lastError().text();
        return false;
    }

    QSqlQuery query(database);
    const QStringList statements = {
        "PRAGMA foreign_keys = ON",
        "CREATE TABLE IF NOT EXISTS students ("
        "id INTEGER PRIMARY KEY, "
        "full_name TEXT NOT NULL, "
        "program TEXT NOT NULL, "
        "section INTEGER NOT NULL)",
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY, "
        "username TEXT NOT NULL UNIQUE, "
        "password_hash TEXT NOT NULL, "
        "salt TEXT NOT NULL, "
        "role TEXT NOT NULL CHECK (role IN "
        "('student', 'teacher', 'school_admin')), "
        "student_id INTEGER REFERENCES students(id))",
        "CREATE TABLE IF NOT EXISTS grades ("
        "student_id INTEGER NOT NULL REFERENCES students(id), "
        "subject_code TEXT NOT NULL, "
        "subject_name TEXT NOT NULL, "
        "units REAL NOT NULL, "
        "grade REAL NOT NULL, "
        "PRIMARY KEY (student_id, subject_code))",
        "CREATE TABLE IF NOT EXISTS document_requests ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "student_id INTEGER NOT NULL REFERENCES students(id), "
        "document_type TEXT NOT NULL CHECK (document_type IN "
        "('Certificate of Enrollment', 'Transcript of Records', "
        "'Good Moral Certificate', 'Form 137', 'Form 138')), "
        "status TEXT NOT NULL DEFAULT 'Pending' CHECK "
        "(status IN ('Pending', 'Accepted', 'Rejected')), "
        "requested_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP, "
        "scheduled_at TEXT)"
    };

    for (const QString& statement : statements) {
        if (!query.exec(statement)) {
            error = query.lastError().text();
            database.close();
            return false;
        }
    }

    if (!migrateDocumentRequests(database, error)) {
        database.close();
        return false;
    }

    if (!insertDemoStudent(database, 25050477, "PAUL VINCENT C. TIMON",
                           "TVL", 7, error) ||
        !insertDemoStudent(database, 2547283, "John Lui Zafra",
                           "Abm", 7, error) ||
        !insertDemoAccount(database, "Paul Vincent", "student123",
                           "student", 25050477, error) ||
        !insertDemoAccount(database, "John Lui", "student123",
                           "student", 2547283, error) ||
        !insertDemoAccount(database, "teacher1", "teacher123",
                           "teacher", 0, error) ||
        !insertDemoAccount(database, "admin1", "admin123",
                           "school_admin", 0, error)) {
        database.close();
        return false;
    }

    return true;
}
