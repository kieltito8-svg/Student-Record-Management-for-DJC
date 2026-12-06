#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QString>

bool initializeDatabase(QSqlDatabase& database, QString& error);

#endif
