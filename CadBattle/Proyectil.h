#pragma once
#include "Tanque.h"

namespace CadBattle {
	public ref class Proyectil : public Entidad {
	public:
		property Direccion Dir;
		property int Velocidad;
		property Tanque^ Dueno;
		property bool DeJugador;

		Proyectil(int x, int y, Direccion dir, int velocidad, Tanque^ dueno, bool deJugador) : Entidad(x, y) {
			Ancho = Config::TamProyectil;
			Alto = Config::TamProyectil;
			Dir = dir;
			Velocidad = velocidad;
			Dueno = dueno;
			DeJugador = deJugador;
		}
	};
}
