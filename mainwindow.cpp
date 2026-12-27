#include "mainwindow.h"

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QColorDialog>
#include <QComboBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QImage>
#include <QPen>

class DrawingArea : public QWidget
{
public:
    enum PenStyle
    {
        Line,
        Circle,
        Square
    };

    DrawingArea(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setMinimumSize(600, 400);

        image = QImage(900, 600, QImage::Format_RGB32);
        image.fill(Qt::white);

        penColor = Qt::black;
        penStyle = Line;
        drawing = false;
    }

    void setPenStyle(PenStyle style)
    {
        penStyle = style;
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.drawImage(0, 0, image);
    }

    void mousePressEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton)
        {
            drawing = true;
            lastPoint = event->pos();
            drawPoint(lastPoint);
            update();
        }

        if (event->button() == Qt::RightButton)
        {
            QColor newColor = QColorDialog::getColor(
                penColor, this, "Выбор цвета пера");

            if (newColor.isValid())
            {
                penColor = newColor;
            }
        }
    }

    void mouseMoveEvent(QMouseEvent *event) override
    {
        if (drawing && (event->buttons() & Qt::LeftButton))
        {
            QPoint currentPoint = event->pos();

            QPainter painter(&image);
            painter.setRenderHint(QPainter::Antialiasing);

            QPen pen(penColor, 4);
            pen.setCapStyle(Qt::RoundCap);
            pen.setJoinStyle(Qt::RoundJoin);

            painter.setPen(pen);
            painter.setBrush(penColor);

            if (penStyle == Line)
            {
                painter.drawLine(lastPoint, currentPoint);
            }
            else if (penStyle == Circle)
            {
                painter.drawEllipse(currentPoint.x() - 6,
                                    currentPoint.y() - 6, 12, 12);
            }
            else if (penStyle == Square)
            {
                painter.drawRect(currentPoint.x() - 6,
                                 currentPoint.y() - 6, 12, 12);
            }

            lastPoint = currentPoint;
            update();
        }
    }

    void mouseReleaseEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton)
        {
            drawing = false;
        }
    }

private:
    QImage image;
    QColor penColor;
    QPoint lastPoint;

    PenStyle penStyle;
    bool drawing;

    void drawPoint(const QPoint &point)
    {
        QPainter painter(&image);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(penColor, 4));
        painter.setBrush(penColor);

        if (penStyle == Line)
        {
            painter.drawPoint(point);
        }
        else if (penStyle == Circle)
        {
            painter.drawEllipse(point.x() - 6,
                                point.y() - 6, 12, 12);
        }
        else if (penStyle == Square)
        {
            painter.drawRect(point.x() - 6,
                             point.y() - 6, 12, 12);
        }
    }
};

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    createInterface();
}

MainWindow::~MainWindow()
{
}

void MainWindow::createInterface()
{
    setWindowTitle("Рисование мышью");
    resize(900, 650);

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    QHBoxLayout *controlLayout = new QHBoxLayout();

    QLabel *styleLabel = new QLabel("Стиль пера:");

    QComboBox *styleBox = new QComboBox();
    styleBox->addItem("Линия");
    styleBox->addItem("Кружки");
    styleBox->addItem("Квадратики");

    DrawingArea *drawingArea = new DrawingArea();

    controlLayout->addWidget(styleLabel);
    controlLayout->addWidget(styleBox);
    controlLayout->addStretch();

    mainLayout->addLayout(controlLayout);
    mainLayout->addWidget(drawingArea);

    connect(styleBox,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            drawingArea,
            [drawingArea](int index)
            {
                drawingArea->setPenStyle(
                    static_cast<DrawingArea::PenStyle>(index));
            });

    setCentralWidget(centralWidget);
}

