#ifndef ZONE_COMPUTATION_TEST_MAINWINDOW_H
#define ZONE_COMPUTATION_TEST_MAINWINDOW_H

#include <QMainWindow>


QT_BEGIN_NAMESPACE

namespace Ui
{
    class MainWindow;
}

QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
};


#endif //ZONE_COMPUTATION_TEST_MAINWINDOW_H
