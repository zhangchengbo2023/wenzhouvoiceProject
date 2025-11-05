#ifndef CLICKABLELABEL_H
#define CLICKABLELABEL_H

#include <QObject>
#include <QLabel>
#include <QMenu>
#include <QMouseEvent>
#include <QDialog>
#include <QTextEdit>
#include <QPushButton>
#include <QTimer>
#include <QDebug>
#include <commandprocessor.h>
class ClickableLabel : public QLabel
{
    Q_OBJECT
public:
    explicit ClickableLabel(QWidget* parent=nullptr):QLabel(parent){
        connect(&timer,&QTimer::timeout,this,&ClickableLabel::updateTextPosition);
        timer.setInterval(50);
          //QTimer::singleShot(100,this,&ClickableLabel::displayCurrentText);
          connect(&CommandProcessor::getinstance(),&CommandProcessor::displayContext,this,&ClickableLabel::updateText,Qt::QueuedConnection);

    }
protected:
    void mousePressEvent(QMouseEvent *ev) override;
    void paintEvent(QPaintEvent* event)override;
    void setScrollingText(const QString& text);//0 自己发出  1 转发别的主控
    void setScrollingTextBySelf(const QString& text);//自己发布消息
    void setScrollingTextByOther(const QString& text);//显示别人发的消息
signals:
    void sendDisplayText(const QString& text);
private slots:
    void updateTextPosition();
    void displayCurrentText();
    void updateText(const QString& labelID,const QString& text);
public slots:
    void emitData(){
        if(this->text().isEmpty()){
            return;
        }
        QString sendText = this->objectName()+"|DISPLAY|"+this->text();
        emit sendDisplayText(sendText);//需要转发给其他主控
    }
private:
    void showContextMenu(const QPoint&pos);
    void showEditDialog();
    QTimer timer;
    QTimer displayTimer;
    QString fullText;
    int textX;//文本重绘起始位置
    int textWidth;//文本宽度
};

#endif // CLICKABLELABEL_H
