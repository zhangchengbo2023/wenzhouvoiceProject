#ifndef FILEPARSER_H
#define FILEPARSER_H

#include <QObject>
#include <QCoreApplication>
#include <QQueue>
#include <QTime>
#include <QTimer>
#include "QXlsx/header/xlsxdocument.h"
#include <QMap>
#include <QSet>
#include <QDate>
struct DataSchedule{
    QString trainNumber;
    QTime departureTime;
    QTime longStationTime;
};


class fileParser : public QObject
{
    Q_OBJECT
public:
    fileParser(QObject * parent = nullptr);
    ~fileParser();
    bool loadData();
    QTime convertExcelTime(double excelTime);
    bool shouldProcess(const QDate& currentDate,const QTime& currentTime,const QTime& minBefore,const QTime& targetTime);
public slots:
    void startChecking();
    void stopChecking();
    void updateTimePoints(const QMap<QString,QTime> &newTimePoints);
    void updateMultiTimePoints(QMultiMap <QString,QTime> &timespoint_MultiMap);
signals:
    void timePointReached(const QString& timeName);
private:
    QTimer *timer;
    QQueue<DataSchedule> scheduleQueue;
    void checkTimes();

    QMap<QString,QTime> m_TimePoints;
    QMultiMap <QString,QTime> timespoint_MultiMap;
    QSet<QString> m_notifiedTimes;
    QDate m_lastCheckDate;
    bool m_running = false;

    QDateTime loadDateTime;
};

#endif // FILEPARSER_H
