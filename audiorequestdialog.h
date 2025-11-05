#ifndef AUDIOREQUESTDIALOG_H
#define AUDIOREQUESTDIALOG_H

#include <QDialog>
#include <QPushButton>
#include <QLabel>
#include <QPalette>
#include <QStyleFactory>
namespace Ui {
class AudioRequestDialog;
}

class AudioRequestDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AudioRequestDialog(QWidget *parent = nullptr);
    ~AudioRequestDialog();
signals:
    void choiceMade(int choice);
private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();
public slots:
    void ongetClintID(const QString& sourceID);

private:
    Ui::AudioRequestDialog *ui;
};

#endif // AUDIOREQUESTDIALOG_H
