#pragma once
#include <QString>
#include <QWidget>

struct ScoreRow { QString name; int wins=0, draws=0, losses=0, points=0; };

void save_score_row(const ScoreRow& add);
void show_leaderboard(QWidget* parent);