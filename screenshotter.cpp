#include "screenshotter.h"
#include <QGuiApplication>
#include <QScreen>
#include <QApplication>
#include <QWindow>
#include <QRubberBand>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QEventLoop>
#include <QKeyEvent>

Screenshotter::Screenshotter(QObject *parent)
    : QObject(parent)
    , isSelecting(false)
{
}

Screenshotter::~Screenshotter()
{
    if (overlayLabel) {
        overlayLabel->close();
        delete overlayLabel;
    }
}

QPixmap Screenshotter::captureFullScreen()
{
    QScreen *screen = QGuiApplication::primaryScreen();
    return screen->grabWindow(0);
}

QPixmap Screenshotter::captureActiveWindow()
{
    QWindow *window = QGuiApplication::focusWindow();
    if (!window) {
        QPoint pos = QCursor::pos();
        window = QGuiApplication::topLevelAt(pos);
    }

    if (window) {
        QScreen *screen = QGuiApplication::primaryScreen();
        return screen->grabWindow(0, window->geometry().x(), window->geometry().y(),
                                  window->geometry().width(), window->geometry().height());
    }
    return captureFullScreen();
}

QPixmap Screenshotter::captureArea()
{
    // Получаем полный скриншот для фона
    QPixmap fullScreen = captureFullScreen();

    // Создаем затемненный оверлей
    overlayLabel = new QLabel();
    overlayLabel->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);

    // В Qt6 используем primaryScreen для получения геометрии
    QScreen *primaryScreen = QGuiApplication::primaryScreen();
    overlayLabel->setGeometry(primaryScreen->geometry());

    overlayLabel->setAttribute(Qt::WA_TranslucentBackground);
    overlayLabel->show();

    // Затемняем изображение
    QImage dimmed = fullScreen.toImage().convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < dimmed.height(); ++y) {
        QRgb *scanLine = reinterpret_cast<QRgb*>(dimmed.scanLine(y));
        for (int x = 0; x < dimmed.width(); ++x) {
            QRgb &pixel = scanLine[x];
            pixel = qRgba(qRed(pixel) * 0.3, qGreen(pixel) * 0.3,
                          qBlue(pixel) * 0.3, 200);
        }
    }

    overlayLabel->setPixmap(QPixmap::fromImage(dimmed));

    // Создаем рамку для выделения
    rubberBand = new QRubberBand(QRubberBand::Rectangle, overlayLabel);

    // Устанавливаем фильтр событий
    overlayLabel->installEventFilter(this);

    // Ждем выбора области
    QEventLoop loop;
    connect(this, &Screenshotter::selectionFinished, &loop, &QEventLoop::quit);
    loop.exec();

    QRect selection = rubberBand->geometry();

    delete rubberBand;
    delete overlayLabel;

    if (selection.isValid() && !selection.isEmpty()) {
        return fullScreen.copy(selection);
    }

    return QPixmap();
}

bool Screenshotter::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == overlayLabel) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);

        switch (event->type()) {
        case QEvent::MouseButtonPress:
            if (mouseEvent->button() == Qt::LeftButton) {
                selectionOrigin = mouseEvent->pos();
                rubberBand->setGeometry(QRect(selectionOrigin, QSize()));
                rubberBand->show();
                isSelecting = true;
            }
            return true;

        case QEvent::MouseMove:
            if (isSelecting) {
                QRect rect(selectionOrigin, mouseEvent->pos());
                rubberBand->setGeometry(rect.normalized());
            }
            return true;

        case QEvent::MouseButtonRelease:
            if (isSelecting && mouseEvent->button() == Qt::LeftButton) {
                isSelecting = false;
                emit selectionFinished();
            }
            return true;

        case QEvent::KeyPress:
            if (static_cast<QKeyEvent*>(event)->key() == Qt::Key_Escape) {
                rubberBand->hide();
                emit selectionFinished();
            }
            return true;

        default:
            break;
        }
    }

    return QObject::eventFilter(obj, event);
}

QPixmap Screenshotter::captureScreen(const QRect &rect)
{
    QScreen *screen = QGuiApplication::primaryScreen();
    return screen->grabWindow(0, rect.x(), rect.y(), rect.width(), rect.height());
}
