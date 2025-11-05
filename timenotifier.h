#ifndef TIMENOTIFIER_H
#define TIMENOTIFIER_H

#include <QObject>
#include <QThread>
#include "fileparser.h"
class timeNotifier : public QObject
{
    Q_OBJECT
public:
    explicit timeNotifier(QObject *parent = nullptr);
    ~ timeNotifier();
    void setTimePoints(const QMap<QString,QTime> &timePoints);
    void start();
    void stop();
    void loadFile();
signals:
    void timePointTriggered(const QString& timeName);
    void updateTimerPoint(const QMap<QString,QTime>& timePoints);
private:
    QThread *m_workerThread;
    fileParser *m_worker;
signals:

};

#endif // TIMENOTIFIER_H
