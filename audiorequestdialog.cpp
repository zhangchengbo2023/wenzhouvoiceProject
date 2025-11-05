#include "audiorequestdialog.h"
#include "ui_audiorequestdialog.h"

AudioRequestDialog::AudioRequestDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AudioRequestDialog)
{
    ui->setupUi(this);
    setWindowTitle("语音通话请求");
}

AudioRequestDialog::~AudioRequestDialog()
{
    delete ui;
}

void AudioRequestDialog::on_pushButton_clicked()
{
    //接听通话
    emit choiceMade(1);
    accept();
}

void AudioRequestDialog::on_pushButton_2_clicked()
{
    //拒绝通话
    emit choiceMade(0);
    reject();
}

void AudioRequestDialog::ongetClintID(const QString &sourceID)
{
    //获取到客户端ID
    QString message = QString("来自%1的通话请求，是否接听？").arg(sourceID);
    ui->label->setText(message);
}
