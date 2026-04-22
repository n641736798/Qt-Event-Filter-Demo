#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , button1ClickCount(0)
    , button2ClickCount(0)
{
    setWindowTitle("Qt Event Filter 演示");
    resize(500, 400);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    layout = new QVBoxLayout(centralWidget);
    layout->setSpacing(20);
    layout->setContentsMargins(30, 30, 30, 30);

    infoLabel = new QLabel("Event Filter 工作原理：<br>"
                           "1. 事件首先发送到被观察者的eventFilter<br>"
                           "2. 返回true表示事件被拦截，不再传递到目标控件<br>"
                           "3. 返回false表示事件继续传递到目标控件<br><br>"
                           "演示说明：<br>"
                           "- 按钮1的点击事件会被拦截，计数增加但按钮本身不会响应点击<br>"
                           "- 按钮2的点击事件会放行，计数增加同时按钮本身会响应点击", this);
    infoLabel->setWordWrap(true);
    layout->addWidget(infoLabel);

    button1 = new QPushButton("按钮1（点击事件被拦截）", this);
    button1->setFixedHeight(40);
    layout->addWidget(button1);

    button2 = new QPushButton("按钮2（点击事件正常放行）", this);
    button2->setFixedHeight(40);
    layout->addWidget(button2);

    eventLogLabel = new QTextEdit(this);
    eventLogLabel->setReadOnly(true);
    eventLogLabel->setPlaceholderText("事件日志将显示在这里...");
    eventLogLabel->append("事件日志：");
    layout->addWidget(eventLogLabel);

    // 给两个按钮安装事件过滤器，当前MainWindow作为过滤器
    button1->installEventFilter(this);
    button2->installEventFilter(this);

    connect(button2, &QPushButton::clicked, this, [=](){
        eventLogLabel->append("✅ 按钮2的clicked信号被触发，事件已传递到目标控件");
    });
}

MainWindow::~MainWindow()
{
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == button1 || watched == button2) {
        QString buttonName = (watched == button1) ? "按钮1" : "按钮2";

        if (event->type() == QEvent::MouseButtonPress) {
            eventLogLabel->append(QString("⌛ %1 被鼠标按下，事件在eventFilter中被捕获").arg(buttonName));

            if (watched == button1) {
                button1ClickCount++;
                eventLogLabel->append(QString("🚫 %1 点击事件被拦截，当前点击次数：%2").arg(buttonName).arg(button1ClickCount));
                return true; // 拦截事件，不再传递给button1
            } else {
                button2ClickCount++;
                eventLogLabel->append(QString("✅ %1 点击事件放行，当前点击次数：%2").arg(buttonName).arg(button2ClickCount));
                return false; // 放行事件，继续传递给button2
            }
        } else if (event->type() == QEvent::Enter) {
            eventLogLabel->append(QString("👆 鼠标进入%1区域").arg(buttonName));
            return false; // 放行进入事件
        } else if (event->type() == QEvent::Leave) {
            eventLogLabel->append(QString("👋 鼠标离开%1区域").arg(buttonName));
            return false; // 放行离开事件
        }
    }

    // 其他事件交给父类处理
    return QMainWindow::eventFilter(watched, event);
}
