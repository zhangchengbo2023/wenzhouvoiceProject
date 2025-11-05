#include "detectdialog.h"
#include "ui_detectdialog.h"
#include "commandprocessor.h"
#include <QsLog/QsLog.h>
DetectDialog::DetectDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DetectDialog)
{
    ui->setupUi(this);
//    QString lab = "S0101_4";
//    updateLabel(lab);
    connect(&CommandProcessor::getinstance(),&CommandProcessor::DetectContext,this,&DetectDialog::updateLabel,Qt::QueuedConnection);
}

DetectDialog::~DetectDialog()
{
    delete ui;
}

void DetectDialog::updateLabel(const QString &client)
{
    QLOG_DEBUG()<<"update label:"<<client;
    QLabel* label = findChild<QLabel*>(client);
    if(label){
        label->setStyleSheet("color:#F0F8FF;border-radius:5px;background-color:green;");
    }
}

void DetectDialog::on_pushButton_clicked()
{
    accept();
}
