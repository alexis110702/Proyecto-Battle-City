#pragma once
#include "Tanque.h"

namespace CadBattle {
	public ref class Jugador : public Tanque {
	public:
		property int XInicio;
		property int YInicio;

		Jugador(int x, int y) : Tanque(x, y, Direccion::Arriba, 4) {
			XInicio = x;
			YInicio = y;
			Vidas = Config::VidasIniciales;
			Recarga = 15;
		}
	};
}
