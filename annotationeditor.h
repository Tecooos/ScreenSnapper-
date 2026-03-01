#ifndef ANNOTATIONEDITOR_H
#define ANNOTATIONEDITOR_H

#include <QWidget>
#include <QPixmap>
#include <QCloseEvent>

class AnnotationEditor : public QWidget
{
    Q_OBJECT
public:
    explicit AnnotationEditor(const QPixmap &screenshot, QWidget *parent = nullptr);
    ~AnnotationEditor();

signals:
    void finished(const QPixmap &result);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void save();
    void cancel();

private:
    QPixmap originalPixmap;
};

#endif // ANNOTATIONEDITOR_H
