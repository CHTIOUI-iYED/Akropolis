#include "vuepartie.h"
#include <QLabel>
#include <QVBoxLayout>

VuePartie::VuePartie(QWidget *parent) : QWidget(parent) {
    QVBoxLayout* layout = new QVBoxLayout(this);
    QLabel* label = new QLabel("--- PLATEAU DE JEU ---");
    label->setAlignment(Qt::AlignCenter);
    layout->addWidget(label);
}
