#include "PasswordHash.h"

#include <QCryptographicHash>
#include <QMessageAuthenticationCode>

QByteArray derivePasswordHash(const QByteArray& password, const QByteArray& salt) {
    constexpr quint32 iterations = 600000;

    QByteArray blockInput = salt;
    blockInput.append(char(0));
    blockInput.append(char(0));
    blockInput.append(char(0));
    blockInput.append(char(1));

    QMessageAuthenticationCode hmac(QCryptographicHash::Sha256, password);
    hmac.addData(blockInput);
    QByteArray current = hmac.result();
    QByteArray result = current;

    for (quint32 iteration = 1; iteration < iterations; ++iteration) {
        hmac.reset();
        hmac.addData(current);
        current = hmac.result();
        for (qsizetype i = 0; i < result.size(); ++i) {
            result[i] = static_cast<char>(
                static_cast<unsigned char>(result.at(i)) ^
                static_cast<unsigned char>(current.at(i)));
        }
    }

    return result;
}
