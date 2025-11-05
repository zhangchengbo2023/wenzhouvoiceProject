#include "timenotifier.h"
#include <QMap>


timeNotifier::timeNotifier(QObject *parent) : QObject(parent),m_workerThread(new QThread(this)),m_worker(new fileParser)
{

    m_worker->moveToThread(m_workerThread);
    connect(m_workerThread,&QThread::finished,m_worker,&QObject::deleteLater);

    connect(m_worker,&fileParser::timePointReached,this,&timeNotifier::timePointTriggered);
    connect(this,&timeNotifier::updateTimerPoint,m_worker,&fileParser::updateTimePoints);//加载时间数据
    m_workerThread->start();
}

timeNotifier::~timeNotifier()
{
    if(m_workerThread){
        m_workerThread->quit();
        m_workerThread->wait();
    }
}

void timeNotifier::setTimePoints(const QMap<QString, QTime> &timePoints)
{

    emit updateTimerPoint(timePoints);

}

void timeNotifier::start()
{
    QMetaObject::invokeMethod(m_worker,"startChecking",Qt::QueuedConnection);
}

void timeNotifier::stop()
{
    QMetaObject::invokeMethod(m_worker,"stopChecking",Qt::QueuedConnection);
}

void timeNotifier::loadFile()
{
    m_worker->loadData();
    start();
}
