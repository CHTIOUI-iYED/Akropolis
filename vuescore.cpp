#include "VueScore.h"

VueScore::VueScore(QWidget *parent) : QTableWidget(parent) {
    setColumnCount(3);
    QStringList headers;
    headers << "Joueur" << "Pierres" << "Score";
    setHorizontalHeaderLabels(headers);

    verticalHeader()->setVisible(false); // Cache les numéros de ligne
    setEditTriggers(QAbstractItemView::NoEditTriggers); // Lecture seule
    setSelectionMode(QAbstractItemView::NoSelection);

    // Remplissage test
    updateScoreTest();
}

void VueScore::updateScoreTest() {
    setRowCount(2); // 2 Joueurs pour l'exemple

    // Joueur 1
    setItem(0, 0, new QTableWidgetItem("Moi"));
    setItem(0, 1, new QTableWidgetItem("3"));
    setItem(0, 2, new QTableWidgetItem("12"));

    // Joueur 2
    setItem(1, 0, new QTableWidgetItem("Adversaire"));
    setItem(1, 1, new QTableWidgetItem("5"));
    setItem(1, 2, new QTableWidgetItem("8"));
}
