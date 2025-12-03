#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "jeu/Partie.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_boutonSuivant_clicked();

    // --- AJOUTE CETTE LIGNE ICI ---
    void onTuileClicked();

private:
    Ui::MainWindow *ui;
    int indexJoueurCourant = 0;
    void miseAJourInterface();
};
#endif // MAINWINDOW_H
