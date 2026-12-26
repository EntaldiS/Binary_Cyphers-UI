#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->cipherComboBox->addItem("XOR", QVariant::fromValue(controller::CipherType::XOR));
    ui->cipherComboBox->addItem("RC4", QVariant::fromValue(controller::CipherType::RC4));
    ui->cipherComboBox->addItem(tr("XTEA (16 байт)"), QVariant::fromValue(controller::CipherType::XTEA));

    connect(&m_controller, &controller::statusUpdated, this, [this](const QString &msg) {
        ui->statusBar->showMessage(msg);
    });

    connect(&m_controller, &controller::errorOccurred, this, [this](const QString &err) {
        QMessageBox::warning(this, tr("Ошибка"), err);
    });


    connect(ui->genKeyButton, &QPushButton::clicked, this, [this]() {
        auto cipher = ui->cipherComboBox->currentData().value<controller::CipherType>();
        ui->keyLineEdit->setText(m_controller.generateKey(cipher));
    });

    connect(ui->encryptButton, &QPushButton::clicked, this, [this]() {
        auto cipher = ui->cipherComboBox->currentData().value<controller::CipherType>();
        m_controller.processFile(ui->inputLineEdit->text(),
                                 ui->outputLineEdit->text(),
                                 ui->keyLineEdit->text(),
                                 cipher,
                                 true);
    });

    connect(ui->decryptButton, &QPushButton::clicked, this, [this]() {
        auto cipher = ui->cipherComboBox->currentData().value<controller::CipherType>();
        m_controller.processFile(ui->inputLineEdit->text(),
                                 ui->outputLineEdit->text(),
                                 ui->keyLineEdit->text(),
                                 cipher,
                                 false);
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_filePickButton_clicked()
{
    QString inputFilePath = QFileDialog::getOpenFileName(this, tr("Выберите входной файл"));
    if (!inputFilePath.isEmpty()) {
        ui->inputLineEdit->setText(inputFilePath);
    }
}

void MainWindow::on_fileSaveButton_clicked()
{
    QString outputFilePath = QFileDialog::getSaveFileName(this, tr("Сохранить файл как"));
    if (!outputFilePath.isEmpty()) {
        ui->outputLineEdit->setText(outputFilePath);
    }
}
