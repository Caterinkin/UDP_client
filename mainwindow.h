#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "udpworker.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Слоты из прекода - обработка кнопок Старт/Стоп
    void on_pb_start_clicked();
    void on_pb_stop_clicked();

    // Новый слот для отправки пользовательских датаграмм
    void on_pb_send_clicked();

    // Слот из прекода для обработки полученных датаграмм
    void onDatagramReceived(QNetworkDatagram datagram);

private:
    Ui::MainWindow *ui;
    UdpWorker* udpWorker;
    bool isStarted;

    // Новый метод для отправки пользовательских сообщений
    void sendUserDatagram(const QString& message);
};

#endif // MAINWINDOW_H
