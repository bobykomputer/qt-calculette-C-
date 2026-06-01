#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <iostream>
#include <vector>
#include <qlabel.h>
#include <QGridLayout>


double calcul (double valeurA, double valeurB, QString operateur) {
    if (operateur == "+") {
        return valeurA + valeurB;
    }
    else if (operateur == "-") {
        return valeurA - valeurB;
    }
    else if (operateur == "*") {
        return valeurA * valeurB;
    }
    else if (operateur == "/") {
        return valeurA / valeurB;
    }
    else {
        return 0;
    }
}

bool verifDivision (int valeur, QLabel *resultat){
    if (valeur == 0){
        resultat->setText("Division par 0 impossible");
        return false;
    } else {
        return true;
    }
}

bool finParenthèse (int sens, QLabel *resultat ){
    if (sens == 1){
        resultat->setText("Ferme ta parenthèse");
        return false;
    }
    else {
        return true;
    }
}


void submit (QString disp, QString &text, QLabel *resultat) {
    //QString taille = QString::number(text.size());
    resultat->setText("test");

    QVector<QString> block;
    int end = 0; //0=block fermé et 1=ouvert
    QString tempo;

    for (int i = 0; i < text.size(); i++) {
        if (text[i] == "(") {
            end = 1;
        }
        else if ( text[i] == ")") {
            end = 0;
            block.push_back(tempo);
            tempo="";
        }
        else if (end == 1) {
            tempo = tempo + text[i];
        }
        else if (end == 0) {
            resultat->setText("fermé");
        }
    }



    //block = {3+8, 2+3}
    // séparation pour detection priorité (* ou /):
    QVector<QString> sousbloc;
    for ( int i=0; i < block.size(); i++) {
        int indice = i;
        QString nombre;
        for (int i=0; i< block[indice].size(); i++) {

            if (block[indice][i] == "*"){
                sousbloc.push_back(nombre);
                sousbloc.push_back("*");
                nombre = "";
            }
            else if (block[indice][i] == "/"){
                sousbloc.push_back(nombre);
                sousbloc.push_back("/");
                nombre = "";
            }
            else if (block[indice][i] == "+"){
                sousbloc.push_back(nombre);
                sousbloc.push_back("+");
                nombre = "";
            }
            else if (block[indice][i] == "-"){
                if (i == 0 || i-1 >= 0 && block[indice][i-1] == "*" || block[indice][i-1] == "/" || block[indice][i-1] == "+"){
                    if (nombre != "") {
                        sousbloc.push_back(nombre);
                    }
                    //nombre = "";
                    nombre = nombre + block[indice][i];
                    continue;

                } else if (block[indice][i+1] == "-"){
                    if (nombre != "") {
                        sousbloc.push_back(nombre);
                    }
                    nombre = "";
                    nombre = nombre + block[indice][i];
                    sousbloc.push_back("-");
                    i ++;
                    continue;
                } else {
                    if (nombre != "") {
                        sousbloc.push_back(nombre);
                    }
                    sousbloc.push_back("-");
                    nombre = "";
                }
            }
            else {
                nombre = nombre + block[indice][i];

            }
        }
        sousbloc.push_back(nombre);
        nombre = "";
        sousbloc.push_back("|");
    }


    //sousbloc = {33, +, 8, |, 2, +, 3}
    QVector<QString> priorite;
    for ( int i=0; i < sousbloc.size(); i++) {
        QString cal;
        if (i+2 < sousbloc.size() && sousbloc[i+1] == "*"){
            int resultat1 = calcul(sousbloc[i].toDouble(), sousbloc[i+2].toDouble(), "*");
            cal = QString::number(resultat1);
            if (i + 4 < sousbloc.size() && sousbloc[i+3] == "*"){
                cal = QString::number(calcul(resultat1, sousbloc[i+4].toDouble(), "*"));
                priorite.push_back(cal);
                i=i+4;
                continue;
            }
            else if (i + 4 < sousbloc.size() && sousbloc[i+3] == "/"){
                if (!verifDivision(sousbloc[i+4].toInt(), resultat)) {
                    return;
                }
                cal = QString::number(calcul(resultat1, sousbloc[i+4].toDouble(), "/"));
                priorite.push_back(cal);
                i=i+4;
                continue;
            }else {
                priorite.push_back(cal);
                i=i+2;
                continue;
            }
        }
        else if (i+2 < sousbloc.size() && sousbloc[i+1] == "/"){
            if (!verifDivision(sousbloc[i+2].toInt(), resultat)) {
                return;
            }
            int resultat1 = calcul(sousbloc[i].toDouble(), sousbloc[i+2].toDouble(), "/");
            cal = QString::number(resultat1);
            if (i + 4 < sousbloc.size() && sousbloc[i+3] == "*"){
                cal = QString::number(calcul(resultat1, sousbloc[i+4].toDouble(), "*"));
                priorite.push_back(cal);
                i=i+4;
                continue;
            }
            else if (i + 4 < sousbloc.size() && sousbloc[i+3] == "/"){
                if (!verifDivision(sousbloc[i+4].toInt(), resultat)) {
                    return;
                }
                cal = QString::number(calcul(resultat1, sousbloc[i+4].toDouble(), "/"));
                priorite.push_back(cal);
                i=i+4;
                continue;
            }else {
                priorite.push_back(cal);
                i=i+2;
                continue;
            }
        }
        else if (sousbloc[i] == "|"){
            priorite.push_back(sousbloc[i]);
        }
        else if (sousbloc[i] == "*" || sousbloc[i] == "/") {
            i = i + 2;
            continue;
        }
        else {
            priorite.push_back(sousbloc[i]);
        }
    }

    QVector<QString> resultatParenthese;

    if (priorite.isEmpty()) {
        resultatParenthese.push_back("");
    }
    else {
        QString result1 = priorite[0];
        for ( int i=0; i < priorite.size(); i++) {
            if (i+2 < priorite.size() && priorite[i+1] == "+"){
                result1 = QString::number(calcul(result1.toDouble(), priorite[i+2].toDouble(), "+"));
                i=i+1;
                continue;
            }
            else if (i+2 < priorite.size() && priorite[i+1] == "-"){
                result1 = QString::number(calcul(result1.toDouble(), priorite[i+2].toDouble(), "-"));
                i=i+1;
                continue;
            }
            else if (priorite[i] == "|"){
                resultatParenthese.push_back(result1);
                resultatParenthese.push_back("|");
                if (i + 1 < priorite.size()) {
                    result1 = priorite[i+1];
                }
                continue;
            }
            else {
                //code

            }
        }
    }

    int passer = 0;
    int compteur = 0;
    int fisrtPass = 0; // 1= pass 
    QVector<QString> calculFinal;
    for ( int i=0; i < text.size(); i++) {
        if (text[i] == "("){
            passer = 1;
            fisrtPass = 1;
            if (i > 0 && text[i-1] != "*" && text[i-1] != "/" && text[i-1] != "-" && text[i-1] != "+"){
                calculFinal.push_back("*");
            }
        }
        else if (text[i] == ")"){
            passer = 0;
        }
        else if (passer == 1 && fisrtPass == 1){
            fisrtPass = 0;
            for (; compteur < resultatParenthese.size() && resultatParenthese[compteur] != "|"; compteur++){
                calculFinal.push_back(resultatParenthese[compteur]);
            }
            if (resultatParenthese[compteur] == "|"){
                compteur ++;
            }
        }
        else if (passer == 0){
            calculFinal.push_back(text[i]);
        }
        else {
            continue;
        }
    }


    QVector<QString> trie;
    QString nb2 = "";
    for ( int i=0; i < calculFinal.size(); i++) {
        if (calculFinal[i] == "*"){
            trie.push_back(nb2);
            trie.push_back("*");
            nb2 = "";
        }
        else if (calculFinal[i] == "/"){
            trie.push_back(nb2);
            trie.push_back("/");
            nb2 = "";
        }
        else if (calculFinal[i] == "+"){
            trie.push_back(nb2);
            trie.push_back("+");
            nb2 = "";
        }
        else if (calculFinal[i] == "-"){
            if (i == 0 || i-1 >= 0 && calculFinal[i-1] == "*" || calculFinal[i-1] == "/" || calculFinal[i-1] == "+"){
                if (nb2 != "") {
                    trie.push_back(nb2);
                }
                //nombre = "";
                nb2 = nb2 + calculFinal[i];
                continue;

            } else if (calculFinal[i+1] == "-"){
                if (nb2 != "") {
                    trie.push_back(nb2);
                }
                nb2 = "";
                nb2 = nb2 + calculFinal[i];
                trie.push_back("-");
                i ++;
                continue;
            } else {
                trie.push_back(nb2);
                trie.push_back("-");
                nb2 = "";
            }
        }
        else {
            nb2 = nb2 + calculFinal[i];
        }
    }
    trie.push_back(nb2);
    nb2 = "";


    QVector<QString> priorite2;
    for ( int i=0; i < trie.size(); i++) {
        QString cal;
        if (i+2 < trie.size() && trie[i+1] == "*"){
            double resultat1 = calcul(trie[i].toDouble(), trie[i+2].toDouble(), "*");
            cal = QString::number(resultat1);
            if (i + 4 < trie.size() && trie[i+3] == "*"){
                cal = QString::number(calcul(resultat1, trie[i+4].toDouble(), "*"));
                priorite2.push_back(cal);
                i=i+4;
                continue;
            }
            else if (i + 4 < trie.size() && trie[i+3] == "/"){
                if (!verifDivision(trie[i+4].toInt(), resultat)) {
                    return;
                }
                cal = QString::number(calcul(resultat1, trie[i+4].toDouble(), "/"));
                priorite2.push_back(cal);
                i=i+4;
                continue;
            }else {
                priorite2.push_back(cal);
                i=i+2;
                continue;
            }
        }
        else if (i+2 < trie.size() && trie[i+1] == "/"){
            if (!verifDivision(trie[i+2].toInt(), resultat)) {
                return;
            }
            double resultat1 = calcul(trie[i].toDouble(), trie[i+2].toDouble(), "/");
            cal = QString::number(resultat1);
            if (i + 4 < trie.size() && trie[i+3] == "*"){
                cal = QString::number(calcul(resultat1, trie[i+4].toDouble(), "*"));
                priorite2.push_back(cal);
                i=i+4;
                continue;
            }
            else if (i + 4 < trie.size() && trie[i+3] == "/"){
                if (!verifDivision(trie[i+4].toInt(), resultat)) {
                    return;
                }
                cal = QString::number(calcul(resultat1, trie[i+4].toDouble(), "/"));
                priorite2.push_back(cal);
                i=i+4;
                continue;
            }else {
                priorite2.push_back(cal);
                i=i+2;
                continue;
            }
        }
        else if (trie[i] == "|"){
            priorite2.push_back(trie[i]);
        }
        else if (trie[i] == "*" || trie[i] == "/") {
            i = i + 2;
            continue;
        }
        else {
            priorite2.push_back(trie[i]);
        }
    }

    QVector<QString> solution;
    QString result2 = priorite2[0];
    for ( int i=0; i < priorite2.size(); i++) {
        if (i+2 < priorite2.size() && priorite2[i+1] == "+"){
            result2 = QString::number(calcul(result2.toDouble(), priorite2[i+2].toDouble(), "+"));
            i=i+1;
            continue;
        }
        else if (i+2 < priorite2.size() && priorite2[i+1] == "-"){
            result2 = QString::number(calcul(result2.toDouble(), priorite2[i+2].toDouble(), "-"));
            i=i+1;
            continue;
        }
        else {
            solution.push_back(result2);
        }
    }


    QString affichage;
    for (QString val : solution) {
        affichage += val;
    }
    resultat->setText(affichage);
};

int main(int argc, char *argv[]) {

    QApplication app(argc, argv);
        app.setStyle("Fusion");

    QMainWindow fen;
    fen.setWindowTitle("Calculette");
    fen.resize(400, 400);

    QWidget *central = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(central);
    QVBoxLayout *layAffiche = new QVBoxLayout;

    QLabel *ecran = new QLabel("");
    QLabel *resultat = new QLabel("=");
    QString text = "";
    int sens = 0;

    QGridLayout *boutons = new QGridLayout;

    std::vector<std::vector<std::string>> grid = {
        {"Ce", "C", "()", ""},
        {"1", "2", "3", "/"},
        {"4", "5", "6", "*"},
        {"7", "8", "9", "-"},
        {"0", ".", "=", "+"}
    };

    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 4; col++) {

            std::string disp = grid[row][col];
                                //ligne, colonne

            QPushButton *b1 = new QPushButton(QString::fromStdString(disp));
            boutons->addWidget(b1, row, col);
  

            QObject::connect(b1, &QPushButton::clicked, [disp, ecran, &text, resultat, &sens] () {
                if (disp == "=") {
                    if (!finParenthèse (sens, resultat )){
                        return;
                    }
                    QString disp2 = QString::fromStdString(disp);
                    submit(disp2, text, resultat);

                }
                else if (disp == "Ce")
                {
                    text = "";
                    sens = 0;
                    ecran -> setText(text);
                }
                else if (disp == "C")
                {
                    if (!text.isEmpty()){
                        if (text[text.size()-1] == ")") {
                            sens = 1;
                        }
                        else if (text[text.size()-1] == "(") {
                            sens = 0;
                        }
                        text.remove(text.size() - 1, 1);
                    }
                    ecran -> setText(text);
                }
                else if (disp == "()")
                {
                    if (sens == 0) {
                        QString disp = "(";
                        text = text + disp;
                        ecran -> setText(text);
                        sens = 1;
                    }
                    else if ( sens == 1) {
                        if (text[text.size()-1] != "*" && text[text.size()-1] != "/" && text[text.size()-1] != "+" && text[text.size()-1] != "-" && text[text.size()-1] != "("){
                            QString disp = ")";
                            text = text + disp;
                            ecran -> setText(text);
                            sens = 0;
                        } else {
                            resultat->setText("un nombre est attendu");
                        }
                    }
                }
                else {
                    resultat->setText("");
                    text = text + QString::fromStdString(disp);
                    ecran -> setText(text);
                }
            });

            b1->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

            if (disp == "=") {
                b1->setStyleSheet(
                    "QPushButton {"
                    "font-size: 20px;"
                    "background-color: #0070de;"
                    "color: white;"

                    "padding: 20px;"
                    "border-radius: 6px;"
                    "}"

                    "QPushButton:hover {"
                    "background-color: #3990e4;"
                    "}"

                    "QPushButton:pressed {"
                    "background-color: #2f2f2f;"
                    "}"
                    );
            }
            else if (disp == "C" || disp == "Ce"  || disp == "()"  || disp == "+" || disp == "-" || disp == "*" || disp == "/") {
                b1->setStyleSheet(
                    "QPushButton {"
                    "font-size: 20px;"
                    "background-color: #343434;"
                    "color: white;"

                    "padding: 20px;"
                    "border-radius: 6px;"
                    "}"

                    "QPushButton:hover {"
                    "background-color: #454545;"
                    "}"

                    "QPushButton:pressed {"
                    "background-color: #2f2f2f;"
                    "}"
                    );
            }
            else if (disp == "") {
                b1->setStyleSheet(
                    "QPushButton {"
                    "font-size: 20px;"
                    "background-color: #343434;"
                    "color: white;"

                    "padding: 20px;"
                    "border-radius: 6px;"
                    "}"
                    );
            }
            else {
                b1->setStyleSheet(
                    "QPushButton {"
                    "font-size: 20px;"
                    "background-color: #5e5e5e;"
                    "color: white;"

                    "padding: 20px;"
                    "border-radius: 6px;"
                    "}"

                    "QPushButton:hover {"
                    "background-color: #7b7b7b;"
                    "}"

                    "QPushButton:pressed {"
                    "background-color: #2f2f2f;"
                    "}"
                    );
            }

            ecran->setStyleSheet(
                "background-color: #474747;"
                "color: white;"
                "font-size: 25px;"
                "padding: 10px;"
                "border: 1px solid black;"
            );

            resultat->setStyleSheet(
                "background-color: #474747;"
                "color: white;"
                "font-size: 25px;"
                "padding: 10px;"
                "border: 1px solid black;"
            );

            central->setStyleSheet(
                "background-color: #3d3d3d;"
            );
        }
    }


    layAffiche->addWidget(ecran);
    layAffiche->addWidget(resultat);
    layout->addLayout(layAffiche);
    layout->addLayout(boutons);

    fen.setCentralWidget(central);
    fen.show();
    return app.exec();
}
