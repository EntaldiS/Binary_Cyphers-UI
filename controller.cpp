// controller.cpp
#include "controller.h"

controller::controller(QObject *parent)
    : QObject(parent)
{
}

QString controller::generateKey()
{
    std::string rawKey = m_cyphers.keyGen();
    return QString::fromStdString(rawKey);
}

void controller::processFile(const QString &inputPath,
                             const QString &outputPath,
                             const QString &key,
                             CipherType cipher,
                             bool isEncrypt)
{
    if (inputPath.isEmpty() || outputPath.isEmpty()) {
        emit errorOccurred(tr("Укажите входной и выходной файлы!"));
        emit processingFinished(false);
        return;
    }

    if (key.isEmpty()) {
        emit errorOccurred(tr("Ключ шифрования не может быть пустым!"));
        emit processingFinished(false);
        return;
    }

    std::string stdKey = key.toStdString();
    if (cipher == CipherType::XTEA && stdKey.size() != 16) {
        emit errorOccurred(tr("Для алгоритма XTEA ключ должен состоять ровно из 16 символов!"));
        emit processingFinished(false);
        return;
    }

    emit statusUpdated("Чтение файла...");
    std::string stdInPath = inputPath.toLocal8Bit().toStdString();
    if (!m_fileProcessing.readFile(stdInPath)) {
        emit errorOccurred(tr("Не удалось открыть входной файл: ") + inputPath);
        emit processingFinished(false);
        return;
    }

    emit statusUpdated(isEncrypt ? tr("Шифрование данных...") : tr("Дешифрование данных..."));
    std::vector<std::byte> &buffer = m_fileProcessing.sendBuffer();
    bool cryptoOk = false;

    switch (cipher) {
    case CipherType::XOR:
        cryptoOk = m_cyphers.xorEncryptDecrypt(buffer, stdKey);
        break;
    case CipherType::RC4:
        cryptoOk = m_cyphers.rc4EncryptDecrypt(buffer, stdKey);
        break;
    case CipherType::XTEA:
        if (isEncrypt) {
            cryptoOk = m_cyphers.xteaEncrypt(buffer, stdKey);
        } else {
            cryptoOk = m_cyphers.xteaDecrypt(buffer, stdKey);
        }
        break;
    }

    if (!cryptoOk) {
        emit errorOccurred(tr("Ошибка при выполнении криптографической операции (проверьте ключ или целостность файла)."));
        emit processingFinished(false);
        return;
    }

    emit statusUpdated(tr("Запись результата..."));
    std::string stdOutPath = outputPath.toLocal8Bit().toStdString();
    if (!m_fileProcessing.writeFile(stdOutPath)) {
        emit errorOccurred(tr("Не удалось записать выходной файл: ") + outputPath);
        emit processingFinished(false);
        return;
    }

    emit statusUpdated(tr("Операция успешно завершена!"));
    emit processingFinished(true);
}
