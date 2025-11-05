#ifndef SPEECHDIALOG_H
#define SPEECHDIALOG_H

#include <QDialog>
#include <QCheckBox>
namespace Ui {
class SpeechDialog;
}

class SpeechDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SpeechDialog(QWidget *parent = nullptr);
    ~SpeechDialog();
protected:
    virtual void  paintEvent(QPaintEvent *event)override;
private:
    Ui::SpeechDialog *ui;
    QList<QCheckBox*> checkBoxes;
    QStringList resopnseList;
public slots:

    void onOk();
    void onBusy();
    void responseText(const QString& clientId);

signals:

    void sendText(const QString &text);

private slots:

    void on_btnSend_clicked();

    void on_btnSelectAll_clicked();
};

#endif // SPEECHDIALOG_H
