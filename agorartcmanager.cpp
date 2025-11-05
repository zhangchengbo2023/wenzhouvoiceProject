#include "agorartcmanager.h"
#include <QDir>
#include <QCoreApplication>
#define APPID "f2ab082592a94791a3fcb85181af3d99"
AgoraRtcManager::AgoraRtcManager(QObject *parent) : QObject(parent)
  , m_rtcEventHandler(new RtcEventHandler())
{
    getSettings();
    initialize();
}

void AgoraRtcManager::getSettings()
{
    QString executableDir = QCoreApplication::applicationDirPath();
    QDir dir(executableDir);
    dir.cdUp();
    QString proDir = dir.absolutePath();
    QString path = proDir + "/files/settingsConf.ini";
    settings = new QSettings(path,QSettings::IniFormat);
}

bool AgoraRtcManager::initialize()
{

    //create engine
    rtcEngine = createAgoraRtcEngine();
    if(rtcEngine == nullptr){
        qDebug()<<"create rtc engine failed";
        return false;
    }
    //initialize engine
    //std::string strAppID = "25cebb63ce534c9ba2054ee7b6f2b0c2";
    QString appID = settings->value("rtc_appID").toString();
    qDebug()<<"get rtc_appid:"<<appID;
    RtcEngineContext context;
    context.appId = APPID;
    context.channelProfile = agora::CHANNEL_PROFILE_COMMUNICATION;
    context.eventHandler = m_rtcEventHandler.get();
    int ret = rtcEngine->initialize(context);
    if(ret !=0){
        qDebug()<<"initialize rtc engine failed,errcode:"<<ret;
        return false;
    }

    rtcEngine->enableVideo();

    m_audioDeviceManager = new AAudioDeviceManager(rtcEngine);

    rtcEngine->setVideoEncoderConfiguration(m_videoEncoderConfig);
    return true;
}

void AgoraRtcManager::joinChannel(const QString& channel)
{
    qDebug()<<"rtc  joinChannel==============================================";
    if(rtcEngine != nullptr){
        //QString appID("25cebb63ce534c9ba2054ee7b6f2b0c2");
        //QString appID = settings->value("appID").toString();
        //QString rtcChannel = settings->value("rtcChannel").toString();
        int m_uid = 0;
        rtcEngine->startMediaRenderingTracing();
        ChannelMediaOptions options;
        options.channelProfile = agora::CHANNEL_PROFILE_COMMUNICATION;
        //options.clientRoleType = agora::rtc::CLIENT_ROLE_BROADCASTER;
        options.publishMicrophoneTrack = true;
        options.autoSubscribeAudio = true;

        rtcEngine->joinChannel(APPID, channel.toUtf8().data(), m_uid, options);
        rtcEngineBusy = true;//正在频道中
    }

}

void AgoraRtcManager::leaveChannel()
{
    qDebug()<<"rtc leave channel";
    if(rtcEngine != nullptr){

        rtcEngine->leaveChannel();
        rtcEngineBusy = false;
    }
}

bool AgoraRtcManager::getRtcEngileStatus()
{
    return rtcEngineBusy;
}


AgoraRtcManager::~AgoraRtcManager()
{
    if(rtcEngine){
        rtcEngine->disableAudio();
        rtcEngine->release();
        rtcEngine = nullptr;
    }
}

void RtcEventHandler::onJoinChannelSuccess(const char *channel, uid_t uid, int elapsed)
{
    qDebug()<<"onJoinChannelSuccess channel:"<<channel<<",Uid:"<<uid;
    QString message = QString("JoinChannel Success ,channel name:%1").arg(channel);
    //emit logforUI(message);

}

void RtcEventHandler::onLeaveChannel(const RtcStats &stats)
{
    qDebug()<<"onLeaveChannel";
    QStringList msgList;
    msgList<<"onLeaveChannel,time(s):"<<QString::number(stats.connectTimeMs / 1000)<<",users in channel:"<<QString::number(stats.userCount);
    QString message = msgList.join(" ");
    //emit logforUI(message);
}

void RtcEventHandler::onUserJoined(uid_t uid, int elapsed)
{
    Q_UNUSED(elapsed)
    qDebug()<<"onUserJoined,user id:"<<uid;
    QString message = QString("user joined ,uid:%1").arg(uid);
    //emit logforUI(message);
}

void RtcEventHandler::onUserOffline(uid_t uid, USER_OFFLINE_REASON_TYPE reason)
{
    Q_UNUSED(reason)
    qDebug()<<"onUserOffline,user id:"<<uid;
    QString message = QString("user offline ,uid:%1").arg(uid);
    //emit logforUI(message);
}

void RtcEventHandler::onActiveSpeaker(uid_t uid)
{
    qDebug()<<"onActiveSpeaker,user id:"<<uid;
    QString message = QString("activespeaker ,uid:%1").arg(uid);
    //emit logforUI(message);
}
