#include "MainWindow.h"
#include <QToolBar>
//#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QFileDialog>
//#include <QMessageBox>
#include <QTime>
#include <fstream>
//#include <sstream>

///constructorul interfetei
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Biletul 6 - Lista Linara simplu inlantuita ordonata crescator");
    resize(800, 550);
    setupUI();
}

void MainWindow::setupUI() {

    /// toolbarul
    QToolBar* toolbar = addToolBar("Operatii");
    toolbar -> setMovable(false);

    listaSelector = new QComboBox();
    listaSelector->addItem("Lista 1");
    listaSelector->addItem("Lista 2");
    listaSelector->setFixedWidth(90);
    toolbar->addWidget(listaSelector);

    toolbar->addSeparator();

    inputVal = new QLineEdit();
    inputVal -> setPlaceholderText("Valoare: ");
    inputVal -> setFixedWidth(80);
    toolbar -> addWidget(inputVal);

    toolbar -> addSeparator();

    toolbar -> addAction("e) cautare ", this, &MainWindow::onCauta);
    toolbar -> addAction("f) adaugare ", this, &MainWindow::onAdauga);
    toolbar -> addAction("g) sterge", this, &MainWindow::onSterge);

    toolbar -> addSeparator();

    toolbar -> addAction("h) interclasare ", this, &MainWindow::onInterclasare);

    toolbar -> addSeparator();

    toolbar -> addAction("i.1) Citeste in fisier ", this, &MainWindow::onCitesteDinFisier);
    toolbar -> addAction("i.2) Scrie in fisier ", this, &MainWindow::onScrieInFisier);

    toolbar -> addSeparator();

    toolbar -> addAction("Reset ", this, &MainWindow::onListaNoua);

    ///containerul
    auto *central = new QWidget(this);
    setCentralWidget(central);

    auto* mainLayout = new QVBoxLayout(central);
    mainLayout -> setSpacing(8);
    mainLayout -> setContentsMargins(10,10,10,10);

    auto* scroll1 = new QScrollArea();
    scroll1 -> setWidgetResizable(true);
    scroll1 -> setMinimumHeight(80);
    scroll1 -> setMaximumHeight(120);

    zonaL1 = new QWidget();
    new QHBoxLayout(zonaL1);
    scroll1 -> setWidget(zonaL1);

    auto* scroll2 = new QScrollArea();
    scroll2 -> setWidgetResizable(true);
    scroll2 -> setMinimumHeight(80);
    scroll2 -> setMaximumHeight(120);

    zonaL2 = new QWidget();
    new QHBoxLayout(zonaL2);
    scroll2 -> setWidget(zonaL2);

    auto* scroll3 = new QScrollArea();
    scroll3 -> setWidgetResizable(true);
    scroll3 -> setMinimumHeight(80);
    scroll3 -> setMaximumHeight(120);

    zonaRez = new QWidget();
    new QHBoxLayout(zonaRez);
    scroll3 -> setWidget(zonaRez);

    mainLayout -> addWidget(new QLabel("<b>Lista 1:</b>"));
    mainLayout -> addWidget(scroll1);
    mainLayout -> addWidget(new QLabel("<b>Lista 2:</b>"));
    mainLayout -> addWidget(scroll2);
    mainLayout -> addWidget(new QLabel("<b>Lista 3:</b>"));
    mainLayout -> addWidget(scroll3);

    mainLayout -> addWidget(new QLabel("<b>Log:</b>"));
    logOutput = new QTextEdit();
    logOutput -> setReadOnly(true);
    logOutput -> setMaximumHeight(130);
    logOutput -> setStyleSheet("background: #1e1e1e; color: #9cdcfe; font-family:monospace; font-size:12px");

    mainLayout -> addWidget(logOutput);

    refreshListe();
    log("Aplicatie pornita. Introduceti o valoare si apasati o operatie");
}

Lista& MainWindow::getActiveLista() {
    return (listaSelector->currentIndex() == 0) ? L1 : L2;
}

const Lista& MainWindow::getActiveListaConst() const {
    return (listaSelector->currentIndex() == 0) ? L1 : L2;
}

QString MainWindow::getActiveListaName() const {
    return listaSelector->currentText();
}

void MainWindow::drawListe(QWidget* zona, const Lista& L, const QString& nume) {
    QLayout* layout = zona->layout();
    if (!layout) return;

    QLayoutItem* item;
    while ((item = layout->takeAt(0)) != nullptr) {
        if (item->widget()) delete item->widget();
        delete item;
    }

    auto* hLayout = qobject_cast<QHBoxLayout*>(layout);
    if (!hLayout) return;

    if (L.EsteVida()) {
        auto* gol = new QLabel("[ vida ]", zona);
        gol->setStyleSheet("color: gray; font-style: italic; padding: 8px;");
        hLayout->addWidget(gol);
    } else {
        const Nod* p = L.getPrim();
        while (p) {
            auto* nod = new QLabel(QString::number(p->info), zona);
            nod->setAlignment(Qt::AlignCenter);
            nod->setMinimumWidth(40);
            nod->setStyleSheet(
                "background:#dbeafe;"
                "border:2px solid #3b82f6;"
                "border-radius:6px;"
                "padding:6px 10px;"
                "font-weight:bold;"
                "font-size:14px;"
            );
            hLayout->addWidget(nod);

            auto* sageata = new QLabel("->", zona);
            sageata->setStyleSheet("color:#94a3b8; font-size:16px; padding:0 2px;");
            hLayout->addWidget(sageata);

            p = p->urm;
        }

        auto* nil = new QLabel("null", zona);
        nil->setStyleSheet(
            "color:#94a3b8; border:1px dashed #cbd5e1;"
            "border-radius:4px; padding:4px 8px; font-size:11px;"
        );
        hLayout->addWidget(nil);
    }

    hLayout->addStretch();
    zona->update();
}

void MainWindow::refreshListe() const {
    drawListe(zonaL1, L1, "Lista 1: ");
    drawListe(zonaL2, L2, "Lista 2: ");
    drawListe(zonaRez, rez, "Lista rez: ");
}

void MainWindow::log(const QString& msg, bool error) const {
    QString culoare = error ? "#f87171" : "#4ade80";
    QString ts = QTime::currentTime().toString("hh:mm::ss");
    logOutput -> append(QString("<span style='color:%1'>[%2] %3</span>").arg(culoare, ts, msg));
}

void MainWindow::onCauta() const {
    bool ok = false;
    const int val = inputVal -> text().toInt(&ok);
    if (!ok) { log("Valoare invalida.", true); return; };

    if (getActiveListaConst().cauta(val))
        log(QString("Valoarea %1 a fost gasita in %2").arg(QString::number(val), getActiveListaName()));
    else
        log(QString("Valoarea %1 nu exista in %2").arg(QString::number(val), getActiveListaName()), true);
}

void MainWindow::onAdauga() {
    bool ok = false;
    const int val = inputVal -> text().toInt(&ok);
    if (!ok) { log("Valoare invalida.", true); return; };

    getActiveLista().adauga(val);
    log(QString("A fost adaugat %1 in %2").arg(QString::number(val), getActiveListaName()));
    refreshListe();
}

void MainWindow::onSterge() {
    bool ok = false;
    const int val = inputVal -> text().toInt(&ok);
    if (!ok) { log("Valoare invalida.", true); return; };

    if (!getActiveLista().cauta(val)) {
        log(QString("Valoarea %1 nu exista in %2.").arg(QString::number(val), getActiveListaName()), true);
        return;
    }
    getActiveLista().sterge(val);
    log(QString("A fost sters %1 din %2").arg(QString::number(val), getActiveListaName()));
    refreshListe();
}

void MainWindow::onInterclasare() {
    if (L2.EsteVida()) {
        log("Lista este vida. Interclasarea nu poate avea loc", true);
        return;
    }
    rez = L1+L2;
    log("Interclasara a avut loc. Rezultatul este in rez");
    refreshListe();
}

void MainWindow::onCitesteDinFisier() {
    const QString path = QFileDialog::getOpenFileName(
        this, "Deschide fisier", "", "Text (*.txt);;All (*)"
    );
    if (path.isEmpty()) return;

    std::ifstream fin(path.toStdString());
    if (!fin) { log("Nu pot deschide fisierul.", true); return; }

    fin >> getActiveLista();
    log(QString("Lista 1 incarcata din: %1").arg(path));
    refreshListe();
}

void MainWindow::onScrieInFisier() {
    const QString path = QFileDialog::getSaveFileName(
        this, "Salveaza fisier", "lista.txt", "Text (*.txt)"
    );
    if (path.isEmpty()) return;

    std::ofstream fout(path.toStdString());
    if (!fout) { log("Nu pot scrie in fisier.", true); return; }

    fout << getActiveLista();
    log(QString("Lista 1 salvata in: %1").arg(path));
}

void MainWindow::onListaNoua() {
    getActiveLista() = Lista();
    log(QString("%1 a fost resetata.").arg(getActiveListaName()));
    refreshListe();
}
