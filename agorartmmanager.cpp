#include "agorartmmanager.h"
#include <QDebug>
#define APPID "f2ab082592a94791a3fcb85181af3d99"
#define USERID "08"
#include <QCoreApplication>
#include <QDir>
#include "QsLog/QsLog.h"
AgoraRtmManager::AgoraRtmManager(QObject *parent) : QObject(parent)
    ,m_eventHandler(new RtmEventHandler())
{
    getSettings();
    initialize();
    //connect(&CommandProcessor::getinstance(),&CommandProcessor::deliverServerGroup,this,&AgoraRtmManager::OndeliverServerGroup);
}

AgoraRtmManager::~AgoraRtmManager()
{
    if(rtmClient){
        rtmClient->release();
        rtmClient = nullptr;
    }
}

void AgoraRtmManager::getSettings()
{
    QString executableDir = QCoreApplication::applicationDirPath();
    QDir dir(executableDir);
    dir.cdUp();
    QString proDir = dir.absolutePath();
    QString path = proDir + "/files/settingsConf.ini";
    settings = new QSettings(path,QSettings::IniFormat);

}

bool AgoraRtmManager::initialize()
{

    QString rtmAppID = settings->value("rtm_appID").toString();
    QString userID = settings->value("rtm_UserID").toString();
    QString childChannel = settings->value("rtm_childChannel").toString();
    QString childChannel2 = settings->value("rtm_childChannel2").toString();
    QString childChannel3 = settings->value("rtm_childChannel3").toString();
    //使用std::string 来接收QString 不能直接使用QString转std::string然后转const char*
    //原因：std::string如果是QString转换的临时变量  会影响const char*的值导致引擎创建失败
    std::string appid = rtmAppID.toStdString();
    std::string userid = userID.toStdString();
    m_eventHandler->setChildChannel(childChannel,childChannel2,childChannel3);
    m_eventHandler->setLocalID(userID);
    RtmConfig config;

    config.appId = APPID;
    config.userId = userid.c_str();
    config.eventHandler = m_eventHandler.get();
    int errCode = 0;
    rtmClient  = agora::rtm::createAgoraRtmClient(config,errCode);
    if(!rtmClient || errCode != 0){
        qDebug()<<"createClient failed,err:"<<errCode;
        return false;
    }
    m_eventHandler->initialize(rtmClient);
    loginRtmClient();

    return true;
}

void AgoraRtmManager::loginRtmClient()
{
    uint64_t requestId = 0;
    QString rtmAppID = settings->value("rtm_appID").toString();
    std::string appid = rtmAppID.toStdString();
    rtmClient->login(APPID,requestId);
}

void AgoraRtmManager::logoutRtmClient()
{
    uint64_t requestId = 0;
    rtmClient->logout(requestId);
}

void AgoraRtmManager::subscribeChannel()
{
    uint64_t requestId = 0;
    SubscribeOptions options;
    QString channel = settings->value("rtm_Channel").toString();
    rtmClient->subscribe(channel.toStdString().c_str(), options, requestId);
}

void AgoraRtmManager::unsubscribeChannel()
{
    uint64_t requestId = 0;
    QString channel = settings->value("rtm_Channel").toString();
    rtmClient->unsubscribe(channel.toStdString().c_str(),requestId);
}

void AgoraRtmManager::publishMessage(const QString &channelName, const QString &message)
{
    QLOG_DEBUG()<<"publishMessage :"<<message;
    Q_UNUSED(channelName)



    publishTextLocalClient(message);

}

void AgoraRtmManager::publishTextCommon(const QString &text)
{
    QString rtmUserID = settings->value("rtm_UserID").toString();
    QString message = text + "|" + rtmUserID;
    qDebug()<<"转发给serverGroup:"<<message;
    //需要转发 直接发给serverGroup


    QByteArray encodeMessage = message.toUtf8().toBase64();
    QString sendmsg = QString::fromUtf8(encodeMessage);
    //qDebug()<<"base64 text:"<<sendmsg;

    PublishOptions options;
    options.messageType = RTM_MESSAGE_TYPE_STRING;
    options.channelType = RTM_CHANNEL_TYPE_MESSAGE;
    uint64_t requestId = 0;
    rtmClient->publish("serverGroup", sendmsg.toStdString().c_str(), sendmsg.size(), options, requestId);
}

void AgoraRtmManager::publishTextLocalClient(const QString &text)
{
    //QLOG_DEBUG()<<"发给本地列车，内容:"<<text;
   //不需要转发 只发本地 childChannel childChannel2 childChannel3

    QByteArray encodeMessage = text.toUtf8().toBase64();
    QString sendmsg = QString::fromUtf8(encodeMessage);
    //qDebug()<<"base64 text:"<<sendmsg;
    //QString childChannel = settings->value("rtm_childChannel").toString();//管理的列车端
    //QString childChannel2 = settings->value("rtm_childChannel2").toString();//管理的列车端
    //QString childChannel3 = settings->value("rtm_childChannel3").toString();//管理的列车端
    PublishOptions options;
    options.messageType = RTM_MESSAGE_TYPE_STRING;
    options.channelType = RTM_CHANNEL_TYPE_MESSAGE;
    uint64_t requestId = 0;

    rtmClient->publish("RtmClient", sendmsg.toStdString().c_str(), sendmsg.size(), options, requestId);
    //rtmClient->publish(childChannel2.toStdString().c_str(), sendmsg.toStdString().c_str(), sendmsg.size(), options, requestId);
    //rtmClient->publish(childChannel3.toStdString().c_str(), sendmsg.toStdString().c_str(), sendmsg.size(), options, requestId);

}

void AgoraRtmManager::sendStartAudioCommand(const QString& channel)
{

    QString command = "START_CALL";
    QString rtmChannel = settings->value("rtm_childChannel").toString();
    QString rtmUserID = settings->value("rtm_UserID").toString();
    //QString rtcChannel = settings->value("rtc_Channel").toString();
    QString commandMessage = QString("%1|COMMAND|%2|%3").arg(rtmUserID).arg(command).arg(channel);

//    //判断是否需要转发
//    int rtmRangeMax = settings->value("rtm_rangeMax").toInt();
//    int rtmRangeMin = settings->value("rtm_rangeMin").toInt();

//    // 提取第 4 位和第 5 位（索引从 0 开始）
//    QString extractedString = channel.mid(3, 2);  //S0101_1 取出01列车
//    qDebug()<<"range min:"<<rtmRangeMin<<",range max:"<<rtmRangeMax<<",target id:"<<extractedString;

//    bool ok;
//    int value = extractedString.toInt(&ok);
//    if (!ok) {
//            qDebug() << "字符串转换为整数失败！";

//        }
//    if(value >= rtmRangeMin && value <= rtmRangeMax){
//        //在本机管控范围内 不需要转发
//        publishMessage(rtmChannel,commandMessage,false);
//    }else{
//        publishMessage(rtmChannel,commandMessage,true);
//    }

     publishMessage(rtmChannel,commandMessage);
}

void AgoraRtmManager::sendEndAudioCommand(const QString& channel)
{
    QString command = "END_CALL";
    QString rtmChannel = settings->value("rtm_childChannel").toString();
    QString rtmUserID = settings->value("rtm_UserID").toString();
    //QString rtcChannel = settings->value("rtc_Channel").toString();
    QString commandMessage = QString("%1|COMMAND|%2|%3").arg(rtmUserID).arg(command).arg(channel);
//    //判断是否需要转发
//    int rtmRangeMax = settings->value("rtm_rangeMax").toInt();
//    int rtmRangeMin = settings->value("rtm_rangeMin").toInt();

//    // 提取第 4 位和第 5 位（索引从 0 开始）
//    QString extractedString = channel.mid(3, 2);  //S0101_1 取出01列车
//    qDebug()<<"range min:"<<rtmRangeMin<<",range max:"<<rtmRangeMax<<",target id:"<<extractedString;

//    bool ok;
//    int value = extractedString.toInt(&ok);
//    if (!ok) {
//            qDebug() << "字符串转换为整数失败！";

//        }
//    if(value >= rtmRangeMin && value <= rtmRangeMax){
//        //在本机管控范围内 不需要转发
//        publishMessage(rtmChannel,commandMessage,false);
//    }else{
//        publishMessage(rtmChannel,commandMessage,true);
//    }
    publishMessage(rtmChannel,commandMessage);
}

void AgoraRtmManager::sendAcceptAudioCommand(const QString& channel)
{
    QString command = "ACCPET_CALL";
    QString rtmChannel = settings->value("rtm_childChannel").toString();
    QString rtmUserID = settings->value("rtm_UserID").toString();
    //QString rtcChannel = settings->value("rtc_Channel").toString();
    QString commandMessage = QString("%1|COMMAND|%2|%3").arg(rtmUserID).arg(command).arg(channel);
//    //判断是否需要转发
//    int rtmRangeMax = settings->value("rtm_rangeMax").toInt();
//    int rtmRangeMin = settings->value("rtm_rangeMin").toInt();

//    // 提取第 4 位和第 5 位（索引从 0 开始）
//    QString extractedString = channel.mid(3, 2);  //S0101_1 取出01列车
//    qDebug()<<"range min:"<<rtmRangeMin<<",range max:"<<rtmRangeMax<<",target id:"<<extractedString;

//    bool ok;
//    int value = extractedString.toInt(&ok);
//    if (!ok) {
//            qDebug() << "字符串转换为整数失败！";

//        }
//    if(value >= rtmRangeMin && value <= rtmRangeMax){
//        //在本机管控范围内 不需要转发
//        publishMessage(rtmChannel,commandMessage,false);
//    }else{
//        publishMessage(rtmChannel,commandMessage,true);
//    }
    publishMessage(rtmChannel,commandMessage);

}

void AgoraRtmManager::sendRejectAudioCommand(const QString& channel)
{
    QString command = "REJECT_CALL";
    QString rtmChannel = settings->value("rtm_childChannel").toString();
    QString rtmUserID = settings->value("rtm_UserID").toString();
    //QString rtcChannel = settings->value("rtc_Channel").toString();
    QString commandMessage = QString("%1|COMMAND|%2|%3").arg(rtmUserID).arg(command).arg(channel);
//    //判断是否需要转发
//    int rtmRangeMax = settings->value("rtm_rangeMax").toInt();
//    int rtmRangeMin = settings->value("rtm_rangeMin").toInt();

//    // 提取第 4 位和第 5 位（索引从 0 开始）
//    QString extractedString = channel.mid(3, 2);  //S0101_1 取出01列车
//    qDebug()<<"range min:"<<rtmRangeMin<<",range max:"<<rtmRangeMax<<",target id:"<<extractedString;

//    bool ok;
//    int value = extractedString.toInt(&ok);
//    if (!ok) {
//            qDebug() << "字符串转换为整数失败！";

//        }
//    if(value >= rtmRangeMin && value <= rtmRangeMax){
//        //在本机管控范围内 不需要转发
//        publishMessage(rtmChannel,commandMessage,false);
//    }else{
//        publishMessage(rtmChannel,commandMessage,true);
//    }

    publishMessage(rtmChannel,commandMessage);

}

void AgoraRtmManager::sendBusyAudioCommand(const QString& channel)
{
    QString command = "BUSY_CALL";
    QString rtmChannel = settings->value("rtm_childChannel").toString();
    QString rtmUserID = settings->value("rtm_UserID").toString();
    //QString rtcChannel = settings->value("rtc_Channel").toString();
    QString commandMessage = QString("%1|COMMAND|%2|%3").arg(rtmUserID).arg(command).arg(channel);

    publishMessage(rtmChannel,commandMessage);

}

void AgoraRtmManager::sendDetect()
{
    QString rtmUserID = settings->value("rtm_UserID").toString();
    QString commandMessage = QString("DETECT|%1").arg(rtmUserID);
    QString rtmChannel = settings->value("rtm_childChannel").toString();
    publishMessage(rtmChannel,commandMessage);
}

void AgoraRtmManager::sendOnlineRet(const QString &client)
{
    //QString rtmUserID = settings->value("rtm_UserID").toString();
    QString commandMessage = QString("ONLINERET|%1").arg(client);
    QString rtmChannel = settings->value("rtm_childChannel").toString();
    publishMessage(rtmChannel,commandMessage);
}

void AgoraRtmManager::sendAutoText(const QString &client)
{
    //QString rtmUserID = settings->value("rtm_UserID").toString();
    QString commandMessage = QString("AUTOTEXT|%1").arg(client);
    QString rtmChannel = settings->value("rtm_childChannel").toString();
    publishMessage(rtmChannel,commandMessage);
}

void AgoraRtmManager::joinTopic(const QString &topicName)
{
    Q_UNUSED(topicName)
}

void AgoraRtmManager::OndeliverServerGroup(const QString &message)
{
    QLOG_DEBUG()<<"OndeliverServerGroup message:"<<message;
    PublishOptions options;
    options.messageType = RTM_MESSAGE_TYPE_STRING;
    options.channelType = RTM_CHANNEL_TYPE_MESSAGE;
    uint64_t requestId = 0;
    rtmClient->publish("serverGroup", message.toStdString().c_str(), message.size(), options, requestId);
}



void RtmEventHandler::onJoinResult(const uint64_t requestId, const char *channelName, const char *userId, RTM_ERROR_CODE errorCode)
{
    qDebug()<<"onJoinResult requestID:"<<requestId<<",channelName:"<<channelName<<",userID:"<<userId;
}

void RtmEventHandler::onLeaveResult(const uint64_t requestId, const char *channelName, const char *userId, RTM_ERROR_CODE errorCode)
{
    Q_UNUSED(errorCode)
    qDebug()<<"onLeaveResult requestID:"<<requestId<<",channelName:"<<channelName<<",userID:"<<userId;
}

void RtmEventHandler::onLoginResult(const uint64_t requestId, RTM_ERROR_CODE errorCode)
{
    Q_UNUSED(requestId)
    if(errorCode != RTM_ERROR_OK){
         qDebug()<<"onLoginResult: login rtm failed,errcode:"<<errorCode;
         qDebug()<<"err info:"<<getErrorReason(errorCode);
     }else{
        qDebug()<<"onLoginResult: login rtm succeed";

    }
}

void RtmEventHandler::onLogoutResult(const uint64_t requestId, RTM_ERROR_CODE errorCode)
{
    Q_UNUSED(requestId)
    if(errorCode != RTM_ERROR_OK){
        qDebug()<<"onLogoutResult: logout rtm failed,err"<<errorCode;
        qDebug()<<"err info:"<<getErrorReason(errorCode);
    }else{
        qDebug()<<"onLoginResult: logout rtm succeed";

    }
}
#include <QTimer>
#include <QCoreApplication>
void RtmEventHandler::onSubscribeResult(const uint64_t requestId, const char *channelName, RTM_ERROR_CODE errorCode)
{
    if(errorCode != RTM_ERROR_OK){
         qDebug()<<"onSubscribeResult failed,err:"<<errorCode;
         qDebug()<<"onSubscribeResult err info:"<<getErrorReason(errorCode);
    }else{
         qDebug()<<"onSubscribeResult succeed:"<<requestId<<",channelName:"<<channelName;
         //加入已订阅频道列表 避免重复订阅
         subscribedChannels.insert(channelName);
         qDebug()<<"subscribed channels count:"<<subscribedChannels.size();

      }

}

void RtmEventHandler::onPublishResult(const uint64_t requestId, RTM_ERROR_CODE errorCode)
{
    Q_UNUSED(requestId)
    if(errorCode != RTM_ERROR_OK){
        qDebug()<<"onPublishResult failed,err:"<<errorCode;
    }else{
        qDebug()<<"onPublishResult succedd.";
    }

}

void RtmEventHandler::onJoinTopicResult(const uint64_t requestId, const char *channelName, const char *userId, const char *topic, const char *meta, RTM_ERROR_CODE errorCode)
{
    Q_UNUSED(requestId)
    if(errorCode != RTM_ERROR_OK){
        qDebug()<<"onJoinTopicResult failed,err:"<<errorCode;
    }else{
        qDebug()<<"onJoinTopicResult:requestID:"<<requestId<<",channelName:"<<channelName<<"topic:"<<topic<<"userId:"<<userId<<"meta:"<<meta<<",errcode:"<<errorCode;
    }
}

void RtmEventHandler::onLeaveTopicResult(const uint64_t requestId, const char *channelName, const char *userId, const char *topic, const char *meta, RTM_ERROR_CODE errorCode)
{
    Q_UNUSED(requestId)
    if(errorCode != RTM_ERROR_OK){
        qDebug()<<"onLeaveTopicResult failed,err:"<<errorCode;
    }else{
        qDebug()<<"onLeaveTopicResult succeed :requestID:"<<requestId<<",channelName:"<<channelName<<"topic:"<<topic<<"userId:"<<userId<<"meta:"<<meta<<",errcode:"<<errorCode;
    }
}

void RtmEventHandler::onSubscribeTopicResult(const uint64_t requestId, const char *channelName, const char *userId, const char *topic, UserList succeedUsers, UserList failedUsers, RTM_ERROR_CODE errorCode)
{
    Q_UNUSED(requestId)
    Q_UNUSED(failedUsers)
    if(errorCode != RTM_ERROR_OK){
        qDebug()<<"onSubscribeTopicResult failed,err:"<<errorCode;
    }else{
        qDebug()<<"onSubscribeTopicResult succeed:requestID:"<<requestId<<",channelName:"<<channelName<<"topic:"<<topic<<"userId:"<<userId<<"succeedUsers count:"<<succeedUsers.userCount;
    }
}

void RtmEventHandler::onUnsubscribeTopicResult(const uint64_t requestId, const char *channelName, const char *topic, RTM_ERROR_CODE errorCode)
{
    Q_UNUSED(requestId)
    if(errorCode != RTM_ERROR_OK){
        qDebug()<<"onUnsubscribeResult failed,err:"<<errorCode;
    }else{

        qDebug()<<"onUnsubscribeTopicResult succeed:requestID:"<<requestId<<",channelName:"<<channelName<<",topic:"<<topic;
    }
}

void RtmEventHandler::onUnsubscribeResult(const uint64_t requestId, const char *channelName, RTM_ERROR_CODE errorCode)
{
    Q_UNUSED(requestId)
    if(errorCode != RTM_ERROR_OK){
        qDebug()<<"onUnsubscribeResult failed,err:"<<errorCode;
    }else{

        qDebug()<<"onSubscribeTopicResult succeed:requestID:"<<requestId<<",channelName:"<<channelName;
    }
}

void RtmEventHandler::onConnectionStateChanged(const char *channelName, RTM_CONNECTION_STATE state, RTM_CONNECTION_CHANGE_REASON reason)
{
    QString currState;

    if(state == RTM_CONNECTION_STATE_DISCONNECTED){
        currState = "DISCONNECTED";

    }else if(state == RTM_CONNECTION_STATE_CONNECTING){
        currState = "CONNECTING";

    }else if(state == RTM_CONNECTION_STATE_CONNECTED){

        //此处改进
        //程序启动第一次连接后 订阅频道，后续因为网络波动导致的断开，不重新订阅，避免重复订阅
        currState = "CONNECTED";

        //subscribeChannels();

    }else if(state == RTM_CONNECTION_STATE_RECONNECTING){
        currState = "RECONNECTING";

    }else {
        currState = "RECONNECT FAILED";

    }
    CommandProcessor::getinstance().getConnectState(currState);//连接建立后自动订阅
    qDebug()<<"onConnectionStateChanged,state:"<<currState;
}

void RtmEventHandler::onGetUserChannelsResult(const uint64_t requestId, const ChannelInfo *channels, const size_t count, RTM_ERROR_CODE errorCode)
{

}

void RtmEventHandler::onGetSubscribedUserListResult(const uint64_t requestId, const char *channelName, const char *topic, UserList users, RTM_ERROR_CODE errorCode)
{

}

void RtmEventHandler::onGetOnlineUsersResult(const uint64_t requestId, const UserState *userStateList, const size_t count, const char *nextPage, RTM_ERROR_CODE errorCode)
{
    Q_UNUSED(requestId)
    if(errorCode != RTM_ERROR_OK){
        qDebug()<<"onGetOnlineUsersResult failed,err:"<<errorCode;
    }else{
        qDebug()<<"onGetOnlineUsersResult succeed :requestID:"<<requestId;
    }
}

void RtmEventHandler::onMessageEvent(const IRtmEventHandler::MessageEvent &event)
{
    //自己发出去的消息 自己再收到 直接忽视
    //qDebug()<<"message publisher:"<<event.publisher<<",local id :"<<localId;
    if(event.publisher == localId){
        //qDebug()<<"re recv data.ignore...";
        return;
    }
    QString message = QString::fromLocal8Bit(event.message);
    QByteArray recvData = QByteArray::fromBase64(message.toUtf8());
    QString decodeMsg = QString::fromUtf8(recvData);
    //消息分为两种 1是管控范围的客户端发来的消息 来源于childChannel 2是其他主控处理不了 需要转发的消息 来源于serverGroup

    //qDebug()<<"channel name:"<<event.channelName<<",from publisher:"<<event.publisher<<",topic:"<<event.channelTopic<<"messageLength:"<<decodeMsg.length()<<",message info:"<<decodeMsg;



    //QLOG_DEBUG()<<"onMessageEvent-decode msg:"<<decodeMsg;
    QStringList parts = decodeMsg.split('|');


    //serverGroup需要转发的消息 本机不需要处理 直接转发给下属频道
    PublishOptions options;
    options.messageType = RTM_MESSAGE_TYPE_STRING;
    options.channelType = RTM_CHANNEL_TYPE_MESSAGE;
    uint64_t requestId = 0;
//    if(strcmp(event.channelName,"serverGroup") == 0){
//        //通过主控频道转发来的消息
//        //1是来自客户端的消息 其他服务端处理不了 转发过来的   只有呼叫命令 包含COMMAND
//        //2是其他服务端需要发送给不在管控范围的客户端  转发过来的
//        //qDebug()<<"主控频道消息";
//        if(decodeMsg.contains("COMMAND")){
//            //####语音通话指令
//            //QLOG_DEBUG()<<"通话指令";
//            if(parts[0].size()<=3){
//                QLOG_DEBUG()<<"指令来源是主控端:"<<parts[0]<<",直接转发给本机管控的列车端";
//                //1 主控呼叫列车端 不在管控范围内 需要本机转发 本机只转发不处理
//                //  001  002  003发出的消息 主控呼叫列车 本机不处理直接转发给管控的列车端
//                m_client->publish(this->childChannel.toStdString().c_str(), message.toStdString().c_str(), message.size(), options, requestId);
//                m_client->publish(this->childChannel2.toStdString().c_str(), message.toStdString().c_str(), message.size(), options, requestId);
//                m_client->publish(this->childChannel3.toStdString().c_str(), message.toStdString().c_str(), message.size(), options, requestId);
//            }else{
//                QLOG_DEBUG()<<"指令来源是列车端:"<<parts[0]<<",在本机进行处理或转发";
//                //2 列车呼叫主控，其他主控不是目的地，转发到本机,本机只处理 不转发
//                //如果是列车呼叫主控，通过其他主控转发来的，本机直接处理请求，不是本机就忽视
//                CommandProcessor::getinstance().processDeliverMessage(decodeMsg);//处理 或者忽视  这是收到的其他主控转发来的消息，本机不转发
//            }
//        }else{

//            //####界面UI同步显示指令
//            if(decodeMsg.contains("DISPLAY")){
//                //本机显示 同时发给管控的列车显示
//                //如果消息是本机发出的 忽视
//               CommandProcessor::getinstance().proccesUIdisplay(decodeMsg);
//            }
//            /*else if(decodeMsg.contains("NORESPONSE")){
//                //本机下发了语音播报 列车端的超时报警回复 由其他主控转接来的
//                //只在本机处理
//                QLOG_DEBUG()<<"语音播报响应信息:"<<decodeMsg<<",转发到本机处理";
//                CommandProcessor::getinstance().proccesResponse(decodeMsg);
//            }*/else{
//                //普通文本 语音播报消息 本机不响应 直接转发
//                m_client->publish(this->childChannel.toStdString().c_str(), message.toStdString().c_str(), message.size(), options, requestId);
//                m_client->publish(this->childChannel2.toStdString().c_str(), message.toStdString().c_str(), message.size(), options, requestId);
//                m_client->publish(this->childChannel3.toStdString().c_str(), message.toStdString().c_str(), message.size(), options, requestId);
//            }

//        }

//    }else{
//        //如果是来自管控客户端的消息
//        QLOG_DEBUG()<<"来自本机管控的列车端消息,本机处理";
//        CommandProcessor::getinstance().processMessage(message);
//        //在本机处理 超出管控范围 转发给serverGroup

//    }


        CommandProcessor::getinstance().processMessage(message);
}




void RtmEventHandler::subscribeNextChannel()
{
    qDebug()<<"subscribe channel current indexS:"<<currentChannelIndex;
    if(currentChannelIndex >= channelNames.size()){
        qDebug()<<"subscribe complete";
        return;
    }

    const std::string& channelName = channelNames[currentChannelIndex];
    uint64_t requestId;

    SubscribeOptions options;

    m_client->subscribe(channelName.c_str(), options, requestId);
    currentChannelIndex++;

}

void RtmEventHandler::subscribeServerChannel()
{
    uint64_t requestId = 0;
    SubscribeOptions options;
    m_client->subscribe("RtmClient", options, requestId);
}

void RtmEventHandler::subscribeChildChannel()
{
    uint64_t requestId = 0;
    SubscribeOptions options;
    m_client->subscribe(this->childChannel.toStdString().c_str(), options, requestId);
}

void RtmEventHandler::subscribeChildChannel2()
{
    uint64_t requestId = 0;
    SubscribeOptions options;
    m_client->subscribe(this->childChannel2.toStdString().c_str(), options, requestId);
}

void RtmEventHandler::subscribeChildChannel3()
{
    uint64_t requestId = 0;
    SubscribeOptions options;
    m_client->subscribe(this->childChannel3.toStdString().c_str(), options, requestId);
}

void RtmEventHandler::subscribeChannels()
{

    std::set<std::string> channelsToSubscribe = {this->childChannel.toStdString(), this->childChannel2.toStdString(), this->childChannel3.toStdString()};
     for (const auto& channel : channelsToSubscribe) {
         //逐个查看订阅
         if (subscribedChannels.find(channel) == subscribedChannels.end()) {
              // 如果频道还没有被订阅
             qDebug()<<"连接成功，未订阅频道:"<<channel.c_str();
             uint64_t requestId = 0;
             SubscribeOptions options;
             m_client->subscribe(channel.c_str(), options, requestId);
         }
     }
}

