#pragma once
#include "ObservadorCln.h"

using namespace CadBattle;

namespace ClnBattle {
	/// Aparicion, recogida y efecto de los objetos especiales
	public ref class PowerUpCln abstract sealed {
	public:
		static void Actualizar(Mapa^ mapa, EstadoJuego^ estado, NotificadorJuego^ eventos);
		static void Aplicar(Tanque^ t, PowerUp^ p);
	private:
		static void Generar(Mapa^ mapa, NotificadorJuego^ eventos);
	};
}
