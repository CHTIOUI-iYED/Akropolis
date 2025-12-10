#pragma once
#include <QWidget>
#include <vector>

class VueTuile : public QWidget {
    Q_OBJECT
private:
    int idTuile;
    int coutPierre;
    bool estSelectionnee;
    std::vector<QString> types; // Les 3 types de la tuile (ex: Carriere, Place, Habitation)

public:
    explicit VueTuile(int id, int cout, QWidget *parent = nullptr);
    void setSelectionnee(bool val);
    int getId() const { return idTuile; }

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

signals:
    void tuileClicked(int id); // Signal envoyé quand on clique dessus
};
