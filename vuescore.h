#pragma once
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>

class VueScore : public QWidget {
    Q_OBJECT
public:
    explicit VueScore(QWidget *parent = nullptr);
    void updateScore() {} // Méthode vide appelée par VuePartie
};
