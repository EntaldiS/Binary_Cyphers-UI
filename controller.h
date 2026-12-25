#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>
#include <QString>
#include "cyphers.h"
#include "fileProcessing.h"

class controller : public QObject
{
    Q_OBJECT

public:
    enum class CipherType {
        XOR,
        RC4,
        XTEA
    };
    Q_ENUM(CipherType)

    explicit controller(QObject *parent = nullptr);

    QString generateKey();

    void processFile(const QString &inputPath,
                     const QString &outputPath,
                     const QString &key,
                     CipherType cipher,
                     bool isEncrypt);

signals:
    void statusUpdated(const QString &message);
    void errorOccurred(const QString &errorText);
    void processingFinished(bool success);

private:
    fileProcessing m_fileProcessing;
    cyphers m_cyphers;
};

#endif // CONTROLLER_H
