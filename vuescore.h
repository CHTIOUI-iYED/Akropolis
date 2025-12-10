#pragma once
#include <QTableWidget>
#include <QHeaderView>

class VueScore : public QTableWidget {
    Q_OBJECT
public:
    explicit VueScore(QWidget *parent = nullptr);
    void updateScoreTest(); // Juste pour remplir avec du faux
};
