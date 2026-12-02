#pragma once
#include "Tanque.h"

namespace CadBattle {
	/// Tanque enemigo. Sus caracteristicas (velocidad, resistencia, puntos) las configura
	/// la fabrica concreta que lo crea (patron Factory Method en ClnBattle).
	public ref class Enemigo : public Tanque {
	public:
		property TipoEnemigo Tipo;
		property int TicksCambio;      // ticks hasta que cambie de direccion
		property int Puntos;           // puntos que otorga al ser destruido
		property int TicksNacimiento;  // mientras sea > 0 se muestra la animacion de aparicion

		Enemigo(int x, int y, TipoEnemigo tipo) : Tanque(x, y, Direccion::Abajo, 2) {
			Tipo = tipo;
			TicksCambio = 0;
			Recarga = 45;
			Puntos = 100;
			TicksNacimiento = 0;
		}
	};
}
