#ifndef UDPWORKER_H
#define UDPWORKER_H

#include <QUdpSocket>
#include <QNetworkDatagram>
#include <QObject>
#include <QTimer>

class UdpWorker : public QObject
{
    Q_OBJECT
public:
    explicit UdpWorker(QObject *parent = nullptr);
    void InitSocket();
    void ReadDatagram();
    void SendDatagram(const QByteArray& data);  // Добавляем метод отправки

private slots:
    void onTimeout();  // Слот для обработки таймера

private:
    QUdpSocket* serviceUdpSocket;
    QTimer* timer;     // Таймер для периодической отправки

signals:
    void datagramReceived(QNetworkDatagram datagram);

};

#endif // UDPWORKER_H
