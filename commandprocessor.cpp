#include "commandprocessor.h"
#include <QDebug>
#include <QCoreApplication>
#include <QDir>
#include "QsLog/QsLog.h"
CommandProcessor::CommandProcessor()
{
    getSettings();

}

void CommandProcessor::registerCommand(const QString &command, CommandProcessor::CommandHandler handler)
{
    //新增一个命令的处理函数
    commandHandlers[command] = handler;
}

void CommandProcessor::processDeliverMessage(const QString &message)
{
    //来自于主控转发的 不在其控制范围的管控客户端的消息 超出本机处理范围的客户端 忽视


    if(message.contains("COMMAND")){
        QStringList parts = message.split('|');
        if(parts.size() >= 4){
            QString sourceChannel = parts[0];//命令的来源
            QString command = parts[2];
            QString Channel = parts[3];//命令的目的地
            QLOG_DEBUG()<<"通话命令的目的地:"<<Channel<<",本机ID:"<<localId;
            if(localId == Channel){
                //本机响应

                QLOG_DEBUG()<<"是本机的通话请求，准备响应，呼叫方ID:"<<sourceChannel;
                if(commandHandlers.contains(command)){
                commandHandlers[command](sourceChannel);
                }
            }else{
                //非本机忽视
                QLOG_DEBUG()<<"不是本机通话请求，忽略:";
            }
        }
    }

}

void CommandProcessor::processMessage(const QString &message)
{

    //来自于管控客户端的消息 超出本机处理范围的客户端 需要转发给serverGroup

    QByteArray recvData = QByteArray::fromBase64(message.toUtf8());
    QString decodeMsg = QString::fromUtf8(recvData);
    qDebug()<<"解码结果:"<<decodeMsg;
    if(decodeMsg.contains("COMMAND")){
        QStringList parts = decodeMsg.split('|');
        if(parts.size() >= 4){
            QString sourceChannel = parts[0];//命令的来源
            QString command = parts[2];
            QString Channel = parts[3];//命令的目的地
            QLOG_DEBUG()<<"呼叫目的地:"<<Channel;
            if(localId == Channel){
                //本机响应
                QLOG_DEBUG()<<"呼叫本机，呼叫方ID:"<<sourceChannel;
                if(commandHandlers.contains(command)){
                commandHandlers[command](sourceChannel);
                }
            }/*else{
                //非本机处理 转发
                QLOG_DEBUG()<<"呼叫其他主控，转发给主控频道";
                emit deliverServerGroup(message);
            }*/
        }
    }else if(decodeMsg.contains("DISPLAY")){
                //特定控件显示内容   显示位置|DISPLAY|显示内容
                QStringList parts = decodeMsg.split('|');
                if(parts.size() >= 3){
                    QString labelID = parts[0];
                    QString context = parts[2];
                    emit displayContext(labelID,context);
                }
    }else if(decodeMsg.contains("NORESPONSE")){
        //QLOG_DEBUG()<<"语音播报响应信息";
        CommandProcessor::getinstance().proccesResponse(message);
    }else if(decodeMsg.contains("AUTORESPONSE")){
        //自动消息未回复
        //qDebug()<<"contains autonoresponse";
        //CommandProcessor::getinstance().proccesAutoNoResponse(message);

    }else if(decodeMsg.contains("CONNECTED")){
        //QLOG_DEBUG()<<"通信检测响应信息";
        CommandProcessor::getinstance().proccesDetect(message);
    }else if(decodeMsg.contains("ONLINETEST")){
        //CommandProcessor::getinstance().processOnlineTest(message);
    }



//    if(decodeMsg.contains("COMMAND")){
//        //qDebug()<<"contans command";
//        //命令消息
//        QStringList parts = decodeMsg.split('|');
//        if(parts.size() >= 4){
//            QString sourceChannel = parts[0];//命令的来源
//            QString command = parts[2];
//            QString Channel = parts[3];//命令的目的地
//            if(localId == Channel){
//                qDebug()<<"destination is local client,processing.source from:"<<sourceChannel;
//                if(commandHandlers.contains(command)){
//                    commandHandlers[command](sourceChannel);
//                }
//            }else{
//                qDebug()<<"destination not match local client ,ignore.LOCAL id:"<<localId;
//            }
//        }
//    }else if(decodeMsg.contains("DISPLAY")){
//        //特定控件显示内容   显示位置|DISPLAY|显示内容
//        QStringList parts = decodeMsg.split('|');
//        if(parts.size() >= 3){
//            QString labelID = parts[0];
//            QString context = parts[2];
//            emit displayContext(labelID,context);
//        }
//    }else if(decodeMsg.contains("NORESPONSE")){
//        //特定控件显示内容   显示位置|DISPLAY|显示内容
//        QStringList parts = decodeMsg.split('|');
//        if(parts.size() >= 2){

//            QString clientId = parts[1];
//            emit noresponseContext(clientId);
//        }
//    }
}

void CommandProcessor::getConnectState(const QString& state)
{
    //  1 断开    2 连接中  3 已连接  4  重连中   5 连接失败

   //emit RtmConnectionState(state);
   //qDebug()<<"CommandProcessor::getConnectState:==============================="<<state;
}
void CommandProcessor::getSettings()
{
    QString executableDir = QCoreApplication::applicationDirPath();
    QDir dir(executableDir);
    dir.cdUp();
    QString proDir = dir.absolutePath();
    QString path = proDir + "/files/settingsConf.ini";
    settings = new QSettings(path,QSettings::IniFormat);
    localId = settings->value("rtm_UserID").toString();//获取本地编号用于筛选
    localChannel = settings->value("rtc_Channel").toString();//获取本地编号用于筛选
    QLOG_DEBUG()<<"localId:"<<localId;
}

void CommandProcessor::proccesUIdisplay(const QString &message)
{
    QLOG_DEBUG()<<"本机UI界面显示:"<<message;
     QStringList parts = message.split('|');
     if(parts.size() >= 3){
          QString labelID = parts[0];
          QString context = parts[2];
          emit displayContext(labelID,context);
     }
}

void CommandProcessor::proccesResponse(const QString &message)
{
    QByteArray recvData = QByteArray::fromBase64(message.toUtf8());
    QString decodeMsg = QString::fromUtf8(recvData);
    //qDebug()<<"本机语音播报反馈:"<<decodeMsg;
    QStringList parts = decodeMsg.split('|');
    if(parts.size() >= 2){

        QString clientId = parts[1];
        emit noresponseContext(clientId);
    }
    //转交给serverGroup 谁发布的谁显示
//    QByteArray encodeMessage = message.toUtf8().toBase64();
//    QString sendmsg = QString::fromUtf8(encodeMessage);
    //emit deliverServerGroup(message);
}

void CommandProcessor::proccesAutoNoResponse(const QString &message)
{
    QByteArray recvData = QByteArray::fromBase64(message.toUtf8());
    QString decodeMsg = QString::fromUtf8(recvData);
    //qDebug()<<"decode:"<<decodeMsg;
    QStringList parts = decodeMsg.split('|');
    if(parts.size() >= 2){

        QString text = parts[1];
        QStringList client = text.split('_');//取得列车号
        QString id = client[0];//列车号
        //qDebug()<<"id:"<<id;
        //播报之前  看一下是不是已经播报过了
        emit autoNoresponseContext(id);

    }
}



void CommandProcessor::proccesDetect(const QString &message)
{
    QByteArray recvData = QByteArray::fromBase64(message.toUtf8());
    QString decodeMsg = QString::fromUtf8(recvData);
    qDebug()<<"列车通信检测反馈:"<<decodeMsg;
    QStringList parts = decodeMsg.split('|');
    if(parts.size() >= 2){

        QString clientId = parts[1];
        emit DetectContext(clientId);
    }
}

void CommandProcessor::processAudioMessage(const QString &message)
{
    QStringList parts = message.split('|');
    if(parts.size() >= 4){
    QString sourceChannel = parts[0];//命令的来源
    QString command = parts[2];
    QString Channel = parts[3];//命令的目的地
    QLOG_DEBUG()<<"get destination server ID:"<<Channel;
    if(localId == Channel){
        //本机响应
        QLOG_DEBUG()<<"destination is local client,processing.source from:"<<sourceChannel;
        if(commandHandlers.contains(command)){
        commandHandlers[command](sourceChannel);
        }
    }else{
        QLOG_DEBUG()<<"非本机指令 忽略:"<<message;
//        QByteArray encodeMessage = message.toUtf8().toBase64();
//        QString sendmsg = QString::fromUtf8(encodeMessage);
//        //非本机处理 转发
//        emit deliverServerGroup(encodeMessage);
        }
    }
}

void CommandProcessor::processOnlineTest(const QString &message)
{
    QByteArray recvData = QByteArray::fromBase64(message.toUtf8());
    QString decodeMsg = QString::fromUtf8(recvData);
    QLOG_DEBUG()<<"列车通信检测:"<<decodeMsg;
    QStringList parts = decodeMsg.split('|');
    if(parts.size() >= 2){
        QString sourceChannel = parts[1];//命令的来源
        emit emitOnlineRet (sourceChannel);
    }
}


