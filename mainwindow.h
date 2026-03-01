#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSystemTrayIcon>
#include <memory>

class Screenshotter;
class AnnotationEditor;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void captureFullScreen();
    void captureArea();
    void captureWindow();
    void delayCapture();
    void trayIconActivated(QSystemTrayIcon::ActivationReason reason);
    void showAbout();

private:
    void setupUI();
    void createActions();
    void createTrayIcon();
    void saveScreenshot(const QPixmap &pixmap);

    QSystemTrayIcon *trayIcon;
    QMenu *trayMenu;
    QMenu *captureMenu;

    QAction *fullScreenAction;
    QAction *areaAction;
    QAction *windowAction;
    QAction *delayAction;
    QAction *aboutAction;
    QAction *exitAction;

    std::unique_ptr<Screenshotter> screenshotter;
    AnnotationEditor *editor;

    QString saveDirectory;
    QString imageFormat;
    bool copyToClipboard;
};

#endif // MAINWINDOW_H
