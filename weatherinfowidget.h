#ifndef WEATHERINFOWIDGET_H
#define WEATHERINFOWIDGET_H

#include <QWidget>
#include<QNetworkAccessManager>
#include "ui_weatherinfowidget.h"
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QNetworkReply>
namespace Ui {
class WeatherInfoWidget;
}

class WeatherInfoWidget : public QWidget
{
    Q_OBJECT

public:
    explicit WeatherInfoWidget(QWidget *parent = nullptr)
        :QWidget(parent),ui(new Ui::WeatherInfoWidget){
        ui->setupUi(this);
        manager = new QNetworkAccessManager(this);
        connect(manager,&QNetworkAccessManager::finished,this,&WeatherInfoWidget::onReplyed);

        getWeatherInfo("101210701");//温州城市天气代码 ：101210701


    }
    ~WeatherInfoWidget(){
        if(manager != nullptr){
            delete manager;
        }

        delete ui;
    }
    void getWeatherInfo(const QString& citycode);
    void parseJson(const QByteArray& data);
public slots:
    void onReplyed(QNetworkReply* reply);
private:
    Ui::WeatherInfoWidget *ui;
    QNetworkAccessManager* manager;
};

#endif // WEATHERINFOWIDGET_H
