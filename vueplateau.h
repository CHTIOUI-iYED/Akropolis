#pragma once
#include <QWidget>

// On déclare juste que la classe Cite existe (pour éviter les erreurs d'inclusions circulaires)
class Cite;

class VuePlateau : public QWidget {
    Q_OBJECT

public:
    explicit VuePlateau(QWidget *parent = nullptr);

    // Fonction pour recevoir la cité
    void setCite(Cite* c);

    // Fonction pour redessiner
    void rafraichir();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    // C'EST CETTE LIGNE QUI MANQUAIT :
    Cite* cite;
};
