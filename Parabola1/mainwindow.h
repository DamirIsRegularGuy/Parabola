#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    double xmin;
    double xmax;
    double ymin;
    double ymax;
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void showCoordinates(
        double x0, double x1,
        double y0, double y1
    );

private slots:
    void on_xmin_editingFinished();

    void on_xmax_editingFinished();

    void on_drawButton_clicked();

    void on_clearButton_clicked();

    void on_ymin_editingFinished();

private:
    Ui::MainWindow *ui;
};

extern MainWindow* mainWindow;

#endif // MAINWINDOW_H
