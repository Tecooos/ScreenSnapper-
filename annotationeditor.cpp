#include "annotationeditor.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QFileDialog>
#include <QCloseEvent>

AnnotationEditor::AnnotationEditor(const QPixmap &screenshot, QWidget *parent)
    : QWidget(parent)
    , originalPixmap(screenshot)
{
    setWindowTitle("Редактор");
    resize(800, 600);

    QVBoxLayout *layout = new QVBoxLayout(this);

    QLabel *label = new QLabel("Здесь будет редактор с инструментами");
    label->setAlignment(Qt::AlignCenter);
    layout->addWidget(label);

    QPushButton *saveBtn = new QPushButton("Сохранить");
    QPushButton *cancelBtn = new QPushButton("Отмена");

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addWidget(saveBtn);
    btnLayout->addWidget(cancelBtn);
    layout->addLayout(btnLayout);

    connect(saveBtn, &QPushButton::clicked, this, &AnnotationEditor::save);
    connect(cancelBtn, &QPushButton::clicked, this, &AnnotationEditor::cancel);
}

AnnotationEditor::~AnnotationEditor() {}

void AnnotationEditor::save()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Сохранить скриншот",
                                                    QDir::homePath() + "/Pictures/screenshot.png",
                                                    "Изображения (*.png *.jpg *.bmp)");

    if (!fileName.isEmpty()) {
        if (originalPixmap.save(fileName)) {
            QMessageBox::information(this, "Успех", "Скриншот сохранен");
            emit finished(originalPixmap);
            close();
        } else {
            QMessageBox::warning(this, "Ошибка", "Не удалось сохранить файл");
        }
    }
}

void AnnotationEditor::cancel()
{
    emit finished(QPixmap());
    close();
}

void AnnotationEditor::closeEvent(QCloseEvent *event)
{
    emit finished(QPixmap());
    event->accept();
}
