#include "udpworker.h"
#include <QDebug>
#include <QDateTime>

UdpWorker::UdpWorker(QObject *parent)
    : QObject{parent}
{
    serviceUdpSocket = new QUdpSocket(this);
    timer = new QTimer(this);  // Создаем таймер
}

void UdpWorker::InitSocket()
{
    if (serviceUdpSocket->bind(QHostAddress::LocalHost, 12345)) {
        connect(serviceUdpSocket, &QUdpSocket::readyRead, this, &UdpWorker::ReadDatagram);

        // Настраиваем таймер для отправки времени каждую секунду
        connect(timer, &QTimer::timeout, this, &UdpWorker::onTimeout);
        timer->start(1000);  // Запускаем таймер с интервалом 1 секунда

        qDebug() << "UDP socket bound to port 12345, timer started";
    } else {
        qDebug() << "Failed to bind UDP socket to port 12345";
    }
}

void UdpWorker::ReadDatagram()
{
    while(serviceUdpSocket->hasPendingDatagrams()){
        QNetworkDatagram datagram = serviceUdpSocket->receiveDatagram();
        emit datagramReceived(datagram);
    }
}

void UdpWorker::SendDatagram(const QByteArray& data)
{
    // Отправляем датаграмму на localhost, порт 12345
    serviceUdpSocket->writeDatagram(data, QHostAddress::LocalHost, 12345);
}

void UdpWorker::onTimeout()
{
    // Получаем текущее время
    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QByteArray data = currentTime.toUtf8();

    // Отправляем время
    SendDatagram(data);
    qDebug() << "Sent time:" << currentTime;
}
