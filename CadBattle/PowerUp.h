#pragma once
#include "Bloque.h"

namespace CadBattle {
	public ref class PowerUp : public Bloque {
	public:
		property TipoPowerUp Efecto;

		PowerUp(int x, int y, TipoPowerUp efecto) : Bloque(x, y, TipoBloque::Bonus) {
			Efecto = efecto;
			Duracion = Config::DuracionPowerUp;
		}
	};
}
