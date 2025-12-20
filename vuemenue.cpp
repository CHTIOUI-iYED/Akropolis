#include "vuemenue.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>

VueMenu::VueMenu(QWidget *parent) : QWidget(parent) {
    // Layout principal vertical
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(50, 20, 50, 20); // Marges pour centrer un peu

    // 1. Titre
    titreJeu = new QLabel("AKROPOLIS");
    titreJeu->setAlignment(Qt::AlignCenter);
    titreJeu->setStyleSheet("font-size: 36px; font-weight: bold; color: #d35400; margin-bottom: 20px;");
    mainLayout->addWidget(titreJeu);

    // 2. Groupe Mode Solo
    groupModeSolo = new QGroupBox("Mode Solo (Contre l'Illustre Architecte)");
    groupModeSolo->setCheckable(true);
    groupModeSolo->setChecked(false); // Par défaut désactivé (Mode Multi)

    QHBoxLayout* layoutSolo = new QHBoxLayout(groupModeSolo);
    radioSoloFacile = new QRadioButton("Facile");
    radioSoloMoyen = new QRadioButton("Moyen");
    radioSoloDifficile = new QRadioButton("Difficile");
    radioSoloFacile->setChecked(true);

    layoutSolo->addWidget(radioSoloFacile);
    layoutSolo->addWidget(radioSoloMoyen);
    layoutSolo->addWidget(radioSoloDifficile);

    mainLayout->addWidget(groupModeSolo);

    // 3. Groupe Nombre de Joueurs
    groupNbJoueurs = new QGroupBox("Nombre de joueurs (Humains)");
    QHBoxLayout* layoutNb = new QHBoxLayout(groupNbJoueurs);

    radio2Joueurs = new QRadioButton("2");
    radio3Joueurs = new QRadioButton("3");
    radio4Joueurs = new QRadioButton("4");
    radio2Joueurs->setChecked(true); // Par défaut 2 joueurs

    layoutNb->addWidget(radio2Joueurs);
    layoutNb->addWidget(radio3Joueurs);
    layoutNb->addWidget(radio4Joueurs);

    mainLayout->addWidget(groupNbJoueurs);

    // 4. Groupe Noms des Joueurs (DYNAMIQUE)
    groupNoms = new QGroupBox("Identité des Architectes");
    layoutNoms = new QVBoxLayout(groupNoms);

    // On crée 4 champs, mais on en cachera certains selon le choix
    for(int i = 0; i < 4; ++i) {
        QLineEdit* edit = new QLineEdit();
        edit->setPlaceholderText(QString("Nom du Joueur %1").arg(i + 1));
        listeEditsNoms.push_back(edit);
        layoutNoms->addWidget(edit);
    }
    mainLayout->addWidget(groupNoms);

    // 5. Groupe Variantes (5 Checkboxes)
    groupVariantes = new QGroupBox("Variantes de jeu");
    QVBoxLayout* layoutVar = new QVBoxLayout(groupVariantes);

    QStringList nomsVariantes = {
        "Habitations",
        "Marchés",
        "Casernes",
        "Temples",
        "Jardins"
    };

    for(const QString& nom : nomsVariantes) {
        QCheckBox* cb = new QCheckBox(nom);
        listeCheckVariantes.push_back(cb);
        layoutVar->addWidget(cb);
    }
    mainLayout->addWidget(groupVariantes);

    // 6. Boutons d'action
    btnLancer = new QPushButton("LANCER LA PARTIE");
    btnLancer->setMinimumHeight(50);
    btnLancer->setCursor(Qt::PointingHandCursor);
    btnLancer->setStyleSheet("background-color: #27ae60; color: white; font-size: 18px; font-weight: bold; border-radius: 5px;");

    btnReprendre = new QPushButton("Reprendre une partie (Sauvegarde)");

    mainLayout->addWidget(btnLancer);
    mainLayout->addWidget(btnReprendre);
    mainLayout->addStretch(); // Pousse tout vers le haut

    // --- Connexions ---

    // Mise à jour dynamique de l'interface
    connect(groupModeSolo, &QGroupBox::toggled, this, &VueMenu::onConfigurationChanged);
    connect(radio2Joueurs, &QRadioButton::toggled, this, &VueMenu::onConfigurationChanged);
    connect(radio3Joueurs, &QRadioButton::toggled, this, &VueMenu::onConfigurationChanged);
    connect(radio4Joueurs, &QRadioButton::toggled, this, &VueMenu::onConfigurationChanged);

    // Lancement
    connect(btnLancer, &QPushButton::clicked, this, &VueMenu::signalLancerPartie);
    connect(btnReprendre, &QPushButton::clicked, this, &VueMenu::signalReprendrePartie);

    // Initialisation visuelle correcte
    updateAffichageNoms();
}

void VueMenu::onConfigurationChanged() {
    updateAffichageNoms();
}

void VueMenu::updateAffichageNoms() {
    bool isSolo = groupModeSolo->isChecked();
    int nbJoueursVoulus = 2;

    if (isSolo) {
        // En solo, on joue contre l'IA, donc 1 seul joueur humain à saisir
        groupNbJoueurs->setEnabled(false); // On grise le choix 2/3/4 joueurs
        nbJoueursVoulus = 1;
    } else {
        // En multi, on active le choix
        groupNbJoueurs->setEnabled(true);
        if (radio3Joueurs->isChecked()) nbJoueursVoulus = 3;
        else if (radio4Joueurs->isChecked()) nbJoueursVoulus = 4;
        else nbJoueursVoulus = 2;
    }

    // On affiche ou cache les champs de texte
    for(int i = 0; i < listeEditsNoms.size(); ++i) {
        if (i < nbJoueursVoulus) {
            listeEditsNoms[i]->setVisible(true);
            // Petit bonus UX : changer le placeholder si c'est solo
            listeEditsNoms[i]->setPlaceholderText(isSolo ? "Votre Nom (vs IA)" : QString("Nom du Joueur %1").arg(i + 1));
        } else {
            listeEditsNoms[i]->setVisible(false);
            listeEditsNoms[i]->clear(); // On nettoie pour éviter des bugs
        }
    }
}

// --- Implémentation des Getters ---

int VueMenu::getNbJoueurs() const {
    if (groupModeSolo->isChecked()) return 2; // Solo = 1 Humain + 1 IA = 2 joueurs logiques pour le moteur
    if (radio3Joueurs->isChecked()) return 3;
    if (radio4Joueurs->isChecked()) return 4;
    return 2;
}

QVector<QString> VueMenu::getNomsJoueurs() const {
    QVector<QString> noms;
    for(auto edit : listeEditsNoms) {
        if(edit->isVisible() && !edit->text().isEmpty()) {
            noms.push_back(edit->text());
        } else if (edit->isVisible()) {
            // Nom par défaut si l'utilisateur laisse vide
            noms.push_back(QString("Joueur %1").arg(noms.size() + 1));
        }
    }
    return noms;
}

QVector<bool> VueMenu::getVariantes() const {
    QVector<bool> result;
    for(auto cb : listeCheckVariantes) {
        result.push_back(cb->isChecked());
    }
    return result; // Retourne {true, false, true...} pour les 5 variantes
}

bool VueMenu::isModeSolo() const {
    return groupModeSolo->isChecked();
}

int VueMenu::getNiveauDifficulte() const {
    if (radioSoloDifficile->isChecked()) return 2;
    if (radioSoloMoyen->isChecked()) return 1;
    return 0; // Facile
}
