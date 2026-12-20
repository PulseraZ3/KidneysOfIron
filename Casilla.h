#pragma once
#include <cstdlib>

using namespace std;

class Entidades;

enum TipoTerreno {
    CALLE,
    CESPED,
    AGUA,
    AGUA_PROFUNDA,
    ARENA,
    EDIFICIO
};

class Casilla
{
private:
    int fila;
    int columna;
    TipoTerreno terreno;
    double costoMovimiento;
    double bonoDefensaBase;
    Entidades* ocupante;
    bool alcanzable;
    bool atacable;

public:
    Casilla(int fila = 0, int columna = 0, TipoTerreno tipoTerreno = CESPED)
        : fila(fila), columna(columna),
        ocupante(nullptr), alcanzable(false), atacable(false)
    {
        EstablecerTerreno(tipoTerreno);
    }

    int ObtenerFila() const { return fila; }
    int ObtenerColumna() const { return columna; }

    TipoTerreno ObtenerTerreno() const { return terreno; }

    void EstablecerTerreno(TipoTerreno nuevoTerreno)
    {
        terreno = nuevoTerreno;

        switch (terreno)
        {
        case CALLE:
            costoMovimiento = 0.5;
            bonoDefensaBase = 0.0;
            break;
        case CESPED:
            costoMovimiento = 1.0;
            bonoDefensaBase = 0.0;
            break;
        case AGUA:
            if (rand() % 2 == 0)
            {
                costoMovimiento = 1.0;
            }
            else
            {
                costoMovimiento = 2.0;
            }
            bonoDefensaBase = -0.15;
            break;
        case AGUA_PROFUNDA:
            costoMovimiento = 100.0;
            bonoDefensaBase = -0.15;
            break;
        case ARENA:
            costoMovimiento = 2.0;
            bonoDefensaBase = -0.10;
            break;
        case EDIFICIO:
            costoMovimiento = 4.0;
            bonoDefensaBase = 0.25;
            break;
        }
    }

    double ObtenerCosto() const { return costoMovimiento; }
    void EstablecerCosto(double c) { costoMovimiento = c; }

    double ObtenerBonoDefensa(bool esTanque = false) const
    {
        if (terreno == EDIFICIO && esTanque)
            return 0.0;
        return bonoDefensaBase;
    }

    Entidades* ObtenerOcupante() const { return ocupante; }
    void EstablecerOcupante(Entidades* e) { ocupante = e; }

    bool EstaOcupada() const { return ocupante != nullptr; }

    bool EsAlcanzable() const { return alcanzable; }
    void EstablecerAlcanzable(bool a) { alcanzable = a; }

    bool EsAtacable() const { return atacable; }
    void EstablecerAtacable(bool a) { atacable = a; }
};