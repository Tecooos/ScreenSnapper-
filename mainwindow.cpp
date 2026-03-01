#include "mainwindow.h"
#include "screenshotter.h"
#include "annotationeditor.h"

#include <QApplication>
#include <QMenuBar>
#include <QStatusBar>
#include <QMessageBox>
#include <QFileDialog>
#include <QClipboard>
#include <QSettings>
#include <QCloseEvent>
#include <QDateTime>
#include <QDir>
#include <QInputDialog>
#include <QTimer>
#include <QVBoxLayout>
#include <QLabel>
#include <QFont>
#include <QMenu>
#include <QAction>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , screenshotter(std::make_unique<Screenshotter>())
    , editor(nullptr)
    , copyToClipboard(true)
{
    setupUI();
    createActions();
    createTrayIcon();

    QSettings settings;
    saveDirectory = settings.value("save/directory",
                                   QDir::homePath() + "/Pictures/Screenshots").toString();
    imageFormat = settings.value("save/format", "png").toString();
    copyToClipboard = settings.value("general/copy_to_clipboard", true).toBool();

    QDir dir(saveDirectory);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    setWindowTitle("ScreenSnapper");
    resize(500, 400);

    statusBar()->showMessage("Готов к работе", 3000);
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);

    QLabel *titleLabel = new QLabel("ScreenSnapper");
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(24);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);

    QLabel *infoLabel = new QLabel(
        "Приложение для создания скриншотов\n\n"
        "Горячие клавиши (когда окно активно):\n"
        "F1 - Полный экран\n"
        "F2 - Область\n"
        "F3 - Активное окно\n\n"
        "Иконка в трее для быстрого доступа"
        );
    infoLabel->setAlignment(Qt::AlignCenter);
    infoLabel->setWordWrap(true);

    layout->addWidget(titleLabel);
    layout->addWidget(infoLabel);
    layout->addStretch();

    setCentralWidget(centralWidget);
}

void MainWindow::createActions()
{
    captureMenu = menuBar()->addMenu("&Захват");

    fullScreenAction = new QAction("&Полный экран", this);
    fullScreenAction->setShortcut(QKeySequence("F1"));
    connect(fullScreenAction, &QAction::triggered, this, &MainWindow::captureFullScreen);
    captureMenu->addAction(fullScreenAction);

    areaAction = new QAction("&Область", this);
    areaAction->setShortcut(QKeySequence("F2"));
    connect(areaAction, &QAction::triggered, this, &MainWindow::captureArea);
    captureMenu->addAction(areaAction);

    windowAction = new QAction("&Активное окно", this);
    windowAction->setShortcut(QKeySequence("F3"));
    connect(windowAction, &QAction::triggered, this, &MainWindow::captureWindow);
    captureMenu->addAction(windowAction);

    captureMenu->addSeparator();

    delayAction = new QAction("С &задержкой...", this);
    connect(delayAction, &QAction::triggered, this, &MainWindow::delayCapture);
    captureMenu->addAction(delayAction);

    QMenu *helpMenu = menuBar()->addMenu("&Справка");

    aboutAction = new QAction("&О программе", this);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::showAbout);
    helpMenu->addAction(aboutAction);

    exitAction = new QAction("&Выход", this);
    exitAction->setShortcut(QKeySequence("Ctrl+Q"));
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
}

void MainWindow::createTrayIcon()
{
    trayIcon = new QSystemTrayIcon(this);
    trayIcon->setIcon(QIcon());  // Можно добавить иконку позже

    trayMenu = new QMenu(this);
    trayMenu->addAction(fullScreenAction);
    trayMenu->addAction(areaAction);
    trayMenu->addAction(windowAction);
    trayMenu->addSeparator();
    trayMenu->addAction(aboutAction);
    trayMenu->addSeparator();
    trayMenu->addAction(exitAction);

    trayIcon->setContextMenu(trayMenu);
    trayIcon->setToolTip("ScreenSnapper");

    connect(trayIcon, &QSystemTrayIcon::activated,
            this, &MainWindow::trayIconActivated);

    trayIcon->show();
}

void MainWindow::captureFullScreen()
{
    hide();
    QTimer::singleShot(300, [this]() {
        QPixmap screenshot = screenshotter->captureFullScreen();

        if (!screenshot.isNull()) {
            saveScreenshot(screenshot);
            statusBar()->showMessage("Скриншот сохранен в папку Pictures/Screenshots", 5000);
        }
        show();
    });
}

void MainWindow::captureArea()
{
    hide();
    QTimer::singleShot(300, [this]() {
        QPixmap screenshot = screenshotter->captureArea();

        if (!screenshot.isNull()) {
            saveScreenshot(screenshot);
            statusBar()->showMessage("Скриншот сохранен в папку Pictures/Screenshots", 5000);
        }
        show();
    });
}

void MainWindow::captureWindow()
{
    hide();
    QTimer::singleShot(300, [this]() {
        QPixmap screenshot = screenshotter->captureActiveWindow();

        if (!screenshot.isNull()) {
            saveScreenshot(screenshot);
            statusBar()->showMessage("Скриншот сохранен в папку Pictures/Screenshots", 5000);
        }
        show();
    });
}

void MainWindow::delayCapture()
{
    bool ok;
    int delay = QInputDialog::getInt(this, "Задержка",
                                     "Введите задержку в секундах:", 3, 1, 10, 1, &ok);

    if (ok) {
        hide();
        statusBar()->showMessage(QString("Скриншот через %1 секунд...").arg(delay), delay * 1000);
        QTimer::singleShot(delay * 1000, [this]() {
            QPixmap screenshot = screenshotter->captureFullScreen();

            if (!screenshot.isNull()) {
                saveScreenshot(screenshot);
                statusBar()->showMessage("Скриншот сохранен в папку Pictures/Screenshots", 5000);
            }
            show();
        });
    }
}

void MainWindow::saveScreenshot(const QPixmap &pixmap)
{
    QString fileName = QString("screenshot_%1.%2")
    .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd_hh-mm-ss"))
        .arg(imageFormat);

    QString fullPath = saveDirectory + "/" + fileName;

    if (pixmap.save(fullPath)) {
        qDebug() << "Скриншот сохранен:" << fullPath;
    } else {
        qDebug() << "Ошибка сохранения скриншота";
    }
}

void MainWindow::trayIconActivated(QSystemTrayIcon::ActivationReason reason)
{
    if (reason == QSystemTrayIcon::DoubleClick) {
        if (isVisible()) {
            hide();
        } else {
            show();
            raise();
            activateWindow();
        }
    }
}

void MainWindow::showAbout()
{
    QMessageBox::about(this, "О программе",
                       "<h2>ScreenSnapper v1.0</h2>"
                       "<p>Приложение для создания скриншотов</p>"
                       "<p>Курсовой проект</p>"
                       "<p>2025</p>");
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (trayIcon->isVisible()) {
        hide();
        event->ignore();
    }
}
