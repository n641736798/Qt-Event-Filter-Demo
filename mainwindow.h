#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QEvent>
#include <QTextEdit>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    QWidget *centralWidget;
    QVBoxLayout *layout;
    QPushButton *button1;
    QPushButton *button2;
    QTextEdit *eventLogLabel;
    QLabel *infoLabel;

    int button1ClickCount;
    int button2ClickCount;
};

#endif // MAINWINDOW_H
