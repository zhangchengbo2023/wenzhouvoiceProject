#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include "cmdhandler.h"
#include "calldialog.h"

#include <QWidget>
#include <QTimer>
#include <QTcpSocket>
#include <QPaintEvent>
#include <QPainter>
#include "agorartcmanager.h"
#include "agorartmmanager.h"
#include "speechdialog.h"
#include "weatherinfowidget.h"
#include "autoscrolltextedit.h"
#include <QtTextToSpeech/QTextToSpeech>
#include <QDesktopServices>
#include <QUrl>
#include "detectdialog.h"

#include "timenotifier.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWidget;
}
QT_END_NAMESPACE

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    MainWidget(QWidget *parent = nullptr);
    ~MainWidget();

    void registerCommand();//注册通信命令
    void subscribServerChannel();//登录rtm
    void subscribChildChannel();//登录rtm
    void subscribChildChannel2();//登录rtm
    void subscribChildChannel3();//登录rtm
    void readFile();
    void initStyle();
    void getDialogMsg();
signals:
    //收到通信命令之后转发信号
    void audioRequest(const QString& channel);
    void audioEnd(const QString& channel);
    void audioResponseAccept(const QString& channel);
    void audioResponseReject(const QString& channel);
    void audioResponseBusy(const QString& channel);
    void sendMessagetoCallDialog(const QString& message);
    void sendMessagetoChooseDialog(const QString& message);
public slots:
    //处理语音请求
    void onAudioRequest(const QString& channel);//收到语音请求
    void onAudioEnd(const QString& channel);//结束语音
    void onAudioAccept(const QString& channel);//对方接听语音
    void onAudioReject(const QString& channel);//对方拒接
    void onAudioBusy(const QString& channel);
    void sendRtmText(const QString& text);
    void onUserChoiceMade(int choice);
    void onClientChoosed(const QString& clientId);//做出选择 呼叫的客户端
    void onAudioExit();//通话结束
    void onRefreshTimer();
protected:
//    void paintEvent(QPaintEvent *event) override {
//    QPainter painter(this);
//    QPixmap backgroundPixmap(":/images/back.png");
//    QPixmap scaledBackground = backgroundPixmap.scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
////    int widgetWidth = this->width();
////    int widgetHeight = this->height();

////    int x = (widgetWidth - backgroundPixmap.width()) / 2;
////    int y = (widgetHeight - backgroundPixmap.height()) / 2;
//    painter.drawPixmap(0,0,scaledBackground);
//    }
private slots:

    //语音播报
    void on_btnSpeech_clicked();

    //语音通话
    void on_btnCall_clicked();


    //退出
    void on_btnExit_clicked();

    //锁屏
    void on_btnLock_clicked();

    //定时器
    void onClockTimeout();


    //接收到语音播报 接收
    void onReceiveSpeechOk();
    //接收到语音播报 系统忙
    void onReceiveSpeechBusy();

    //接收到语音通话请求
    void onReceiveCallRequest();

    //接收到语音通话请求
    void onReceiveFileRequest();
    //接收到语音通话等待
    void onReceiveCallWait();
    //接收到语音通话接收
    void onReceiveCallOk();
    //接收到语音通话拒绝
    void onReceiveCallReject();
    //控制指令Socket状态变化
    void onSocketStateChange(QAbstractSocket::SocketState socketState);
    //控制指令处理器输出信息
    void onMessageOut(const QString &message);


    void receivedMessage(const QString& message);//接收rtm信息

    void onlineRet(const QString& client);

    void speechResponse(const QString& client);

    void on_btnDeskTop_clicked();

    void on_btnAlarmProcess_clicked();

    void on_btnAlarmInfo_clicked();

    void on_btnVedio_clicked();

    void on_btnLock_2_clicked();

    void on_btnUnLock_clicked();


    //定时器触发时间 自动发送
    void onTimerTriggered(const QString& timeName);
    QString convertToChineseSpeech(const QString& input);
private:
    Ui::MainWidget *ui;
    AgoraRtcManager* rtc;
    AgoraRtmManager* rtm;
    CallDialog *callDialog;
    SpeechDialog *speechDialog;
    DetectDialog* detectDialog;
    //锁屏标记 true为锁屏状态
    bool m_lockScreen;
    //定时器 1秒出发1次，显示系统时间,定时发送控制指令心跳包
    QTimer m_clockTimer;

    //语音播报对话框
    //CallDialog *callDialog;

    //语音状态
    bool m_voiceStatus;

    //控制指令处理
    CmdHandler *m_cmdHandler;





    //密码确认
    bool confirm();
    //设置锁定状态
    void setLock(bool status);

    //写日志
    //void writeLog(const QString &log);
    WeatherInfoWidget* weatherWidget;
    AutoScrollTextEdit* text;
    QString currentRequest;//存储当前收到的请求编号
    QTextToSpeech* speechEngine;
    timeNotifier* m_timeNotifier;
    QTimer* refreshTimer;
    QString lastBroadCast;
};
#endif // MAINWIDGET_H
