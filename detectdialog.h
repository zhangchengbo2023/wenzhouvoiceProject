#ifndef DETECTDIALOG_H
#define DETECTDIALOG_H

#include <QDialog>
#include <QLabel>
namespace Ui {
class DetectDialog;
}

class DetectDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DetectDialog(QWidget *parent = nullptr);
    ~DetectDialog();
public slots:
    void updateLabel(const QString& client);
private slots:
    void on_pushButton_clicked();

private:
    Ui::DetectDialog *ui;
};

#endif // DETECTDIALOG_H
