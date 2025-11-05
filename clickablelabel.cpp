#include "clickablelabel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "settextdialog.h"
#include <QFontMetrics>
#include <QPainter>
void ClickableLabel::mousePressEvent(QMouseEvent *ev)
{
    if(ev->button() == Qt::LeftButton){
        //左键单机Label 弹出对话框编辑内容
        showEditDialog();
    }else if(ev->button() == Qt::RightButton){
        //showContextMenu(ev->globalPos());
        //qDebug()<<"current text:"<<text();
    }
}

void ClickableLabel::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setFont(font());

    int y = (height() + fontMetrics().ascent() - fontMetrics().descent()) / 2;
    painter.drawText(textX,y,fullText);
}

void ClickableLabel::setScrollingText(const QString &text)
{
    if (text.isEmpty()){
        return;
    }
    fullText = text;
    textX = 0;
    setText(fullText);
    //如果已经包含显示信息的源头来自哪里 说明本地只需要显示 并下发给管理列车显示


//    if(sign){
//        //接收别的主控消息
//        QString message = this->objectName()+"|DISPLAY|"+ fullText + "|END" ;
//        emit sendDisplayText(message);//不需要再转发给其他主控
//        qDebug()<<"从其他主控获取的消息，下发给本机和列车显示， 不需要在转发给其他主控:"<<message;
//    }else{
//        QString sendText = this->objectName()+"|DISPLAY|"+fullText;
//        //qDebug()<<"sending text:"<<sendText;
//        emit sendDisplayText(sendText);//转发给其他主控
//        qDebug()<<"本机发出的消息,转发给其他主控";
//    }

//    QString sendText = this->objectName()+"|DISPLAY|"+fullText;
//    emit sendDisplayText(sendText);
    //发出文本给客户端

    //计算文本宽度
    QFontMetrics fm(font());
    textWidth = fm.horizontalAdvance(fullText);

    //如果超出label宽度 启用滚动显示
    if(textWidth>width()){
        timer.start();
    }else{
        timer.stop();
//        setText(fullText);
//        qDebug()<<"setText:"<<fullText;
    }

}

void ClickableLabel::setScrollingTextBySelf(const QString &text)
{
//    if (text.isEmpty()){
//        return;
//    }
    fullText = text;
    textX = 0;
    setText(fullText);
    QString sendText = this->objectName()+"|DISPLAY|"+fullText;
    emit sendDisplayText(sendText);
    //计算文本宽度
    QFontMetrics fm(font());
    textWidth = fm.horizontalAdvance(fullText);

    //如果超出label宽度 启用滚动显示
    if(textWidth>width()){
        timer.start();
    }else{
        timer.stop();

    }
}

void ClickableLabel::setScrollingTextByOther(const QString &text)
{
    if (text.isEmpty()){
        return;
    }
    fullText = text;
    textX = 0;
    setText(fullText);

    //计算文本宽度
    QFontMetrics fm(font());
    textWidth = fm.horizontalAdvance(fullText);

    //如果超出label宽度 启用滚动显示
    if(textWidth>width()){
        timer.start();
    }else{
        timer.stop();

    }
}

void ClickableLabel::updateTextPosition()
{
    textX -= 2;
    if(textX + textWidth < 0){
        //滚动到底 重置
        textX = width();
    }
    update();
}

void ClickableLabel::displayCurrentText()
{
    //setScrollingText(text());
    //qDebug()<<"original text:"<<text();
}

void ClickableLabel::updateText(const QString &labelID, const QString &text)
{
    //qDebug()<<"ClickableLabel::updateText called,labelID:"<<labelID<<",text info:"<<text;
    //qDebug()<<"this label ID:"<<this->objectName();
    if(objectName().contains(labelID)){
        //qDebug()<<"ClickableLabel::updateText called,labelID:"<<labelID<<",text info:"<<text;
        setScrollingTextByOther(text);
    }
}



void ClickableLabel::showContextMenu(const QPoint &pos)
{
//    QMenu menu;
//    QAction* editAction = menu.addAction("修改");
//    connect(editAction,&QAction::trigger,this,&ClickableLabel::showEditDialog);
//    menu.exec(pos);
}

void ClickableLabel::showEditDialog()
{
    setTextDialog dialog;
    qDebug()<<"now label text:"<<text();
    dialog.setText(text());
    if(dialog.exec() == QDialog::Accepted){
        qDebug()<<"set label text:"<<dialog.getText();
        setScrollingTextBySelf(dialog.getText());//自己发布消息
    }
}
