#ifndef SETTEXTDIALOG_H
#define SETTEXTDIALOG_H

#include <QDialog>

namespace Ui {
class setTextDialog;
}

class setTextDialog : public QDialog
{
    Q_OBJECT

public:
    explicit setTextDialog(QWidget *parent = nullptr);
    ~setTextDialog();
    void setText(const QString& text);
    QString getText()const;

//private slots:
//    void on_pushButton_clicked();

//    void on_pushButton_2_clicked();

private:
    Ui::setTextDialog *ui;
};

#endif // SETTEXTDIALOG_H
