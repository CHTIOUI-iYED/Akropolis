#pragma once
#include <QWidget>
#include <QRadioButton>
#include <QCheckBox>
#include <QLineEdit>
#include <QPushButton>
#include <QGroupBox>

class VueMenu : public QWidget {
    Q_OBJECT
private:
    QGroupBox* groupNbJoueurs;
    QRadioButton* radio2Joueurs;
    QRadioButton* radio3Joueurs;
    QRadioButton* radio4Joueurs;

    QCheckBox* checkVariante;

    QLineEdit* inputNomJoueur;

    QGroupBox* groupModeSolo;
    QRadioButton* radioSoloFacile;
    QRadioButton* radioSoloDifficile;

    QPushButton* btnLancer;
    QPushButton* btnReprendre;

public:
    explicit VueMenu(QWidget *parent = nullptr);

signals:
    void signalLancerPartie();
};
