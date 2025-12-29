#include "ui.hpp"
#include "scores.hpp"

#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsEllipseItem>
#include <QMessageBox>
#include <QPen>
#include <QBrush>
#include <QVariantAnimation>
#include <QTimer>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFile>
#include <QTextStream>
#include <QStringConverter>

#include <optional>
#include <vector>
#include <algorithm>
#include <array>
#include <memory>
#include <functional>

constexpr int CELL = 64;
constexpr int MARGIN = 8;

using TileGrid = std::array<std::array<QGraphicsRectItem*,8>,8>;

static QRectF cellRect(int r,int c){ return QRectF(c*CELL, r*CELL, CELL, CELL); }
static QRectF pieceRect(int r,int c){ return QRectF(c*CELL+MARGIN, r*CELL+MARGIN, CELL-2*MARGIN, CELL-2*MARGIN); }

static void build_board(QGraphicsScene* scene, TileGrid& tiles){
    for(int r=0;r<8;r++)
        for(int c=0;c<8;c++){
            QRectF rect=cellRect(r,c);
            bool dark=((r+c)%2==1);
            auto* tile = scene->addRect(rect, QPen(Qt::NoPen),
                             QBrush(dark? QColor(80,80,80) : QColor(220,220,220)));
            tile->setZValue(0);
            tile->setData(0,r); tile->setData(1,c);
            tile->setFlag(QGraphicsItem::ItemIsSelectable,true);
            tiles[r][c]=tile;
        }
}

static void draw_pieces(QGraphicsScene* scene, const Board& b){
    const auto itemsCopy=scene->items();
    for(auto* it: itemsCopy) if(it->zValue()>=1.0){ scene->removeItem(it); delete it; }

    for(int r=0;r<8;r++)
        for(int c=0;c<8;c++){
            int v=b[r][c]; if(v==EMPTY) continue;
            QRectF e=pieceRect(r,c);
            QColor color = (owner(v)==1? QColor(230,30,30) : QColor(40,80,220));
            auto* p = scene->addEllipse(e, QPen(Qt::black,1), QBrush(color));
            p->setZValue(1);
            if(is_king(v)){
                auto* cr = scene->addEllipse(e.adjusted(10,10,-10,-10),
                               QPen(Qt::black,1), QBrush(QColor(255,215,0)));
                cr->setZValue(2);
            }
        }
}

// UI state kept alive via shared_ptr captured by lambdas
struct UIState {
    Board board;
    int player = 1;
    std::optional<QPoint> origin;
    bool chainLock = false; int chain_r=-1, chain_c=-1;
    TileGrid tiles{};
    std::vector<QGraphicsRectItem*> hintItems;
    std::vector<Move> lastHints;
    QLabel* turnLabel = nullptr;
    QGraphicsScene* scene = nullptr;
    QWidget* window = nullptr;
    QString nameA, nameB;
    std::function<void()> updateTurn;
};

static void clear_hints(UIState& st){
    for(auto* it: st.hintItems){ st.scene->removeItem(it); delete it; }
    st.hintItems.clear(); st.lastHints.clear();
}

static void show_hints(UIState& st, const std::vector<Move>& legal, int r0,int c0){
    clear_hints(st);
    for(const auto& m: legal){
        if(m.step.r0!=r0 || m.step.c0!=c0) continue;
        auto* h = st.scene->addRect(cellRect(m.step.r1,m.step.c1),
                      QPen(Qt::NoPen),
                      QBrush(m.cap_r==-1? QColor(0,255,0,90) : QColor(255,215,0,120)));
        h->setZValue(0.5);
        st.hintItems.push_back(h); st.lastHints.push_back(m);
    }
}

static void flash_tile(QGraphicsScene* scene,int r,int c,QColor color=QColor(0,180,255,140)){
    auto* overlay=scene->addRect(cellRect(r,c), QPen(Qt::NoPen), QBrush(color));
    overlay->setZValue(0.7);
    auto* anim=new QVariantAnimation(scene);
    anim->setDuration(260); anim->setStartValue(1.0); anim->setEndValue(0.0);
    QObject::connect(anim,&QVariantAnimation::valueChanged,[overlay](const QVariant& v){
        overlay->setOpacity(v.toDouble());
    });
    QObject::connect(anim,&QVariantAnimation::finished,[scene,overlay,anim](){
        scene->removeItem(overlay); delete overlay; anim->deleteLater();
    });
    anim->start();
}

void run_ui(Board& board, const QString& nameA, const QString& nameB){
    auto st = std::make_shared<UIState>();
    st->board = board;
    st->nameA = nameA; st->nameB = nameB;

    // UI raíz
    QWidget* window = new QWidget;
    window->setWindowTitle("Damas — Estructurada (Qt, sin POO)");
    st->window = window;
    auto* root = new QVBoxLayout(window);
    auto* top  = new QHBoxLayout(); root->addLayout(top);

    auto* turnLabel = new QLabel("Turno: Reina Roja");
    QFont f=turnLabel->font(); f.setBold(true); turnLabel->setFont(f);
    st->turnLabel = turnLabel;

    auto* lbBtn = new QPushButton("Tabla de posiciones");
    auto* drawBtn = new QPushButton("Declarar empate");
    auto* resetBtn = new QPushButton("Reiniciar");

    top->addWidget(turnLabel,1);
    top->addWidget(lbBtn,0);
    top->addWidget(drawBtn,0);
    top->addWidget(resetBtn,0);

    // Escena y vista
    QGraphicsScene* scene = new QGraphicsScene;
    scene->setSceneRect(0,0,8*CELL,8*CELL);
    st->scene = scene;
    build_board(scene, st->tiles);
    draw_pieces(scene, st->board);
    auto* view = new QGraphicsView(scene);
    view->setRenderHint(QPainter::Antialiasing,true);
    view->setFixedSize(8*CELL+2, 8*CELL+2);
    root->addWidget(view);

    // estado interno
    st->player = 1;
    st->chainLock = false; st->chain_r=st->chain_c=-1;

    st->updateTurn = [st](){
        st->turnLabel->setText(QString("Turno: %1").arg(st->player==1? "Reina Roja" : "Reina Blanca"));
    };

    // Botones
    QObject::connect(lbBtn, &QPushButton::clicked, [st](){ show_leaderboard(st->window); });

    QObject::connect(resetBtn, &QPushButton::clicked, [st,scene](){
        auto ret=QMessageBox::question(st->window,"Reiniciar",
            "¿Seguro que quieres reiniciar?\nSe perderá el progreso.",
            QMessageBox::Yes|QMessageBox::No, QMessageBox::No);
        if(ret!=QMessageBox::Yes) return;

        init_board(st->board); st->player=1; st->chainLock=false; st->chain_r=st->chain_c=-1;
        clear_hints(*st); st->origin.reset();
    draw_pieces(scene, st->board); st->updateTurn();
    });

    QObject::connect(drawBtn, &QPushButton::clicked, [st,scene](){
        auto ret = QMessageBox::question(
            st->window, "Declarar empate",
            "¿Ambos jugadores acuerdan declarar EMPATE?\n"
            "Se sumará 1 punto a cada uno y la partida terminará.",
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No
        );
        if(ret != QMessageBox::Yes) return;

        ScoreRow addA{st->nameA}, addB{st->nameB};
        addA.draws = 1; addA.points = 1;
        addB.draws = 1; addB.points = 1;
        save_score_row(addA);
        save_score_row(addB);

        auto again = QMessageBox::question(
            st->window, "Nueva partida",
            "Se registró el EMPATE.\n¿Jugar otra partida?",
            QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes
        );
        if(again == QMessageBox::Yes){
            init_board(st->board); st->player=1; st->chainLock=false; st->chain_r=st->chain_c=-1;
            clear_hints(*st); st->origin.reset();
            draw_pieces(scene, st->board); st->updateTurn();
        }else{
            st->window->close();
        }
    });

    // Logica de seleccion
    QObject::connect(scene,&QGraphicsScene::selectionChanged,[st](){
        auto sel=st->scene->selectedItems(); if(sel.isEmpty()) return;
        auto* it=sel.back(); int r=it->data(0).toInt(); int c=it->data(1).toInt();

        for(auto* s: sel) if(auto rect=qgraphicsitem_cast<QGraphicsRectItem*>(s))
            rect->setPen(QPen(QColor(255,215,0),2));

        if(st->chainLock && !st->origin){
            st->origin=QPoint(st->chain_r,st->chain_c);
            std::vector<Move> legal; gen_legal_moves(st->board,st->player,legal);
            show_hints(*st,legal,st->chain_r,st->chain_c);
            return;
        }

        if(!st->origin){
            if(owner(st->board[r][c])==st->player){
                st->origin=QPoint(r,c);
                std::vector<Move> legal; gen_legal_moves(st->board,st->player,legal);
                show_hints(*st,legal,r,c);
            }else{
                it->setSelected(false);
                if(auto rect=qgraphicsitem_cast<QGraphicsRectItem*>(it))
                    rect->setPen(Qt::NoPen);
            }
            return;
        }

        int r0=st->origin->x(), c0=st->origin->y();
        int r1=r, c1=c;
        auto cand=std::find_if(st->lastHints.begin(),st->lastHints.end(),[&](const Move& m){
            return m.step.r0==r0 && m.step.c0==c0 && m.step.r1==r1 && m.step.c1==c1;
        });

        bool moved=false, crowned=false, another=false;
        if(cand!=st->lastHints.end()) moved=apply_move(st->board,*cand,st->player,crowned,another);

        for(auto* item: st->scene->items()) if(item->zValue()==0){
            item->setSelected(false);
            if(auto rect=qgraphicsitem_cast<QGraphicsRectItem*>(item))
                rect->setPen(Qt::NoPen);
        }
        clear_hints(*st); st->origin.reset();

        if(moved){
            draw_pieces(st->scene, st->board); flash_tile(st->scene,r1,c1);

            if(is_game_over(st->board,(st->player==1?2:1))){
                QMessageBox::information(st->window,"Fin del juego",
                    QString("¡Gana el jugador %1!").arg(st->player==1?"Reina Roja":"Reina Blanca"));

                const bool ganaA=(st->player==1);
                ScoreRow addA{st->nameA}, addB{st->nameB};
                if(ganaA){ addA.wins=1; addA.points=3; addB.losses=1; }
                else     { addB.wins=1; addB.points=3; addA.losses=1; }
                save_score_row(addA); save_score_row(addB);

                auto again=QMessageBox::question(st->window,"Nueva partida","¿Jugar otra partida?",
                                                 QMessageBox::Yes|QMessageBox::No,QMessageBox::Yes);
                if(again==QMessageBox::Yes){
                    init_board(st->board); st->player=1; st->chainLock=false; st->chain_r=st->chain_c=-1;
                    draw_pieces(st->scene, st->board); st->updateTurn();
                }else{
                    st->window->close();
                }
                return;
            }

            if(another && !crowned){
                st->chainLock=true; st->chain_r=r1; st->chain_c=c1;
                std::vector<Move> legal; gen_legal_moves(st->board,st->player,legal);
                show_hints(*st,legal,st->chain_r,st->chain_c);
                return;
            }else{
                st->chainLock=false; st->chain_r=st->chain_c=-1;
                st->player = (st->player==1?2:1); st->updateTurn();
            }
        }
    });

    window->show();
}