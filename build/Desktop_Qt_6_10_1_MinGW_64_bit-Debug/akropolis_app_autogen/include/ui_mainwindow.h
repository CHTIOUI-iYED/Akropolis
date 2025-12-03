/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QLabel *labelNomJoueur;
    QLabel *labelPierres;
    QPushButton *boutonLancer;
    QPushButton *boutonSuivant;
    QWidget *containerChantier;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        labelNomJoueur = new QLabel(centralwidget);
        labelNomJoueur->setObjectName("labelNomJoueur");

        gridLayout->addWidget(labelNomJoueur, 0, 0, 1, 1);

        labelPierres = new QLabel(centralwidget);
        labelPierres->setObjectName("labelPierres");

        gridLayout->addWidget(labelPierres, 1, 0, 1, 1);

        boutonLancer = new QPushButton(centralwidget);
        boutonLancer->setObjectName("boutonLancer");

        gridLayout->addWidget(boutonLancer, 2, 1, 1, 1);

        boutonSuivant = new QPushButton(centralwidget);
        boutonSuivant->setObjectName("boutonSuivant");

        gridLayout->addWidget(boutonSuivant, 3, 0, 1, 1);

        containerChantier = new QWidget(centralwidget);
        containerChantier->setObjectName("containerChantier");

        gridLayout->addWidget(containerChantier, 4, 0, 1, 2);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 26));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Akropolis", nullptr));
        labelNomJoueur->setText(QCoreApplication::translate("MainWindow", "Joueur : Inconnu", nullptr));
        labelPierres->setText(QCoreApplication::translate("MainWindow", "Pierres : 0", nullptr));
        boutonLancer->setText(QCoreApplication::translate("MainWindow", "Nouvelle Partie", nullptr));
        boutonSuivant->setText(QCoreApplication::translate("MainWindow", "Fin de tour", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
