#ifndef CALLDIALOG_H
#define CALLDIALOG_H


#include <QDialog>
#include <QTcpSocket>
//#include <QAudioSource>
//#include <QAudioSink>
#include <QAudio>
#include "agorartcmanager.h"
#include "agorartmmanager.h"

namespace Ui {
class CallDialog;
}

class CallDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CallDialog(QWidget *parent = nullptr);
    ~CallDialog();

    void updateUIpage(int index);
    //连接服务器
    void connectServer();
    //与服务器断开连接
    void disconnectServer();
    //等待服务器接收
    //void waitServer();

    //注册RTM命令


    //开始语音通话
    void startAudio(const QString& channelName);
    //结束语音通话
    void endAudio();

    //发送普通消息
    void sendNormalMessage(const QString& message);

    //发送命令消息
    void sendCommand(const QString& command,const QString& payload);
private:
    Ui::CallDialog *ui;

    //是否要连接
    bool m_connect;

    //服务器IP地址
    QString m_serverIP;
    //语音通讯端口
    int m_Port;

    //控制指领通讯TCP Socket
    QTcpSocket *m_tcpClient=nullptr;

    //语音输入
    //QAudioSource *m_input=nullptr;
    QIODevice *m_inputDevice=nullptr;

    //语音输出
    //QAudioSink *m_output;
    QIODevice *m_outputDevice;



    //获取配置信息
    void readConfig();
    AgoraRtcManager* rtc = nullptr;
    AgoraRtmManager* rtm = nullptr;
public slots:
    void onWait();
    void onOk();
    void onUImessage(const QString& message);
signals:
    void serverChoose(const QString& clientId);
    void audioExit();
private slots:
    //自定义槽函数
    void onConnected(); //Socket connected
    void onDisconnected();//Socket disconnected
    //void onStateChange(QAbstractSocket::SocketState socketState);
    void onReadyRead();//读取 socket 传入的数据

    void onReadySend(); //语音输入,发送语音


    void on_pushButton_s0101_clicked();
    void on_pushButton_s0102_clicked();
    void on_pushButton_s0103_clicked();
    void on_pushButton_s0104_clicked();
    void on_pushButton_s0105_clicked();
    void on_pushButton_s0106_clicked();
    void on_pushButton_s0107_clicked();
    void on_pushButton_s0108_clicked();
    void on_pushButton_s0109_clicked();
    void on_pushButton_s0110_clicked();
    void on_pushButton_s0111_clicked();
    void on_pushButton_s0112_clicked();
    void on_pushButton_s0113_clicked();
    void on_pushButton_s0114_clicked();
    void on_pushButton_s0115_clicked();
    void on_pushButton_s0116_clicked();
    void on_pushButton_s0101_2_clicked();
    void on_pushButton_s0117_clicked();
    void on_pushButton_s0118_clicked();
    void on_pushButton_clicked();


    void on_pushButton_exit_clicked();

    void on_pushButton_s0104_2_clicked();
    void on_pushButton_s0107_2_clicked();
    void on_pushButton_s0110_2_clicked();
    void on_pushButton_s0113_2_clicked();
    void on_pushButton_s0116_2_clicked();
    void on_pushButton_s0102_2_clicked();
    void on_pushButton_s0105_2_clicked();
    void on_pushButton_s0108_2_clicked();
    void on_pushButton_s0111_2_clicked();
    void on_pushButton_s0114_2_clicked();
    void on_pushButton_s0117_2_clicked();
    void on_pushButton_s0103_2_clicked();
    void on_pushButton_s0106_2_clicked();
    void on_pushButton_s0109_2_clicked();
    void on_pushButton_s0112_2_clicked();
    void on_pushButton_s0115_2_clicked();
    void on_pushButton_s0118_2_clicked();
};

#endif // CALLDIALOG_H
