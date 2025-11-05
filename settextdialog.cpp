#include "settextdialog.h"
#include "ui_settextdialog.h"

setTextDialog::setTextDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::setTextDialog)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    connect(ui->pushButton,&QPushButton::clicked,this,&QDialog::accept);
    connect(ui->pushButton_2,&QPushButton::clicked,this,&QDialog::reject);
}

setTextDialog::~setTextDialog()
{
    delete ui;
}

void setTextDialog::setText(const QString &text)
{
    ui->textEdit->setText(text);
}

QString setTextDialog::getText() const
{
    return ui->textEdit->toPlainText();
}

//void setTextDialog::on_pushButton_clicked()
//{
//    accept();
//}

//void setTextDialog::on_pushButton_2_clicked()
//{
//    reject();
//}
