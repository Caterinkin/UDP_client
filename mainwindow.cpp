#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QUdpSocket>
#include <QMessageBox>
#include <QDebug>
#include <QRegularExpression>  // Добавляем для работы с регулярными выражениями
#include <QTextCursor>         // Для прокрутки текста

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , udpWorker(new UdpWorker(this))
    , isStarted(false)
{
    ui->setupUi(this);

    // Сохраняем функционал из прекода - подключаем сигнал от udpWorker
    connect(udpWorker, &UdpWorker::datagramReceived, this, &MainWindow::onDatagramReceived);

    // Сохраняем начальное состояние из прекода
    ui->pb_stop->setEnabled(false);
    ui->pb_send->setEnabled(false);
    ui->te_result->setPlaceholderText("Принятые данные будут отображаться здесь...");
    ui->ln_datagram->setPlaceholderText("Введите сообщение для отправки...");

    // Информационное сообщение при запуске (из прекода)
    ui->te_result->append("Для начала работы нажмите кнопку 'Старт'");
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Сохраняем метод из прекода - запуск сервера
void MainWindow::on_pb_start_clicked()
{
    udpWorker->InitSocket();
    isStarted = true;

    // Сохраняем логику управления кнопками из прекода
    ui->pb_start->setEnabled(false);
    ui->pb_stop->setEnabled(true);
    ui->pb_send->setEnabled(true);

    ui->te_result->append("UDP сервер запущен на порту 12345");
    ui->te_result->append("Сервер автоматически отправляет время каждую секунду");
}

// Сохраняем метод из прекода - остановка сервера
void MainWindow::on_pb_stop_clicked()
{
    isStarted = false;

    // Сохраняем логику управления кнопками из прекода
    ui->pb_start->setEnabled(true);
    ui->pb_stop->setEnabled(false);
    ui->pb_send->setEnabled(false);

    ui->te_result->append("UDP сервер остановлен");
}

// Новый метод для отправки пользовательских датаграмм
void MainWindow::on_pb_send_clicked()
{
    if (!isStarted) {
        QMessageBox::information(this, "Информация", "Сервер не запущен. Нажмите 'Старт'.");
        return;
    }

    QString message = ui->ln_datagram->text().trimmed();

    if (message.isEmpty()) {
        QMessageBox::information(this, "Информация", "Введите сообщение для отправки.");
        return;
    }

    // Используем отдельный метод для отправки пользовательских сообщений
    sendUserDatagram(message);
}

// Метод отправки пользовательской датаграммы
void MainWindow::sendUserDatagram(const QString& message)
{
    // СОЗДАЕМ ОТДЕЛЬНЫЙ UDP СOKET ДЛЯ ОТПРАВКИ ПОЛЬЗОВАТЕЛЬСКИХ СООБЩЕНИЙ
    QUdpSocket* sendSocket = new QUdpSocket(this);

    // Преобразуем текст в байты
    QByteArray data = message.toUtf8();

    // Отправляем датаграмму на localhost, порт 12345
    qint64 bytesSent = sendSocket->writeDatagram(data, QHostAddress::LocalHost, 12345);

    if (bytesSent == -1) {
        // Ошибка отправки
        QString errorText = QString("Ошибка отправки пользовательского сообщения: %1").arg(sendSocket->errorString());
        ui->te_result->append(errorText);
    } else {
        // Успешная отправка
        QString successText = QString("Отправлено пользовательское сообщение размером %1 байт").arg(bytesSent);
        ui->te_result->append(successText);

        // Очищаем поле ввода
        ui->ln_datagram->clear();
    }

    // Удаляем временный сокет отправки
    sendSocket->deleteLater();
}

// Сохраняем и расширяем метод из прекода - обработка полученных датаграмм
void MainWindow::onDatagramReceived(QNetworkDatagram datagram)
{
    if (datagram.isValid()) {
        // Получаем информацию об отправителе
        QString senderAddress = datagram.senderAddress().toString();

        // Получаем данные
        QByteArray data = datagram.data();
        QString messageText = QString::fromUtf8(data);

        // Определяем тип сообщения (время или пользовательское)
        QString messageType;

        // Создаем регулярное выражение для проверки формата времени
        QRegularExpression timeRegex("^\\d{4}-\\d{2}-\\d{2} \\d{2}:\\d{2}:\\d{2}$");
        QRegularExpressionMatch match = timeRegex.match(messageText);

        if (match.hasMatch()) {
            messageType = "время";
        } else {
            messageType = "пользовательское сообщение";
        }

        // Формируем строку для отображения согласно заданию:
        // "Принято сообщение от адрес отправителя, размер сообщения(байт) Х"
        QString displayMessage = QString("Принято сообщение от %1, размер сообщения(байт) %2")
                               .arg(senderAddress)
                               .arg(data.size());

        // Добавляем информацию о типе сообщения
        displayMessage += QString("\nТип: %1").arg(messageType);

        if (messageType == "время") {
            displayMessage += QString("\nВремя: %1").arg(messageText);
        } else {
            displayMessage += QString("\nТекст: %1").arg(messageText);
        }

        displayMessage += "\n" + QString().fill('-', 50);

        // Добавляем сообщение в текстовое поле
        ui->te_result->append(displayMessage);

        // Прокручиваем к последнему сообщению
        QTextCursor cursor = ui->te_result->textCursor();
        cursor.movePosition(QTextCursor::End);
        ui->te_result->setTextCursor(cursor);
    }
}
