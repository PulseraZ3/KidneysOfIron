#pragma once
#include "Casilla.h"
#include "Militar.h"
#include <vector>
#include <string>
#include <queue>
#include <cmath>
#include <algorithm>
#include <utility>
#include <functional>

using namespace std;

struct ResultadoCombate
{
    bool valido;
    int danioAlDefensor;
    int danioAlAtacante;
    bool defensorEliminado;
    bool atacanteEliminado;
};

class Tablero {
private:
    int filas;
    int columnas;
    int altoCasillas;
    int anchoCasillas;
    vector<vector<Casilla>> casillas;
    vector<vector<double>> costosMinimos;

    void PintarRectanguloTerreno(int fIni, int fFin, int cIni, int cFin, TipoTerreno tipo)
    {
        for (int f = fIni; f <= fFin; f++) {
            for (int c = cIni; c <= cFin; c++) {
                Casilla* casilla = ObtenerCasilla(f, c);
                if (casilla != nullptr) {
                    casilla->EstablecerTerreno(tipo);
                }
            }
        }
    }

public:
    Tablero(int filas = 16, int columnas = 32, int anchoCasilla = 0, int altoCasilla = 0) {
        this->filas = filas;
        this->columnas = columnas;
        this->anchoCasillas = anchoCasilla;
        this->altoCasillas = altoCasilla;

        casillas.resize(filas);
        costosMinimos.resize(filas);
        for (int f = 0; f < filas; f++) {
            casillas[f].resize(columnas);
            costosMinimos[f].resize(columnas, 1e9);
            for (int c = 0; c < columnas; c++) {
                casillas[f][c] = Casilla(f, c);
            }
        }
    }

    int ObtenerFilas() const {
        return filas;
    }

    int ObtenerColumnas() const {
        return columnas;
    }

    int ObtenerAnchoCasilla() const {
        return anchoCasillas;
    }

    int ObtenerAltoCasilla() const {
        return altoCasillas;
    }

    Casilla* ObtenerCasilla(int fila, int columna)
    {
        if (fila < 0 || fila >= filas ||
            columna < 0 || columna >= columnas)
            return nullptr;

        return &casillas[fila][columna];
    }

    const Casilla* ObtenerCasilla(int fila, int columna) const
    {
        if (fila < 0 || fila >= filas ||
            columna < 0 || columna >= columnas)
            return nullptr;

        return &casillas[fila][columna];
    }

    void AplicarMapaDesdeTexto(const vector<string>& mapaTexto) {
        int maxF = (int)mapaTexto.size();
        if (maxF > filas) {
            maxF = filas;
        }

        for (int f = 0; f < maxF; f++) {
            int maxC = (int)mapaTexto[f].size();
            if (maxC > columnas) {
                maxC = columnas;
            }
            for (int c = 0; c < maxC; c++) {
                char simbolo = mapaTexto[f][c];
                if (simbolo == 'C') {
                    casillas[f][c].EstablecerTerreno(CALLE);
                }
                else if (simbolo == 'W') {
                    casillas[f][c].EstablecerTerreno(AGUA);
                }
                else if (simbolo == 'P') {
                    casillas[f][c].EstablecerTerreno(AGUA_PROFUNDA);
                }
                else if (simbolo == 'A') {
                    casillas[f][c].EstablecerTerreno(ARENA);
                }
                else if (simbolo == 'E') {
                    casillas[f][c].EstablecerTerreno(EDIFICIO);
                }
                else {
                    casillas[f][c].EstablecerTerreno(CESPED);
                }
            }
        }
    }

    void CargarTerrenosEscenario(int idEscenario) {
        for (int f = 0; f < filas; f++) {
            for (int c = 0; c < columnas; c++) {
                casillas[f][c].EstablecerTerreno(CESPED);
            }
        }

        vector<string> mapa;

        if (idEscenario == 1) {
            //Stalingrado
            mapa = {
                "...EEAAAPP...CC..E....E.......EE",
                ".CEEEAAAPPPPPCCCCCCCCCCCCCCCC.EE",
                ".CEEEEAAAPPPPCCE.EEE........C.EE",
                ".CEEEECEEAAPPCCPPPPPPP.....EC.EE",
                ".CECCCCEEECAACCPPPPPPPPPP.EEC.EE",
                ".CCCCCCEEEEEECCEECPECCCCCCCCCCC.",
                ".CCEEECEEEEEECCEEEPPCEEECCCCCCE.",
                ".CCCCCCCCCCCCCCEEEPPCEEEEPPCEEC.",
                ".CCECCCCCCECECCEECPECCEEEEPPEEE.",
                ".CEEECCCEEEEECEEEEPPCEEEEEPPEEE.",
                ".CCEECCCEEEEECEEEEPPCECCCCEPPCCC",
                ".CEEEECEEEEEECECCEPECCCCCCCCCCC.",
                ".CCCECCEECEEECCECCCCCECCECCCCCC.",
                ".CCCCCCCCCCCCCCECCCCCE..EEEPP...",
                "EEEEEEEECCCEEEEEEEPCCE.....EP...",
                "EEEEEEEEEEEEEEEEE.P.EEEEEE..P.EE"
            };
        }
        else if (idEscenario == 2) {
            // ESCENARIO 2: DESEMBARCO DE NORMANDIA (16x32)
            // W = Mar vadeable (orilla), A = Playa de arena
            // E = Bunkers en las colinas  antitanque (obstaculos)
            // C = Camino/carretera del pueblo (derecha)
            // . = Cesped (bosque y llanura)
            mapa = {
                "WWWWWAAAAAA.E..........E........", 
                "WWWWWAAAAAA............E........",
                "WWWWWAAAAAA.E..........E........", 
                "WWWWWAAAAAA.E...........E.....CC", 
                "WWWWAAAAAAA...................CE",  
                "WWWWAAAAAAAE.E............E...CE",  
                "WWWWAAAAAAAA...........E...E..CE",  
                "WWWWAAAAAAAAAE.........E......C.",  
                "WWWWWAAAAAAAA..........E......CE",  
                "WWWWWAAAAAAAA.................C.",  
                "WWWWWWAAAAAAAAE.........CCCCCCCC",  
                "WWWWWWAAAAAAAA........E.......CE", 
                "WWWWWWAAAAAAAA........E.......C.",
                "WWWWWWAAAAAAAAA...............CE",  
                "WWWWWWWAAAAAAAAE..............CE", 
                "WWWWWWWAAAAAAAAAE.............C."  
            };
        }
        else if (idEscenario == 3) {
            // ESCENARIO 3: BATALLA DE BERLIN (16x32 real) - P = Rio Spree (100 PM), C = Puentes (0.5 PM)
            mapa = {
                "EECEEEECEEEEEEECEEEEEEECEEEEEEEE",
                "CCCCEEECCCCCCEECEEEECCCECCEEEEEE",
                "EECCEEECEEEEEEECEEECEEECEEEEEEEE",
                "CCCCCCCECCCCCCCECCCCCCCECCCCCCCC",
                "EEEEEEECEEEECEECEEEEEEECEECEEEEE",
                "EEEEEEECEEEEEEEECEEEEEECEEEEEEEE",
                ".......C...............C........",
                "PPPPPPPCPPPPPPPPPPPPPPPCPPPPPPPP",
                "PPPPPPPCPPPPPPPPPPPPPPPCPPPPPPPP",
                "CCCCEEECEEEEEEEECCCCCCCCEEEEEEEE",
                "EEECECECECEEECCCEEEEECECCCCEEEEE",
                "EEEEEEECEEEECEECEEEEECECEEEEEEEE",
                "CCCCCCCECCCCCCCECCCCCCCECCCCCCCC",
                "EEEEEEECEEEEEEECEEEEEEECEEEEEEEE",
                "EEEEEEECEEEEEEECEEEEECCCEEEEEEEE",
                "EEEEEEECEEEECEECEEEECEECEEECEEEE"
            };
        }

        AplicarMapaDesdeTexto(mapa);
    }

    void LimpiarEstadosCasillas()
    {
        for (int f = 0; f < filas; f++) {
            for (int c = 0; c < columnas; c++) {
                casillas[f][c].EstablecerAlcanzable(false);
                casillas[f][c].EstablecerAtacable(false);
                costosMinimos[f][c] = 1e9;
            }
        }
    }

    bool ColocarUnidad(Militar* unidad, int fila, int columna)
    {
        if (unidad == nullptr)
            return false;

        Casilla* destino = ObtenerCasilla(fila, columna);
        if (destino == nullptr || destino->EstaOcupada())
            return false;

        destino->EstablecerOcupante(unidad);
        unidad->EstablecerPosicion(fila, columna);
        return true;
    }

    void RemoverEntidad(int fila, int columna)
    {
        Casilla* casilla = ObtenerCasilla(fila, columna);
        if (casilla != nullptr) {
            casilla->EstablecerOcupante(nullptr);
        }
    }

    void CalcularCasillasAlcanzables(Militar* unidad)
    {
        for (int f = 0; f < filas; f++) {
            for (int c = 0; c < columnas; c++) {
                casillas[f][c].EstablecerAlcanzable(false);
                costosMinimos[f][c] = 1e9;
            }
        }

        if (unidad == nullptr || !unidad->EstaVivo() || unidad->YaAtacoEsteTurno())
            return;

        double pmDisponibles = unidad->ObtenerMovimientoRestante();
        if (pmDisponibles <= 0.0)
            return;

        int fInicio = unidad->ObtenerFila();
        int cInicio = unidad->ObtenerColumna();

        if (ObtenerCasilla(fInicio, cInicio) == nullptr)
            return;

        typedef pair<int, int> Coord;
        typedef pair<double, Coord> Nodo;
        priority_queue<Nodo, vector<Nodo>, greater<Nodo>> cola;

        costosMinimos[fInicio][cInicio] = 0.0;
        cola.push(make_pair(0.0, make_pair(fInicio, cInicio)));

        int df[4] = { -1, 1, 0, 0 };
        int dc[4] = { 0, 0, -1, 1 };

        while (!cola.empty()) {
            Nodo actual = cola.top();
            cola.pop();

            double costoActual = actual.first;
            int f = actual.second.first;
            int c = actual.second.second;

            if (costoActual > costosMinimos[f][c] + 1e-6)
                continue;

            for (int i = 0; i < 4; i++) {
                int nf = f + df[i];
                int nc = c + dc[i];

                Casilla* vecina = ObtenerCasilla(nf, nc);
                if (vecina == nullptr)
                    continue;

                if (vecina->EstaOcupada()) {
                    Militar* ocupante = (Militar*)vecina->ObtenerOcupante();
                    if (ocupante != nullptr && ocupante->ObtenerEquipo() != unidad->ObtenerEquipo()) {
                        continue;
                    }
                }

                double nuevoCosto = costoActual + vecina->ObtenerCosto();

                if (nuevoCosto <= pmDisponibles + 1e-6 && nuevoCosto < costosMinimos[nf][nc] - 1e-6) {
                    costosMinimos[nf][nc] = nuevoCosto;
                    cola.push(make_pair(nuevoCosto, make_pair(nf, nc)));
                }
            }
        }

        for (int f = 0; f < filas; f++) {
            for (int c = 0; c < columnas; c++) {
                if (f == fInicio && c == cInicio)
                    continue;

                if (costosMinimos[f][c] <= pmDisponibles + 1e-6 && !casillas[f][c].EstaOcupada()) {
                    casillas[f][c].EstablecerAlcanzable(true);
                }
            }
        }
    }

    void CalcularCasillasAtacables(Militar* unidad)
    {
        for (int f = 0; f < filas; f++) {
            for (int c = 0; c < columnas; c++) {
                casillas[f][c].EstablecerAtacable(false);
            }
        }

        if (unidad == nullptr || !unidad->EstaVivo() || unidad->YaAtacoEsteTurno())
            return;

        int fOrigen = unidad->ObtenerFila();
        int cOrigen = unidad->ObtenerColumna();

        int df[4] = { -1, 1, 0, 0 };
        int dc[4] = { 0, 0, -1, 1 };

        for (int i = 0; i < 4; i++) {
            int nf = fOrigen + df[i];
            int nc = cOrigen + dc[i];

            Casilla* vecina = ObtenerCasilla(nf, nc);
            if (vecina == nullptr)
                continue;

            if (vecina->EstaOcupada()) {
                Militar* posibleEnemigo = (Militar*)vecina->ObtenerOcupante();
                if (posibleEnemigo != nullptr &&
                    posibleEnemigo->EstaVivo() &&
                    posibleEnemigo->ObtenerEquipo() != unidad->ObtenerEquipo()) {
                    vecina->EstablecerAtacable(true);
                }
            }
        }
    }

    void CalcularOpcionesUnidad(Militar* unidad)
    {
        LimpiarEstadosCasillas();
        CalcularCasillasAlcanzables(unidad);
        CalcularCasillasAtacables(unidad);
    }

    bool MoverUnidad(Militar* unidad, int filaDestino, int colDestino)
    {
        if (unidad == nullptr || !unidad->EstaVivo())
            return false;

        Casilla* casillaDestino = ObtenerCasilla(filaDestino, colDestino);
        if (casillaDestino == nullptr || !casillaDestino->EsAlcanzable() || casillaDestino->EstaOcupada())
            return false;

        int filaOrigen = unidad->ObtenerFila();
        int colOrigen = unidad->ObtenerColumna();
        double costeUsado = costosMinimos[filaDestino][colDestino];

        Casilla* casillaOrigen = ObtenerCasilla(filaOrigen, colOrigen);
        if (casillaOrigen != nullptr) {
            casillaOrigen->EstablecerOcupante(nullptr);
        }

        casillaDestino->EstablecerOcupante(unidad);
        unidad->RegistrarMovimiento(costeUsado, filaDestino, colDestino);

        CalcularOpcionesUnidad(unidad);
        return true;
    }

    bool TieneAliadoEn8Direcciones(Militar* unidad) const
    {
        if (unidad == nullptr)
            return false;

        int fBase = unidad->ObtenerFila();
        int cBase = unidad->ObtenerColumna();

        for (int df = -1; df <= 1; df++) {
            for (int dc = -1; dc <= 1; dc++) {
                if (df == 0 && dc == 0)
                    continue;

                const Casilla* vecina = ObtenerCasilla(fBase + df, cBase + dc);
                if (vecina == nullptr)
                    continue;

                if (vecina->EstaOcupada()) {
                    Militar* posibleAliado = (Militar*)vecina->ObtenerOcupante();
                    if (posibleAliado != nullptr &&
                        posibleAliado->EstaVivo() &&
                        posibleAliado->ObtenerEquipo() == unidad->ObtenerEquipo()) {
                        return true;
                    }
                }
            }
        }

        return false;
    }

    ResultadoCombate AtacarEnCruz(Militar* atacante, Militar* defensor)
    {
        ResultadoCombate resultado;
        resultado.valido = false;
        resultado.danioAlDefensor = 0;
        resultado.danioAlAtacante = 0;
        resultado.defensorEliminado = false;
        resultado.atacanteEliminado = false;

        if (atacante == nullptr || defensor == nullptr)
            return resultado;
        if (!atacante->EstaVivo() || !defensor->EstaVivo())
            return resultado;
        if (atacante->YaAtacoEsteTurno())
            return resultado;
        if (atacante->ObtenerEquipo() == defensor->ObtenerEquipo())
            return resultado;

        int dist = abs(atacante->ObtenerFila() - defensor->ObtenerFila()) +
            abs(atacante->ObtenerColumna() - defensor->ObtenerColumna());
        if (dist != 1)
            return resultado;

        Casilla* casillaAtc = ObtenerCasilla(atacante->ObtenerFila(), atacante->ObtenerColumna());
        Casilla* casillaDef = ObtenerCasilla(defensor->ObtenerFila(), defensor->ObtenerColumna());
        if (casillaAtc == nullptr || casillaDef == nullptr)
            return resultado;

        double bonoClaseAtc = atacante->ObtenerBonoContra(defensor->ObtenerTipo());
        double bonoAliadoAtc = 0.0;
        if (TieneAliadoEn8Direcciones(atacante)) {
            bonoAliadoAtc = 0.15;
        }
        double fsAtc = atacante->ObtenerFactorSalud();
        double fuerzaAtc = atacante->ObtenerAtaque() * (1.0 + bonoClaseAtc + bonoAliadoAtc) * fsAtc;

        bool esTanqueDef = false;
        if (defensor->ObtenerTipo() == TANQUE) {
            esTanqueDef = true;
        }
        double bonoTerrenoDef = casillaDef->ObtenerBonoDefensa(esTanqueDef);
        double bonoAtrinchDef = defensor->ObtenerBonoAtrincheramiento();
        double fuerzaDef = defensor->ObtenerDefensa() * (1.0 + bonoTerrenoDef + bonoAtrinchDef);

        int danioAtc = (int)round(30.0 * (fuerzaAtc / fuerzaDef));
        if (danioAtc < 1) {
            danioAtc = 1;
        }

        defensor->RecibirDanio(danioAtc);
        atacante->RegistrarAtaque();

        resultado.valido = true;
        resultado.danioAlDefensor = danioAtc;

        if (!defensor->EstaVivo()) {
            resultado.defensorEliminado = true;
            atacante->AplicarCuracionPorKill();
            casillaDef->EstablecerOcupante(nullptr);
            LimpiarEstadosCasillas();
            return resultado;
        }

        double fsDefActualizado = defensor->ObtenerFactorSalud();
        double fuerzaContra = fuerzaDef * fsDefActualizado;
        double resistenciaAtc = atacante->ObtenerAtaque() * (1.0 + bonoClaseAtc + bonoAliadoAtc);

        int danioContra = (int)round(30.0 * (fuerzaContra / resistenciaAtc));
        if (danioContra < 1) {
            danioContra = 1;
        }

        atacante->RecibirDanio(danioContra);
        resultado.danioAlAtacante = danioContra;

        if (!atacante->EstaVivo()) {
            resultado.atacanteEliminado = true;
            defensor->AplicarCuracionPorKill();
            casillaAtc->EstablecerOcupante(nullptr);
        }

        LimpiarEstadosCasillas();
        return resultado;
    }

    void IniciarTurnoEquipo(vector<Militar*>& unidadesEquipo)
    {
        LimpiarEstadosCasillas();
        for (size_t i = 0; i < unidadesEquipo.size(); i++) {
            if (unidadesEquipo[i] != nullptr && unidadesEquipo[i]->EstaVivo()) {
                unidadesEquipo[i]->IniciarNuevoTurno();
            }
        }
    }

    void FinalizarTurnoEquipo(vector<Militar*>& unidadesEquipo)
    {
        LimpiarEstadosCasillas();
        for (size_t i = 0; i < unidadesEquipo.size(); i++) {
            if (unidadesEquipo[i] != nullptr && unidadesEquipo[i]->EstaVivo()) {
                unidadesEquipo[i]->FinalizarTurno();
            }
        }
    }
};