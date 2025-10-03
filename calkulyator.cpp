#include "calkulyator.h"
#include <QDebug>
#include <QStringList>
#include <QList>
#include <string>
Calkulyator::Calkulyator() {}

double Calkulyator::getResultFromString(QString &str)
{
    QString ex("cat puma dog puma");

    qDebug() << "input:" << str;
    int rightPos;
    while((rightPos = str.indexOf(")")) != -1){
        int len = str.size() - rightPos;
        int leftPos = str.lastIndexOf("(",-len);
        qDebug() << leftPos << " " << rightPos;
        QString subStr = str.mid(leftPos+2, rightPos - leftPos - 3);
        qDebug() << subStr;
        double res = calculate(subStr);
        str.replace(leftPos, rightPos - leftPos + 1, QString::number(res));
        qDebug() << str;
    }
    return calculate(str);
}

double Calkulyator::calculate(QString &str)
{
    QStringList list = str.split(" ");
    qDebug() << list;
    QList<Item> items;
    for(QString& s:list){
        std::string tmp = s.toStdString();
        Item it;
        if(tmp.find_first_of("0123456789") != std::string::npos){
            it.value = s.toDouble();
            it.weight = 0;

        }else{
            it.znak = tmp[0];
            if(tmp[0] == '+' || tmp[0] == '-'){
                it.weight = 1;
            }else{
                it.weight = 2;
            }
        }
        items.append(it);
    }
    printList(items);
    for(int i = 0;i<items.size(); ++i){
        if(items[i].weight == 2){
            if(items[i].znak == '*'){
                items[i-1].value *= items[i+1].value;
            }else if(items[i].znak == '/'){
                items[i-1].value /= items[i+1].value;
            }
            items.remove(i, 2);
            --i;
        }
    }
    qDebug() << "------------------";
    printList(items);
    for(int i = 0;i<items.size(); ++i){
        if(items[i].weight == 1){
            if(items[i].znak == '+'){
                items[i-1].value += items[i+1].value;
            }else if(items[i].znak == '-'){
                items[i-1].value -= items[i+1].value;
            }
            items.remove(i, 2);
            --i;
        }
    }
    qDebug() << "------------------";
    printList(items);
    return items[0].value;
}

void Calkulyator::printList(QList<Item> items)
{
    for(Item a:items){
        if(a.weight == 0){
            qDebug() << a.value;
        }else{
            qDebug() << a.znak;
        }
    }
}
