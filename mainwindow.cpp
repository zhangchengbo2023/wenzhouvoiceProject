#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QHostInfo>

#include "voicedialog.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("轨道交通驾驶知识应答及语音对话服务端");

    LabListen=new QLabel("监听状态：");
    LabListen->setMinimumWidth(150);
    ui->statusbar->addWidget(LabListen);
    LabSocketState=new QLabel ("Socket 状态：");
    LabSocketState->setMinimumWidth(200);
    ui->statusbar->addWidget(LabSocketState);

    tcpServer=new QTcpServer(this);
    connect(tcpServer,&QTcpServer::newConnection,this,&MainWindow::onNewConnection);

    //开始监听
    startListen();
}

MainWindow::~MainWindow()
{
    delete ui;

    if(tcpSocket->state()==QAbstractSocket::ConnectedState)
    {
        tcpSocket->close();
    }


    if(tcpServer->isListening())
    {
        tcpServer->close();
    }


}



//开始监听
void MainWindow::startListen()
{
    //开始监听
    QHostAddress addr("0.0.0.0");
    tcpServer->listen(addr, 10000); //开始监听
    LabListen->setText("监听状态：正在监听");
}

//建立新连接
void MainWindow::onNewConnection()
{
    tcpSocket = tcpServer->nextPendingConnection(); //获取socket

    connect(tcpSocket, &QTcpSocket::connected,this, &MainWindow::onClientConnected);
    onClientConnected();
    connect(tcpSocket, &QTcpSocket::disconnected,this, &MainWindow::onClientDisconnected);
    connect(tcpSocket, &QTcpSocket::stateChanged,this,&MainWindow::onSocketStateChange);
    onSocketStateChange(tcpSocket->state());
    connect(tcpSocket,&QTcpSocket::readyRead,this,&MainWindow::onSocketReadyRead);
}


void MainWindow::onClientConnected()
{   //客户端接入时
    ui->plainTextEdit->appendPlainText("**client socket connected");
    ui->plainTextEdit->appendPlainText("**peer address:"
                                       +tcpSocket->peerAddress().toString());
    ui->plainTextEdit->appendPlainText("**peer port: "
                                       +QString::number(tcpSocket->peerPort()));
}

void MainWindow::onClientDisconnected()
{//客户端断开连接时
    ui->plainTextEdit->appendPlainText("**client socket disconnected");
    tcpSocket->deleteLater();
}

void MainWindow::onSocketStateChange(QAbstractSocket::SocketState socketState)
{//socket状态变化时
    switch(socketState){
    case QAbstractSocket::UnconnectedState:
        LabSocketState->setText("socket 状态：UnconnectedState"); break;
    case QAbstractSocket::HostLookupState:
        LabSocketState->setText("scoket状态：HostLookupState"); break;
    case QAbstractSocket::ConnectingState:
        LabSocketState->setText("scoket状态：ConnectingState"); break;
    case QAbstractSocket::ConnectedState:
        LabSocketState->setText("scoket状态：ConnectedState"); break;
    case QAbstractSocket::BoundState:
        LabSocketState->setText("scoket状态：BoundState"); break;
    case QAbstractSocket::ClosingState:
        LabSocketState->setText("scoket ClosingState"); break;
    case QAbstractSocket::ListeningState:
        LabSocketState->setText("scoket 状态：ListeningState");
    }
}


void MainWindow::onSocketReadyRead()
{ //读取缓冲区行文本
    while(tcpSocket->canReadLine())
    {
        QString cmd=tcpSocket->readLine();
        ui->plainTextEdit->appendPlainText("[in] "+cmd);

        //判断指令
    }

}

//启动呼叫对话框
void MainWindow::on_pushButton_clicked()
{
    VoiceDialog *voiceDialog=new VoiceDialog();  //语音通话对话框
    Qt::WindowFlags flags=voiceDialog->windowFlags();
    voiceDialog->setWindowFlags(flags | Qt::MSWindowsFixedSizeDialogHint);
    voiceDialog->exec();// 以模态方式显不对话框，
    delete voiceDialog;
}

