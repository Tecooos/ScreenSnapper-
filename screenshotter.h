#ifndef SCREENSHOTTER_H
#define SCREENSHOTTER_H

#include <QObject>
#include <QPixmap>
#include <QPointer>

class QRubberBand;
class QLabel;

class Screenshotter : public QObject
{
    Q_OBJECT
public:
    explicit Screenshotter(QObject *parent = nullptr);
    ~Screenshotter();

    QPixmap captureFullScreen();
    QPixmap captureActiveWindow();
    QPixmap captureArea();

signals:
    void selectionFinished();

private:
    QPixmap captureScreen(const QRect &rect);
    bool eventFilter(QObject *obj, QEvent *event) override;

    QPointer<QRubberBand> rubberBand;
    QPointer<QLabel> overlayLabel;
    QPoint selectionOrigin;
    bool isSelecting;
};

#endif // SCREENSHOTTER_H
