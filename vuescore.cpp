#include "vuescore.h"
#include <QLabel>
#include <QVBoxLayout>

VueScore::VueScore(QWidget *parent) : QWidget(parent) {
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Vue Score"));
}
