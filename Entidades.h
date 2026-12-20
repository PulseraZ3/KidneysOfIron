#pragma once
#include <string>
enum Direccion {
    NORTE,
    SUR,
    ESTE,
    OESTE
};
class Entidades
{
protected:
    std::string nombre;
    std::string sprite;
    Direccion direccion;
    int equipo;
    int fila;
    int columna;

public:
    Entidades(std::string nombre, std::string sprite,
        int equipo, int fila, int columna)
    {
        direccion = SUR;
        this->nombre = nombre;
        this->sprite = sprite;
        this->equipo = equipo;
        this->fila = fila;
        this->columna = columna;
    }

    virtual ~Entidades() {}

    std::string ObtenerNombre() { return nombre; }
    virtual std::string ObtenerSprite()
    {
        return sprite;
    }

    int ObtenerEquipo() { return equipo; }
    int ObtenerFila() { return fila; }
    int ObtenerColumna() { return columna; }

    void EstablecerPosicion(int fila, int columna)
    {
        this->fila = fila;
        this->columna = columna;
    }
    Direccion ObtenerDireccion()
    {
        return direccion;
    }

    void EstablecerDireccion(Direccion nuevaDireccion)
    {
        direccion = nuevaDireccion;
    }
};