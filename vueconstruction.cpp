#include "vueconstruction.h"
#include "plateau/Place.h"
#include <QPainter>
#include <cmath>

void VueConstruction::paintEvent(QPaintEvent *) {
    if (!construction) return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // --- 1. Calcul des points de l'hexagone ---
    QPolygonF hexagone;
    double w = width();
    double h = height();
    QPointF centre(w / 2.0, h / 2.0);
    // On réduit un peu le rayon (-1) pour que les bords ne soient pas coupés
    double rayon = qMin(w, h) / 2.0 - 6;

    if (rayon < 1) rayon = 1;

    for (int i = 0; i < 6; ++i) {
        double angle_deg = 60 * i;
        double angle_rad = 3.14159 / 180.0 * angle_deg;
        hexagone << QPointF(centre.x() + rayon * cos(angle_rad),
                            centre.y() + rayon * sin(angle_rad));
    }

    // --- 2. Dessin de l'Hexagone (Fond + Contour) ---
    painter.setBrush(determinerCouleur());

    // Contour noir un peu épais pour bien délimiter la case
    painter.setPen(QPen(Qt::black, 2));

    // ON DESSINE LE POLYGONE (Et surtout pas drawRect !)
    painter.drawPolygon(hexagone);


    // --- 3. Ajout du Texte (Étoiles / Carrière) ---
    painter.setPen(Qt::white);

    // Gestion Carrière
    if (construction->get_type_construction() == "carriere") {
        QFont f = painter.font();
        f.setPixelSize(10); // Taille fixe pour être lisible
        painter.setFont(f);
        painter.drawText(rect(), Qt::AlignCenter, "Carrière");
    }

    // Gestion Étoiles
    int nbEtoiles = getNombreEtoiles();
    if (nbEtoiles > 0) {
        QString etoiles = "";
        for(int i=0; i<nbEtoiles; i++) etoiles += "*";
        QFont f = painter.font();
        f.setBold(true);
        f.setPixelSize(18); // Etoiles bien visibles
        painter.setFont(f);
        painter.drawText(rect(), Qt::AlignCenter, etoiles);
    }
}

VueConstruction::VueConstruction(Construction* c, QWidget *parent)
    : QWidget(parent), construction(c) {

    // 1. Fond Transparent (INDISPENSABLE pour ne pas avoir le carré)
    setAttribute(Qt::WA_TranslucentBackground);

    // 2. Laisser passer les clics (pour que VueTuile gère le clic)
    setAttribute(Qt::WA_TransparentForMouseEvents);
}

QColor VueConstruction::determinerCouleur() const {
    if (!construction) return Qt::transparent; // Vide

    std::string type = construction->get_type_construction();

    // 1. Les Quartiers
    if (type == "Habitation") return QColor(0, 0, 255);      // Bleu
    if (type == "Marche") return QColor(255, 215, 0);        // Jaune
    if (type == "Caserne") return QColor(255, 69, 0);        // Rouge
    if (type == "Temple") return QColor(138, 43, 226);       // Violet
    if (type == "Jardin") return QColor(34, 139, 34);        // Vert
    if (type == "carriere") return QColor(169, 169, 169);    // Gris Pierre

    // 2. Les Places (On fonce un peu la couleur pour différencier)
    if (type == "Place") {
        // On cast pour accéder aux méthodes spécifiques de Place
        const Place* p = dynamic_cast<const Place*>(construction);
        if (p) {
            std::string c = p->getCouleur();
            if (c == "bleu") return QColor(0, 0, 255);
            if (c == "jaune") return QColor(255, 215, 0);
            if (c == "rouge") return QColor(255, 69, 0);
            if (c == "violet") return QColor(138, 43, 226);
            if (c == "vert") return QColor(34, 139, 34);
        }
        return Qt::black; // Fallback
    }

    return Qt::white;
}

int VueConstruction::getNombreEtoiles() const {
    if (construction && construction->get_type_construction() == "Place") {
        const Place* p = dynamic_cast<const Place*>(construction);
        if (p) return p->getNbEtoiles();
    }
    return 0;
}

