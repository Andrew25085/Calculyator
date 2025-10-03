#ifndef CALKULYATOR_H
#define CALKULYATOR_H
#include <QString>
#include <QList>

struct Item{
    double value;
    char znak;
    int weight;
};

class Calkulyator
{
public:
    Calkulyator();
    double getResultFromString(QString& str);
    double calculate(QString& str);
    void printList(QList<Item> items);
};

#endif // CALKULYATOR_H
