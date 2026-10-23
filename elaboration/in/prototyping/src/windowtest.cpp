

#include "windowtest.h"
#include "ui_windowtest.h"


windowTest::windowTest(QWidget *parent) : QWidget(parent), ui(new Ui::windowTest)
{
    ui->setupUi(this);
}

windowTest::~windowTest()
{
    delete ui;
}
