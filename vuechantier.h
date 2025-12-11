#pragma once
#include <QWidget>
#include <QHBoxLayout>
#include <vector>
#include "VueTuile.h"

class VueChantier : public QWidget {
    Q_OBJECT
private:
    QHBoxLayout* layoutTuiles;
    std::vector<VueTuile*> tuiles; // Stocke les vues

public:
    explicit VueChantier(QWidget *parent = nullptr);
};
