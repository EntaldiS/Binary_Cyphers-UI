#include "../controller/controller.h"
#include "../cipher_algorithms/ICipher.h"
#include "../cipher_algorithms/rc4.h"
#include "../cipher_algorithms/xor.h"
#include "../cipher_algorithms/xtea.h"

controller::controller(QObject *parent)
    : QObject(parent)
{
    setAlgorithm(CipherType::XOR);
}

void controller::setAlgorithm(CipherType algorithmName)
{
    switch (algorithmName) {
    case CipherType::XOR:
        cipher = std::make_unique<xor_h>();
        break;
    case CipherType::RC4:
        cipher = std::make_unique<rc4>();
        break;
    case CipherType::XTEA:
        cipher = std::make_unique<xtea>();
        break;
    }
}

QString controller::generateKey(CipherType algorithmName)
{
    setAlgorithm(algorithmName);
    if (!cipher) {
        return QString();
    }

    std::string rawKey = cipher->generateKey();
    return QString::fromStdString(rawKey);
}

void controller::processFile(const QString &inputPath,
                             const QString &outputPath,
                             const QString &key,
                             CipherType algorithmName,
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
    if (algorithmName == CipherType::XTEA && stdKey.size() != 16) {
        emit errorOccurred(tr("Для алгоритма XTEA ключ должен состоять ровно из 16 символов!"));
        emit processingFinished(false);
        return;
    }

    emit statusUpdated(tr("Чтение файла..."));
    std::string stdInPath = inputPath.toLocal8Bit().toStdString();
    if (!m_fileProcessing.readFile(stdInPath)) {
        emit errorOccurred(tr("Не удалось открыть входной файл: ") + inputPath);
        emit processingFinished(false);
        return;
    }

    emit statusUpdated(isEncrypt ? tr("Шифрование данных...") : tr("Дешифрование данных..."));

    setAlgorithm(algorithmName);
    if (!cipher) {
        emit errorOccurred(tr("Неизвестный алгоритм шифрования."));
        emit processingFinished(false);
        return;
    }

    std::vector<std::byte> &buffer = m_fileProcessing.sendBuffer();
    bool cryptoOk = false;

    if (isEncrypt) {
        cryptoOk = cipher->encrypt(buffer, stdKey);
    } else {
        cryptoOk = cipher->decrypt(buffer, stdKey);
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
