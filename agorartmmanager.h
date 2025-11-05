#ifndef AGORARTMMANAGER_H
#define AGORARTMMANAGER_H

#include <QObject>
#include "AgoraRtmBase.h"
#include "IAgoraRtmClient.h"
#include "commandprocessor.h"
#include <QSettings>
#include <QDebug>
#include <set>
using namespace  std;
using namespace agora::rtm;



class RtmEventHandler : public IRtmEventHandler{

public:

    //构造时保存rtm指针 用于转发
    RtmEventHandler()
        :m_client(nullptr),currentChannelIndex(0){}
    void initialize(agora::rtm::IRtmClient* client){
       m_client = client;
       //持有rtmclient指针
    }
    void setChildChannel(const QString& channelName,const QString& channel2,const QString& channel3){

        childChannel = channelName;
        childChannel2 = channel2;
        childChannel3 = channel3;
        channelNames.push_back(childChannel.toStdString());
        channelNames.push_back(childChannel2.toStdString());
        channelNames.push_back(childChannel3.toStdString());
        //qDebug()<<"set childchannel name:"<<childChannel;
    }
    void setLocalID(const QString& localID){
        localId = localID;
        qDebug()<<"local ID :"<<localId;
    }
    //void subscribFirst(const uint64_t requestId, const char* channelName);
    void subscribeNextChannel();
    void subscribeServerChannel();
    void subscribeChildChannel();
    void subscribeChildChannel2();
    void subscribeChildChannel3();
    void subscribeChannels();//需要订阅的频道
    virtual void onJoinResult(const uint64_t requestId, const char *channelName, const char *userId, RTM_ERROR_CODE errorCode) override;
    virtual void onLeaveResult(const uint64_t requestId, const char *channelName, const char *userId, RTM_ERROR_CODE errorCode) override;
    virtual void onLoginResult(const uint64_t requestId, RTM_ERROR_CODE errorCode) override;
    virtual void onLogoutResult(const uint64_t requestId, RTM_ERROR_CODE errorCode) override;
    virtual void onSubscribeResult(const uint64_t requestId, const char *channelName, RTM_ERROR_CODE errorCode) override;
    virtual void onPublishResult(const uint64_t requestId, RTM_ERROR_CODE errorCode) override;
    virtual void onJoinTopicResult(const uint64_t requestId, const char *channelName, const char *userId, const char *topic, const char *meta, RTM_ERROR_CODE errorCode) override;
    virtual void onLeaveTopicResult(const uint64_t requestId, const char *channelName, const char *userId, const char *topic, const char *meta, RTM_ERROR_CODE errorCode) override;
    virtual void onSubscribeTopicResult(const uint64_t requestId, const char *channelName, const char *userId, const char *topic, UserList succeedUsers, UserList failedUsers, RTM_ERROR_CODE errorCode) override;
    virtual void onUnsubscribeTopicResult(const uint64_t requestId, const char *channelName, const char *topic, RTM_ERROR_CODE errorCode) override;
    virtual void onUnsubscribeResult(const uint64_t requestId, const char *channelName, RTM_ERROR_CODE errorCode) override;
    virtual void onConnectionStateChanged(const char *channelName, RTM_CONNECTION_STATE state, RTM_CONNECTION_CHANGE_REASON reason) override;
    virtual void onGetUserChannelsResult(const uint64_t requestId, const ChannelInfo *channels, const size_t count, RTM_ERROR_CODE errorCode) override;
    virtual void onGetSubscribedUserListResult(const uint64_t requestId, const char *channelName, const char *topic, UserList users, RTM_ERROR_CODE errorCode) override;
    virtual void onGetOnlineUsersResult(const uint64_t requestId, const UserState *userStateList, const size_t count, const char *nextPage, RTM_ERROR_CODE errorCode) override;
    virtual void onMessageEvent(const MessageEvent &event) override;


    agora::rtm::IRtmClient* m_client;//保存rtmclient
    QString childChannel;//子频道 各自服务端的分频道
    QString childChannel2;
    QString childChannel3;
    size_t currentChannelIndex;
    QString localId;
    std::vector<std::string> channelNames;
    std::set<std::string> subscribedChannels;  // 记录已订阅的频道
};

class AgoraRtmManager : public QObject
{
    Q_OBJECT
public:
    explicit AgoraRtmManager(QObject *parent = nullptr);
    ~AgoraRtmManager();
    void getSettings();//获取本地配置
    bool initialize();
    void loginRtmClient();
    void logoutRtmClient();
    void subscribeChannel();
    void unsubscribeChannel();
    void publishMessage(const QString& channelName,const QString& message);//deliver 是否需要转发 0不需要  1需要
    void publishTextCommon(const QString& text);//需要其他主控转发
    void publishTextLocalClient(const QString& text);//本机管控的终端 不需要转发
    void sendStartAudioCommand(const QString& channel);
    void sendEndAudioCommand(const QString& channel);
    void sendAcceptAudioCommand(const QString& channel);
    void sendRejectAudioCommand(const QString& channel);
    void sendBusyAudioCommand(const QString& channel);
    void sendDetect();
    void sendOnlineRet(const QString& client);
    void sendAutoText(const QString& client);
    void joinTopic(const QString& topicName);
    std::unique_ptr<RtmEventHandler> m_eventHandler;
signals:
    void logforUI(const QString& message);
public slots:
    void OndeliverServerGroup(const QString& message);
private:
    IRtmClient* rtmClient;
    //std::unique_ptr<RtmEventHandler> m_eventHandler;
    QSettings* settings;
};

#endif // AGORARTMMANAGER_H
