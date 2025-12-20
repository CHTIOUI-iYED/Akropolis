#pragma once

#include <QWidget>
#include <QPushButton>
#include <QRadioButton>
#include <QCheckBox>
#include <QLineEdit>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QVector>
#include <QLabel>

class VueMenu : public QWidget {
    Q_OBJECT

public:
    explicit VueMenu(QWidget *parent = nullptr);

    // --- Getters (Pour que MainWindow récupère les infos) ---
    int getNbJoueurs() const;                  // Retourne 2, 3 ou 4
    QVector<QString> getNomsJoueurs() const;   // Retourne la liste des noms saisis
    QVector<bool> getVariantes() const;        // Retourne les 5 booléens pour les règles
    bool isModeSolo() const;                   // True si mode solo activé
    int getNiveauDifficulte() const;           // 0=Facile, 1=Moyen, 2=Difficile

signals:
    void signalLancerPartie(); // Signal envoyé quand on clique sur "Lancer"
    void signalReprendrePartie();

private slots:
    // Appelé quand on change une option pour mettre à jour l'affichage (cacher/montrer des noms)
    void onConfigurationChanged();

private:
    // --- Interface ---

    // Titre
    QLabel* titreJeu;

    // Section Solo
    QGroupBox* groupModeSolo;
    QRadioButton* radioSoloFacile;
    QRadioButton* radioSoloMoyen;
    QRadioButton* radioSoloDifficile;

    // Section Nombre de Joueurs
    QGroupBox* groupNbJoueurs;
    QRadioButton* radio2Joueurs;
    QRadioButton* radio3Joueurs;
    QRadioButton* radio4Joueurs;

    // Section Noms (Dynamique)
    QGroupBox* groupNoms;
    QVBoxLayout* layoutNoms;
    QVector<QLineEdit*> listeEditsNoms; // Liste de nos 4 champs de texte potentiels

    // Section Variantes
    QGroupBox* groupVariantes;
    QVector<QCheckBox*> listeCheckVariantes; // Les 5 cases à cocher

    // Boutons
    QPushButton* btnLancer;
    QPushButton* btnReprendre;

    // Méthode interne pour gérer la visibilité des champs
    void updateAffichageNoms();
};
