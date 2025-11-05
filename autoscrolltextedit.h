#ifndef AUTOSCROLLTEXTEDIT_H
#define AUTOSCROLLTEXTEDIT_H

#include <QApplication>
#include <QTextEdit>
#include <QTimer>
#include <QScrollBar>
#include <QFile>
#include <QTextOption>
#include <QTextStream>
#include <QDebug>
class AutoScrollTextEdit: public QTextEdit{
    Q_OBJECT
public:
    AutoScrollTextEdit(QWidget* parent = nullptr):QTextEdit(parent){
        setReadOnly(true);
        setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
        setWordWrapMode(QTextOption::WordWrap);
        setAlignment(Qt::AlignLeft);
        setStyleSheet("background:transparent;color:#F0F8FF");
        QFont font = this->font();
        font.setPointSize(19);
        font.setLetterSpacing(QFont::AbsoluteSpacing,5);
        font.setFamily("楷体");
        setFont(font);

        //行间距
        // QTextCursor cursor = this->textCursor();
        // cursor.movePosition(QTextCursor::Start);
        // while(!cursor.atEnd()){
        //     QTextBlockFormat blockFormat;
        //     blockFormat.setLineHeight(20,QTextBlockFormat::LineHeightAtLeast);
        //     cursor.setBlockCharFormat(blockFormat);
        //     cursor.movePosition(QtextCursor::Down);


        // }



    }
    void setTextContent(const QStringList& lines){
        for(const QString& line:lines){
            append(line);
        }
    }
    void loadTextFromFile(const QString& name){
//        QFile file(name);
//        if(file.open(QIODevice::ReadOnly)){
//            QTextStream in(&file);
//            while(!in.atEnd()){
//                QString line = in.readLine();
//                append(line);
//            }
//            file.close();
//        }
//        else{
//            append("cant open file");
//        }
        QFile file(name);
        if(file.open(QIODevice::ReadOnly | QIODevice::Text)){
            QTextStream in(&file);
            in.setCodec("UTF-8");
            QString text = in.readAll();
            qDebug()<<"text size::"<<text.size();
            setPlainText(text);
        }
    }
public slots:
    void scrollContent(){
        QScrollBar* scrollBar = verticalScrollBar();
        scrollBar->hide();
        int maxValue = scrollBar->maximum();
        int currentValue = scrollBar->value();

        if(currentValue == maxValue){
            scrollBar->setValue(scrollBar->minimum());

        }else{
            scrollBar->setValue(currentValue + 1);
        }
    }
};

#endif // AUTOSCROLLTEXTEDIT_H
