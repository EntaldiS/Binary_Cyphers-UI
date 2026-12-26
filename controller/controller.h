#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <QObject>
#include <QString>
#include <memory>
#include "../cipher_algorithms/ICipher.h"
#include "../fileOperations/fileProcessing.h"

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

    Q_INVOKABLE QString generateKey(CipherType algorithmName);

    Q_INVOKABLE void processFile(const QString &inputPath,
                                 const QString &outputPath,
                                 const QString &key,
                                 CipherType algorithmName,
                                 bool isEncrypt);

signals:
    void statusUpdated(const QString &message);
    void errorOccurred(const QString &errorText);
    void processingFinished(bool success);

private:
    void setAlgorithm(CipherType algorithmName);

    fileProcessing m_fileProcessing;
    std::unique_ptr<ICipher> cipher;
};

#endif // CONTROLLER_H
