#include "speechdialog.h"
#include "ui_speechdialog.h"
#include <QPainter>
#include <QDebug>
#include "commandprocessor.h"
SpeechDialog::SpeechDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SpeechDialog)
{
    ui->setupUi(this);
    resopnseList.clear();
    //setAttribute(Qt::WA_TranslucentBackground); // 使窗口背景透明
    setStyleSheet(R"(
        QDialog {
            /*background-color: white;*/
            border: 1px solid #000000; /* 边框宽度和颜色 */
            padding: 10px; /* 内边距 */
            border-radius: 5px; /* 边框圆角 */
        }
    )");

    ui->label->setText("选择或输入语音播报内容");

// 连接radio button的toggled信号到一个lambda函数
//    connect(ui->radioButton, &QRadioButton::toggled, [&](bool checked) {
//        if (checked && ui->radioButton->isChecked()) {
//            ui->plainTextEdit->clear();
//            ui->plainTextEdit->appendPlainText("灵昆至机场上/下行长达区间驾驶，加强瞭望，保证精神状态良好");
//        }
//    });

//    QObject::connect(ui->radioButton1, &QRadioButton::toggled, [&](bool checked){
//        if (checked && ui->radioButton1->isChecked()) {
//            ui->plainTextEdit->clear();
//            ui->plainTextEdit->appendPlainText("注意设置列车空调、广播、照明，规范站台立岗，确保符合运营规范");
//        }
//    });

    connect(ui->radioButton_1, &QRadioButton::toggled, [&](bool checked) {
        if (checked && ui->radioButton_1->isChecked()) {
            ui->plainTextEdit->clear();
            ui->plainTextEdit->appendPlainText("灵昆至机场上/下行长大区间驾驶，加强瞭望，保证精神状态良好");
        }
    });

    QObject::connect(ui->radioButton_3, &QRadioButton::toggled, [&](bool checked){
        if (checked && ui->radioButton_3->isChecked()) {
            ui->plainTextEdit->clear();
            ui->plainTextEdit->appendPlainText("注意设置列车空调、广播、照明，规范站台立岗，确保符合运营规范");
        }
    });

    QObject::connect(ui->radioButton_4, &QRadioButton::toggled, [&](bool checked){
        if (checked && ui->radioButton_4->isChecked()) {
            ui->plainTextEdit->clear();
            ui->plainTextEdit->appendPlainText("午间驾驶，请加强瞭望，保证精神状态良好。");
        }
    });

    ui->radioButton_1->setChecked(true);

    checkBoxes.append(ui->checkBox_S101);
    checkBoxes.append(ui->checkBox_S102);
    checkBoxes.append(ui->checkBox_S103);
    checkBoxes.append(ui->checkBox_S104);
    checkBoxes.append(ui->checkBox_S105);
    checkBoxes.append(ui->checkBox_S106);
    checkBoxes.append(ui->checkBox_S107);
    checkBoxes.append(ui->checkBox_S108);
    checkBoxes.append(ui->checkBox_S109);
    checkBoxes.append(ui->checkBox_S110);
    checkBoxes.append(ui->checkBox_S111);
    checkBoxes.append(ui->checkBox_S112);
    checkBoxes.append(ui->checkBox_S113);
    checkBoxes.append(ui->checkBox_S114);
    checkBoxes.append(ui->checkBox_S115);
    checkBoxes.append(ui->checkBox_S116);
    checkBoxes.append(ui->checkBox_S117);
    checkBoxes.append(ui->checkBox_S118);


    connect(&CommandProcessor::getinstance(),&CommandProcessor::noresponseContext,this,&SpeechDialog::responseText,Qt::QueuedConnection);
    ui->plainTextEdit_noresponse->setPlainText("未回复客户端:");
}

SpeechDialog::~SpeechDialog()
{
    delete ui;
}

void SpeechDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    QPixmap backgroundPixmap(":/images/background1.png");
    int widgetWidth = width();
    int widgetHeight = height();

    int x = (widgetWidth - backgroundPixmap.width()) / 2;
    int y = (widgetHeight - backgroundPixmap.height()) / 2;
    painter.drawPixmap(x,y,backgroundPixmap);
}

void SpeechDialog::on_btnSend_clicked()
{


    if(ui->plainTextEdit->toPlainText().length()>0){
        QString text = ui->plainTextEdit->toPlainText();
//        QString rtmText;
//        if(text.contains("区间")){
//            rtmText = "1";
//        }else if(text.contains("设置")){
//            rtmText = "2";
//        }else if(text.contains("午间")){
//            rtmText = "3";
//        }else{
//            rtmText = text;
//        }

        for (QCheckBox *checkBox : checkBoxes) {
            if (checkBox->isChecked()) {
                text.append("|");
                //qDebug() << checkBox->text().toStdString().c_str() << "is selected";
                text.append(checkBox->text().toStdString().c_str());
            }
        }
//        qDebug()<<"sending text:"<<text;
        emit sendText(text);

    }
    else
        ui->label->setText("选择或输入语音播报内容");
}

void SpeechDialog::onOk()
{
    ui->label->setText("语音播报内容发送成功");
}

void SpeechDialog::onBusy()
{
    ui->label->setText("系统忙语音播报内容发送失败");
}

void SpeechDialog::responseText(const QString &clientId)
{
    //追加显示未回复的客户端编号
    ui->plainTextEdit_noresponse->appendPlainText(clientId);
}


void SpeechDialog::on_btnSelectAll_clicked()
{

}
