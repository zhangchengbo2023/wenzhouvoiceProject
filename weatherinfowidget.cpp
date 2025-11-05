#include "weatherinfowidget.h"
#include <QNetworkReply>
void WeatherInfoWidget::getWeatherInfo(const QString &citycode)
{
    QUrl url("http://t.weather.itboy.net/api/weather/city/"+citycode);
    manager->get(QNetworkRequest(url));
}

void WeatherInfoWidget::parseJson(const QByteArray &data)
{
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if(doc.isNull()){
        qDebug()<<"json parse failed";
        return;
    }
    QJsonObject jsonObj = doc.object();
    if(jsonObj.contains("data") && jsonObj["data"].isObject()){
        QJsonObject jsonDataObj = jsonObj["data"].toObject();
        if(jsonDataObj.contains("wendu") && jsonDataObj["wendu"].isString()){
            QString temprature = jsonDataObj["wendu"].toString();
            qDebug()<<"temprature is:"<<temprature;
            ui->label_temprature->setText(temprature);
        }
        if(jsonDataObj.contains("shidu") && jsonDataObj["shidu"].isString()){
            QString shidu = jsonDataObj["shidu"].toString();
            qDebug()<<"shidu is:"<<shidu;
            ui->label_shidu->setText(shidu);
        }
        if(jsonDataObj.contains("quality") && jsonDataObj["quality"].isString()){
            QString quality = jsonDataObj["quality"].toString();
            qDebug()<<"quality is:"<<quality;
            ui->label_quality->setText(quality);
        }
        if(jsonDataObj.contains("pm25") && jsonDataObj["pm25"].isString()){
            QString pm25 = jsonDataObj["pm25"].toString();
            qDebug()<<"pm25 is:"<<pm25;
            ui->label_pm25->setText(pm25);
        }
        if(jsonDataObj.contains("forecast") && jsonDataObj["forecast"].isArray()){
            QJsonArray itemsArray = jsonDataObj["forecast"].toArray();
            for(int i = 0;i < 1;i++){
                //只取第一天的
                QJsonObject currentData = itemsArray[i].toObject();
                if(currentData.contains("type") && currentData["type"].isString()){
                    QString type = currentData["type"].toString();
                    qDebug()<<"type is:"<<type;
                    ui->label_type->setText(type);
                }
                // if(currentData.contains("fx") && currentData["fx"].isString()){
                //     QString fx = currentData["fx"].toString();
                //     qDebug()<<"fx is:"<<fx;

                // }
                if(currentData.contains("fl") && currentData["fl"].isString()){
                    QString f1 = currentData["fl"].toString();
                    qDebug()<<"fl is:"<<f1;
                    ui->label_fl->setText(f1);

                }
            }
        }
    }
}

void WeatherInfoWidget::onReplyed(QNetworkReply *reply)
{
    qDebug()<<"net work reply success";
    int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    if(reply->error()!=QNetworkReply::NoError||status!=200)
    {
        qDebug()<<reply->errorString().toLatin1().data();
        //QMessageBox::warning(this,"天气","请求数据失败",QMessageBox::Ok);
    }
    else
    {
        QByteArray byteArray = reply->readAll();
        //qDebug()<<"onReplyed read all: "<<byteArray.data();
        parseJson(byteArray);
    }
    reply->deleteLater();


}
