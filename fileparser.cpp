#include "fileparser.h"
#include<QFileDialog>
#include <QDebug>
#include "QsLog/QsLog.h"
fileParser::fileParser(QObject *parent) : QObject(parent)
{
    timer = new QTimer(this);
    m_lastCheckDate = QDate::currentDate();
    connect(timer,&QTimer::timeout,this,&fileParser::checkTimes);
}

fileParser::~fileParser()
{
    stopChecking();
}

bool fileParser::loadData()
{
    //记录加载日期

    loadDateTime = QDateTime::currentDateTime();
    QString filePath = QFileDialog::getOpenFileName(nullptr, "选择发车文件", "", "files (*.xlsx)");
    QXlsx::Document xlsx(filePath);
    if(!xlsx.load()){
        //qDebug()<<"xlsx file not loaded.";
        return false;
    }
    m_TimePoints.clear();
    QMap<QString,QTime> timepoints;
    QMultiMap <QString,QTime> timepoint_MultiMap;
    int row = 2;
    while(true){
        //字母列号转换为数字列
        QString trainNumberCol = "A";
        QString depatureTimeCol = "D";//发车时间
        QString longStationTimeCol = "E";//长大区间
        QXlsx::CellReference trainRef(trainNumberCol + QString::number(row));
        QXlsx::CellReference timeRef(depatureTimeCol + QString::number(row));
        QXlsx::CellReference LongStationtimeRef(longStationTimeCol + QString::number(row));
        auto cellTime = xlsx.cellAt(timeRef);
        auto cellLongStationTime = xlsx.cellAt(LongStationtimeRef);
        auto cellTrain = xlsx.cellAt(trainRef);
        //if(!cellTime || !cellTrain) break;
        if(!cellTrain ){

            //qDebug()<<"invalid row get.break";
            break;
        }
        if(cellTrain->value().toString().size() < 5){
            //qDebug()<<"invalid data get.break";
            break;
        }
        DataSchedule schedule;
        QString currentTrainName = cellTrain->value().toString();//保存当前列车编号

        schedule.trainNumber = cellTrain->value().toString();

        //解析时间
        QVariant timerVar = cellTime->value();
        QVariant longStationTimerVar = cellLongStationTime->value();
        if(timerVar.type() == QVariant::Time){
            schedule.departureTime = timerVar.toTime();
            schedule.longStationTime = longStationTimerVar.toTime();
        }else if(timerVar.type() == QVariant::DateTime){
            schedule.departureTime = timerVar.toDateTime().time();
            schedule.longStationTime = longStationTimerVar.toDateTime().time();
        }else if(timerVar.type() == QVariant::Double){
            double excelTimeValue = timerVar.toDouble();
            double longStationTimeValue = longStationTimerVar.toDouble();
            schedule.departureTime = convertExcelTime(excelTimeValue);
            schedule.longStationTime = convertExcelTime(longStationTimeValue);
        }else{
            QString timeStr = timerVar.toString();
            QString longStationTimeStr = longStationTimerVar.toString();
            //qDebug()<<"timeStr format:"<<timeStr;
            QTime departureTime = QTime::fromString(timeStr,"HH:mm:ss").addSecs(-40);//首发站提前40秒 .addSecs(-40)
            QTime longStationTime = QTime::fromString(longStationTimeStr,"HH:mm:ss").addSecs(120);//长大区间延后2分钟  .addSecs(120)
            QString departure = cellTrain->value().toString() + "_1";//列车号_1  出发时间
            QString longstation = cellTrain->value().toString() + "_2";//列车号_2  长达区间时间

            if(!departureTime.isValid() && !longStationTime.isValid()){
                qDebug()<<"departure time and long station time is valid";
                row++;
                continue;
            }
            if(departureTime.isValid()){
                //timepoints[departure] =departureTime;
                timepoint_MultiMap.insert(departure,departureTime);
                //qDebug()<<"add train time name:"<<departure<<",time:"<<departureTime.toString("HH:mm:ss");
            }
            if(longStationTime.isValid()){
                //timepoints[longstation] = longStationTime;
                timepoint_MultiMap.insert(longstation,longStationTime);
                //qDebug()<<"add train time name:"<<longstation<<",time:"<<longStationTime.toString("HH:mm:ss");
            }
        }


        row++;
    }
//    qDebug()<<"Loaded Excel file, timepoint  map size:"<<timepoints.size();
//    if(timepoints.size() > 0){
//        updateTimePoints(timepoints);
//    }
//    QTime current = QTime::currentTime();
//    timepoint_MultiMap.insert(QString("checkTime"),current);//记录下导入表格的时间
//    QTime val = timepoint_MultiMap.value(QString("checkTime"));
//    qDebug()<<"val time:"<<val.toString("HH:mm:ss");
      if(timepoint_MultiMap.size() > 0){
          updateMultiTimePoints(timepoint_MultiMap);
          QLOG_DEBUG()<<"load file at"<<loadDateTime.date().toString("yyyy-MM-dd");
      }
    //获取
    //QList<QTime> time_List = timepoint_MultiMap.values(QString("S0105_1"));
    //QList<QTime> time_List2 = timepoint_MultiMap.values(QString("S0105_2"));
    //qDebug()<<"S0105_1 size:"<<time_List.size();
    //qDebug()<<"S0105_2 size:"<<time_List2.size();
    return true;
}

QTime fileParser::convertExcelTime(double excelTime)
{
    double timeFraction = excelTime - floor(excelTime);
    double totalSeconds = timeFraction * 24 * 60 * 60;
    int hours = static_cast<int>(totalSeconds / 3600) % 24;
    int minutes = static_cast<int>((totalSeconds - hours * 3600) / 60) % 60;
    int seconds = static_cast<int>(totalSeconds) % 60;

    return QTime(hours, minutes, seconds);
}

bool fileParser::shouldProcess(const QDate &currentDate, const QTime &currentTime, const QTime& minBefore,const QTime &targetTime)
{
    if(currentDate > loadDateTime.date()){

        //每分钟检查一次  大于一分钟差距的时间不处理
        //QTime minbefore = currentTime.addSecs(-60);
        return (currentTime >= targetTime) && (targetTime >= minBefore);

    }else if((currentDate == loadDateTime.date()) && (targetTime >= loadDateTime.time())){
        //first day
        //如果时间小于 导入时间 跳过
       //return currentTime >= targetTime;
       return (currentTime >= targetTime) && (targetTime >= minBefore);
    }else{
        return false;
    }
}

void fileParser::startChecking()
{
    if(m_running) return;

    m_running = true;
//    m_notifiedTimes.clear();
//    m_lastCheckDate = QDate::currentDate();

//    QTimer::singleShot(10000,this,&fileParser::checkTimes);
    timer->start(30*1000);
}

void fileParser::stopChecking()
{
    timer->stop();
    m_running = false;
}

void fileParser::updateTimePoints(const QMap<QString, QTime> &newTimePoints)
{
    m_TimePoints = newTimePoints;
    m_notifiedTimes.clear();
    startChecking();
}

void fileParser::updateMultiTimePoints(QMultiMap<QString, QTime> &new_MultiMap)
{
    timespoint_MultiMap = new_MultiMap;
    //startChecking();
}

void fileParser::checkTimes()
{
    if(!m_running) return;
//    QTime current = QTime::currentTime();

   QDateTime currentDateTime = QDateTime::currentDateTime();
   QDate currentDate = currentDateTime.date();
   QTime currentTime = currentDateTime.time();
   QTime minbefore = currentTime.addSecs(-30);//30秒之前 到现在之间的 时间点
   //唯一的Key
   QSet<QString> keys = timespoint_MultiMap.keys().toSet();
   //当前key的所有时间点
   for(const QString& key : keys){
       //qDebug()<<"current key:"<<key;
       QList<QTime> timePoints = timespoint_MultiMap.values(key);

       for(const QTime& timePoint : timePoints){
            if(shouldProcess(currentDate,currentTime,minbefore,timePoint)){
                qDebug()<<"time point passed for: "<< key <<" at: "<<timePoint.toString("hh:mm:ss");
                //qDebug()<<"time point range begin : "<<minbefore.toString("hh:mm:ss")<<",end :"<<currentTime.toString("hh:mm:ss");
                emit timePointReached(key);
            }
       }
   }

//    if(m_lastCheckDate != QDate::currentDate()){
//        m_notifiedTimes.clear();
//        m_lastCheckDate = QDate::currentDate();
//    }

//    for(auto it = m_TimePoints.begin();it != m_TimePoints.end(); ++it){


//        if(current.hour() == it.value().hour() && current.minute() == it.value().minute()){

//            //小时和分钟一样即可
//            if(!m_notifiedTimes.contains(it.key())){
//                //保证不重复
//                //qDebug()<<"time check worker:已触发定时器:"<<it.key();
//                emit timePointReached(it.key());
//                m_notifiedTimes.insert(it.key());
//            }
//        }


//    }

    //从导入表格的时间开始
//    QTime val = timespoint_MultiMap.value(QString("checkTime"));
//    QTime current = QTime::currentTime();

//    for(auto it = timespoint_MultiMap.begin(); it != timespoint_MultiMap.end();){
//        if(current >= it.value() &&  it.value() >= val){
//            emit timePointReached(it.key());

//            //qDebug()<<"before erase,left size:"<<timespoint_MultiMap.count(QString("S0105_1"));
//            //qDebug()<<"now reach time:"<<it.value();
//            it = timespoint_MultiMap.erase(it);

//            //qDebug()<<"after erase,left size:"<<timespoint_MultiMap.count(QString("S0105_1"));

//        }else{
//            ++it;
//        }
//    }

//    if(m_running){
//        QTimer::singleShot(60000,this,&fileParser::checkTimes);
//    }
}
