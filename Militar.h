#pragma once
#include "Entidades.h"
#include <string>
#include <algorithm>
#include <cmath>

using namespace std;

enum TipoUnidad {
    INFANTERIA,
    TANQUE,
    CAZACARROS,
    BAZOOKA
};


class Militar : public Entidades
{
protected:
    TipoUnidad tipo;
    int vida;
    int vidaMax;
    int movimiento;
    double movimientoRestante;
    int ataque;
    int defensa;
    int turnosAtrincherado;
    bool seMovioEsteTurno;
    bool yaAtacoEsteTurno;
    void ConfigurarSegunTipo(TipoUnidad tipoUnidad) {
        tipo = tipoUnidad;
        vida = 100;
        vidaMax = 100;
        turnosAtrincherado = 0;
        seMovioEsteTurno = false;
        yaAtacoEsteTurno = false;

        if (tipo == INFANTERIA) {
            nombre = "Peloton de infanteria";
            movimiento = 4;
            ataque = 70;
            defensa = 70;
        }
        else if (tipo == TANQUE) {
            nombre = "Tanque";
            movimiento = 7;
            ataque = 80;
            defensa = 80;
        }
        else if (tipo == BAZOOKA) {
            nombre = "Peloton bazooka";
            movimiento = 7;
            ataque = 80;
            defensa = 80;
        }
        else {
            nombre = "Cazacarros";
            movimiento = 5;
            ataque = 70;
            defensa = 70;
        }

        movimientoRestante = movimiento;

        // Equipo 0 inicia mirando a la derecha (5.png), Equipo 1 a la izquierda (1.png)
        if (equipo == 0) {
            ActualizarOrientacionSprite(true);
        }
        else {
            ActualizarOrientacionSprite(false);
        }
    }

public:
    // Constructor de 3 argumentos (por defecto Infanteria)
    Militar(int equipoInicial, int filaInicial, int columnaInicial)
        : Entidades("Unidad", "Assets/Unidades/infanteria.png", equipoInicial, filaInicial, columnaInicial) {
        ConfigurarSegunTipo(INFANTERIA);
    }

    // Constructor de 4 argumentos (con tipo de unidad)
    Militar(int equipoInicial, int filaInicial, int columnaInicial, TipoUnidad tipoUnidad)
        : Entidades("Unidad", "Assets/Unidades/infanteria.png", equipoInicial, filaInicial, columnaInicial) {
        ConfigurarSegunTipo(tipoUnidad);
    }

    void ActualizarOrientacionSprite(bool mirarDerecha) {
        if (equipo) {
            string sufijo = "1.png";
            if (tipo == INFANTERIA) {
                sprite = "Assets/Unidades/infanteria"+sufijo;
            }
            else if (tipo == TANQUE) {
                sprite = "Assets/Unidades/tanque" + sufijo;
            }
            else if (tipo == BAZOOKA) {
                sprite = "Assets/Unidades/bazooka" + sufijo;
            }
            else {
                sprite = "Assets/Unidades/tanque" + sufijo;
            }
        }
        else {
            if (tipo == INFANTERIA) {
                sprite = "Assets/Unidades/infanteria.png";
            }
            else if (tipo == TANQUE) {
                sprite = "Assets/Unidades/tanque.png";
            }
            else if (tipo == BAZOOKA) {
                sprite = "Assets/Unidades/bazooka.png";
            }
            else {
                sprite = "Assets/Unidades/tanque.png";
            }
        }
    }

    TipoUnidad ObtenerTipo() const { return tipo; }
    int ObtenerVida() const { return vida; }
    int ObtenerVidaMax() const { return vidaMax; }
    virtual int ObtenerMovimiento() { return movimiento; }
    double ObtenerMovimientoRestante() const { return movimientoRestante; }
    int ObtenerAtaque() const { return ataque; }
    int ObtenerDefensa() const { return defensa; }
    int ObtenerTurnosAtrincherado() const { return turnosAtrincherado; }
    bool YaAtacoEsteTurno() const { return yaAtacoEsteTurno; }
    bool EstaVivo() const { return vida > 0; }

    double ObtenerFactorSalud() const {
        if (vida <= 0) {
            return 0.0;
        }
        double proporcion = (double)vida / (double)vidaMax;
        return 0.40 + (0.60 * proporcion);
    }

    void IniciarNuevoTurno() {
        movimientoRestante = movimiento;
        seMovioEsteTurno = false;
        yaAtacoEsteTurno = false;
    }

    void RegistrarMovimiento(double costo, int filaDestino, int colDestino) {
        if (colDestino > columna) {
            ActualizarOrientacionSprite(true);
        }
        else if (colDestino < columna) {
            ActualizarOrientacionSprite(false);
        }

        EstablecerPosicion(filaDestino, colDestino);
        movimientoRestante = movimientoRestante - costo;
        if (movimientoRestante < 0.0) {
            movimientoRestante = 0.0;
        }
        seMovioEsteTurno = true;
        turnosAtrincherado = 0; // Al moverse pierde el atrincheramiento
    }

    void RegistrarAtaque() {
        yaAtacoEsteTurno = true;
    }

    void FinalizarTurno() {
        if (!seMovioEsteTurno && turnosAtrincherado < 3) {
            turnosAtrincherado = turnosAtrincherado + 1;
        }
    }

    double ObtenerBonoAtrincheramiento() const {
        return turnosAtrincherado * 0.05;
    }

    double ObtenerBonoContra(TipoUnidad objetivo) const {
        if (tipo == TANQUE && objetivo == INFANTERIA) {
            return 0.40;
        }
        if (tipo == CAZACARROS && objetivo == TANQUE) {
            return 0.45;
        }
        if (tipo == INFANTERIA && objetivo == CAZACARROS) {
            return 0.35;
        }
        return 0.0;
    }

    void RecibirDanio(int danio) {
        vida = max(0, vida - danio);
    }

    // +15% de vida maxima si es Tanque, +10% para el resto
    void AplicarCuracionPorKill() {
        double porcentaje = 0.10;
        if (tipo == TANQUE) {
            porcentaje = 0.15;
        }
        int curacion = (int)round(vidaMax * porcentaje);
        vida = min(vidaMax, vida + curacion);
    }
};