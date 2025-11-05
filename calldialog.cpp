#include "calldialog.h"
#include "ui_calldialog.h"

#include <QSettings>
CallDialog::CallDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CallDialog)
   // , rtc(new AgoraRtcManager(this))
  //  , rtm(new AgoraRtmManager(this))
{
    ui->setupUi(this);

    //setAttribute(Qt::WA_TranslucentBackground); // 使窗口背景透明
    setStyleSheet(R"(
        QDialog {
            /*background-color: white;*/
            border: 1px solid #000000; /* 边框宽度和颜色 */
            padding: 10px; /* 内边距 */
            border-radius: 5px; /* 边框圆角 */
        }
    )");

    readConfig();


//    QAudioFormat format;

//    format.setSampleRate(44100);//采样率
//    format.setChannelCount(2);//声道
//    format.setSampleFormat(QAudioFormat::Int16);//采样精度

//    format.setSampleRate(16000);//采样率
//    format.setChannelCount(2);//声道
//    format.setSampleFormat(QAudioFormat::Int16);//采样精度


//    m_output = new QAudioSink(format,this);
//    m_outputDevice=m_output->start(); //播放语音

//    m_input = new QAudioSource(format,this);//采用格式
//    m_inputDevice=m_input->start();//采集声音


    m_tcpClient=new QTcpSocket(this); //创建 socket 变量

//    connect(m_tcpClient,&QTcpSocket::connected,this,&CallDialog::onConnected);
//    connect(m_tcpClient,&QTcpSocket::disconnected,this,&CallDialog::onDisconnected);

//    connect(m_tcpClient,&QTcpSocket::readyRead, this,&CallDialog::onReadyRead);
//    connect(m_inputDevice,&QIODevice::readyRead,this,&CallDialog::onReadySend);

//    m_Port=10002;
//    rtc->initialize();
//    rtm->initialize();

    //连接消息和界面UI
//    qRegisterMetaType<QTextCursor>("QTextCursor");
//    QTextCursor cursor = ui->textEdit->textCursor();
    //connect(&CommandProcessor::getinstance(),&CommandProcessor::normalMessageReceived,this,&CallDialog::onUImessage);
    ui->stackedWidget->setCurrentIndex(1);
}




CallDialog::~CallDialog()
{
    /*if(m_tcpClient!=nullptr)
    {
        if(m_tcpClient->isOpen())
            m_tcpClient->close();

        //m_tcpClient->deleteLater();
        //delete m_tcpClient;
    }



    if(m_outputDevice!=nullptr)
    {
        if(m_outputDevice->isOpen())
            m_outputDevice->close();

        m_outputDevice->deleteLater();
    }

    if(m_output!=nullptr)
    {
        m_output->stop();
        m_output->deleteLater();

        delete m_output;
    }

    if(m_inputDevice!=nullptr)
    {
        if(m_inputDevice->isOpen())
            m_inputDevice->close();

        m_inputDevice->deleteLater();
    }

    if(m_input!=nullptr)
    {
        m_input->stop();
        m_input->deleteLater();

        delete m_input;
    }*/


    //delete m_outputDevice;
    //delete m_inputDevice;

    delete ui;
}

void CallDialog::updateUIpage(int index)
{
    ui->stackedWidget->setCurrentIndex(index);
}


//获取配置信息
void CallDialog::readConfig()
{
    QString dir = QApplication::applicationDirPath();
    QSettings settings(dir+"/config.ini", QSettings::IniFormat);

    m_serverIP = settings.value("Network/serverIP").toString(); //服务IP地址
}

//连接服务器
void CallDialog::connectServer()
{
    //ui->label->setText("主控接听语音通话...");
    m_connect=true;
    m_tcpClient->connectToHost(m_serverIP,m_Port);


}

//与服务器断开连接
void CallDialog::disconnectServer()
{
    ui->label->setText("主控挂断语音通话...");
    m_connect=false;
}



void CallDialog::startAudio(const QString &channelName)
{
    rtc->joinChannel(channelName);
    qDebug()<<"joined channel:"<<channelName;
}

void CallDialog::endAudio()
{
    rtc->leaveChannel();
    qDebug()<<"leaved channel";
}

void CallDialog::sendNormalMessage(const QString &message)
{
    QString channel = "08";
 //   rtm->publishMessage(channel,message);
}

void CallDialog::sendCommand(const QString &command, const QString& payload)
{
    QString channel = "08";
    QString commandMessage = QString("COMMAND|%1|%2").arg(command).arg(payload);
//    rtm->publishMessage(channel,commandMessage);
}

//等待服务器接收
//void CallDialog::waitServer()
//{
    //ui->label->setText("等待主控接听语音通话...");
//}



void CallDialog::onWait()
{
    ui->label->setText("等待主控接听语音通话...");
}

void CallDialog::onOk()
{
    connectServer();
}

void CallDialog::onUImessage(const QString &message)
{
    qDebug()<<"message on UI:"<<message;
    ui->label->setText(message);
}


//连接成功
void CallDialog::onConnected()
{
    ui->label->setText("语音通话已连接,现在可以通话");
}

//断开连接
void CallDialog::onDisconnected()
{
    ui->label->setText("语音通话断开,现在不能通话");

    on_pushButton_clicked();
}


//接收语音
void CallDialog::onReadyRead()
{
    QCoreApplication::processEvents();
    QByteArray data=m_tcpClient->readAll();
    //写入语音播放队列
    m_outputDevice->write(data);

}


//发送语音
void CallDialog::onReadySend()
{
    QCoreApplication::processEvents();

    QByteArray data = m_inputDevice->readAll();
    if(m_tcpClient->state()==QAbstractSocket::ConnectedState)
    {
       m_tcpClient->write(data);
    }

}

void CallDialog::on_pushButton_clicked()
{
    emit audioExit();
    accept();
}




void CallDialog::on_pushButton_exit_clicked()
{
    accept();
}


void CallDialog::on_pushButton_s0101_clicked()
{
    emit serverChoose(ui->pushButton_s0101->text());
}

void CallDialog::on_pushButton_s0102_clicked()
{
    emit serverChoose(ui->pushButton_s0102->text());
}

void CallDialog::on_pushButton_s0103_clicked()
{
    emit serverChoose(ui->pushButton_s0103->text());
}

void CallDialog::on_pushButton_s0104_clicked()
{
    emit serverChoose(ui->pushButton_s0104->text());
}

void CallDialog::on_pushButton_s0105_clicked()
{
    emit serverChoose(ui->pushButton_s0105->text());
}

void CallDialog::on_pushButton_s0106_clicked()
{
    emit serverChoose(ui->pushButton_s0106->text());
}

void CallDialog::on_pushButton_s0107_clicked()
{
    emit serverChoose(ui->pushButton_s0107->text());
}

void CallDialog::on_pushButton_s0108_clicked()
{
    emit serverChoose(ui->pushButton_s0108->text());
}

void CallDialog::on_pushButton_s0109_clicked()
{
    emit serverChoose(ui->pushButton_s0109->text());
}

void CallDialog::on_pushButton_s0110_clicked()
{
    emit serverChoose(ui->pushButton_s0110->text());
}

void CallDialog::on_pushButton_s0111_clicked()
{
    emit serverChoose(ui->pushButton_s0111->text());
}

void CallDialog::on_pushButton_s0112_clicked()
{
    emit serverChoose(ui->pushButton_s0112->text());
}

void CallDialog::on_pushButton_s0113_clicked()
{
    emit serverChoose(ui->pushButton_s0113->text());
}

void CallDialog::on_pushButton_s0114_clicked()
{
    emit serverChoose(ui->pushButton_s0114->text());
}

void CallDialog::on_pushButton_s0115_clicked()
{
    emit serverChoose(ui->pushButton_s0115->text());
}

void CallDialog::on_pushButton_s0116_clicked()
{
    emit serverChoose(ui->pushButton_s0116->text());
}

void CallDialog::on_pushButton_s0117_clicked()
{
    emit serverChoose(ui->pushButton_s0117->text());
}

void CallDialog::on_pushButton_s0118_clicked()
{
    emit serverChoose(ui->pushButton_s0118->text());
}

void CallDialog::on_pushButton_s0101_2_clicked()
{
    emit serverChoose(ui->pushButton_s0101_2->text());
}

void CallDialog::on_pushButton_s0104_2_clicked()
{
    emit serverChoose(ui->pushButton_s0104_2->text());
}

void CallDialog::on_pushButton_s0107_2_clicked()
{
    emit serverChoose(ui->pushButton_s0107_2->text());
}

void CallDialog::on_pushButton_s0110_2_clicked()
{
    emit serverChoose(ui->pushButton_s0110_2->text());
}

void CallDialog::on_pushButton_s0113_2_clicked()
{
    emit serverChoose(ui->pushButton_s0113_2->text());
}

void CallDialog::on_pushButton_s0116_2_clicked()
{
    emit serverChoose(ui->pushButton_s0116_2->text());
}

void CallDialog::on_pushButton_s0102_2_clicked()
{
    emit serverChoose(ui->pushButton_s0102_2->text());
}

void CallDialog::on_pushButton_s0105_2_clicked()
{
    emit serverChoose(ui->pushButton_s0105_2->text());
}

void CallDialog::on_pushButton_s0108_2_clicked()
{
    emit serverChoose(ui->pushButton_s0108_2->text());
}

void CallDialog::on_pushButton_s0111_2_clicked()
{
    emit serverChoose(ui->pushButton_s0111_2->text());
}

void CallDialog::on_pushButton_s0114_2_clicked()
{
    emit serverChoose(ui->pushButton_s0114_2->text());
}

void CallDialog::on_pushButton_s0117_2_clicked()
{
    emit serverChoose(ui->pushButton_s0117_2->text());
}

void CallDialog::on_pushButton_s0103_2_clicked()
{
    emit serverChoose(ui->pushButton_s0103_2->text());
}

void CallDialog::on_pushButton_s0106_2_clicked()
{
    emit serverChoose(ui->pushButton_s0106_2->text());
}

void CallDialog::on_pushButton_s0109_2_clicked()
{
    emit serverChoose(ui->pushButton_s0109_2->text());
}

void CallDialog::on_pushButton_s0112_2_clicked()
{
    emit serverChoose(ui->pushButton_s0112_2->text());
}

void CallDialog::on_pushButton_s0115_2_clicked()
{
    emit serverChoose(ui->pushButton_s0115_2->text());
}

void CallDialog::on_pushButton_s0118_2_clicked()
{
    emit serverChoose(ui->pushButton_s0118_2->text());
}
