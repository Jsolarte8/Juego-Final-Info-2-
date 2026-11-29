#include "panel_de_datos.h"
#include <QLabel>
#include <QProgressBar>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <algorithm>

namespace {
constexpr int segundosPorMinuto = 60;
constexpr int porcentajeMaximo = 100;
constexpr int umbralDeAlerta = 20;
constexpr int intervaloDeParpadeo = 450;
constexpr int anchoMinimoDeBarra = 105;
constexpr int longitudDeSegundos = 2;

void cambiarTexto(QLabel* etiqueta, const QString& texto)
{
    if (etiqueta->text() != texto) etiqueta->setText(texto);
}
}

PanelDeDatos::PanelDeDatos(QWidget* padre)
    : QWidget(padre), tiempo(new QLabel(this)), gemas(new QLabel(this)),
      oportunidades(new QLabel(this)), semilla(new QLabel(this)),
      provisiones(new QProgressBar(this)), aliento(new QProgressBar(this))
{
    auto* distribucion = new QHBoxLayout(this);
    distribucion->addWidget(tiempo);
    for (auto* barra : {provisiones, aliento}) {
        barra->setMinimumWidth(anchoMinimoDeBarra);
        barra->setRange(0, porcentajeMaximo);
        auto* columna = new QVBoxLayout;
        columna->addWidget(new QLabel(barra == provisiones ? QStringLiteral("Provisiones")
                                                          : QStringLiteral("Aliento"), this));
        columna->addWidget(barra);
        distribucion->addLayout(columna);
    }
    distribucion->addWidget(gemas);
    distribucion->addWidget(oportunidades);
    distribucion->addStretch();
    distribucion->addWidget(semilla);
    temporizadorDeAlerta.setInterval(intervaloDeParpadeo);
    connect(&temporizadorDeAlerta, &QTimer::timeout, this, [this] {
        alertaVisible = !alertaVisible;
        actualizarAlerta();
    });
    actualizarDatosEnPantalla({});
}

void PanelDeDatos::actualizarDatosEnPantalla(const DatosVisualesDePartida& datos)
{
    const int segundos = std::max(0, datos.segundosRestantes);
    cambiarTexto(tiempo, QStringLiteral("%1 %2:%3")
                 .arg(datos.esDeNoche ? QStringLiteral("Noche") : QStringLiteral("Día"))
                 .arg(segundos / segundosPorMinuto)
                 .arg(segundos % segundosPorMinuto, longitudDeSegundos, 10, QLatin1Char('0')));
    cambiarTexto(gemas, QStringLiteral("Gemas: %1").arg(datos.gemas));
    cambiarTexto(oportunidades, QStringLiteral("Acusaciones: %1").arg(datos.oportunidades));
    cambiarTexto(semilla, QStringLiteral("JUEGO #%1").arg(datos.semilla));
    const int maximo = std::max(1, datos.provisionesMaximas);
    if (provisiones->maximum() != maximo) provisiones->setMaximum(maximo);
    const int cantidad = std::clamp(datos.provisiones, 0, maximo);
    if (provisiones->value() != cantidad) provisiones->setValue(cantidad);
    const int porcentaje = std::clamp(datos.alientoPorcentual, 0, porcentajeMaximo);
    if (aliento->value() != porcentaje) aliento->setValue(porcentaje);
    const bool necesitaAlerta = static_cast<double>(cantidad) * porcentajeMaximo / maximo < umbralDeAlerta;
    if (necesitaAlerta && !temporizadorDeAlerta.isActive()) {
        alertaVisible = true;
        temporizadorDeAlerta.start();
        actualizarAlerta();
    } else if (!necesitaAlerta && temporizadorDeAlerta.isActive()) {
        temporizadorDeAlerta.stop();
        alertaVisible = false;
        actualizarAlerta();
    }
}

void PanelDeDatos::actualizarAlerta()
{
    provisiones->setStyleSheet(alertaVisible
        ? QStringLiteral("QProgressBar::chunk { background: #c0392b; }")
        : QString());
}
