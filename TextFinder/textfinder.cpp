#include "textfinder.h"
#include "./ui_textfinder.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

TextFinder::TextFinder(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TextFinder)
{
    ui->setupUi(this);
    LoadTextFile();
}

TextFinder::~TextFinder()
{
    delete ui;
}


void TextFinder::on_findButton_clicked()
{
    QString searchString=ui->lineEdit->text();


    bool bFound = ui->textEdit->find(searchString);// ui->textEdit->find(searchString, QTextDocument::FindWholeWords);

    if (bFound)
    {
        qDebug() << "找到了 '" << searchString << "'";

            //  【关键修复】将焦点设置回 textEdit，这样你才能看到光标
            ui->textEdit->setFocus();

        // 确保找到的文本在视图中是可见的
        // 获取 textEdit 的光标
       // QTextCursor cursor = ui->textEdit->textCursor();
        // 滚动视图，使光标所在的矩形区域可见
       // ui->textEdit->ensureCursorVisible();

    }
    else
    {
        qDebug() << "未找到 '" << searchString << "'";
        // 可以给用户一个提示
        // QMessageBox::information(this, "Not Found", "The text was not found.");
    }
}

void TextFinder::LoadTextFile()
{
    QFile  inputFile(":/input.txt");
    inputFile.open(QIODevice::ReadOnly);

    QTextStream in(&inputFile);
    QString line=in.readAll();
    inputFile.close();

    // 直接设置一个你知道内容的字符串
  //  QString line = "This is a test. This is only a test.";


    ui->textEdit->setPlainText(line);

    ui->textEdit->moveCursor(QTextCursor::Start);

//    QTextCursor cursor=ui->textEdit->textCursor();
//    cursor.movePosition(QTextCursor::Start,QTextCursor::MoveAnchor,1);

}

