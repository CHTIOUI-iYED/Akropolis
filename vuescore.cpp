#include "vuescore.h"

VueScore::VueScore(QWidget *parent) : QWidget(parent) {
    QVBoxLayout* layout = new QVBoxLayout(this);
    QLabel* label = new QLabel("ZONE SCORE (En construction)");
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet("background-color: white; border: 1px solid black; padding: 10px;");
    layout->addWidget(label);
}
