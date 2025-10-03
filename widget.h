 #ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QLabel>

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void btnSlot();
private:
    QSize btnFixedSize = QSize(80,80);
    int fontPixelSize  = 20;
    QLabel* textLabel;
    void initInterface();
    void setResult();
    void addNumber(char ch);
    void addZnak(char ch);
    void addComa();
    void setUpStyle();
    void addBraket(char ch);
    void del();
};
#endif // WIDGET_H
