#ifndef COMMANDHANDLER_H
#define COMMANDHANDLER_H

#include <QObject>
#include <functional>
#include <QMap>
#include <QSettings>
#include <QTimer>
//命令格式
//COMMAND|<CommandType>|<Payload>
//COMMAND|START_CALL|voiceChannel123

class CommandProcessor : public QObject{
    Q_OBJECT
public:
    using CommandHandler = std::function<void(const QString& source)>;
    static CommandProcessor& getinstance(){
        static CommandProcessor instance;
        return instance;
    }
    void registerCommand(const QString&command,CommandHandler handler);
    void processDeliverMessage(const QString& message);
    void processMessage(const QString& message);
    void getConnectState(const QString& state);
    void getSettings();

    //本机UI界面显示处理流程
    void proccesUIdisplay(const QString& message);
    //本机处理 语音播报超时回复
    void proccesResponse(const QString& message);
    //自动播报未响应
    void proccesAutoNoResponse(const QString& message);

    //本机处理 通信检测回复
    void proccesDetect(const QString& message);
    //本机处理 列车端语音通话指令
    void processAudioMessage(const QString& message);
    void processOnlineTest(const QString& message);

signals:
    void normalMessageReceived(const QString& message);//普通文字信息
    void RtmConnectionState(const QString& state);
    void displayContext(const QString& labelID,const QString& context);//特定位置显示
    void noresponseContext(const QString& clientID);
    void autoNoresponseContext(const QString& clientID);

    void DetectContext(const QString& clientID);
    void deliverServerGroup(const QString& message);
    void emitOnlineRet(const QString& client);

private:
    CommandProcessor();
    QMap<QString,CommandHandler> commandHandlers;//命令处理函数集
    QSettings* settings;
    QString localChannel;
    QString localId;

};

#endif // COMMANDHANDLER_H
