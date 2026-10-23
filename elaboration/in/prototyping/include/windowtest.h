
#ifndef ZONE_COMPUTATION_TEST_WINDOWTEST_H
#define ZONE_COMPUTATION_TEST_WINDOWTEST_H

#include <QWidget>


QT_BEGIN_NAMESPACE

namespace Ui
{
    class windowTest;
}

QT_END_NAMESPACE

class windowTest : public QWidget
{
    Q_OBJECT

public:
    explicit windowTest(QWidget *parent = nullptr);
    ~windowTest() override;

private:
    Ui::windowTest *ui;
};


#endif //ZONE_COMPUTATION_TEST_WINDOWTEST_H
