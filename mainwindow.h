#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QLabel>
#include <QTcpServer>
#include <QTcpSocket>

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

private:
    Ui::MainWindow *ui;

    QLabel *LabListen;//状态栏标签
    QLabel *LabSocketState;//状态栏标签



private slots:
    //自定义槽函数
    void onNewConnection();//QTcpServer的newConnection ()信号
    void onSocketStateChange(QAbstractSocket::SocketState socketState);
    void onClientConnected(); //Client Socket connected
    void onClientDisconnected();//Client Socket disconnected
    void onSocketReadyRead();//读取 socket 传入的数据
    void on_pushButton_clicked();
};
#endif // MAINWINDOW_H
