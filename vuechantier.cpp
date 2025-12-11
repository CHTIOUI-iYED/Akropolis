#include "vuechantier.h"
#include <QVBoxLayout>
#include <QLabel>

VueChantier::VueChantier(QWidget *parent) : QWidget(parent) {
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Vue Chantier"));
}
