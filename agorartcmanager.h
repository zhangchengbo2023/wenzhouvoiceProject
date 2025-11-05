#ifndef AGORARTCMANAGER_H
#define AGORARTCMANAGER_H

#include <QObject>
#include "IAgoraRtcEngine.h"
#include <QDebug>
#include "commandprocessor.h"
#include <QSettings>
using namespace agora::rtc;
class RtcEventHandler : public agora::rtc::IRtcEngineEventHandler{

public:
    virtual void onJoinChannelSuccess(const char *channel, uid_t uid, int elapsed) override;
    virtual void onLeaveChannel(const RtcStats &stats) override;
    virtual void onUserJoined(uid_t uid, int elapsed) override;
    virtual void onUserOffline(uid_t uid, USER_OFFLINE_REASON_TYPE reason) override;
    virtual void onActiveSpeaker(uid_t uid) override;

};

class AgoraRtcManager : public QObject
{
    Q_OBJECT
public:
    explicit AgoraRtcManager(QObject *parent = nullptr);
    void getSettings();
    bool initialize();

    void joinChannel(const QString& channel);
    void leaveChannel();
    bool getRtcEngileStatus();

    ~AgoraRtcManager();
signals:

private:
    IRtcEngine* rtcEngine;
    agora::util::AutoPtr<agora::media::IMediaEngine> m_mediaEngile;
    VideoEncoderConfiguration m_videoEncoderConfig;
    AAudioDeviceManager* m_audioDeviceManager = nullptr;
    std::unique_ptr<IRtcEngineEventHandler> m_rtcEventHandler;
    bool rtcEngineBusy = false;
    QSettings* settings;
};

#endif // AGORARTCMANAGER_H
