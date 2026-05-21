#ifndef BILET6_MAINWINDOW_H
#define BILET6_MAINWINDOW_H

#pragma once
#include <QMainWindow>
#include <QLineEdit>
#include <QTextEdit>
#include <QLabel>
#include <QComboBox>
#include "Lista.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
    public:
        explicit MainWindow(QWidget *parent = nullptr);
    private slots:
        void onAdauga(); //pt adaugarea unui nod
        void onSterge(); //pt stergerea unui nod
        void onCauta() const; //pt cautarea unui nod de cheie data
        void onInterclasare(); //pt interclasarea a doua liste
        void onCitesteDinFisier();
        void onScrieInFisier();
        void onListaNoua(); //resetara listei


    private:
        Lista L1, L2, rez;

        QLineEdit * inputVal{}; //casuta pt val
        QTextEdit * logOutput{}; //zona de log;
        QWidget * zonaL1{}, * zonaL2{}, * zonaRez; //zone vizuale pt cele 2 liste

        QComboBox* listaSelector;
        Lista& getActiveLista();
        const Lista& getActiveListaConst() const;
        QString getActiveListaName() const;

        void setupUI();
        void refreshListe() const;

    static void drawListe(QWidget * zona, const Lista& L, const QString& nume);

    void log(const QString& msg,bool error = false) const;
};

#endif //BILET6_MAINWINDOW_H
