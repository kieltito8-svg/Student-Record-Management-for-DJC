#ifndef PASSWORDHASH_H
#define PASSWORDHASH_H

#include <QByteArray>

QByteArray derivePasswordHash(const QByteArray& password, const QByteArray& salt);

#endif
