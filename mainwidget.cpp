#include "mainwidget.h"
#include "ui_mainwidget.h"

#include "speechdialog.h"
#include "calldialog.h"
#include "speechdialog.h"
#include "pwdialog.h"
#include "autoscrolltextedit.h"
#include <QDateTime>
#include "commandprocessor.h"
#include <QMessageBox>
#include "audiorequestdialog.h"
#include "QsLog/QsLog.h"
MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWidget)
    , rtm(new AgoraRtmManager(this))
    , m_timeNotifier(new timeNotifier(this))
{
    ui->setupUi(this);
    initStyle();
    //初始化系统时钟
    ui->lblClock->setText( QDateTime::currentDateTime().toString("yyyy年MM月dd HH:mm:ss"));
    speechEngine =new QTextToSpeech(this);
    speechEngine->setLocale(QLocale::Chinese);
    //readFile();
    //未处于语音状态
    m_voiceStatus=false;

    //启动定时器
    m_clockTimer.setInterval(1000); //设置定时周期，单位：毫秒
    connect(&m_clockTimer, &QTimer::timeout, this, &MainWidget::onClockTimeout);
    m_clockTimer.start();

    //未锁屏
    m_lockScreen=false;


    connect(m_timeNotifier,&timeNotifier::timePointTriggered,this,&MainWidget::onTimerTriggered);

    registerCommand();

    connect(this,&MainWidget::audioRequest,this,&MainWidget::onAudioRequest,Qt::QueuedConnection);
    connect(this,&MainWidget::audioEnd,this,&MainWidget::onAudioEnd,Qt::QueuedConnection);
    connect(this,&MainWidget::audioResponseAccept,this,&MainWidget::onAudioAccept,Qt::QueuedConnection);
    connect(this,&MainWidget::audioResponseReject,this,&MainWidget::onAudioReject,Qt::QueuedConnection);

    //QTimer::singleShot(10000,this,&MainWidget::subscribChannel);
    //setWindowFlags(Qt::FramelessWindowHint);
    connect(ui->label_action1,&ClickableLabel::sendDisplayText,this,&MainWidget::sendRtmText);
    connect(ui->label_action2,&ClickableLabel::sendDisplayText,this,&MainWidget::sendRtmText);
    connect(ui->label_action3,&ClickableLabel::sendDisplayText,this,&MainWidget::sendRtmText);
    connect(ui->label_info1,&ClickableLabel::sendDisplayText,this,&MainWidget::sendRtmText);
    connect(ui->label_info2,&ClickableLabel::sendDisplayText,this,&MainWidget::sendRtmText);
    connect(ui->label_info3,&ClickableLabel::sendDisplayText,this,&MainWidget::sendRtmText);
    connect(ui->label_msg1,&ClickableLabel::sendDisplayText,this,&MainWidget::sendRtmText);
    connect(ui->label_msg2,&ClickableLabel::sendDisplayText,this,&MainWidget::sendRtmText);
    connect(ui->label_msg3,&ClickableLabel::sendDisplayText,this,&MainWidget::sendRtmText);

    connect(&CommandProcessor::getinstance(),&CommandProcessor::emitOnlineRet,this,&MainWidget::onlineRet,Qt::QueuedConnection);

    connect(&CommandProcessor::getinstance(),&CommandProcessor::autoNoresponseContext,this,&MainWidget::speechResponse,Qt::QueuedConnection);
    //间隔订阅
    QTimer::singleShot(1000,this,&MainWidget::subscribServerChannel);

    //QTimer::singleShot(10000,this,&MainWidget::getDialogMsg);

    refreshTimer = new QTimer(this);
    refreshTimer->setInterval(60*1000);
    connect(refreshTimer,&QTimer::timeout,this,&MainWidget::onRefreshTimer);
}

MainWidget::~MainWidget()
{
    m_clockTimer.stop();

    //delete m_cmdHandler;

    delete ui;
}

void MainWidget::registerCommand()
{
    CommandProcessor::getinstance().registerCommand("START_CALL",[this](const QString& payload){
        QLOG_DEBUG()<<"start call command received from channel:"<<payload;



        emit audioRequest(payload);
    });



    CommandProcessor::getinstance().registerCommand("END_CALL",[this](const QString& payload){
        QLOG_DEBUG()<<"end call command received with channel:"<<payload;
        //rtcLeaveChannel();
        emit audioEnd(payload);
    });

    CommandProcessor::getinstance().registerCommand("ACCEPT_CALL",[this](const QString& payload){
        QLOG_DEBUG()<<"accept call command received with channel:"<<payload;
        //rtcLeaveChannel();
        emit audioResponseAccept(payload);
    });

    CommandProcessor::getinstance().registerCommand("REJECT_CALL",[this](const QString& payload){
        QLOG_DEBUG()<<"reject call command received with channel:"<<payload;
        //rtcLeaveChannel();
        emit audioResponseReject(payload);
    });

    CommandProcessor::getinstance().registerCommand("BUSY_CALL",[this](const QString& payload){
        QLOG_DEBUG()<<"busy call command received with channel:"<<payload;
        //rtcLeaveChannel();
        emit audioResponseBusy(payload);
    });
}

void MainWidget::subscribServerChannel()
{
    rtm->m_eventHandler->subscribeServerChannel();
}

void MainWidget::subscribChildChannel()
{
    rtm->m_eventHandler->subscribeChildChannel();
}

void MainWidget::subscribChildChannel2()
{
    rtm->m_eventHandler->subscribeChildChannel2();
}

void MainWidget::subscribChildChannel3()
{
    rtm->m_eventHandler->subscribeChildChannel3();
}



void MainWidget::readFile()
{

//    QString path = "/info.txt";
//    QString currentDir = QCoreApplication::applicationDirPath();

//    QString fileName = currentDir+path;
//    text->loadTextFromFile(fileName);
}

void MainWidget::initStyle()
{
    setWindowFlag(Qt::FramelessWindowHint);
    showMinimized();
    QPixmap pixmap(":/images/image4_3_2.png");
    int newWidth = pixmap.width() * 0.582;
            int newHeight = pixmap.width() * 0.33;
            QPixmap scaledBg = pixmap.scaled(newWidth, newHeight, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

            QPalette palette;
            palette.setBrush(QPalette::Window, scaledBg);
            setPalette(palette);
}

void MainWidget::getDialogMsg()
{
    if (callDialog && callDialog->isVisible()) {

        connect(this,&MainWidget::sendMessagetoCallDialog,callDialog,&CallDialog::onUImessage);

    }
    QString msg = "正在通话中";
    emit sendMessagetoCallDialog(msg);
}


void MainWidget::onAudioRequest(const QString& channel)
{

    //先看下是否正在通话中
    //qDebug()<<"onAudioRequest: audio status =============================:"<<m_voiceStatus;
    if(m_voiceStatus){
        rtm->sendBusyAudioCommand(channel);
        return;
    }
    QString context = "收到语音通话请求,是否接听";
    speechEngine->say(context);
    currentRequest = channel;
    AudioRequestDialog* requestDialog = new AudioRequestDialog(this);
    connect(this,&MainWidget::sendMessagetoChooseDialog,requestDialog,&AudioRequestDialog::ongetClintID);
    connect(requestDialog,&AudioRequestDialog::choiceMade,this,&MainWidget::onUserChoiceMade);
    emit sendMessagetoChooseDialog(channel);
    Qt::WindowFlags flags=requestDialog->windowFlags();
    requestDialog->setWindowFlags(flags | Qt::MSWindowsFixedSizeDialogHint|Qt::FramelessWindowHint);
    requestDialog->exec();
//    QMessageBox::StandardButton reply = QMessageBox::question(this, "请求消息", "收到语音通话请求，是否接听？",
//                                                                      QMessageBox::Yes | QMessageBox::No);
//    if (reply == QMessageBox::Yes) {
//        rtm->sendAcceptAudioCommand(channel);
//        rtc = new AgoraRtcManager(this);
//        rtc->joinChannel(channel);//收到客户端语音通话请求  如果同意 加入客户端自己的语音频道
//        m_voiceStatus = true;
//        //qDebug()<<"accepted audio status =============================:"<<m_voiceStatus;
//        //qDebug()<<"join channel ========================================:"<<channel;
//        callDialog=new CallDialog(this);  //语音通讯对话框
//        Qt::WindowFlags flags=callDialog->windowFlags();
//        callDialog->setWindowFlags(flags | Qt::MSWindowsFixedSizeDialogHint|Qt::FramelessWindowHint);
//        callDialog->exec();

//        //主动关闭语音
//        rtm->sendEndAudioCommand(channel);
//        rtc->leaveChannel();
//        rtc->deleteLater();
//        m_voiceStatus = false;
//        qDebug()<<"exited, audio status =============================:"<<m_voiceStatus;
//    }else{
//        //拒接  回复
//        rtm->sendRejectAudioCommand(channel);
//    }
}

void MainWidget::onAudioEnd(const QString &channel)
{
    Q_UNUSED(channel)
    //收到对方退出语音频道 自行退出
    if(!m_voiceStatus){
        //如果没在语音状态 不处理
        return;
    }
    onAudioExit();
    if (callDialog && callDialog->isVisible()) {
        callDialog->accept();  // 关闭模态对话框

    }
//    QMessageBox::StandardButton reply = QMessageBox::question(this, "对方已离开", "对方已离开，是否也退出对话？",
//                                                                      QMessageBox::Yes | QMessageBox::No);
//            if (reply == QMessageBox::Yes) {
//                // 如果选择了"是"，则关闭模态对话框
//                if (callDialog && callDialog->isVisible()) {
//                    callDialog->accept();  // 关闭模态对话框

//                }
//            }
}

void MainWidget::onAudioAccept(const QString &channel)
{
//    Q_UNUSED(channel)
//    QMessageBox::information(this, "语音请求", "对方接听成功，可以开始对话",QMessageBox::Ok);
    //ui->label->setText("对方已接听，可以开始对话");
    if (callDialog && callDialog->isVisible()) {

        connect(this,&MainWidget::sendMessagetoCallDialog,callDialog,&CallDialog::onUImessage);

    }
    QString msg = "正在通话中";
    emit sendMessagetoCallDialog(msg);
}

void MainWidget::onAudioReject(const QString &channel)
{
    Q_UNUSED(channel)
    //qDebug()<<"audio reject,audio status =============================:"<<m_voiceStatus;
    if(!m_voiceStatus){
        //没在通话状态 退出
        return;
    }
    QString msg = "对方拒绝通话";
    emit sendMessagetoCallDialog(msg);
    //ui->label->setText("对方拒绝语音通话请求");
    onAudioExit();
    if (callDialog && callDialog->isVisible()) {
        callDialog->accept();  // 关闭模态对话框

    }
//    QMessageBox::StandardButton reply = QMessageBox::question(this, "对方拒绝接听", "对方已拒绝，是否也退出对话？",
//                                                                      QMessageBox::Yes | QMessageBox::No);
//            if (reply == QMessageBox::Yes) {
//                // 如果选择了"是"，则关闭模态对话框
//                if (callDialog && callDialog->isVisible()) {
//                    callDialog->accept();  // 关闭模态对话框

//                }
//            }
}

void MainWidget::onAudioBusy(const QString &channel)
{
    Q_UNUSED(channel)
    //qDebug()<<"audio reject,audio status =============================:"<<m_voiceStatus;
    if(!m_voiceStatus){
        //没在通话状态 退出
        return;
    }
    onAudioExit();
    QString msg = "通话占线中...";
    emit sendMessagetoCallDialog(msg);
    if (callDialog && callDialog->isVisible()) {
        callDialog->accept();  // 关闭模态对话框

    }
//    QMessageBox::StandardButton reply = QMessageBox::question(this, "对方占线", "正在占线，是否退出对话？",
//                                                                      QMessageBox::Yes | QMessageBox::No);
//            if (reply == QMessageBox::Yes) {
//                // 如果选择了"是"，则关闭模态对话框
//                if (callDialog && callDialog->isVisible()) {
//                    callDialog->accept();  // 关闭模态对话框

//                }
//            }
}
void MainWidget::onUserChoiceMade(int choice)
{
    if(choice == 1){
        rtm->sendAcceptAudioCommand(currentRequest);
        rtc = new AgoraRtcManager(this);

        QString audioChannel = QString("Audio%1").arg(currentRequest);
        QLOG_DEBUG()<<"已选择接听通话,join audio channel:"<<audioChannel;
        rtc->joinChannel(audioChannel);
        m_voiceStatus = true;

        callDialog=new CallDialog(this);  //语音通讯对话框
        callDialog->updateUIpage(0);
        connect(this,&MainWidget::sendMessagetoCallDialog,callDialog,&CallDialog::onUImessage);

        connect(callDialog,&CallDialog::audioExit,this,&MainWidget::onAudioExit);
        Qt::WindowFlags flags=callDialog->windowFlags();
        QString context = "语音通话中";
        emit sendMessagetoCallDialog(context);
        callDialog->setWindowFlags(flags | Qt::MSWindowsFixedSizeDialogHint|Qt::FramelessWindowHint);
        callDialog->exec();



        m_voiceStatus = false;

        delete callDialog;
    }else{
        rtm->sendRejectAudioCommand(currentRequest);
    }
}

void MainWidget::onClientChoosed(const QString& clientId)
{
    if (callDialog && callDialog->isVisible()) {
        callDialog->updateUIpage(0);
        QString channel = QString("Audio%1").arg(clientId);
        QLOG_DEBUG()<<"已呼出,join audio channel:"<<channel;
        //开始通话 根据选择的ID 发出通话请求
        rtm->sendStartAudioCommand(clientId);
        currentRequest = clientId;//保存当前通话流程的客户端
//        //自己加入RTC频道等待
        rtc = new AgoraRtcManager(this);
        rtc->joinChannel(channel);
    }
}

void MainWidget::onAudioExit()
{
    rtm->sendEndAudioCommand(currentRequest);
  if(rtc != nullptr){
      rtc->leaveChannel();
      rtc->deleteLater();
  }
}

void MainWidget::onRefreshTimer()
{
    lastBroadCast.clear();
    qDebug()<<"清除历史记录";
    refreshTimer->stop();
}
void MainWidget::sendRtmText(const QString &text)
{
    //QLOG_DEBUG()<<"recv data:"<<text<<"from:"<<this->sender();
    //转发给其他主控 其他列车列车
//    QStringList part = text.split('|');
//    if(part.size() <= 2){
//        qDebug()<<"没有标记END,需要转发给主频道,text:"<<text;
//        rtm->publishTextCommon(text);
//    }
//    if(!text.contains("END")){
//        qDebug()<<"消息发布来自本机，共享给其他主控";
//        //rtm->publishTextCommon(text);
//    }


    //下发给管控列车
    //rtm->publishTextLocalClient(text);


    rtm->publishTextLocalClient(text);
}

bool MainWidget::confirm()
{
    PWDialog *pwDialog=new PWDialog(this);  //语音通讯对话框
    Qt::WindowFlags flags=pwDialog->windowFlags();
    pwDialog->setWindowFlags(flags | Qt::MSWindowsFixedSizeDialogHint|Qt::FramelessWindowHint);
    //以模态方式显不对话框
    if( pwDialog->exec()==QDialog::Accepted)
    {
        if(pwDialog->password()=="123456")
        {
            return true;
        }


    }

    delete pwDialog;

    return false;
}

//设置锁屏状态
void MainWidget::setLock(bool status)
{
    QString str=status ? "解锁屏幕":"锁定屏幕";
    m_lockScreen=status;
    ui->btnLock->setText(str);
    ui->btnSpeech->setEnabled(!m_lockScreen);
    ui->btnCall->setEnabled(!m_lockScreen);
    ui->btnExit->setEnabled(!m_lockScreen);
}


//启动知识应答
void MainWidget::on_btnSpeech_clicked()
{
    speechDialog=new SpeechDialog(this);  //语音播报对话框
    connect(speechDialog,&SpeechDialog::sendText,this,&MainWidget::sendRtmText);
//    connect(m_cmdHandler,&CmdHandler::receiveSpeechOk,speechDialog,&SpeechDialog::onOk);
//    connect(m_cmdHandler,&CmdHandler::receiveSpeechBusy,speechDialog,&SpeechDialog::onBusy);
    Qt::WindowFlags flags=speechDialog->windowFlags();
    speechDialog->setWindowFlags(flags | Qt::MSWindowsFixedSizeDialogHint|Qt::FramelessWindowHint);

    speechDialog->exec();// 以模态方式显不对话框，
    delete speechDialog;
}

//服务端启动语音通讯
void MainWidget::on_btnCall_clicked()
{
    if(!m_voiceStatus)
    {
        m_voiceStatus=true;
        callDialog=new CallDialog(this);
        connect(this,&MainWidget::sendMessagetoCallDialog,callDialog,&CallDialog::onUImessage);
        connect(callDialog,&CallDialog::serverChoose,this,&MainWidget::onClientChoosed);
        connect(callDialog,&CallDialog::audioExit,this,&MainWidget::onAudioExit);
        Qt::WindowFlags flags_=callDialog->windowFlags();
        callDialog->setWindowFlags(flags_ | Qt::MSWindowsFixedSizeDialogHint|Qt::FramelessWindowHint);
        callDialog->exec();// 以模态方式显不对话框
        m_voiceStatus=false;
        delete callDialog;
        //qDebug()<<"call dialog closed.";
    }

    //获取请求通话的ID
//    QString userID = ui->comboBox->currentText();
//    QString channel = "Audio"+userID;
//    qDebug()<<"current rtc channel"<<channel;
//    if(!m_voiceStatus)
//    {
//        rtm->sendStartAudioCommand(userID);
//        rtc = new AgoraRtcManager(this);
//        rtc->joinChannel(channel);
//        m_voiceStatus = true;
//        callDialog=new CallDialog(this);  //语音通讯对话框
//        connect(this,&MainWidget::sendMessagetoCallDialog,callDialog,&CallDialog::onMessFromMian);
//        Qt::WindowFlags flags=callDialog->windowFlags();
//        callDialog->setWindowFlags(flags | Qt::MSWindowsFixedSizeDialogHint|Qt::FramelessWindowHint);

//        callDialog->exec();// 以模态方式显不对话框

//        m_voiceStatus=false;

//        //结束语音通话
//        rtm->sendEndAudioCommand(userID);
//        rtc->leaveChannel();
//        rtc->deleteLater();
//        delete callDialog;
//    }
}


//接收到语音播报 接收
void MainWidget::onReceiveSpeechOk()
{


}

//接收到语音播报 系统忙
void MainWidget::onReceiveSpeechBusy()
{


}


//接收到语音通话请求,启动语音通讯
void MainWidget::onReceiveCallRequest()
{

//    if(!m_voiceStatus)
//    {
//        m_voiceStatus=true;
//        m_cmdHandler->sendCallOk();
//        //启动通话对话
//        CallDialog *callDialog=new CallDialog(this);  //语音通讯对话框
//        Qt::WindowFlags flags=callDialog->windowFlags();
//        callDialog->setWindowFlags(flags | Qt::MSWindowsFixedSizeDialogHint|Qt::FramelessWindowHint);
//        callDialog->startListen();
//        callDialog->exec();// 以模态方式显不对话框

//        m_voiceStatus=false;

//        delete callDialog;


//    }
//    else
//    {
//        //发送语音通话 等待
//        m_cmdHandler->sendCallWait();
//    }

}

void MainWidget::onReceiveFileRequest()
{

}

//接收到语音通话等待
void MainWidget::onReceiveCallWait()
{
    //if(callDialog!=nullptr)
    //{
        //callDialog->waitClient();
    //}
}


//接收到语音通话接受
void MainWidget::onReceiveCallOk()
{
    //结束请求
    m_cmdHandler->stopCallRequest();
    //if(callDialog!=nullptr)
    //{
        //callDialog->startListen();
    //}
}


//接收到语音通话拒绝
void MainWidget::onReceiveCallReject()
{
    //结束请求
    //m_cmdHandler->stopCallRequest();
    //if(callDialog!=nullptr)
    //{
        //callDialog->stopListen();
    //}
}


//控制指令处理器Socket状态变化
void MainWidget::onSocketStateChange(QAbstractSocket::SocketState socketState)
{

}
//控制指令处理器输出信息
void MainWidget::onMessageOut(const QString &message)
{
//    if(ui->plainTextEdit->document()->lineCount()>100)
//        ui->plainTextEdit->clear();
//    ui->plainTextEdit->appendPlainText(message);
}

void MainWidget::receivedMessage(const QString &message)
{
    qDebug()<<"receivedMessage:"<<message;
}

void MainWidget::onlineRet(const QString &client)
{
    rtm->sendOnlineRet(client);
}

void MainWidget::speechResponse(const QString &client)
{
    //S0101
    if(lastBroadCast != client){
        QString chinese = convertToChineseSpeech(client);
        QString voice = QString("%1车司机未确认自动播报信息,").arg(chinese);
        QString repeatString = voice.repeated(3);
        repeatString.chop(1);
        QLOG_DEBUG()<<"speech:"<<repeatString;

        speechEngine->say(repeatString);
        lastBroadCast = client;
        refreshTimer->start();
    }else{
        QLOG_DEBUG()<<"1分钟内重复内容，取消播报";
    }

}



//定时器
void MainWidget::onClockTimeout()
{
    //显示时钟
    ui->lblClock->setText(QDateTime::currentDateTime().toString("yyyy年MM月dd HH:mm:ss"));

}


//锁定屏幕
void MainWidget::on_btnLock_clicked()
{
//    bool ok=confirm();

//    if(ok)
//    {
//        setLock(!m_lockScreen);
//    }
    ui->label_msg1->emitData();
    ui->label_msg2->emitData();
    ui->label_msg3->emitData();
    ui->label_info1->emitData();
    ui->label_info2->emitData();
    ui->label_info3->emitData();
    ui->label_action1->emitData();
    ui->label_action2->emitData();
    ui->label_action3->emitData();
}

//退出系统
void MainWidget::on_btnExit_clicked()
{
//    bool ok=confirm();
//    if(ok)
//    {
//        close();
//    }
    m_timeNotifier->stop();
    close();
}


void MainWidget::on_btnDeskTop_clicked()
{
    //QDesktopServices::openUrl(QUrl("https://www.hirige-tech.com:8443/Watchman/#/home"));
    rtm->sendDetect();
    detectDialog=new DetectDialog(this);  //语音播报对话框


    Qt::WindowFlags flags=detectDialog->windowFlags();
    detectDialog->setWindowFlags(flags | Qt::MSWindowsFixedSizeDialogHint|Qt::FramelessWindowHint);

    detectDialog->exec();// 以模态方式显不对话框，
    delete detectDialog;

}

void MainWidget::on_btnAlarmProcess_clicked()
{
    QDesktopServices::openUrl(QUrl("https://www.hirige-tech.com:8443/Watchman/#/monitorCenter/alarmManagement/adasAlarm"));
}

void MainWidget::on_btnAlarmInfo_clicked()
{
    QDesktopServices::openUrl(QUrl("https://www.hirige-tech.com:8443/Watchman/#/monitorCenter/alarmAnalysis/adasAlarmAnalysis"));
}

void MainWidget::on_btnVedio_clicked()
{
    QDesktopServices::openUrl(QUrl("https://www.hirige-tech.com:8443/Watchman/#/monitorCenter/monitorManagement/realTimeWsLive"));
}

void MainWidget::on_btnLock_2_clicked()
{
//    ui->btnExit->setStyleSheet("color:#808080;border-radius:5px; background-color:transparent;background-color:rgba(0, 102, 153,170)");
//    ui->btnExit->setEnabled(false);
      //m_timeNotifier->loadFile();
}

void MainWidget::on_btnUnLock_clicked()
{
//    ui->btnExit->setStyleSheet("color:#F0F8FF;border-radius:5px; background-color:transparent;background-color:rgba(0, 102, 153,170)");
//    ui->btnExit->setEnabled(true);
    //m_timeNotifier->stop();

}

void MainWidget::onTimerTriggered(const QString &timeName)
{
    //QLOG_DEBUG()<<"on timer triggered,message:"<<timeName;
    //qDebug()<<"on timer triggered,message:"<<timeName;
    //rtm->sendAutoText(timeName);
}

QString MainWidget::convertToChineseSpeech(const QString &input)
{
    if (input.length() < 2) {
            return "";
        }
     QString lastTwoDigits = input.right(2);
     QMap<QChar, QString> digitMap = {
            {'0', "零"},
            {'1', "一"},
            {'2', "二"},
            {'3', "三"},
            {'4', "四"},
            {'5', "五"},
            {'6', "六"},
            {'7', "七"},
            {'8', "八"},
            {'9', "九"}
        };
     QString result;
         for (QChar digit : lastTwoDigits) {
             if (digitMap.contains(digit)) {
                 result += digitMap[digit];
             }
         }

         return result;
}
