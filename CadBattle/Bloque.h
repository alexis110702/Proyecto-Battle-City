#pragma once
#include "Entidad.h"
#include "Enumeraciones.h"

namespace CadBattle {
	public ref class Bloque : public Entidad {
	public:
		property TipoBloque Tipo;
		property int Resistencia;   // impactos que soporta; -1 = indestructible
		property int Duracion;      // ticks de vida (PowerUp) o cuadro de explosion (Base destruida)

		Bloque(int x, int y, TipoBloque tipo) : Entidad(x, y) {
			Tipo = tipo;
			Duracion = 0;
			if (tipo == TipoBloque::Ladrillo) Resistencia = 2;
			else if (tipo == TipoBloque::Base) Resistencia = 1;
			else Resistencia = -1;
		}
	};
}
