#include "scores.hpp"
#include <QFile>
#include <QTextStream>
#include <QStringConverter>
#include <QMessageBox>

void save_score_row(const ScoreRow& add){
    QVector<ScoreRow> rows;
    {
        QFile f("scores.csv");
        if(f.open(QIODevice::ReadOnly | QIODevice::Text)){
            QTextStream in(&f); in.setEncoding(QStringConverter::Utf8);
            while(!in.atEnd()){
                const auto line=in.readLine();
                if(line.trimmed().isEmpty()) continue;
                const auto p=line.split(',');
                if(p.size()<5) continue;
                rows.push_back({p[0], p[1].toInt(), p[2].toInt(), p[3].toInt(), p[4].toInt()});
            }
        }
    }
    bool found=false;
    for(auto& r: rows){
        if(r.name==add.name){
            r.wins+=add.wins; r.draws+=add.draws; r.losses+=add.losses; r.points+=add.points;
            found=true; break;
        }
    }
    if(!found) rows.push_back(add);

    std::sort(rows.begin(), rows.end(), [](const ScoreRow& a,const ScoreRow& b){
        if(a.points!=b.points) return a.points>b.points;
        if(a.wins  !=b.wins)   return a.wins  >b.wins;
        return a.name.toLower()<b.name.toLower();
    });

    QFile f("scores.csv");
    if(f.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)){
        QTextStream out(&f); out.setEncoding(QStringConverter::Utf8);
        for(const auto& r: rows)
            out << r.name << "," << r.wins << "," << r.draws << ","
                << r.losses << "," << r.points << "\n";
    }
}

void show_leaderboard(QWidget* parent){
    QFile f("scores.csv");
    QString text="Tabla de posiciones (puntos desc):\n\n";
    if(f.open(QIODevice::ReadOnly | QIODevice::Text)){
        QTextStream in(&f); in.setEncoding(QStringConverter::Utf8);
        int pos=1;
        while(!in.atEnd()){
            const auto line=in.readLine();
            if(line.trimmed().isEmpty()) continue;
            const auto p=line.split(',');
            if(p.size()<5) continue;
            text += QString::number(pos++) + ". " + p[0] + " — "
                 + "Ptos: " + p[4] + " | G:" + p[1] + " E:" + p[2] + " P:" + p[3] + "\n";
        }
    }else{
        text += "(vacío)";
    }
    QMessageBox::information(parent, "Tabla de posiciones", text);
}