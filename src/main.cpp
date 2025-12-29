// Programa principal reducido inicializa Qt, pide nombres y lanza la UI modular

#include <QApplication>
#include <QInputDialog>
#include <QLoggingCategory>
#include <QByteArray>

#include "engine.hpp"
#include "ui.hpp"

//  Filtro de warnings  
static QtMessageHandler g_prevHandler = nullptr;

static void quietWindowsGeometryWarnings(QtMsgType type,
                                         const QMessageLogContext& ctx,
                                         const QString& msg)
{
    // Geometría del QInputDialog 
    if (msg.contains("QWindowsWindow::setGeometry"))
        return;

    if (g_prevHandler) g_prevHandler(type, ctx, msg);
}

int main(int argc, char* argv[]){
    // Silenciar categorias del plugin de plataforma ANTES de iniciar Qt
    qputenv("QT_LOGGING_RULES", QByteArray("qt.qpa.*=false;qt.qpa.windows.*=false"));

    QApplication app(argc, argv);

    // Filtro puntual para los warnings de geometria
    g_prevHandler = qInstallMessageHandler(quietWindowsGeometryWarnings);

    // refuerzo por categoria en runtime
    QLoggingCategory::setFilterRules(QStringLiteral("qt.qpa.*=false\nqt.qpa.windows.*=false"));

    // Estado del juego
    Board board{}; init_board(board);

    // Nombres de jugadores 
    QString nameA = QInputDialog::getText(nullptr,"Jugador A","Nombre del jugador Reina Roja:");
    if(nameA.trimmed().isEmpty()) nameA="JugadorA";
    QString nameB = QInputDialog::getText(nullptr,"Jugador B","Nombre del jugador Reina Blanca:");
    if(nameB.trimmed().isEmpty()) nameB="JugadorB";

    // Crear y mostrar la UI modular
    run_ui(board, nameA, nameB);

    return app.exec();
}