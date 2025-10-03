#include "widget.h"
#include <QPushButton>
#include <QDebug>
#include "calkulyator.h"
#include <QFontDatabase>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    initInterface();
    setUpStyle();
    textLabel->setText("0");
}

Widget::~Widget() {}

void Widget::btnSlot()
{
    QPushButton* btn = qobject_cast<QPushButton*> (sender());
    qDebug() << btn->text();
    char ch = btn->text().toStdString()[0];
    switch (ch) {
    case '=':
        setResult();
        break;
    case '+':
    case '-':
    case '*':
    case '/':
        addZnak(ch);
        break;
    case '(':
    case ')':
        addBraket(ch);
        break;
    case 'C':
        textLabel->setText("0");
        break;
    case '<':
        del();
        break;
    case ',':
        addComa();
        break;
    default:
        addNumber(ch);
        break;
    }
}

void Widget::initInterface()
{
    this->setWindowTitle("Калькулятор");
    QFont font = this->font();
    font.setPixelSize(fontPixelSize);
    this->setFont(font);

    textLabel = new QLabel("0", this);
    textLabel->setFixedSize(btnFixedSize.width()*4+30,40);
    textLabel->move(10,10);

    int x = 10;
    int y = 60;
    const int rowCount = 4;
    const int columnCount = 5;

    char btnTextArray[rowCount][columnCount+1] = {
        "123+-",
        "456*/",
        "789()",
        "0,=<C"
    };

    for(int row=0;row<rowCount;++row){
        for(int col=0;col<columnCount;++col){
            QPushButton* btn = new QPushButton(QString(btnTextArray[row][col]),this);
            btn->setFixedSize(btnFixedSize);
            btn->move(x,y);
            x += btnFixedSize.width() + 10;
            connect(btn, &QPushButton::clicked, this, &Widget::btnSlot);
            QString name = "btn_" + QString::number(row) + "_" + QString::number(col);
            btn->setObjectName(name);
        }
        y += btnFixedSize.height() + 10;
        x = 10;
    }
}

void Widget::setResult()
{
    Calkulyator cl;
    QString str = textLabel->text();
    str.replace(",",".");
    double res = cl.getResultFromString(str);
    QString resStr = QString::number(res);
    resStr.replace(".", ",");
    textLabel->setText(resStr);
}

void Widget::addNumber(char ch)
{
    std::string last = textLabel->text().last(1).toStdString();
    if(last.find_first_of("+-*/(") != std::string::npos){
        textLabel->setText(textLabel->text() + ' ' + ch);
        return;
    }

    if(textLabel->text()=="0"){
        textLabel->clear();
    }
    textLabel->setText(textLabel->text() + ch);
}

void Widget::addZnak(char ch)
{
    std::string last = textLabel->text().last(1).toStdString();
    if(last.find_first_of("0123456789)") != std::string::npos){
        textLabel->setText(textLabel->text() + ' ' + ch);
        return;
    }
}

void Widget::addComa()
{
    std::string last = textLabel->text().last(1).toStdString();
    if(last.find_first_of("0123456789") != std::string::npos){
        std::string str = textLabel->text().toStdString();
        size_t startPos = str.find_last_not_of("0123456789,");
        std::string subStr = str.substr(startPos+1, str.size() - startPos - 1);
        if(subStr.find(",") == std::string::npos){
            textLabel->setText(textLabel->text() + ',');
        }
        return;
    }
}

void Widget::setUpStyle()
{
    int id = QFontDatabase::addApplicationFont(":/resources/Roboto-Regular.ttf");
    qDebug() << QFontDatabase::applicationFontFamilies(id).at(0);
    QString qss = "QWidget{"
                  "background-color:#333333;"
                  "}"
                  "QPushButton{"
                  "background-color:#4f4f4f;"
                  "color:#cccccc;"
                  "border: 2px solid #555555;"
                  "border-radius:5px;"
                  "}"
                  "QPushButton::hover{"
                  "background-color:#555555;"
                  "color:#dddddd;"
                  "}"
                  "QPushButton::pressed{"
                  "background-color:#5f5f5f;"
                  "}"
                  "QPushButton#btn_0_3,"
                  "QPushButton#btn_0_4,"
                  "QPushButton#btn_1_3,"
                  "QPushButton#btn_1_4,"
                  "QPushButton#btn_2_3,"
                  "QPushButton#btn_2_4{"
                  "background-color:#3344cc;"
                  "border: 2px solid #6587ba;"
                  "}"
                  "QPushButton#btn_0_3::hover,"
                  "QPushButton#btn_0_4::hover,"
                  "QPushButton#btn_1_3::hover,"
                  "QPushButton#btn_1_4::hover,"
                  "QPushButton#btn_2_3::hover,"
                  "QPushButton#btn_2_4::hover{"
                  "background-color:#6587ba;"
                  "border: 2px solid #6587ba;"
                  "}"
                  "QPushButton#btn_3_2{"
                  "background-color:#dd2233;"
                  "border: 2px solid #bc2344;"
                  "}"
                  "QPushButton#btn_3_2::hover{"
                  "background-color: #bc2344;"
                  "border: 2px solid #bc2344;"
                  "}"
                  "QPushButton#btn_3_4{"
                  "background-color:#00bb00;"
                  "border: 2px solid #22aa22;"
                  "}"
                  "QPushButton#btn_3_4::hover{"
                  "background-color:#22aa22;"
                  "border: 2px solid #22aa22;"
                  "}"
                  "QLabel{"
                  "background-color:#dddddd;"
                  "}";
    this->setStyleSheet(qss);
}

void Widget::addBraket(char ch)
{
    std::string last = textLabel->text().last(1).toStdString();
    if(ch=='('){
        if(textLabel->text() == "0"){
            textLabel->setText("(");
            return;
        }
        if(last.find_first_of("+-*/(") != std::string::npos){
            textLabel->setText(textLabel->text() + " " + ch);
        }
    }else{
        if(textLabel->text() == "0"){
            return;
        }
        if(last.find_first_of("0123456789)") != std::string::npos){
            textLabel->setText(textLabel->text() + " " + ch);
        }
    }
}

void Widget::del()
{
    std::string str = textLabel->text().toStdString();
    if(str.size() == 1){
        textLabel->setText("0");
        return;
    }
    if(str[str.std::string::npos - 2] == ' '){
        textLabel->setText(textLabel->text().first(textLabel->text().size()-2));
    }
    textLabel->setText(textLabel->text().first(textLabel->text().size()-1));
}







